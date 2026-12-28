# One-way 433 MHz test

This test uses two Arduino boards: one transmitter board sends a numbered
test message every two seconds, and one receiver board prints each valid
message. The counter starts at 1 and increments for each transmission. The
receiver never replies.

This is a radio link test, not an alarm application or a commercial sensor
decoder. Do not rely on it for life safety; use certified, independently
functioning alarms.

## Wiring

Read the [hardware notes](../../docs/hardware.md) before connecting modules.
Use the transmitter module and transmitter Arduino for the TX side, and the
receiver module and receiver Arduino for the RX side.

| Side | Module connection | Arduino connection |
| --- | --- | --- |
| TX | Transmitter data input | D5 |
| TX | Module ground | GND |
| RX | Receiver data output | D4 |
| RX | Module ground | GND |

Power each module only at its documented supply voltage. Confirm module
pinouts, signal compatibility, and the matching radio frequency. The radios
must use appropriate antennas and comply with local regulations. D10 is used
internally by the RadioHead driver as its default push-to-talk control; leave
it unconnected.

## Build and upload

Install PlatformIO Core or the VS Code PlatformIO extension. Run commands from
this directory. The first build downloads the AVR platform and RadioHead if
they are not already installed.

For two Mega 2560 boards:

```sh
pio run -e mega-tx -e mega-rx
pio device list
pio run -e mega-tx -t upload --upload-port /dev/ttyACM0
pio run -e mega-rx -t upload --upload-port /dev/ttyACM1
```

Replace the serial ports with those assigned to your boards. Uno targets are
`uno-tx` and `uno-rx`; classic ATmega328P Nano targets are `nano-tx` and
`nano-rx`. A Nano with a different bootloader may need a different board
definition. Build all configured targets with `pio run`.

## Watch messages

Open one serial monitor for each board in separate terminals:

```sh
pio device monitor --port /dev/ttyACM0 --baud 115200
pio device monitor --port /dev/ttyACM1 --baud 115200
```

The transmitter terminal should show lines like:

```text
TX: sent Hello from Tx device #1
TX: sent Hello from Tx device #2
```

The receiver terminal should show matching lines:

```text
RX: received Hello from Tx device #1
RX: received Hello from Tx device #2
```

The first send occurs about two seconds after startup. If the TX counter
continues but the RX terminal shows nothing, check board roles, module wiring,
power, frequency, and antennas. Close each serial monitor before uploading to
that board.

## Host-side tests

From this directory, with a C++11 compiler:

```sh
g++ -std=c++11 -Wall -Wextra -Werror -I../rf-test/test/fakes -DRF_ONE_WAY_TX=1 test/firmware_test.cpp -o /tmp/abt-rf-one-way-tx-test
/tmp/abt-rf-one-way-tx-test
g++ -std=c++11 -Wall -Wextra -Werror -I../rf-test/test/fakes -DRF_ONE_WAY_TX=0 test/firmware_test.cpp -o /tmp/abt-rf-one-way-rx-test
/tmp/abt-rf-one-way-rx-test
```

These tests verify the counter payload, serial messages, and that RX does not
transmit. They do not verify physical radios or over-the-air delivery.