# Gremlins - Arduino Tamagotchi Clone

A retro virtual pet handheld console built on the **Arduino Uno (ATmega328P)**. Features an animated 128×64 monochrome OLED display, a DS1302 real-time clock (RTC) for persistent timekeeping, a responsive 3-button control system, and a piezo buzzer for sound effects and intro melodies.
   
---

## 📸 Overview & Features

* **128×64 OLED Graphics (U8g2):** Utilizes U8g2's single-page buffer (`NONAME_1_HW_I2C`) to keep RAM usage minimal (~128 bytes of screen buffer) on the ATmega328P's 2 KB SRAM.
* **Animated Sprites:** Non-blocking frame animations (e.g. flower and skeleton sprites) stored efficiently in Flash memory (`PROGMEM`).
* **Real-Time Clock (DS1302):** Battery-backed real-world date and time tracking with day-of-week calculation.
* **Virtual Pet Care Mechanics:** RTC-based decay progression system where pet health decays over real-world elapsed time and can be restored through care actions.
* **Interactive Menu & Actions System:** State-machine-driven interface with inverse-highlight selection boxes, debounced button handling, and an in-game Actions menu (including tool equipment like the Watering Can).
* **Non-Blocking Intro Song & Beeps:** Custom melody playback without freezing display rendering or button inputs.
* **Resilient I2C Bus Management:** Includes bus recovery clocking (9 SCL pulses + STOP condition) and auto-address detection (`0x3C` / `0x3D`) with safe timeout protection.

---

## 🔌 Hardware Wiring & Pinout

### Pin Assignment Table

| Component | Component Pin | Arduino Uno Pin | Notes |
| :--- | :--- | :--- | :--- |
| **OLED Display** | `VCC` | `5V` | Connect directly to Arduino 5V header |
| | `GND` | `GND` | Connect directly to Arduino GND header |
| | `SCL` | `A5` | I2C Clock (100 kHz Standard Speed) |
| | `SDA` | `A4` | I2C Data |
| **RTC (DS1302)** | `VCC` | `5V` | Requires CR2032 or CR1220 backup battery |
| | `GND` | `GND` | Common Ground |
| | `CLK` | `D6` | 3-wire serial clock (`sclkPin`) |
| | `DAT / IO`| `D7` | 3-wire serial bidirectional data (`ioPin`) |
| | `RST / CE`| `D8` | 3-wire chip enable / reset (`rstPin`) |
| **Buttons** | Forward | `D2` | Active LOW (`INPUT_PULLUP` enabled in software) |
| | Select | `D3` | Active LOW (`INPUT_PULLUP` enabled in software) |
| | Back | `D4` | Active LOW (`INPUT_PULLUP` enabled in software) |
| **Buzzer** | `+` (Positive) | `D5` | Place a 100Ω–220Ω resistor in series to prevent brown-out resets |
| | `-` (Ground) | `GND` | Common Ground |

> [!TIP]
> **Button Wiring:** Connect one side of each momentary push-button to the designated digital pin (`D2`, `D3`, `D4`) and the other side directly to **GND**. No external pull-up resistors are required because internal pullups are enabled in software.

---

## 🎮 Controls & Interface

### 1. Start Screen
* Shows the **"GREMLINS"** title screen and plays the intro theme song.
* Press **any button** (Forward, Select, or Back) to enter the Main Menu.

### 2. Main Menu
* **Forward Button (`D2`):** Moves the selection box down (`New Game` $\rightarrow$ `Load Game` $\rightarrow$ `Back`).
* **Back Button (`D4`):** Moves the selection box up.
* **Select Button (`D3`):** Confirms the highlighted choice:
  * **New Game:** Enters the Pet Gameplay Screen.
  * **Load Game:** Displays the loading prompt.
  * **Back:** Returns to the Start Screen.
* **Secret Shortcut (Clock Screen):** Press **Forward + Back simultaneously** to open the real-time Clock Screen!

### 3. Clock Screen
* Displays real-world date (`DD/MM/YY`), current 24-hour time (`HH:MM:SS`), and day of the week fetched from the DS1302 RTC.
* Press **Select** or **Back** to return to the Main Menu.

### 4. Pet Game Screen (New Game)
* Displays animated pet frames using non-blocking delta-time intervals as long as `flowerHealth > 0`.
* Runs periodic decay checks in the background against the DS1302 RTC unix timestamp (`Unix32Time()`).
* **Forward Button (`D2`):** Enters the **Actions Menu** to select items/tools.
* **Select Button (`D3`):** Performs the currently equipped action:
  * If the **Watering Can** is equipped (`actions == 1`), waters the flower (restores health up to 5 and resets the decay timer).
* **Back Button (`D4`):** Returns to the Main Menu.

