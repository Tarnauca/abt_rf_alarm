# ABT RF alarm experiments

Experiments for receiving inexpensive 433 MHz sensors and eventually
integrating them with the ABT home automation platform.

The firmware experiments include:

- [RF test setup, builds, and verification](firmware/rf-test/README.md)
- [One-way TX/RX test setup, builds, and verification](firmware/rf-one-way/README.md)
- [Hardware and safety notes](docs/hardware.md)

Each board needs its own Arduino, 433 MHz transmitter, and 433 MHz receiver.
The test uses its own packet format; it does not yet receive commercial sensor
messages, register sensors, or integrate with ABT.

This project is experimental. Do not rely on it as the sole fire alarm or
life-safety system; use certified, independently functioning alarms.
