# Binary-watch
Wristwatch that displays time in a binary system
# Binary Wristwatch (STM32L011)

![Binary Watch](Media/Watch.jpg)

## Yo, friends! Daniel is here!
Welcome to **Daniel's Hardware Lab**! This is an open-source binary wristwatch powered by an ultra-low-power STM32 microcontroller. No bloated features, no daily charging — just pure binary time and months of battery life on a single coin cell.

📺 **Watch the full build video & prototype drama on YouTube:** [Link to video]

![Inside View](Media/back_side.jpg)

---

## ⚡ Key Features
* **Microcontroller:** STM32L011F4 (TSSOP-20) running on an external 32.768 kHz LSE crystal for high accuracy.
* **Ultra-Low Power:** Consumes less than 100 µA in deep sleep mode. Runs for months on a single **CR2032** 3V battery.
* **Smart Sleep & Wake-up:** LEDs automatically turn off after 5 seconds. Top and bottom buttons are locked in sleep mode via a logical interrupt mask to prevent accidental pocket presses.
* **Silk-screen Hints:** Includes power-of-two labels (`1, 2, 4, 8...`) right on the PCB so you can read the time in seconds without doing math in your head.
* **Production-Ready:** Features exposed test points on the back for fast pogo-pin SWD flashing.

---

## 🕒 How to Read Time
The display uses 10 LEDs arranged in two rows (12-hour format):
* **Top Row (4 LEDs):** Hours (`8, 4, 2, 1`).
* **Bottom Row (6 LEDs):** Minutes (`32, 16, 8, 4, 2, 1`).

Press the **middle button** to wake up the watch, then simply add up the numbers next to the glowing LEDs!

---

## 🛠️ Repository Structure
* `Hardware/` — Full Altium Designer project (`Binary Watch 2`), Draftsman fabrication drawings (`Binary Watch 2.1`), PDF schematics, `BOM` spreadsheet, and ready-to-order `Gerbers.zip`.
* `Firmware/BW_Code/` — Complete STM32CubeIDE project with C source code (`Src/`, `Inc/`) and pre-compiled binary in `Debug/`.
* `Case/` — 3D models for the watch enclosure (`Case`, `Lid`, `Button`, and `Watch_Assembly`).
* `Media/` — Photos of the assembled watch and internal layout.

---

## 📐 Engineering & Design Standards
This project was designed with international readability and manufacturing (DFM) in mind:
* **Schematics:** Drawn according to **ANSI/ASME Y14.1** and **IEEE 315** standards using unified typography and standard reference designators (`U`, `Q`, `D`, `R`, `C`, `SW`).
* **PCB Layout:** Metric grid routing with dual-dimension fabrication drawings (**mm [inches]**) in Draftsman.

---

## 🔧 How to Build & Flash
1. Order the PCB using `Hardware/Gerbers.zip` (1.6 mm thickness, FR-4).
2. Source the components using `Hardware/BOM.xlsx` (or `.csv`).
3. Solder the components (pay extra attention to keeping the 32.768 kHz crystal traces clean to avoid parasitic capacitance).
4. Flash the compiled `.hex`/`.elf` firmware from `Firmware/BW_Code/Debug/` via SWD (`VDD`, `GND`, `SWDIO`, `SWCLK` pads on the back of the PCB).
5. 3D-print the enclosure parts from `Case/`, secure the PCB inside, install a CR2032 battery, screw on the back lid, and enjoy!
