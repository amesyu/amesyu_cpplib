#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief 対話問題用の入出力 (質問回数制限・ローカル実行対応)
 * @date 2026-12-17 16:11 (JST)
 * @commit b06e13f
 */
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
        out << "? " << s << std::endl;
        Reply value;
        if (!(in >> value)) throw std::runtime_error("interactive input failed");
        return value;
    }

    template <class... Args> void answer(const Args&... args) {
        assert(!finished);
        finished = true;
        out << "! " << join(args...) << std::endl;
    }

  private:
    int limit, used = 0;
    bool finished = false;
    std::istream& in;
    std::ostream& out;
    Handler handler;

    template <class T, class... Args> static std::string join(const T& first, const Args&... rest) {
        std::ostringstream os;
        os << first;
        ((os << ' ' << rest), ...);
        return os.str();
    }
};
