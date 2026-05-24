AquaVac — Next-Gen IoT Smart Toilet System
A fully automated IoT-based smart toilet system built on ESP8266 — featuring IR-triggered sequential automation (suction → flush → UV sterilisation), MQ2 gas leak
detection, and real-time Telegram alerts.

>>>Problem Statement
Public and shared restrooms face three major hygiene challenges:
- Manual flushing is unhygienic and often skipped
- Gas leaks (methane, LPG) in enclosed washrooms go undetected
- No post-use sterilisation leaves surfaces contaminated

"AquaVac" solves all three with a single ESP8266-based automated system — no human interaction required from entry to exit.

 >>Key Features

- "IR-triggered automation" — detects user presence and automatically starts the cleaning sequence
- "3-stage sequential pipeline" — Suction (3s) → Flush (5s) → UV Sterilisation (4s), fully non-blocking
- "MQ2 gas leak detection" — monitors air quality continuously; fires Telegram alert instantly on detection
- "Telegram Bot integration" — real-time mobile notifications for gas alerts and system startup
- "Wi-Fi connected" — ESP8266 connects to network, enabling remote monitoring
- "Non-blocking timer logic" — uses `millis()` instead of `delay()` for reliable multi-relay control
- "Auto-reset" — system resets after each cycle, ready for next user

>>>How It Works
 Automation Sequence (triggered by IR sensor)
```
User Detected (IR LOW)
        ↓
  Suction Pump ON  ──── 3 seconds ────→  Suction OFF
                                                ↓
                                        Flush Valve ON  ──── 5 seconds ────→  Flush OFF
                                                                                    ↓
                                                                            UV Light ON  ──── 4 seconds ────→  UV OFF
                                                                                                                    ↓
                                                                                                            ✅ Cycle Complete
```


>>>Gas Detection (runs continuously in parallel)
```
MQ2 reads analog value every loop
    ↓
Value > 200 threshold?
    ↓ YES
Telegram alert → "⚠️ ALERT! Gas leakage detected!"
    ↓
Alert suppressed until value drops below threshold (no spam)
```

---

>>>Components Used
| Component | Purpose |
|---|---|
| ESP8266 (NodeMCU) | Main microcontroller + Wi-Fi |
| IR Sensor | Detects user presence (D2) |
| MQ2 Gas Sensor | Detects LPG / methane / smoke (A0) |
| Relay Module (x3) | Controls suction pump, flush valve, UV light |
| Suction Pump | Waste removal (relay on D6) |
| Flush Valve/Solenoid | Water flush (relay on D1) |
| UV Sterilisation Light | Post-flush disinfection (relay on D5) |
| Telegram Bot | Mobile alerts via `UniversalTelegramBot` library |

---

>>>Pin Configuration
| Pin | Component |
|---|---|
| `A0` | MQ2 Gas Sensor (analog) |
| `D1` | Relay — Flush Valve |
| `D2` | IR Sensor |
| `D5` | Relay — UV Light |
| `D6` | Relay — Suction Pump |

>>>Project Structure
```
AquaVac-A-Next-Gen-IoT-Suction-Toilet/
├── AQUAVAC.ino     ← Main ESP8266 sketch
└── README.md
```

>>>How to Run
1. "Install Arduino IDE"and add ESP8266 board support
2. "Install libraries:"
   - `ESP8266WiFi` — built-in with ESP8266 board package
   - `UniversalTelegramBot` — via Library Manager
   - `WiFiClientSecure` — built-in
3. "Create a Telegram Bot:"
   - Message `@BotFather` on Telegram → `/newbot` → copy the token
   - Get your chat ID from `@userinfobot`
4. "Update credentials" in the code:
   ```cpp
   const char* ssid = "YOUR_WIFI_NAME";
   const char* password = "YOUR_WIFI_PASSWORD";
   String botToken = "YOUR_BOT_TOKEN";
   String chatID = "YOUR_CHAT_ID";
   ```
5. "Upload to ESP8266" and open Serial Monitor at 115200 baud
6. On startup, you'll receive: "System Started!"* on Telegram

>>>Key Insight
This project demonstrates a real-world IoT automation pipeline — sensor input → sequential relay control → cloud notification — which is the core architecture used 
in industrial IoT systems for process automation.



