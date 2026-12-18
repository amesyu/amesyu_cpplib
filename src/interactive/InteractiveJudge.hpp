#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief 対話問題のローカル実行 (ジャッジと解答を istream / ostream でつなぐ)
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
// 解答は solve(in, out), ジャッジは judge(in, out, secret) と書く. 提出時は solve(std::cin, std::cout).
// 解答の出力は flush した時点で相手に届く. 応答がないまま timeout が過ぎると EOF として扱う.
namespace interactive_internal {
class Pipe {
  public:
    void write(const std::string& s) {
        if (s.empty()) return;
        { std::lock_guard lock(m); buf += s; }
        cv.notify_all();
    }
    void close() {
        { std::lock_guard lock(m); closed = true; }
        cv.notify_all();
    }
    // 空文字列は相手が閉じたか時間切れ.
    std::string read(std::chrono::milliseconds timeout) {
        // 応答はすぐ来ることが多いので, 眠る前に少し待ち回る.
        for (int spin = 0; spin < 4096; ++spin) {
            {
                std::lock_guard lock(m);
                if (!buf.empty() || closed) return std::exchange(buf, {});
            }
            std::this_thread::yield();
        }
        std::unique_lock lock(m);
        if (!cv.wait_for(lock, timeout, [&] { return !buf.empty() || closed; }))
            std::cerr << "interactive: no response in " << timeout.count() << " ms (missing flush?)\n";
        return std::exchange(buf, {});
    }
  private:
    std::mutex m;
    std::condition_variable cv;
    std::string buf;
    bool closed = false;
};
class OutBuf : public std::streambuf {
  public:
    explicit OutBuf(Pipe& p) : pipe(p) {}
  protected:
    int_type overflow(int_type c) override {
        if (!traits_type::eq_int_type(c, traits_type::eof())) pending += traits_type::to_char_type(c);
        return traits_type::not_eof(c);
    }
    std::streamsize xsputn(const char* s, std::streamsize n) override { pending.append(s, n); return n; }
    int sync() override { pipe.write(std::exchange(pending, {})); return 0; }
  private:
    Pipe& pipe;
    std::string pending;
};
class InBuf : public std::streambuf {
  public:
    InBuf(Pipe& p, std::chrono::milliseconds t) : pipe(p), timeout(t) {}
  protected:
    int_type underflow() override {
        if (gptr() == egptr()) {
            data = pipe.read(timeout);
            if (data.empty()) return traits_type::eof();
            setg(data.data(), data.data(), data.data() + data.size());
        }
        return traits_type::to_int_type(*gptr());
    }
  private:
    Pipe& pipe;
    std::chrono::milliseconds timeout;
    std::string data;
};
} // namespace interactive_internal
// judge の戻り値 (判定結果) を返す. solve が投げた例外は judge の終了後に投げ直す.
template <class Solve, class Judge>
auto run_interactive(Solve solve, Judge judge, std::istream& secret,
                     std::chrono::milliseconds timeout = std::chrono::seconds(5)) {
    using namespace interactive_internal;
    Pipe to_judge, to_solver;
    std::exception_ptr error;
    std::thread solver([&] {
        InBuf ib(to_solver, timeout);
        OutBuf ob(to_judge);
        std::istream in(&ib);
        std::ostream out(&ob);
        try {
            solve(in, out);
        } catch (...) {
            error = std::current_exception();
        }
        out.flush();
        to_judge.close();
    });
    InBuf ib(to_judge, timeout);
    OutBuf ob(to_solver);
    std::istream in(&ib);
    std::ostream out(&ob);
    auto finish = [&] {
        out.flush();
        to_solver.close();
        solver.join();
        if (error) std::rethrow_exception(error);
    };
    try {
        auto result = judge(in, out, secret);
        finish();
        return result;
    } catch (...) {
        to_solver.close();
        if (solver.joinable()) solver.join();
        throw;
    }
}
