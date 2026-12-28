# Half-duplex RF test

Two boards take turns over 433 MHz. Role A sends numbered requests; role B
responds with the same number. A allows 1.5 seconds for the reply, then waits
2 seconds after success or timeout before starting another exchange. B waits
40 ms before replying, allowing A to switch to receive mode. Both roles print
events and cumulative counters over serial at 115200 baud. Times and pins are
constants near the top of `src/main.cpp`.

The RadioHead ASK driver handles over-the-air framing and error detection. The
test payload is a magic byte, message type, and 32-bit sequence number. This
format is for this experiment, not a sensor protocol, and has no authentication.
There are no automatic retries: timeouts are measurements, not guaranteed
evidence that a particular component failed. The `invalid` count only covers
RadioHead packets delivered to the application with an invalid test payload;
packets rejected by the radio driver are not included.

## Wire both boards

Read [hardware notes](../../docs/hardware.md) first. On **each** Arduino:

| Module connection | Arduino connection |
| --- | --- |
| Receiver data output | D4 |
| Transmitter data input | D5 |
| Each module's ground | GND |
| Each module's supply | Confirm the module's required voltage first |

Confirm module pinouts and voltage/logic compatibility before connecting power.
The receiver and transmitter must use the same frequency. Use appropriate
antennas and respect local radio regulations.

## Build and upload

Install PlatformIO Core or the VS Code PlatformIO extension. Run commands from
this directory. The first build downloads the AVR platform and RadioHead if not
already installed.

```sh
pio run -e mega-a -e mega-b
pio device list
pio run -e mega-a -t upload --upload-port /dev/ttyACM0
pio run -e mega-b -t upload --upload-port /dev/ttyACM1
```

Replace the serial ports with those actually assigned to the two boards.
Available role pairs are `mega-a`/`mega-b`, `uno-a`/`uno-b`, and
`nano-a`/`nano-b`. Nano environments target the classic ATmega328P with the
old bootloader; a different bootloader may need a different board definition.
Build all configured environments with `pio run -e mega-a -e mega-b -e uno-a
-e uno-b -e nano-a -e nano-b`.

Open a serial monitor for each board, using the appropriate ports:

```sh
pio device monitor --port /dev/ttyACM0 --baud 115200
pio device monitor --port /dev/ttyACM1 --baud 115200
```

Close the relevant monitor before uploading. Serial port paths can change
after reconnecting a board. Some boards reset when their monitor opens.

## Verify

1. Power both boards and confirm that their monitors identify roles A and B
   and print `Radio ready`. Initialization errors halt the test visibly.
2. Observe A sending numbered requests, B receiving them and sending replies,
   and A receiving matching replies. Observe the summaries over a sustained
   run and note any timeouts.
3. Power off B. A should report timeouts rather than successful replies.
   Restore B and check that exchanges resume.
4. For a meaningful result, record the board models, module markings, antenna,
   power, distance, environment, number of requests, replies and timeouts.

A timeout can result from loss in either direction, interference, wiring or
other causes. This test does not establish a safe operating range, verify
commercial sensor compatibility, or prove that alarm messages cannot be lost
or spoofed. Physical testing is required; a successful build is not a radio test.

## Host-side tests

From this directory, with a C++11 compiler:

```sh
g++ -std=c++11 -Wall -Wextra -Werror test/protocol_test.cpp -o /tmp/abt-rf-protocol-test
/tmp/abt-rf-protocol-test
g++ -std=c++11 -Wall -Wextra -Werror -Itest/fakes -DRF_TEST_ROLE_A=1 test/firmware_test.cpp -o /tmp/abt-rf-role-a-test
/tmp/abt-rf-role-a-test
g++ -std=c++11 -Wall -Wextra -Werror -Itest/fakes -DRF_TEST_ROLE_A=0 test/firmware_test.cpp -o /tmp/abt-rf-role-b-test
/tmp/abt-rf-role-b-test
```

These tests check payload encoding, validation, and role behavior with a fake
radio and clock. They do not test the real radio driver, hardware timing, board
uploads, or RF communication.
