# Hardware notes

The initial test uses two Arduino boards and two 433 MHz transmitter/receiver
sets, such as the [linked set](https://robokit.ro/ro/product/433-mhz-rf-modul-receptor-transmitator-fara-fir).
Each board has both a transmitter and a receiver. They transmit in turns on the
same frequency; this is not full duplex.

Before powering anything, identify each module's VCC, GND, and data pins from
its markings and a matching datasheet or vendor documentation. Receiver boards
may have multiple data or ground pins; do not assume their order. Confirm that
the module supply voltage and output logic levels are compatible with the
Arduino. Start with the module's specified supply voltage; do not apply a
higher transmitter voltage without checking its data-input requirements too.
Each board's modules must share ground with that Arduino.

Both Mega 2560 and classic Uno/Nano are 5 V boards. The configured data pins
are D4 for receiver data and D5 for transmitter data. They are ordinary
digital pins, not power pins. RadioHead also configures D10 as a push-to-talk
output and uses Timer 1 on these boards; leave D10 unconnected and check for
timer conflicts before adding other hardware or libraries. Follow the modules' antenna recommendations;
avoid operating a transmitter without an appropriate antenna when its
documentation requires one. Applicable 433 MHz frequencies, power limits, and
duty-cycle restrictions vary by location.

These modules are susceptible to interference and lost messages. The test
protocol is not authenticated or encrypted, and a successful test does not
establish alarm reliability or sensor compatibility. Use independently
functioning certified fire alarms for life safety.
