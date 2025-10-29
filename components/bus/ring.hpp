#pragma once
#include <atomic>
#include <cstddef>
template<typename T, size_t N>
class Ring {
public:
  bool push(const T& v){
    auto w = widx.load(std::memory_order_relaxed);
    auto r = ridx.load(std::memory_order_acquire);
    if (((w+1)%N)==r) return false;
    buf[w]=v;
    widx.store((w+1)%N, std::memory_order_release);
    return true;
  }
  bool pop(T& out){
    auto r = ridx.load(std::memory_order_relaxed);
    auto w = widx.load(std::memory_order_acquire);
    if (r==w) return false;
    out = buf[r];
    ridx.store((r+1)%N, std::memory_order_release);
    return true;
  }
private:
  T buf[N];
  std::atomic<size_t> ridx{0}, widx{0};
};
