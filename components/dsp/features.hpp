#pragma once
#include <vector>
#include <cmath>
inline float rms(const std::vector<float>& x){
  double s=0; for(float v: x){ s+= (double)v*v; } return std::sqrt(s/x.size());
}
inline void energy_bands(const std::vector<float>& x, float fs,
                         float f1,float f2,float f3,float f4,
                         float& e1,float& e2,float& e3){
  size_t N=x.size(); size_t K=N/2+1;
  std::vector<double> re(K,0), im(K,0);
  for(size_t k=0;k<K;++k){
    for(size_t n=0;n<N;++n){
      double a = -2.0*3.1415926535*(double)k*(double)n/(double)N;
      re[k]+= x[n]*std::cos(a); im[k]+= x[n]*std::sin(a);
    }
  }
  auto band=[&](float a,float b){
    size_t ka=std::max<size_t>(0, std::floor(a*N/fs));
    size_t kb=std::min<size_t>(K-1, std::floor(b*N/fs));
    double e=0; for(size_t k=ka;k<=kb;++k) e+= re[k]*re[k]+im[k]*im[k];
    return (float)(e/N);
  };
  e1=band(f1,f2); e2=band(f2,f3); e3=band(f3,f4);
}
