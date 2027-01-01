# Integration on STM32C031K6T6

fixture.c is portable application logic for an STM32Cube project. It has no vector table, STM32 peripheral layer or flash image. Hardware initialization, fault supervision and remote temperature calibration are still required. Run sh test.sh on a host compiler to repeat the unit tests. The dual AMC6821 setup test uses simulated registers. Temperatures in test.c are arbitrary test inputs.

## Pin plan

| LQFP32 pin | Signal | Use |
| --- | --- | --- |
| 7 PA0 | LEVEL | TIM1_CH1 AF5, push-pull active high |
| 10 PA3 | DMX_RX | USART2_RX AF1, 250000 bit/s, 8 data, no parity, 2 stop |
| 30 PB6 / 31 PB7 | SCL / SDA | I2C1 AF6 open drain, start at 100 kHz |
| 2 PC14 | HSE | 32 MHz 3.3 V clock input. HSE bypass only. |
| 15 PB0 | FAULT | Active-low digital input from both SMBALERT and FAN-FAULT pairs. |
| 8 PA1 | VBAT_S | ADC_IN1. 150 kΩ over 10 kΩ, multiply by 16 for voltage after D5. Allow for diode and wiring losses. |
| 9 PA2 | N_AUX | ADC_IN2, optional J11 NTC |
| 11 PA4 | OK | Shared active-low OVR. Low also inhibits the PWM gate. |
| 12 PA5 | N_LOC | ADC_IN5, controller TH1 |
| 13 PA6 | N_COB | ADC_IN6, COB thermistor J10 |
| 14 PA7 | N_PWR | ADC_IN7, driver via J3 |
| 16 PB1 | HOT | Shared active-low THERM |
| 19 PA9 / 21 PA10 | TX1 / RX1 | Native ROM USART1 TX / RX, no remap |
| 24 PA13 / 25 PA14 | SWDIO / SWCLK | PA14 also BOOT0. PF2 pin 6 stays NRST. |
| 29 PB5 | DMX_LED | Push-pull, high lights amber D4 when a fresh DMX frame has been accepted. |

See ../FIRST_FLASH.md for USB-only commissioning. The blank STM32C031 uses its built-in ROM on USART1. Disconnect battery power to both boards, then J3. J4 powers U6 and the switched logic rail once the computer enumerates the bridge. Keep the host awake during programming. Use no flow control. The optional rom_check.py synchronizes with the factory loader and requests its product ID. It cannot erase, program or set option bytes.

Use USART1 on PA9 and PA10, AF1. Leave the pin remapping bits clear. Avoid pull-ups or driving PA3 when RUN_3V3 is absent. On USB alone inhibit lighting, keep the DAC at a defined state, skip fan spin-up checks and leave PA0 low. Do not drive outputs solely because the MCU has power. Set cooling and headroom permission false until an accepted battery measurement, valid temperature readings and verified tach signals are available. The existing light_request implementation rejects an absent pack. Check undervoltage recovery after plugging in J1. A host suspend or cable removal can reset a USB-powered system.

## DMX status

Initialize PB5 low. Update it with dmx_status(&snapshot, now_ms) in the main loop from the same atomic snapshot as the PWM logic. D4 should stay on for fresh complete frames even at zero intensity. Darken D4 after the receive timeout. D3 is wired to the selected logic supply and needs no firmware.

## DMX and LED PWM

1. Hold PA0 low. Start on the internal clock. Set flash latency for 32 MHz. Enable bypass on the external oscillator input while HSE is off, enable HSE, wait for ready with a timeout and switch to HSE. Check status, set AHB and APB to divide by 1, verify TIM1 at 32 MHz and set USART2 BRR to 128 for 16× oversampling. A clock failure must inhibit the output. For all 65536 digital settings use TIM1 upcounting mode 1, PSC=0, ARR=65534, period=65535 at 488.29 Hz. This permits a compare above ARR for continuous ON. For 500 Hz use PSC=0, ARR=63999, period=64000. This gives 64001 digital states. Enable preload, update event, CC1E and TIM1 main output enable with CCR1 initially zero. Maintain a watchdog and configure safe pin states during reset.
2. Configure USART2 receive only. Use a qualified DMX BREAK and mark-after-break to call dmx_break. For example, monitor PA3 with EXTI and a microsecond timer during framing errors, timestamping the falling and rising edges of BREAK and the next start edge. Require at least 88 µs low and 8 µs high for receiver compatibility. Do not treat every zero byte or framing error as a break. Suppress the break framing byte, clear UART error flags and discard corrupt/incomplete packets with dmx_error. Bare LIN break detection needs additional timing qualification. Deliver the start code and slots to dmx_byte with a monotonic millisecond tick.
3. Set DMX_ADDRESS from 1 to 511 at build time. Default is 1 coarse and 2 fine, start code 0. Apply updates only after a complete pair. Call dmx_tick at least every 10 ms and snapshot the state atomically. Use light_request() at least every 10 ms with the guards below. command() only rescales duty and checks timeout and thermal permission. The example blacks out after 500 ms without valid data or immediately on loss of thermal permission. Latch shutdown in application code until the fault is acknowledged. Timer resolution cannot guarantee visible resolution. Characterize minimum repeatable pulse area over the input range and map the low end accordingly.

