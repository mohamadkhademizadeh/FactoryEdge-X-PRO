#pragma once
#include <vector>
namespace mbrtu {
  inline bool init(int uart,int tx,int rx,int de,int baud){ (void)uart;(void)tx;(void)rx;(void)de;(void)baud; return true; }
  inline bool read_holding(uint8_t id, uint16_t addr, uint16_t cnt, std::vector<uint16_t>& out){
    out.resize(cnt); for(int i=0;i<cnt;i++) out[i]=addr+i; return true;
  }
}
