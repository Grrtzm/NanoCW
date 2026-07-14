# Assembly Notes

## Mechanical assembly

1. Print the enclosure and lid from the OpenSCAD source files.
2. Fit the LCD1602 module behind the front opening.
3. Install the rotary encoder and knob.
4. Mount the passive buzzer in its circular recess.
5. Install the Arduino Nano and the PJ-324M-compatible paddle socket.
6. Route the wiring so that the lid closes without pinching conductors.

## Electrical notes

- Use a common ground for the Nano, LCD, encoder, buzzer and paddle.
- Connect the LCD through I²C using A4 for SDA and A5 for SCL.
- Connect the paddle socket as Tip = DIT, Ring = DAH and Sleeve = common.
- Fit approximately 100 Ω in series with an 8 Ω or 16 Ω passive buzzer.
- Do not connect D13 directly to a transmitter. A future transmitter interface
  should provide suitable switching and electrical isolation.

## First start

1. Upload the firmware.
2. Confirm that the LCD initialises correctly.
3. Open the serial monitor at 115200 baud.
4. Verify DIT and DAH operation.
5. Check the menu, sidetone and EEPROM restore behaviour.
