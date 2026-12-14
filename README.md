# ESP32 Internet Radio Streamer with VS1053 Decoder

![The finished radio: printed case with a 4-digit LED display and a rotary knob](images/cover.jpg)

A small internet radio for your workbench or desk. An ESP32 picks up MP3 radio streams over Wi-Fi and feeds them to a VS1053 decoder board, which drives any powered speaker or amplifier through a 3.5 mm cable. A 4-digit LED display shows a short code for the station (like nPr or 947), turning the knob steps through up to ten saved stations, and pressing it makes the current one the start-up favourite. There is no hard-coding: hold the button on the back while it starts and it opens its own setup page, where you enter your Wi-Fi and station addresses from a phone. Everything fits in a compact printed box.

Remix of [SIMPLE ESP32 Radio Streamer](https://www.instructables.com/SIMPLE-ESP32-Radio-Streamer/) by hausofpayne17, updated/refurbished for modern use. Print files unchanged.

## Install and build guide

Everything the guide refers to is in this repository: the sketch `SuperSimpleStreamingSourceFinal.ino` with `configSave.h` and `displayText.h` in `source/upstream/files/`, and the four print files in `print-files/`.

A small Wi-Fi radio for the workbench. An ESP32 dev board fetches MP3 internet radio streams and passes them to a VS1053
decoder board. The decoder's 3.5 mm jack feeds a powered speaker or an amplifier. A TM1637 4-digit LED display shows a
short station code, a rotary encoder steps through up to ten saved stations, and pressing the encoder knob saves the
current station as the one it plays at power-up. Wi-Fi and stations are entered from a phone on a setup page the radio
serves itself, so nothing is hard-coded.

This is an intermediate build: you solder modules onto a 50 x 70 mm prototype board by hand, point to point, and you
install a few Arduino libraries. There is no on-screen song title; the display only shows the station code.

Design: SIMPLE ESP32 Radio Streamer by hausofpayne17 (Gord Payne), CC BY-NC-SA 4.0 —
https://www.instructables.com/SIMPLE-ESP32-Radio-Streamer/ . This guide and parts list were written by Hawkridge; the print
files are unchanged and the sketch is unchanged apart from the setup-page password (see step 1). This remix has not been
built and tested by Hawkridge yet.

### What you need

The Bill of Material lists every part with a link. In short:

- An ESP32-WROOM-32 dev board in the common 30-pin layout (pins labelled VP and D35 on one side), USB-C.
- A VS1053 MP3 decoder board (a VS1053B board with a 3.5 mm phone jack and XRST, XCS, XDCS, DREQ pins).
- A TM1637 4-digit LED display module with 0.36 inch digits. The case window is 30.5 x 14.5 mm, so the larger 0.56 inch
  module does not fit.
- A KY-040 (HW-040) rotary encoder module with push switch.
- A 6 x 6 mm tactile button with a tall stem and a 10 kOhm resistor (config/reboot button).
- A 5 x 7 cm double-sided prototype board, female header strips, 22 AWG solid hookup wire and a few M2 self-tapping screws.
- A 3.5 mm male-to-male audio cable, a USB wall charger (5 V 2 A), a USB-A to USB-C cable and PLA filament.
- Something to listen with: any powered speaker or amplifier with a 3.5 mm AUX input. If you hear hum, add the optional
  3.5 mm ground loop isolator inline.
- Tools: a 3D printer, a soldering iron, side cutters, a multimeter with a continuity beeper, and a computer with the
  Arduino IDE.

### 1. Upload the sketch first

Load and test the program on the bench before you solder anything into the case.

1. Install the Arduino IDE (2.x). In Boards Manager install **esp32 by Espressif Systems**, version **2.0.17** (the last
   2.x release). The decoder library below was last updated in October 2023, before the 3.x board package; start with
   2.0.17 and only move up if you know the library builds there.
2. In Library Manager install: **WiFiManager** (by tzapu/tablatronix), **TM1637** (by Avishay Orpaz, provides
   `TM1637Display.h`), **Ai Esp32 Rotary Encoder** (by Igor Antolic) and **ArduinoJson** version **6.21.x** (the sketch
   uses the version 6 `StaticJsonDocument`).
3. The decoder library **ESP32-vs1053_ext** by schreibfaul1 is archived on GitHub and not in Library Manager. Download the
   ZIP of the pinned commit
   https://github.com/schreibfaul1/ESP32-vs1053_ext/archive/d8a75510496a405e548bd6de281efc4d2c958eb0.zip and add it with
   Sketch > Include Library > Add .ZIP Library.
4. Make a folder named `SuperSimpleStreamingSourceFinal` and copy the three files from the GitHub repository
   (`source/upstream/files/`) into it: `SuperSimpleStreamingSourceFinal.ino`, `configSave.h` and `displayText.h`.
5. Open `configSave.h` and set your own setup-page password on the line
   `#define CONFIG_AP_PASSWORD "CHANGE-ME-8-chars"`. It must be 8 to 63 characters. (The original file used the word
   "password" here; anyone near the radio could open its setup page with that.)
6. Board: **ESP32 Dev Module**, partition scheme **Default 4MB with spiffs**. Open the `.ino`, plug in the board and click
   Upload. The display and decoder are not needed for the upload itself.

The sketch stores your settings in the ESP32's SPIFFS area and creates it on first start. If the serial monitor
(115200 baud) keeps reporting that it cannot mount the file system, uncomment the line `//SPIFFS.format();` in
`configSave.h`, upload once, then comment it out again and upload again.

### 2. Print the parts

Print `case1f.stl`, `lid1f.stl` and one knob in PLA. The upstream prints used 5 % infill with supports. Use `Dknob.stl` if
your encoder has a D-shaped shaft (most KY-040 modules do) or `ridgedKnob.stl` for a round shaft; a dab of hot glue
holds a loose knob. You may need to file the corners of the lid's lip so it slides into the case.

Case openings, so you know where each part goes:

- Front: a 30.5 x 14.5 mm window for the display and a 7.5 mm hole for the encoder bushing.
- Back: a 6 mm hole for the config/reboot button and an 8.5 mm hole for the audio cable.
- Side: a 12 x 8 mm opening for the ESP32's USB-C socket.

### 3. Wiring

All pin numbers below are the ones in the sketch (`SuperSimpleStreamingSourceFinal.ino`, lines 34-62 and 91). Where the
article's pin picture disagrees, the sketch wins: the picture lists the config button on GPIO 22 and one version lists the
display DIO on GPIO 32, but the sketch reads GPIO 23 and GPIO 25.

VS1053 decoder board:

| VS1053 pin | ESP32 pin |
|---|---|
| 5V | VIN (5 V from USB) |
| GND | GND |
| SCLK | GPIO 18 (D18) |
| MOSI | GPIO 16 (RX2) |
| MISO | GPIO 4 (D4) |
| XCS | GPIO 19 (D19) |
| XDCS | GPIO 21 (D21) |
| DREQ | GPIO 5 (D5) |
| XRST | EN |

Display, encoder and button:

| Part pin | ESP32 pin | Note |
|---|---|---|
| TM1637 VCC | 3V3 | |
| TM1637 GND | GND | |
| TM1637 CLK | GPIO 26 (D26) | |
| TM1637 DIO | GPIO 25 (D25) | |
| Encoder + | 3V3 | keeps CLK and DT at 3.3 V |
| Encoder GND | GND | |
| Encoder CLK | GPIO 36 (VP) | input-only pin |
| Encoder DT | GPIO 35 (D35) | input-only pin |
| Encoder SW | GPIO 17 (TX2) | |
| Button, one side | 3V3 | |
| Button, other side | GPIO 23 (D23) | |
| 10 kOhm resistor | GPIO 23 to GND | pull-down |

The article wires the config button to 5 V. ESP32 inputs are 3.3 V parts, so this guide uses 3V3 for the button; the
sketch only checks for a HIGH level, so it works the same.

The radio is powered through the ESP32's USB-C socket. Do not also feed 5 V into VIN while USB is plugged in.

### 4. Build the board

1. Plan the layout on the 50 x 70 mm board with the modules sitting in female header sockets, so the ESP32 and the
   VS1053 board stay removable: two 15-pin sockets for the ESP32, one socket for the VS1053 signal pins.
2. Put the ESP32 at the edge that faces the side USB opening, so the USB-C socket lines up with it when the board sits in
   the case.
3. Wire point to point on the back with 22 AWG solid wire, following the two tables. Keep the SPI wires (18, 16, 4, 19,
   21, 5) short.
4. Solder the config button and its 10 kOhm resistor onto a small scrap of prototype board, so you can mount it against
   the inside of the back wall with the stem through the 6 mm hole.
5. Before you plug in any module, check every joint with the continuity beeper, and check that 3V3, VIN and GND are not
   shorted to each other.

### 5. Bench test

1. Plug the ESP32 and the VS1053 board into their sockets and connect the display, encoder and button with their wires.
2. Plug the audio cable into the VS1053 phone jack and into your powered speaker, volume low.
3. Hold the config button and plug in USB. The display shows `CFG` (see the next step to set up Wi-Fi and stations).
4. After setup, the display shows `conn` while it connects and then the station code. Turn the encoder to step through
   stations; after about one second on a station the radio connects to it.

### 6. Set up Wi-Fi and stations

1. With `CFG` on the display, open the Wi-Fi list on a phone or laptop and join **RadioAP** with the password you set in
   step 1. A setup page opens (if not, browse to 192.168.4.1).
2. Tap **Configure WiFi**, pick your network and enter its password. The sketch stores up to 19 characters for the network
   name and for the password; a longer Wi-Fi password will not work.
3. Fill in at least one station: a code of up to 4 characters and the stream address (up to 89 characters). The display
   can show these characters: A b C c d E F f G H h I J L n O o P r S t U u Y, the digits, - and _.
4. Tap **Save**. The radio saves the settings, restarts, joins your Wi-Fi and plays the first station.

Stream addresses: use a direct MP3 stream link from the station's own website or from a radio directory. Use plain
`http://` streams at 64 kbit/s or more: the library cannot play some low-bitrate (around 48 kbit/s) or `https://` streams.
To change stations later, hold the config button while you plug in USB. Pressing it while the radio runs reboots it;
keep holding it through the restart and it opens the setup page again.

Press the encoder knob to make the current station the favourite that plays at power-up; the display shows `SF`. The
volume is fixed at the decoder's maximum (21) in the sketch, so set the level on your speaker.

### 7. Assembly

1. Fit the display behind the front window and the encoder through the 7.5 mm hole, then tighten the encoder nut.
2. Fix the prototype board on the posts in the case with M2 self-tapping screws, with the USB-C socket at the side
   opening.
3. Mount the button board so the stem sits in the 6 mm hole in the back wall (a dab of hot glue holds it).
4. Run the audio cable from the VS1053 jack out through the 8.5 mm hole. If the cable bends too tightly, trim the plug's
   strain-relief fins (the upstream build did this).
5. Push the knob on, close the lid and connect the charger with the USB-C cable.

### Troubleshooting

- **Display stays dark:** check TM1637 VCC (3V3), CLK on GPIO 26 and DIO on GPIO 25.
- **Stuck on `conn`:** the Wi-Fi details are wrong or the password is longer than 19 characters; hold the button at power-up
  and enter them again. Watch the serial monitor for the dots of the Wi-Fi connect loop.
- **Shows `nonE` or no sound:** the stream address is not a direct MP3 stream, is `https://`, or has a low bitrate. Try
  another stream of the same station.
- **Board hangs after "SPI started" in the serial monitor:** the author reports that his VS1053 board only started reliably
  after he commented out a block of three lines in the library's `begin()` function (`vs1053_ext.cpp`). Try the board
  first as it is; if it hangs, check the wiring and then try that change.
- **Turning the knob does nothing or skips:** check CLK on GPIO 36 and DT on GPIO 35, and that the encoder + pin is on
  3V3. The sketch counts 4 steps per detent; some encoders need 2 (change `ROTARY_ENCODER_STEPS`).
- **Pressing the knob does nothing:** check SW on GPIO 17. If your module has no pull-up resistor fitted for SW, add a
  10 kOhm resistor from SW to 3V3.
- **Hum or buzz from the speaker:** this is usually a ground loop between the USB charger and the amplifier. Plug the
  ground loop isolator inline in the audio cable, or power both from the same power strip.
- **Radio reboots by itself:** use a charger that supplies at least 2 A and a short USB cable.

## Bill of Material and build guide (PDF)

- **Bill of Material (web page):** [open in the browser](https://toolknox.github.io/hawkridge-esp32-internet-radio-streamer/bill-of-material.html) - click straight through to each part.
- More Hawkridge builds: [browse every project with its parts list](https://toolknox.github.io/?utm_source=github&utm_medium=readme&utm_campaign=esp32-internet-radio-streamer)
- [Bill of Material (PDF)](docs/ESP32%20Internet%20Radio%20Streamer%20with%20VS1053%20Decoder%20-%20remix%20-%20Bill%20of%20Material.pdf) - every part to buy, with shop links.
- [Build Guide (PDF)](docs/ESP32%20Internet%20Radio%20Streamer%20with%20VS1053%20Decoder%20-%20remix%20-%20Build%20Guide.pdf)

## Repository contents

- `print-files/` - the 4 print files (STL): case, lid and two knob styles, unchanged from the original.
- `source/upstream/` - the files attached to the original Instructable (`E1URLYGLWC4C11Y, modified 2025-07-18`): the STL files and the sketch with its two header files in `files/`, and the author's photos in `images/`. One change: in `configSave.h` the original setup-page password is replaced by a `CONFIG_AP_PASSWORD` line you set yourself (header comment in the file); everything else is unchanged.
- `docs/` - this build guide as Markdown and PDF, the Bill of Material PDF, the upstream file manifest with hashes, the Instructable record and its licence record.
- `images/` - cover image.

## Credits and license

Original design, files and photos: hausofpayne17, SIMPLE ESP32 Radio Streamer - https://www.instructables.com/SIMPLE-ESP32-Radio-Streamer/ (Instructable `E1URLYGLWC4C11Y, modified 2025-07-18`).

Creative Commons Attribution-NonCommercial-ShareAlike 4.0 International (CC BY-NC-SA 4.0) - see `LICENSE.md`. The original Instructable, its print files, sketch and photos were published by hausofpayne17 (Gord Payne) under CC BY-NC-SA 4.0 (Instructables licence record in `docs/upstream-license.txt`). This remix is shared under the same licence: credit the original author, non-commercial use only, and share changes under the same terms. The decoder library ESP32-vs1053_ext (GPL-3.0) is not included; the guide links its pinned commit.

Changes in this repository: a new build guide (upload first with pinned library versions, printing, a wiring table taken from the sketch with the config button on 3.3 V, board build, bench test, Wi-Fi and station setup, assembly, troubleshooting), a Bill of Material with current parts and a display that fits the case window, and in configSave.h the setup-page password replaced by a CONFIG_AP_PASSWORD line you set yourself. Print files unchanged.
