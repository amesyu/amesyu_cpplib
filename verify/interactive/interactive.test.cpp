#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/interactive/InteractiveJudge.hpp"
using namespace std;

// 最初に N を送り, "? i" には A_i を返す. 質問は N 回まで, 最後に "! A_1 ... A_N" で答える.
bool judge(istream& in, ostream& out, istream& secret) {
    int n;
    secret >> n;
    vector<long long> a(n);
    for (auto& x : a) secret >> x;
    out << n << endl;
    for (int asked = 0;;) {
        string type;
        if (!(in >> type)) return false;
        if (type == "!") {
            for (auto x : a) {
                long long y;
                if (!(in >> y) || y != x) return false;
            }
            return true;
        }
        int i;
        if (type != "?" || !(in >> i) || ++asked > n || i < 1 || n < i) return false;
        out << a[i - 1] << endl;
    }
}

void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        out << "? " << i + 1 << endl;
        in >> a[i];
    }
    out << "!";
    for (auto x : a) out << ' ' << x;
    out << endl;
}

void test() {
    for (string data : {"3\n5 -1 7\n", "1\n42\n", "0\n"}) {
        istringstream secret(data);
        assert(run_interactive(solve, judge, secret));
    }
    // 質問しすぎ, 誤答
    istringstream s1("2\n1 2\n");
    assert(!run_interactive([](istream& in, ostream& out) {
        int n, x;
        in >> n;
        for (int k = 0; k < 3; ++k) out << "? 1" << endl, in >> x;
        out << "! 1 1" << endl;
    }, judge, s1));
    istringstream s2("2\n1 2\n");
    assert(!run_interactive([](istream& in, ostream& out) {
        int n;
        in >> n;
        out << "! 2 1" << endl;
    }, judge, s2));
    // flush 忘れは時間切れで EOF になる
    istringstream s3("1\n9\n");
    assert(!run_interactive([](istream& in, ostream& out) {
        int n, x;
        in >> n;
        out << "? 1\n";
        in >> x;
        out << "! " << x << endl;
    }, judge, s3, chrono::milliseconds(50)));
    // 解答の例外は呼び出し側に伝わる
    istringstream s4("1\n9\n");
    bool thrown = false;
    try {
        run_interactive([](istream&, ostream&) { throw runtime_error("solver"); }, judge, s4,
                        chrono::milliseconds(50));
    } catch (const runtime_error& e) {
        thrown = string(e.what()) == "solver";
    }
    assert(thrown);
}

int main() {
    test();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
