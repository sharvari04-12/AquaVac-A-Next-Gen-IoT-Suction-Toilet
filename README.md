>>>Electronic Voting Machine using Arduino<<<
A hardware-based Electronic Voting Machine (EVM) prototype built with Arduino and a 16x2 I2C LCD display — supports 4 political parties,
real-time vote display, automatic winner declaration, and tie detection.

Problem Statement:
Traditional paper-based voting is slow, error-prone, and difficult to count at scale. This project builds a simplified but functional EVM prototype that 
demonstrates secure vote casting, real-time counting, and automatic result declaration — using only a microcontroller and basic hardware components.

>>>Key Features
-"4-party voting system" — BJP, INC, AAP, and OTH (Others)
-"Real-time vote count display" on 16x2 I2C LCD — updates instantly after every vote
-"5-button interface"— 4 voting buttons + 1 result button
-"Automatic winner declaration" — LCD displays winning party on result button press
-"Tie detection" — displays "Tie Up Or No Result" when no clear winner
-"No-vote guard" — detects and displays "No Voting..." if result is requested with zero votes
-"LED confirmation" — LED blinks on each valid vote cast
"Vote reset" — all counts reset to zero after result is displayed, ready for next round

>>>Components Used
| Component | Specification |
| Microcontroller | Arduino (Uno/Nano) |
| Display | 16x2 I2C LCD (address 0x27) |
| Input | 5x Tactile Push Buttons |
| Indicators | 2x LEDs (vote confirmation + result) |
| Communication | I2C protocol (SDA/SCL) |
| Library | `LiquidCrystal_I2C`, `Wire.h` |

>>>How It Works
>Voting Phase
- Each of the 4 buttons (pins 3–6) corresponds to one party: BJP, INC, AAP, OTH
- Pressing a button increments that party's vote count
- The LCD continuously shows all 4 party names with live vote counts below them
- An LED blinks for 300ms to confirm each vote was registered
>Result Phase
- Pressing the 5th button (pin 7) triggers result calculation
- The system compares all 4 vote totals and displays the winning party
- If counts are equal or no votes were cast, appropriate messages are shown
- All vote counts reset to zero after result display — system is ready for next session

>>>LCD Layout (during voting)
BJP  INC  AAP  OTH
 3    5    2    1

>>>Project Structure
Electronic-Voting-Machine-Project/
├── evm.ino          ← Main Arduino sketch
├── EVM_VIDEO.mp4    ← Demo video of working hardware
└── README.md

>>>How to Run
1. **Install Arduino IDE** from [arduino.cc](https://www.arduino.cc/en/software)
2. **Install the library** — go to Sketch → Include Library → Manage Libraries → search `LiquidCrystal I2C` → Install
3. **Wire the components** as per the pin definitions in code:
   - Buttons → pins 3, 4, 5, 6, 7
   - LEDs → pins 10, 11, 12, 13
   - LCD → I2C (SDA/SCL) with address `0x27`
4. **Upload `evm.ino`** to your Arduino board
5. Press voting buttons to cast votes, press button 5 to see results
"Note:" If LCD doesn't display, try changing I2C address from `0x27` to `0x3F` in line 3 of the code.

>>>Key Learnings
- I2C communication protocol for LCD interfacing
- Debounce logic using `while(digitalRead(sw)==0)` to prevent multiple vote registration on single press
- Real-time state management on a microcontroller with no OS
- Interrupt-free polling loop design for embedded systems

 👩‍💻 Author
Sharvari Mahajan & Group 
Electronics & Telecommunication Engineering, K.C. College of Engineering  
[LinkedIn](https://www.linkedin.com/in/sharvari-mahajan-2568ba2a1) · [GitHub](https://github.com/sharvari04-12)
