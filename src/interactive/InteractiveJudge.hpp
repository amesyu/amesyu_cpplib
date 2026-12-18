#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief 対話問題のローカル実行と判定 (judge / solve)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/interactive/InteractiveJudge.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
namespace interactive {
// int のまま return 1 と return QLE を同じラムダで使える。
inline constexpr int AC = 0, WA = 1, QLE = 2, IDLE = 3;

struct Verdict {
    int code;
    constexpr operator int() const { return code; }

    friend std::ostream& operator<<(std::ostream& os, Verdict v) {
        switch (v.code) {
            case AC: return os << "AC";
            case WA: return os << "WA";
            case QLE: return os << "QLE";
            case IDLE: return os << "IDLE";
            default: return os << v.code;
        }
    }
};
} // namespace interactive

namespace interactive_internal {
struct Channel {
    std::string data;
    bool waiting = false, closed = false;
};

struct Session {
    Channel queries, replies;
    std::mutex mutex;
    std::condition_variable cv;
    bool idle = false;

    void send(Channel& ch, std::string data, bool close = false) {
        {
            std::lock_guard lock(mutex);
            if (ch.data.empty()) ch.data = std::move(data);
            else ch.data += data;
            ch.closed = close;
        }
        cv.notify_all();
    }

    std::string receive(Channel& in, const Channel& out) {
        std::unique_lock lock(mutex);
        if (in.data.empty() && !in.closed && !idle) {
            // 通知直後は相手がまだ起きていない場合がある。両方向とも空なら進めない。
            if (out.waiting && out.data.empty()) {
                idle = true;
                cv.notify_all();
                return {};
            }
            in.waiting = true;
            cv.wait(lock, [&] { return idle || in.closed || !in.data.empty(); });
            in.waiting = false;
        }
        if (idle) return {};
        return std::exchange(in.data, {});
    }
};

class Input : public std::streambuf {
    Session& session;
    Channel& in;
    Channel& out;
    std::string data;

    int_type underflow() override {
        if (gptr() == egptr()) {
            data = session.receive(in, out);
            if (data.empty()) return traits_type::eof();
            setg(data.data(), data.data(), data.data() + data.size());
        }
        return traits_type::to_int_type(*gptr());
    }

  public:
    Input(Session& session, Channel& in, Channel& out) : session(session), in(in), out(out) {}
};

class Output : public std::stringbuf {
    Session& session;
    Channel& out;

    int sync() override {
        session.send(out, std::move(*this).str());
        return 0;
    }

  public:
    Output(Session& session, Channel& out) : session(session), out(out) {}
};

// 終了時は残った出力を渡し、例外時も必ず相手の読み取りを解除する。
template <class F>
void run(Session& session, Channel& in, Channel& out, F f) {
    try {
        Input ib(session, in, out);
        Output ob(session, out);
        std::istream is(&ib);
        std::ostream os(&ob);
        f(is, os);
        session.send(out, std::move(ob).str(), true);
    } catch (...) {
        session.send(out, {}, true);
        throw;
    }
}
} // namespace interactive_internal

// judge(is, os, secret) と solve(is, os) を接続し、judge の判定を返す。
template <class Judge, class Solve>
interactive::Verdict run_interactive(Judge&& judge, Solve&& solve, std::istream& secret = std::cin) {
    interactive_internal::Session session;
    std::exception_ptr error;
    std::jthread solver([&] {
        try {
            interactive_internal::run(session, session.replies, session.queries, std::ref(solve));
        } catch (...) {
            error = std::current_exception();
        }
    });
    int code;
    interactive_internal::run(session, session.queries, session.replies,
                              [&](std::istream& is, std::ostream& os) { code = judge(is, os, secret); });
    solver.join();
    if (error) std::rethrow_exception(error);
    return {session.idle ? interactive::IDLE : code};
}

// "? payload" を送信して応答を 1 つ読む. local には模擬ジャッジを渡せる.
template <class Reply = int> struct InteractiveJudge {
    using Handler = std::function<Reply(const std::string&)>;

    explicit InteractiveJudge(int limit, std::istream& in = std::cin, std::ostream& out = std::cout)
        : limit(limit), in(in), out(out) {
        assert(limit >= 0);
    }

    InteractiveJudge(int limit, Handler local) : InteractiveJudge(limit) {
        handler = std::move(local);
    }

    int count() const { return used; }

    template <class... Args> Reply ask(const Args&... args) {
        assert(!finished && used < limit);
        ++used;
        auto s = join(args...);
        if (handler) return handler(s);
        out << line('?', s) << std::endl;
        Reply value;
        if (!(in >> value)) throw std::runtime_error("interactive input failed");
        return value;
    }

    // 模擬ジャッジ使用時は出力せず, submitted() で回答を取得できる.
    template <class... Args> void answer(const Args&... args) {
        assert(!finished);
        finished = true;
        result = join(args...);
        if (!handler) out << line('!', *result) << std::endl;
    }

    const std::optional<std::string>& submitted() const { return result; }

  private:
    int limit, used = 0;
    bool finished = false;
    std::istream& in;
    std::ostream& out;
    Handler handler;
    std::optional<std::string> result;

    // 引数なしなら空文字列.
    template <class... Args> static std::string join(const Args&... args) {
        std::ostringstream os;
        [[maybe_unused]] bool first = true;
        ((os << (first ? "" : " ") << args, first = false), ...);
        return os.str();
    }

    static std::string line(char mark, const std::string& s) {
        return s.empty() ? std::string(1, mark) : mark + (' ' + s);
    }
};
