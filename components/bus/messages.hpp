#pragma once
#include <stdint.h>

struct FeatureFrame {
  uint64_t ts_ms;
  float rms;
  float e_low, e_mid, e_high;
};

struct InferMsg {
  uint64_t ts_ms;
  float score;
  FeatureFrame feat;
};

struct ModbusSnapshot {
  uint64_t ts_ms;
  uint16_t regs[8];
  int count;
};

enum class MsgType : uint8_t { Feature=1, Infer=2, Modbus=3 };

struct BusMsg {
  MsgType type;
  union {
    FeatureFrame feat;
    InferMsg infer;
    ModbusSnapshot modbus;
  };
};