## Rev F sensor changes

Use PC14 for HSE bypass. PC15 is spare. Read PB0 and PB1 as digital inputs for FAULT and HOT. Sample the wired fault signal after startup and poll both fan controllers. PA2 is analog with no digital pull. If EXTI is used for FAULT, change its port and line. Keep PA4 connected to the shared hardware inhibit.

The regular ADC scan can use ascending channels 1 (battery), 2 (J11), 5 (TH1), 6 (J10), 7 (driver). Update DMA order accordingly. Initialize a persistent configuration flag for J11 to false unless the auxiliary sensor is installed. Do not infer configuration by detecting an open circuit. Use aux_ntc_permit(enabled, fresh, raw, limit_C) together with all other required health checks in the cooled argument of light_request. If enabled, a missing, stale, shorted or hot probe must inhibit output. Track age independently and latch faults with a separate cooler recovery temperature. Select the trip limit for the actual mounting location. Unit test values do not establish a safe limit.

## ADC, trim and commissioning guards

1. Calibrate the 12-bit ADC, use adequate sample time for about 10 kΩ source impedance, and measure VDDA using VREFINT. Average several samples of each channel after the RC filters have settled. Test for rail faults, stale samples and implausible slopes. bus_mv estimates BAT after D5. To call light_request with pack_mv, first correct for measured Schottky drop at the actual load and temperature. The permitted range for the corrected reading is 12000–42000 mV. Use conservative uncertainty bounds at both endpoints and near the 36 V trim threshold. With USB only, a reading near zero must stay invalid. Do not add a fixed offset to a missing supply. Include ADC error and harness drop when establishing thresholds. Firmware cannot protect against input voltage transients.
2. Call ntc_celsius for each configured 10 kΩ NTC. It uses the 3960 K beta approximation and the 10 kΩ pull-up. A lower code means a hotter sensor. A false result blocks the LED. Calibrate the actual external probe and measure the offsets to COB case, driver hot spot and converter loss. Use separate trip and recovery values. Passing the range check alone never grants cooling permission.
3. Begin with the hardware timer output low. Assert cooled only after testing all three required NTCs, J11 if enabled, two AMCs, fans and faults. Pass headroom=true only inside an experimentally approved voltage, current and temperature region. The ADC does not measure LED voltage. In uncharacterized operation leave it false. The helper keeps trim at a fixed operator-selected value through each DMX fade. It rejects codes above 3600 for shunt margin and rejects any nonzero code at or above 36 V. Those are initial engineering limits. At high voltage use qualified full-current PWM with trim=0 or stay off. Include tolerance and hysteresis in any mode change.
4. On a forbidden plan, force PWM low immediately and leave the DAC alone. For the first command or a trim change, first blank PWM. Construct two bytes with dac_fast_bytes and send them as one I²C write to the 7-bit MCP4725 address 0x60. Read at least three bytes back and compare the live value, (byte1 << 4) | (byte2 >> 4), indexing from byte0. Check power-down bits and error status. Abort on any error. This avoids EEPROM wear. Allow time for the circuit to settle, then recheck the plan before enabling. Verify optical transitions and the startup current waveform under load. Repeated duty-only updates require no DAC transaction.
5. For a valid, verified plan use compare for TIM1 CCR1. At fixed trim the duty follows the 16-bit DMX value. A larger code lowers the scale for the whole fade. Calibrate any change between scales to avoid a visible step. Clamp minimum pulses to measured optical behavior. These host functions do not initialize peripherals or implement the supervisory state machine. Link libm for logf. Verify MCU memory usage and timing after integrating the target application.

## Cooling

Call fan_begin for 0x18 and 0x19 after reset. The arguments are unshifted 7-bit addresses. Shift once at the STM32 HAL boundary if it expects a left-shifted address. Choose local and remote critical limits from measured temperature margins. Configuration 4 requires bit 7 set, with OVREN bit 4 explicitly enabled. PWMINV=0 and the external NMOS produce active-high 25 kHz control at the fans. This setup assumes two pulses per revolution. Verify actual waveforms and supply currents at 100%, 50% and 0% with the chosen fans.

Keep the LED dark until both devices are present, limits read back correctly, fresh temperatures and tach counts are plausible and no faults are active. Allow at least two fresh tach updates at initial full speed. Read temperature low bits (0x06) immediately before each high byte (local 0x0A, remote 0x0B). Reject -128 °C startup values. Read tach low 0x08 before high 0x09. Reject zero and saturated counts. RPM ≈ 6000000 / count. Calibrate actual speed limits. Poll both status registers (0x02/0x03) on both parts even when using the shared alert signals. Remember sticky and read-to-clear flags in software. A remote-sensor fault can latch OVR low until a reset.

At startup run both fans at full speed. A host may adjust each software duty register 0x22 after validation. A conservative initial test policy keeps full fan speed whenever lit. Add a measured fan curve and independent timeout, overtemperature, bus-loss and stall checks before field use. Check the required configuration bits periodically. Revoke thermal_permit on any error, command full cooling if possible and force a timer shutdown. U5 provides a direct path for configured OVR only. A stopped fan, disconnected PWM cable or crashed MCU still needs system-level protection.
