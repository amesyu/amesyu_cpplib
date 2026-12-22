#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief ExtPriorityQueue
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/ExtPriorityQueue.hpp
 * @date 2026-12-21 01:57 (JST)
 * @commit 2171c7a
 * @note erase(x) は x がキューに含まれている場合のみ呼ぶこと
 */
template<
    class T,
    class Container = std::vector<T>,
    class Compare = std::less<typename Container::value_type>
>
struct ExPriorityQueue {
public:
    ExPriorityQueue() = default;
    void push(const T& x) {
        pq1.push(x);
    }
    void erase(const T& x) {
        pq2.push(x);
    }
    T top() {
        sync();
        return pq1.top();
    }
    void pop() {
        sync();
        pq1.pop();
    }
    int size() const { return (int)pq1.size() - (int)pq2.size(); }
    bool empty() const { return size() == 0; }
private:
    std::priority_queue<T, Container, Compare> pq1, pq2;
    void sync() {
        while(!pq2.empty() && pq1.top() == pq2.top()) {
            pq1.pop();
            pq2.pop();
        }
    }
};

template<class T, class... Options>
using ExtPriorityQueue = ExPriorityQueue<T, Options...>;
