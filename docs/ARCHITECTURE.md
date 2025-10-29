# Architecture
- **Tasks**: Sensor (ADC) → DSP → ML → MQTT, plus Modbus, HTTP, NTP.
- **Bus**: Lock-free rings `g_bus`, `g_infer_bus` carry typed `BusMsg`.
- **DSP**: Hann, RMS, energy bands (simple DFT).
- **ML**: TinyAE placeholder; drop TFLM model into `components/ml/model_data.c`.
- **Web UI**: Single-file app; production uses SPIFFS + richer UI and WS.
- **Modbus**: RTU master stub; replace with esp-modbus for real PLCs.
