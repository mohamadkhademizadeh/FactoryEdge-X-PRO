#pragma once
#include <vector>
#include <cmath>
inline void hann(std::vector<float>& x){
  size_t N=x.size();
  for(size_t n=0;n<N;++n){
    float w = 0.5f - 0.5f*std::cos(2.0f*3.1415926535f*n/(N-1));
    x[n]*=w;
  }
}
