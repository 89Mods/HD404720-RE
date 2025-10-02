# HD404720 Reverse Engineering

## Abstract

The HD404720 Series are 4-bit MCUs with high-voltage GPIO capabilities produced by Hitachi and includes part numbers HD40472x and HD407472x. These chips contain a hidden TEST-mode that was reverse-engineered.

HD404720 MCUs come with different ROM options, but mostly OTP and mask-ROM, with a rare re-programmable UV-EPROM version existing, but requiring a high-voltage programmer and out-of-production adapter board.
As a result, discarded MCUs can often be obtained for next to nothing, but may appear useless due to the non-reprogrammable ROM.

However, it has been found that a undocumented TEST-mode exists on these parts, which allows them to execute code from an external ROM, which may be anything, including modern flash ICs.

## File Index

`HD404720_experiments`

Breakout board for a HD404720 IC to arduino mega to apply arbitrary stimuli on chip pins.

`ArduinoSrc`

Arduino Mega source-code for aforementioned breakout board, simulating an external ROM and allowing experimental arbitrary code execution on the HD404720.

`test_pgm`

HD404720 assembly program to blink an LED

`HD404720_standalone`

KiCad schematic for wiring up an HD404720 to an external ROM, based on RE results. Untested.

## Details

A set of three pins on the chip enable TEST-mode when put into a specific configuration. TEST, R92 and R93. TEST must be pulled low, R92 high and R93 low. These pins are also used to put the device into ROM-programming mode on OTP and re-programmable parts, but using a different combination.

The existance of this programming mode, and the specific voltage level combination on not one, but three pins to enter it were the first hint that a TEST-mode might exist. During ROM-programming mode, the device has to present address inputs and a bi-directional data bus to allow access to the ROM. However, the address lines are only ever inputs and the bus must be controlled externally, but there was enough evidence to investigate.

The datasheet warns against releasing RESET while TEST is low.

Releasing RESET while TEST is low, then, transforms a number of chip pins from GPIO to something else. Reverse engineering the resulting pinout took up the bulk of the RE effort. The results are as follows:

The program counter (address) is presented as R00 - R03 => A0 - A3,  R10 - R13 => A4 - A7,  R20 - R23 => A8 - A11,  R30 - R31 => A12 - A13, and begins counting up from 0 after reset.

Instruction data is then also received on GPIO pins (note: instructions are 10-bits wide): R10 - R13 => I0 - I3, R20 - R23 => I4 - I7, R30 - R31 => I8 - I9.

Note that 10 pins are shared between address and data. As expected, the information is multiplexed and the address is only presented for a few clock cycles before the pins switch to inputs to accept an instruction. Then, they become outputs again and present the next address. R00 - R03 also switch directions, even though they are not involved in reading an instruction.

Timing for latching the address and providing the instruction is generated on pins D4 and D6, although all pins D4 - D11 switch to outputs in TEST-mode. The others contain divisions of the clock signal or other signaling who’s purpose is still unknown. These pins can no longer be used for GPIO.

The signal on D4 is shapped oddly, but its rising edge will always overlap with address being presented, and can thus be used to trigger D-flip-flops (a simple latch will not suffice) to hold all 10 bits of the address. D6 mirrors the direction of the address/data lines and is low when those pins are inputs. It may be used to condition an active-low output-enable on a ROM chip.

The MCU appears to run in machine cycles that are a constant 4 clock cycles long, with D4 and D6 synchronized to them. As a result, counting clock cycles to know when to latch the address and when to provide an instruction is also possible.

No other pins of the MCU are used in the TEST-mode and can be used for GPIO. This leaves about half of the D-lines and 26 GPIOs pins, which includes all with alternative special-purposes, such as the serial ports or PWM out. However, the TEST-mode pins overlap almost entirely with the VFD driver functionality, but this is useless anyways as it depends on a second internal ROM, which cannot be overriden externally.
