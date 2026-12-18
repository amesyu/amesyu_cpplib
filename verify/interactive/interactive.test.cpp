#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/interactive/InteractiveJudge.hpp"
using namespace std;
using namespace interactive;

int judge(istream& is, ostream& os, istream& secret) {
    int n;
    if (!(secret >> n) || n < 0) return WA;
    vector<int> a(n);
    for (int& x : a) if (!(secret >> x)) return WA;
    os << n << endl;
    int count = 0;
    string type;
    while (is >> type) {
        if (type == "query") {
            if (count == n) return QLE;
            ++count;
            int i;
            if (!(is >> i) || i < 1 || i > n) return WA;
            os << a[i - 1] << endl;
        } else if (type == "answer") {
            long long sum;
            if (!(is >> sum) || sum != accumulate(a.begin(), a.end(), 0LL)) return WA;
            return AC;
        } else {
            return WA;
        }
    }
    return WA;
}

void solve(istream& is, ostream& os) {
    int n;
    if (!(is >> n)) return;
    long long sum = 0;
    for (int i = 1; i <= n; ++i) {
        os << "query " << i << endl;
        int x;
        if (!(is >> x)) return;
        sum += x;
    }
    os << "answer " << sum << endl;
}

void test() {
    istringstream secret("3 7 -1 2\n0\n1 42\n");
    for (int i = 0; i < 3; ++i) assert(run_interactive(judge, solve, secret) == AC);

    auto check = [](auto f) {
        istringstream data("1 42");
        return run_interactive(judge, f, data);
    };
    for (string s : {"", "bad", "query 0", "query 2", "query x", "answer 0", "answer"})
        assert(check([&](istream&, ostream& os) { os << s; }) == WA);
    assert(check([](istream&, ostream& os) { os << "answer 42"; }) == AC);

    bool eof = false;
    auto verdict = check([&](istream& is, ostream& os) {
        int n, x;
        is >> n;
        os << "que" << flush << "ry 1\nquery 1\n" << flush;
        is >> x;
        assert(x == 42);
        eof = !(is >> x);
    });
    assert(eof && verdict == QLE);

    // flush せずに返答を待つと、両者が入力待ちになる。
    assert(check([](istream& is, ostream& os) {
        int n, x;
        is >> n;
        os << "query 1\n";
        assert(!(is >> x));
    }) == IDLE);

    ostringstream result;
    for (int code : {AC, WA, QLE, IDLE, 99}) result << Verdict{code} << ' ';
    assert(result.str() == "AC WA QLE IDLE 99 ");

    try {
        check([](istream&, ostream&) { throw runtime_error("solve"); });
        assert(false);
    } catch (const runtime_error& e) {
        assert(string(e.what()) == "solve");
    }
    try {
        run_interactive([](istream&, ostream&, istream&) -> int { throw runtime_error("judge"); },
                        solve);
        assert(false);
    } catch (const runtime_error& e) {
        assert(string(e.what()) == "judge");
    }
}

int main() {
    test();
    long long sum = 0;
    auto check = [&](istream& is, ostream& os, istream& secret) {
        long long a, b;
        if (!(secret >> a >> b)) return 1;
        os << a << ' ' << b << endl;
        return (is >> sum) && sum == a + b ? AC : WA;
    };
    auto add = [](istream& is, ostream& os) {
        long long a, b;
        if (is >> a >> b) os << a + b << endl;
    };
    auto result = run_interactive(check, add);
    if (result != AC) return result.code;
    cout << sum << '\n';
}
