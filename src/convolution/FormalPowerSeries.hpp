#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Convolution.hpp"
#include "Convolution998244353.hpp"

/**
 * @brief FormalPowerSeries
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/convolution/FormalPowerSeries.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 */
template <class Mint = ModInt<998244353>> struct FormalPowerSeries : std::vector<Mint> {
    using Base = std::vector<Mint>;
    using FPS = FormalPowerSeries;
    using Base::Base;
    using Base::size;
    using Base::operator[];

    FormalPowerSeries(Base a) : Base(std::move(a)) {}

    // 先頭 n 項を取り出し, 不足分は 0 で埋める.
    FPS pre(int n) const {
        assert(n >= 0);
        FPS a(this->begin(), this->begin() + std::min(n, int(size())));
        a.resize(n);
        return a;
    }

    FPS& operator+=(const FPS& b) {
        this->resize(std::max(size(), b.size()));
        for (int i = 0; i < int(b.size()); ++i) (*this)[i] += b[i];
        return *this;
    }

    FPS& operator-=(const FPS& b) {
        this->resize(std::max(size(), b.size()));
        for (int i = 0; i < int(b.size()); ++i) (*this)[i] -= b[i];
        return *this;
    }

    FPS& operator*=(Mint c) {
        for (auto& x : *this) x *= c;
        return *this;
    }

    friend FPS operator+(FPS a, const FPS& b) { return a += b; }

    friend FPS operator-(FPS a, const FPS& b) { return a -= b; }

    friend FPS operator*(FPS a, Mint c) { return a *= c; }

    friend FPS operator*(const FPS& a, const FPS& b) {
        if constexpr (std::same_as<Mint, ModInt<998244353>>) {
            if (a.size() + b.size() <= (1u << 23) + 1)
                return convolution998244353<Mint>(a, b);
        }
        return convolution<Mint>(a, b);
    }

    FPS diff() const {
        FPS a(size() ? size() - 1 : 0);
        for (int i = 1; i < int(size()); ++i) a[i - 1] = (*this)[i] * i;
        return a;
    }

    FPS integral() const {
        assert(int(size()) < Mint::mod());
        FPS a(size() + 1);
        if (size()) a[1] = 1;
        for (int i = 2; i <= int(size()); ++i) a[i] = -Mint(Mint::mod() / i) * a[Mint::mod() % i];
        for (int i = 1; i <= int(size()); ++i) a[i] *= (*this)[i - 1];
        return a;
    }

    FPS inv(int n = -1) const {
        if (n < 0) n = size();
        if (!n) return {};
        assert(size() && (*this)[0] != Mint(0));
        FPS g{(*this)[0].inv()};
        for (int m = 1; m < n; m *= 2) {
            int k = std::min(2 * m, n);
            g = (g * (FPS{Mint(2)} - (pre(k) * g).pre(k))).pre(k);
        }
        return g;
    }

    FPS log(int n = -1) const {
        if (n < 0) n = size();
        if (!n) return {};
        assert(size() && (*this)[0] == Mint(1));
        return (pre(n).diff() * inv(n)).pre(n - 1).integral();
    }

    FPS exp(int n = -1) const {
        if (n < 0) n = size();
        if (!n) return {};
        assert(!size() || (*this)[0] == Mint(0));
        FPS g{Mint(1)};
        for (int m = 1; m < n; m *= 2) {
            int k = std::min(2 * m, n);
            auto correction = pre(k) - g.log(k);
            correction[0] += 1;
            g = (g * correction).pre(k);
        }
        return g;
    }

    FPS pow(long long exponent, int n = -1) const {
        assert(exponent >= 0);
        if (n < 0) n = size();
        FPS ans(n);
        if (!n) return ans;
        if (!exponent) {
            ans[0] = 1;
            return ans;
        }
        int d = 0;
        while (d < int(size()) && (*this)[d] == Mint(0)) ++d;
        if (d == int(size()) || d > (n - 1) / exponent) return ans;
        int shift = d * exponent;
        Mint c = (*this)[d];
        FPS f(this->begin() + d, this->end());
        FPS g = ((f * c.inv()).log(n - shift) * Mint(exponent)).exp(n - shift) * c.pow(exponent);
        std::copy(g.begin(), g.end(), ans.begin() + shift);
        return ans;
    }

    FPS sqrt(int n = -1) const {
        if (n < 0) n = size();
        if (!n) return {};
        int d = 0;
        while (d < int(size()) && (*this)[d] == Mint(0)) ++d;
        int shift = d / 2;
        if (d == int(size()) || shift >= n) return FPS(n);
        if (d % 2) return {};
        auto root = mod_sqrt((*this)[d]);
        if (!root) return {};
        int terms = n - shift;
        FPS g{*root}, inverse{root->inv()};
        Mint half = Mint(2).inv();
        for (int m = 1; m < terms; m *= 2) {
            int k = std::min(2 * m, terms);
            auto square = g * g;
            square.resize(k);
            FPS residual(k - m);
            for (int index = m; index < k; ++index) {
                Mint coefficient = index < int(size()) - d ? (*this)[d + index] : Mint(0);
                residual[index - m] = coefficient - square[index];
            }
            auto correction = residual * inverse;
            for (int index = 0; index < k - m; ++index)
                g.push_back(correction[index] * half);
            if (k == terms) break;

            auto product = g * inverse;
            auto excess = FPS(product.begin() + m, product.begin() + k) * inverse;
            for (int index = 0; index < k - m; ++index)
                inverse.push_back(-excess[index]);
        }
        FPS ans(n);
        std::copy(g.begin(), g.end(), ans.begin() + shift);
        return ans;
    }

  private:
    // Tonelli-Shanks. x != 0.
    static std::optional<Mint> mod_sqrt(Mint x) {
        int q = Mint::mod() - 1;
        if (x.pow(q / 2) != Mint(1)) return std::nullopt;
        int s = std::countr_zero(unsigned(q));
        q >>= s;
        Mint z = 2;
        while (z.pow((Mint::mod() - 1) / 2) == Mint(1)) z += 1;
        Mint c = z.pow(q), r = x.pow((q + 1) / 2), t = x.pow(q);
        while (t != Mint(1)) {
            int i = 0;
            for (Mint y = t; y != Mint(1); y *= y) ++i;
            Mint b = c.pow(1LL << (s - i - 1));
            r *= b;
            c = b * b;
            t *= c;
            s = i;
        }
        return r;
    }
};
