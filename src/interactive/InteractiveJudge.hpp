#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief 対話問題用の入出力 (質問回数制限・ローカル実行対応)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/interactive/InteractiveJudge.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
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
