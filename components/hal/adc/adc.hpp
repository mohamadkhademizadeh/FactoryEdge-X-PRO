#pragma once
#include <vector>
class ADC {
public:
  bool init(int pin, float fs){ (void)pin; sr=fs; return true; }
  std::vector<float> read(size_t N){
    std::vector<float> x(N);
    static float ph=0;
    for(size_t i=0;i<N;++i){ float t=ph+i/sr; x[i]=0.2f*sinf(2*3.14159f*50*t)+0.03f*((i*31)%100)/100.0f; }
    ph+=N/sr; return x;
  }
private: float sr=1000.0f;
};
