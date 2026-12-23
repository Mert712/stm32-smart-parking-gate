# STM32 Smart Parking Gate & Seismic Safety Station

![Status](https://img.shields.io/badge/Status-In%20Development%20(Hardware%20%26%203D%20Prototype%20Complete)-yellow)
![MCU](https://img.shields.io/badge/MCU-STM32F407VG%20Discovery-blue)
![Core](https://img.shields.io/badge/Core-ARM%20Cortex--M4-green)
![Language](https://img.shields.io/badge/Language-Embedded%20C-lightgrey)

An automated smart parking barrier and environmental monitoring gatehouse powered by the **STM32F407VG Discovery** board. It automatically opens the barrier when a vehicle approaches, displays a clean live dashboard (time, temperature, humidity) on a 128×64 OLED screen, switches to a gate-opening status screen during vehicle transit, and activates a **seismic fail-safe override** that opens and holds the barrier whenever significant vibration is detected.

![Smart Parking Gate 3D Prototype](docs/assets/smart_parking_prototype_isometric.jpg)

---

## Key Features

- **Automated Barrier Control:** HC-SR04 ultrasonic sensor detects approaching vehicles and drives an SG90 servo gate via hardware PWM (`TIM3_CH1`).
- **Live Gatehouse Dashboard:** Displays real-time clock (`RTC`), ambient temperature, and relative humidity (`DHT22`) on a framed 128×64 SSD1306 OLED layout.
- **Dynamic Status Transitions:** Switches smoothly to a **"GATE OPENING"** screen while a vehicle passes through, then returns to the climate & clock dashboard once clear.
- **Earthquake Fail-Safe Mode:** Onboard LIS3DSH accelerometer (`SPI1` + `EXTI0`) triggers an emergency warning, activates status LEDs, and holds the barrier open for safe evacuation during tremors.
- **Low-Cost Modular Enclosure:** Designed around a 400-pin half-size breadboard inside a removable-roof gatehouse for solderless assembly and easy demo maintenance.

---

## System State Machine (FSM)

```mermaid
stateDiagram-v2
    [*] --> IDLE_MONITORING
    IDLE_MONITORING --> VEHICLE_DETECTED: distance <= 15 cm
    VEHICLE_DETECTED --> IDLE_MONITORING: clear for 3 s
    IDLE_MONITORING --> EARTHQUAKE_EMERGENCY: vibration >= threshold
    VEHICLE_DETECTED --> EARTHQUAKE_EMERGENCY: vibration >= threshold
    EARTHQUAKE_EMERGENCY --> IDLE_MONITORING: stable for 5 s
```

- **`STATE_IDLE_MONITORING`:** Barrier closed (`CCR1 = 50`); OLED displays RTC time, temperature, and humidity.
- **`STATE_VEHICLE_DETECTED`:** Barrier open (`CCR1 = 100`); OLED shows vehicle entry / gate-open notice with hold timer.
- **`STATE_EARTHQUAKE_EMERGENCY`:** Highest-priority override — barrier locked open (`CCR1 = 100`), emergency alert on OLED, onboard warning LEDs active.

---

## Hardware & Bill of Materials

Built on the verified hardware configuration from [`stm32f407-embedded-labs`](https://github.com/Mert712/stm32f407-embedded-labs) (`Lab6Servo.ioc`):

| Component | Role | STM32 Peripheral / Pins |
|---|---|---|
| STM32F407VG Discovery | Main controller (168 MHz) | Core MCU |
| SSD1306 128×64 OLED | Gatehouse UI display | `I2C1` (`PB7` SDA, `PB8` SCL) |
| HC-SR04 Ultrasonic Sensor | Vehicle detection | `TIM4_CH1` (`PB6` TRIG), `TIM2_CH1` (`PA15` ECHO) |
| SG90 Micro Servo | Barrier arm actuator | `TIM3_CH1` (`PB4` 50 Hz PWM) |
| DHT22 Sensor | Temperature & humidity | `PB9` GPIO + `TIM1` (1 µs timer) |
| LIS3DSH Accelerometer | Seismic vibration sensing | Onboard `SPI1` (`PA5`–`PA7`, `PE3` CS, `PE0` `EXTI0`) |
| Internal RTC | Live clock (LSI 32 kHz) | `RTC` |
| 400-pin Breadboard | Internal power distribution | 5V rail (Servo, HC-SR04) & 3.3V rail (OLED, DHT22) |

See [`docs/HARDWARE_WIRING.md`](docs/HARDWARE_WIRING.md) for full wiring and power-rail sharing instructions.

---

## Interactive 3D Prototype Viewer

An interactive browser-based 3D model is included at [`docs/otopark_3d_maket.html`](docs/otopark_3d_maket.html). Download and open it in any modern browser to orbit, zoom, and preview all three operating modes (`Normal`, `Vehicle Detected`, and `Earthquake!`).

---

## Repository Structure

```text
stm32-smart-parking-gate/
├── docs/
│   ├── assets/
│   │   └── smart_parking_prototype_isometric.jpg   # 3D concept render
│   ├── HARDWARE_WIRING.md                          # Pinout & breadboard guide
│   └── otopark_3d_maket.html                       # Interactive 3D mockup viewer
├── firmware/
│   ├── Core/
│   │   ├── Inc/                                    # Verified Lab6Servo headers
│   │   └── Src/
│   │       ├── smart_parking_fsm.h                 # Starter FSM interface
│   │       └── smart_parking_fsm.c                 # Starter FSM implementation
│   └── SmartParkingGate.ioc                        # STM32CubeMX hardware config
├── .gitignore
└── README.md
```

---

## Roadmap

- [x] Verify all individual sensor/actuator drivers on STM32F407VG Discovery
- [x] Design 3D isometric concept render and interactive browser prototype
- [x] Define solderless 400-pin breadboard dual power-rail layout
- [x] Implement starter 3-state FSM module (`smart_parking_fsm.h/.c`)
- [ ] Integrate FSM and custom framed OLED templates into full STM32CubeIDE `main.c`
- [ ] Calibrate LIS3DSH tremor threshold and debounce on physical enclosure
- [ ] Complete physical gatehouse build, field test, and project demo

---

## Contributors

- **Esat Mert Sayıcı** — [@Mert712](https://github.com/Mert712)
- **İbrahim Anapalı**
