#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Matrix
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/math/Matrix.hpp
 * @date 2026-12-21 01:57 (JST)
 * @commit 2171c7a
 */
namespace matrix_internal {
template <class T> T add(T a, T b) {
    return a + b;
}

template <class T> T mul(T a, T b) {
    return a * b;
}

template <class T> T zero() {
    return T(0);
}

template <class T> T one() {
    return T(1);
}
} // namespace matrix_internal

template <class T, T (*add)(T, T) = matrix_internal::add<T>,
          T (*mul)(T, T) = matrix_internal::mul<T>, T (*zero)() = matrix_internal::zero<T>,
          T (*one)() = matrix_internal::one<T>>
struct Matrix {
    Matrix(int h = 0, int w = 0) : w(w), a(h, std::vector<T>(w, zero())) {}

    explicit Matrix(std::vector<std::vector<T>> v)
        : w(v.empty() ? 0 : v[0].size()), a(std::move(v)) {
        for (auto& row : a) assert(int(row.size()) == w);
    }

    int height() const { return a.size(); }

    int width() const { return w; }

    std::vector<T>& operator[](int i) {
        assert(0 <= i && i < height());
        return a[i];
    }

    const std::vector<T>& operator[](int i) const {
        assert(0 <= i && i < height());
        return a[i];
    }

    static Matrix identity(int n) {
        Matrix r(n, n);
        for (int i = 0; i < n; ++i) r[i][i] = one();
        return r;
    }

    Matrix operator+(const Matrix& b) const {
        assert(height() == b.height() && w == b.w);
        Matrix r = *this;
        for (int i = 0; i < height(); ++i)
            for (int j = 0; j < w; ++j) r[i][j] = add(a[i][j], b[i][j]);
        return r;
    }

    Matrix operator*(const Matrix& b) const {
        assert(w == b.height());
        Matrix r(height(), b.w);
        for (int i = 0; i < height(); ++i)
            for (int k = 0; k < w; ++k)
                for (int j = 0; j < b.w; ++j) r[i][j] = add(r[i][j], mul(a[i][k], b[k][j]));
        return r;
    }

    Matrix pow(long long k) const {
        assert(height() == w && k >= 0);
        if (k == 0) return identity(w);
        Matrix result = *this;
        for (auto bit = std::bit_floor(static_cast<unsigned long long>(k)) >> 1; bit; bit >>= 1) {
            result = result * result;
            if (k & bit) result = result * (*this);
        }
        return result;
    }

  private:
    int w;
    std::vector<std::vector<T>> a;
};
