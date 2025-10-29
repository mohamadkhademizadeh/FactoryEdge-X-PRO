# FactoryEdge‑X PRO (ESP32, ESP‑IDF/FreeRTOS)

Industrial **edge firmware** for ESP32 tailored to your robotics/automation profile:
- High-rate **vibration** path (ADC DMA → DSP → TinyML anomaly)
- **I²S** mic path (optional audio analytics)
- **IMU**/Temp via **I²C** (sensor fusion hooks)
- **Modbus RTU** (RS485) PLC integration
- **MQTT** telemetry (QoS1) + command RPC
- **HTTP** Web UI (embedded assets or SPIFFS) — config + live charts
- **OTA** with rollback hooks
- **NTP** time sync, **diagnostics** and crash logs
- Modular **task/bus** architecture with typed messages and tracing

> This is a *production-style scaffold* designed to scale to 20k+ LoC cleanly. Start here, then expand modules as needed.

## Quickstart
```bash
pio run -e esp32dev
pio run -e esp32dev -t upload
pio device monitor -b 115200
```

See `docs/` for architecture, message schema, and extension roadmap.
