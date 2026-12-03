# Line-Following Robot

This is the repo with the code for my line-following robot project for 3ELT.

It uses the Waikato Uni CanSat Flight Computer instead of a normal Arduino because:

1. We _were_ going to participate, then my teammates decided to give up a week after agreeing to continue, and
2. I wanted to make my life difficult.

But functionally, they're the same thing (kinda). So here's hoping it works and doesn't blow up in my face :)

## Connecting the board to a computer
So the flight computer has a history of being dumb annoying to connect to, so here's the how-to for using it with CLion (used to be for Arduino IDE, but I migrated, and the Arduino IDE system no longer supports this).
(You do need STM32CubeProgrammer installed for this to work.)

To upload your code:

1. Make sure you have the proper platformio.ini setup. You MUST have (aside from the obvious) "-D USBCON" and "-D PIO_FRAMEWORK_ARDUINO_ENABLE_CDC" set under _build_flags_. _monitor_port_ should also be set to "_/dev/cu.usbmodem*_".
   - NOTE: The path "_/dev/cu.usbmodem*_" is MAC ONLY. Other OS's will have different paths. What are they? No clue, sorry.
2. Connect the BOOT0 pin to the board's 3.3V pin
3. Connect the board to a computer via USB-C cable
   - NOTE: If you have previously uploaded, then you need to replug the cable and power cycle the board (turn it off and on again) before you are able to re-upload
4. Ensure your platformio.ini has been refreshed and can build
5. Make sure the environment you want to upload is selected in the top bar of the window
6. Choose "Upload" from the PIO menu, or run the code from the top bar
7. If you want to monitor, choose "PlatformIO Serial Monitor" from the PIO menu

#### To run your code:

1. If you just uploaded it, then it will run automatically. Just choose PlatformIO Serial Monitor (_pio device monitor_) in the PlatformIO menu.
2. If you would like to run the current code without re-uploading, just disconnect the board from power, disconnect the 3.3V->BOOT0 wire, and turn it back on.
   - NOTE: Currently, it won't start running unless Serial communication is active - this is due to a while(!Serial) in setup(). This is resolved(ish) in feat/board-sensors.
  
#### Why is the board so annoying like this???

- I don't know
- What I do know, is that the board has two states (at least the way I use it). If you use the board differently, it might be completely different. Idk.
  - There is the standard mode, which will run code, and communicate with a Serial monitor. The board is in this state by default.
  - And there is the debug mode, set by providing 3.3V to the BOOT0 pin on startup. This is dfu-capable, and enables the board to receive uploads.
- Power cycling the board will reset the mode to the state of the BOOT0 pin. Powered = debug, unpowered = standard.
- After receiving a new upload, the board will switch automatically from debug to standard, and run the new code.
- If the board is on standard mode on startup, it will run the last uploaded program. It it's on debug mode, it will wait to receive new code.

TLDR; Debug receives, standard runs. BOOT0 controls it. Power cycle to reset to new one.
