# Temptransmitter
Temperature transmitter based on ESP8266 httpserver and DS18B20 sensors


- Hardware: Sonoff S26 (ESP8266EX, 1 MB flash), two DS18B20 sensors on GPIO2. The relay is always off.
- `GET /` returns the lower of the two readings as plain text, `85.0` means no valid reading.
- `CORRECTION` is added to the reading, because the room thermostat subtracts a fixed offset.
- Copy `secrets.h.example` to `secrets.h` before building. `ota.ps1` builds and uploads over WiFi.
- The S26 electronics are not isolated from mains, so the sensors and their wires are live.
