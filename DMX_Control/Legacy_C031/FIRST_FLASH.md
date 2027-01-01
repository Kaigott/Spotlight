# Rev H • Program a blank STM32C031K6T6

The factory ROM loader runs independently of the application and the external oscillator. The CP2102N bridge also starts without MCU software. A blank, factory-configured MCU should accept the first download through J4. A custom bootloader, previous flash operation and ST-LINK are unnecessary for this path. Hardware is untested.

## First programming session

1. With **both** battery feeds removed, disconnect J3, DMX and the fans. A driver supplied separately can run at full light when its control link is open. Inspect orientation, solder and resistance to ground before connecting a computer. On first hardware use a protected USB data hub and monitor the supply.
2. Connect J4 to a computer with a data cable. Keep the computer awake and disable USB selective suspend during erase, download and verify. Use a nominal 5 V data port within the CP2102N supply specification. A charging-only port or cable cannot configure the bridge. Use the Silicon Labs CP210x VCP driver if needed.
3. Confirm a serial port appears and TP1 rises to about 3.3 V relative to TP5. For a blank chip, try connecting with both buttons released. ST RM0490 section 3.1.4 describes the empty check. With normal factory boot settings, the erased first 64 bits at 0x08000000 select system memory on power-up.
4. In STM32CubeProgrammer choose **UART**, the CP210x serial port, 115200 baud, 8 data bits, even parity, 1 stop bit, no flow control. Close other serial clients. Connect and check product ID 0x453 for the C031 family. Confirm the fitted part marking separately. USB DFU is not involved.
5. Before leaving the first session, check the user option bytes if future button entry is desired. Use the tool's named fields. For PA14 boot selection set nBOOT_SEL = 0, nBOOT1 = 1 and leave BOOT_LOCK = 0. Keep NRST functional. Preserve every unrelated option including protection and debug settings. Save the original values. Do not write an entire option word from a generic example. If the tool lacks these named controls, use ST-LINK over SWD for provisioning. Applying options can reload and reset the target. Reconnect in ROM if needed.
6. Select an STM32C031K6 application built for this board. Use the addresses embedded in the HEX or ELF. For a raw application BIN linked at the flash base use 0x08000000. Enable verification. Firmware/ contains portable functions and tests and does not contain a finished lighting firmware image.
7. Disconnect in the programmer. Remove J4 until TP1 falls to zero. Reconnect with BOOT released to start the application. A reset alone may leave the EMPTY state latched. The first power cycle reloads the empty check.
8. Verify repeat access before enclosure assembly. Once pin entry is enabled, hold SW2 BOOT, press and release SW1 RESET, then release BOOT. Connect with the same UART settings. Outside programming, keep BOOT released. Disconnect SWD during the pushbutton test since PA14 is shared with SWCLK.

## Optional read-only check

STM32CubeProgrammer Connect is sufficient. Alternatively close CubeProgrammer, re-enter ROM and run the helper from Firmware/. Use your actual port name. On macOS or Linux the script uses standard Python 3.8+ modules. On Windows install pyserial and specify a COM port.

```sh
python3 rom_check.py /dev/cu.SLAB_USBtoUART
```

The only outgoing bytes are 7F, then 02 FD after the bootloader acknowledges. The tool checks the final acknowledgement and ID. Reset back into ROM before switching clients. The tests simulate the response and do not establish electrical performance.

## Test pads and failure isolation

Measure against TP5. Review/Board_coordinates.csv locates the pads from the front upper-left corner. No pad is a USB power injection point.

| Point | Powered by USB with an awake host | If absent |
| --- | --- | --- |
| TP6 VCP | About 3.3 V, bridge regulator | Check VBUS, U6 pins 5, 6, 7, pin 9 reset and exposed pad |
| TP7 USB_ACT | High after enumeration | Check CC resistors, D+/D−, USB driver, suspend and U6 pin 15 |
| TP8 USB_3V3 | About 3.3 V after enumeration | Check U10 input, enable, orientation and C36/C37 |
| TP1 3V3 | About 3.3 V | Check U11 pins 6, 7 and 2, grounded MODE and PR1 |
| TP9 RUN_3V3 and fan pin 2 | Near zero without J1 | Check source isolation and inspect for solder bridges |
| TP4 NRST | High, low while SW1 held | Check R15, C21 and SW1 |
| TP3 SWCLK/BOOT0 | Low at reset with BOOT released, high with SW2 held | Verify button and R16/R17, remove debugger |
| TP11 RX1 | Host synchronization byte to MCU | Check U4 pin 21, U6 TXD, U12 pins 5 and 8, OE and both rails |
| TP10 TX1 | MCU replies to PC | Check U4 pin 19, U12 pins 1 and 4, U6 RXD |

If the MCU is already programmed, its option bytes may ignore BOOT. If communication fails use ST-LINK connect-under-reset. TP1 is target voltage reference, TP2 SWDIO, TP3 SWCLK, TP4 NRST and TP5 ground. Use a stable target supply. If USB cannot enumerate, power only the controller J1 from a current-limited bench source. Leave the LED driver disconnected.

## Bench acceptance checks

- Check USB in both orientations, first enumeration, suspended host, reset and unplug. Confirm no voltage capable of driving the fan or feeding J1. Confirm no LED PWM high on J3 pin 1 during USB-only reset and firmware start. Do not connect a powered driver to perform this test.
- The bridge defaults to a 100 mA descriptor. Use that as the total USB budget. At 115200 baud its own current is about 9.5 mA typical. A preliminary 40 mA allocation for the remaining logic gives about 50 mA steady. Measure actual loads. The isolated receiver and fan motors are excluded in USB mode.
- C20, C35 and C36 put 7.0 µF nominal directly on VBUS. Include bridge startup and regulator charging when measuring USB inrush. About 10 µF directly on the logic rail and 1.3 ms typical mux soft start give about 25 mA average capacitive charging current during that ramp. This value excludes other startup current and is not a peak limit. Measure attach, steady, suspend and resume currents before claiming compliance.
- Check DC-only operation with no externally driven VBUS at J4. Verify the main 3.3 V rail and both 12 V fan outlets. With both inputs present, scope handover and the 3.3 V rail. Avoid changing sources during writes. Check LED enable only after firmware validates pack voltage, fan startup and thermal protection. The USB connection shares ground with the pack.
- References are linked in README.md. ST AN2606 covers the device bootloader on native PA9 and PA10. RM0490 covers boot selection and the first power cycle. AN3155 covers the serial handshake.
