# Multi-Mode Wire Connection Game

A fun, interactive electronics game based on Arduino Nano. Players must connect the correct GPIO pins using jumper wires based on instructions or clues to reveal a secret code.

## 🕹️ Game Modes

The device supports two distinct gameplay modes:

### 1. Speed Connection (Single Wire)
* **Objective:** Connect a single wire between two random points as fast as possible.
* **Gameplay:** The OLED display shows two GPIO labels (e.g., L1 and P4). The player has a limited time to make the connection. Once successful, a new random pair is displayed.
* **Victory:** Complete a predefined number of connections within the time limit to reveal the **Secret Code**.

### 2. Logic Puzzle (Multi-Wire)
* **Objective:** Correctly wire the entire patch panel based on external clues.
* **Gameplay:** The player must figure out the correct configuration (found elsewhere in the room or game). As the player connects the right wires, the display updates with progress (e.g., "1. OK", "2. OK").
* **Victory:** Once all wires are correctly placed, the display shows the **SECRET** message and the final code.

## 🛠️ Hardware & PCB
This repository includes full **KiCad** design files and Gerber data for the custom PCB.

### Key Components:
* **Controller:** Arduino Nano v3.x
* **Display:** 1.54" OLED (SSD1309) via I2C
* **I/O Expansion:** AW9523B GPIO Expander
* **Power:** LM2596 Step-Down module
* **Interface:** Panel-mounted buttons, LED indicators, and 16x output terminals.

## 📋 Bill of Materials (BOM)
Full list of components can be found in the [BOM.md](./BOM.md) file in the root directory.

## 🚀 Installation & Setup
1.  **Hardware:** Use the `.kicad_pcb` and `.kicad_sch` files or the provided Gerbers in `/gerber_files` for manufacturing.
2.  **Libraries:** Install `U8g2` and `Wire` libraries in your Arduino IDE.
3.  **Upload:** Open the sketch from the `/code` folder and upload it to your Arduino Nano.

## 📂 Project Structure
* **`/code`** - Arduino source code (.ino)
* **`BOM.md`** - Detailed Bill of Materials
* **`connect-game.kicad_pro/sch/pcb`** - Main KiCad project files
* **`/gerber_files`** - Ready-to-use manufacturing data
* **`/ArdinonanoCadFiles`** - Reference CAD models for the Nano
* **`.gitignore`** - Configured to ignore `.history` and `backups`