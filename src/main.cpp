#include <vector>
#include <string>
#include <cstdio>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_timer.h"

#include "include/app.hpp"
#include "components/rtos/task_names.hpp"
#include "components/bus/messages.hpp"
#include "components/bus/ring.hpp"
#include "components/dsp/window.hpp"
#include "components/dsp/features.hpp"
#include "components/ml/tflm.hpp"
#include "components/hal/adc/adc.hpp"
#include "components/services/mqtt/mqtt.hpp"
#include "components/services/http/http.hpp"
#include "components/services/ntp/time.hpp"
#include "components/services/modbus/rtu.hpp"
#include "components/config/config.hpp"
#include "components/utils/serde.hpp"

static Ring<BusMsg, 128> g_bus;
static Ring<BusMsg, 128> g_infer_bus;

extern "C" void app_main(void){ app::start(); }

namespace app {
  void task_sensor(void*){
    ADC adc; adc.init(34, 1000.0f);
    for(;;){
      auto x = adc.read(256);
      hann(x);
      float R = rms(x); float e1,e2,e3; energy_bands(x, 1000.0f, 0,60,60,200,200,400, e1,e2,e3);
      FeatureFrame f { (uint64_t)(esp_timer_get_time()/1000ULL), R, e1,e2,e3 };
      BusMsg m; m.type = MsgType::Feature; m.feat = f; g_bus.push(m);
      vTaskDelay(pdMS_TO_TICKS(50));
    }
  }
  void task_ml(void*){
    TinyAE ae; ae.init();
    for(;;){
      BusMsg in;
      if (g_bus.pop(in) && in.type==MsgType::Feature){
        std::vector<float> F = {in.feat.rms, in.feat.e_low, in.feat.e_mid, in.feat.e_high};
        float s = ae.score(F);
        InferMsg im { in.feat.ts_ms, s, in.feat };
        BusMsg out; out.type=MsgType::Infer; out.infer = im; g_infer_bus.push(out);
      } else {
        vTaskDelay(pdMS_TO_TICKS(5));
      }
    }
  }
  void task_mqtt(void*){
    mq::start(cfg::mqtt_uri());
    char buf[256];
    for(;;){
      BusMsg m;
      if (g_infer_bus.pop(m) && m.type==MsgType::Infer){
        auto &im = m.infer;
        int n = snprintf(buf, sizeof(buf),
          "{\"ts\":%llu,\"score\":%.4f,\"rms\":%.4f,\"e1\":%.4f,\"e2\":%.4f,\"e3\":%.4f}",
          (unsigned long long)im.ts_ms, im.score, im.feat.rms, im.feat.e_low, im.feat.e_mid, im.feat.e_high);
        mq::pub(cfg::mqtt_base()+"/infer", std::string(buf, n));
      } else {
        vTaskDelay(pdMS_TO_TICKS(10));
      }
    }
  }
  void task_modbus(void*){
    mbrtu::init(2,17,16,4,115200);
    for(;;){
      std::vector<uint16_t> regs; mbrtu::read_holding(1, 0x10, 4, regs);
      // Could push onto bus if needed.
      vTaskDelay(pdMS_TO_TICKS(500));
    }
  }
  void task_http(void*){
    web::start();
    for(;;) vTaskDelay(pdMS_TO_TICKS(1000));
  }
  void start(){
    ntp::start();
    xTaskCreatePinnedToCore(task_sensor, TASK_SENSOR, 4096, nullptr, 5, nullptr, 0);
    xTaskCreatePinnedToCore(task_ml,     TASK_ML,     4096, nullptr, 6, nullptr, 1);
    xTaskCreatePinnedToCore(task_mqtt,   TASK_MQTT,   4096, nullptr, 4, nullptr, 1);
    xTaskCreatePinnedToCore(task_modbus, TASK_MODBUS, 4096, nullptr, 4, nullptr, 0);
    xTaskCreatePinnedToCore(task_http,   TASK_HTTP,   4096, nullptr, 3, nullptr, 0);
  }
}