### 5. Actions Menu Screen
* Cycles through available items and equipment:
  * **Action 0:** "No action selected"
  * **Action 1:** Watering Can (renders 128×64 watering can bitmap sprite)
* **Forward Button (`D2`):** Cycles forward through actions.
* **Back Button (`D4`):** Cycles backward through actions.
* **Select Button (`D3`):** Confirms the selected action and returns to the Pet Game Screen.

---

## 🌱 Pet Progression & Decay Mechanics

* **RTC Timekeeping:** Uses `Unix32Time()` from the DS1302 RTC module to calculate elapsed time since `lastWatered`, preserving decay calculation accuracy across loop cycles.
* **Decay Rate:** `flowerHealth` (max 5) decreases proportionally when `timeElapsed >= flowerDecayCooldown`.
* **Watering:** Calling `waterFlower()` increases `flowerHealth` (up to a max of 5) and updates `lastWatered` timestamp.
* **Zero Health State:** When `flowerHealth == 0`, a death notice is rendered on the display.

---

## 📁 Codebase Structure

```
tamagotchiClone/
├── platformio.ini              # PlatformIO build configuration & library dependencies
├── include/
│   ├── config.h                # Hardware pin definitions, screen constants & globals
│   ├── state.h                 # Screen state machine enum (START, MAIN_MENU, NEW_GAME, CLOCK, ACTIONS)
│   ├── oledScreen.h            # OLED drawing and initialization declarations
│   ├── screenControls.h        # Input handling, game loop and menu navigation logic
│   ├── rtcModule.h             # DS1302 real-time clock interface
│   ├── flowerProgression.h     # Flower decay progression and watering logic declarations
│   ├── startingSong.h          # Intro tune melody and non-blocking note player
│   ├── flowerSprite.h          # Animated flower sprite bitmaps (PROGMEM)
│   ├── wateringCanSprite.h     # Watering can sprite bitmap (PROGMEM)
│   └── babySkeletonSprite.h    # Baby skeleton sprite bitmaps (PROGMEM)
└── src/
    ├── main.cpp                # Core Arduino setup() and screen state loop()
    ├── config.cpp              # Global variable definitions & debounce/freeRAM utilities
    ├── oledScreen.cpp          # U8g2 drawing routines, I2C bus recovery & auto-detection
    ├── screenControls.cpp      # Button actions, screen transitions, game loop & actions menu
    ├── rtcModule.cpp           # DS1302 hardware initialization and time reading
    ├── flowerProgression.cpp   # RTC timestamp-based flower decay & watering mechanics
    ├── startingSong.cpp        # Pitch and duration data for non-blocking music playback
    ├── flowerSprite.cpp        # 128x64 bitmap arrays for flower animations
    ├── wateringCanSprite.cpp   # 128x64 bitmap for watering can sprite
    └── babySkeletonSprite.cpp  # 128x64 bitmap arrays for skeleton animations
```

---

## 🛠️ Build & Installation

This project is configured for **[PlatformIO](https://platformio.org/)**.

### Prerequisites
* [VS Code](https://code.visualstudio.com/) with the **PlatformIO IDE** extension installed, or the PlatformIO Core CLI.
* An Arduino Uno board connected via USB.

### Build and Upload

1. **Clone or open the repository** in PlatformIO.
2. **Build the firmware:**
   ```bash
   pio run
   ```
3. **Upload to your Arduino Uno:**
   ```bash
   pio run --target upload
   ```
4. **Open the Serial Monitor (9600 baud):**
   ```bash
   pio device monitor -b 9600
   ```

---

## 💡 Technical Notes & Best Practices

* **I2C Bus Clock (100 kHz):** SSD1306 OLED displays on jumper wires and breadboards should run at **100 kHz standard speed** (`Wire.setClock(100000)`). 400 kHz fast mode often suffers from edge degradation due to breadboard parasitic capacitance and 10kΩ pullups, which can lock up the display controller.
* **Power Stability:** Always connect OLED `VCC` and `GND` directly to the Arduino Uno's board headers rather than flimsy breadboard side rails. Digital controllers like the SSD1306 wake up in display-off sleep mode and will not automatically restart if power flickers for a fraction of a second.
* **Piezo Buzzer Protection:** Always connect a current-limiting resistor (100Ω–220Ω) in series with the buzzer on Pin 5. Directly connecting an 8Ω or 16Ω magnetic speaker can draw over 300 mA, triggering the ATmega328P's hardware Brown-Out Detector (BOD) and causing random reboot loops.
* **Bitmap Orientation (MSB vs. LSB):** Standard Adafruit GFX and monochrome image converters (like image2cpp) export bitmaps in **MSB-first** bit order. U8g2's native `drawXBMP()` function expects **LSB-first** (XBM format). When drawing custom sprites, ensure bit orientation matches your drawing function.
