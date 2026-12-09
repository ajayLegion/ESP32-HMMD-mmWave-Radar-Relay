# ESP32 HMMD mmWave Radar Relay Controller

An ESP32-based presence-detection system that reads HMMD mmWave radar
messages over UART and controls a relay according to detected presence
and measured distance.

The supplied firmware uses an ESP32, an HMMD mmWave radar module, and a
relay output. The earlier PCB photograph and schematic show an ESP32
relay-controller board; verify the physical board's relay input pin and
wiring before using this firmware.

## Features

-   Reads radar messages through ESP32 UART2.
-   Recognizes `ON`, `OFF`, and `Range` messages.
-   Accepts reported distances greater than 0 cm and up to 300 cm.
-   Switches the relay ON when a valid range message is received.
-   Switches the relay OFF when the radar sends `OFF`.
-   Switches the relay OFF if valid range updates stop for more than 5
    seconds.
-   Reduces repeated distance messages by reporting only when the
    distance changes by at least 15 cm.

## Hardware and Pin Connections

  Device signal           ESP32 GPIO Firmware definition
  --------------------- ------------ ---------------------
  Radar TX → ESP32 RX        GPIO 22 `RADAR_RX`
  Radar RX ← ESP32 TX        GPIO 21 `RADAR_TX`
  Radar OUT                  GPIO 23 `RADAR_OUT`
  Relay control input        GPIO 18 `RELAY_PIN`

Connect the radar module's ground and the ESP32 ground together. Confirm
the radar module's supply-voltage requirements and UART logic levels
from its datasheet before connecting it.

`RADAR_OUT` is configured as an input in this firmware, but the current
code does not read that pin. Presence decisions are made from UART
messages.

## Firmware Configuration

The firmware constants are:

  ------------------------------------------------------------------------
  Setting                                      Value Meaning
  --------------------- ---------------------------- ---------------------
  UART baud rate                              115200 Radar serial
                                                     communication

  `MAX_RANGE_CM`                              300 cm Maximum accepted
                                                     range

  `MIN_CHANGE_CM`                              15 cm Minimum distance
                                                     change before
                                                     printing another
                                                     distance report

  `ABSENT_TIMEOUT`                           5000 ms Time without a valid
                                                     range update before
                                                     relay OFF

  Relay active level                            HIGH Relay control output
                                                     is driven HIGH for ON
  ------------------------------------------------------------------------

The relay output is initialized LOW during startup.

## Radar Message Handling

The firmware expects newline-terminated text messages:

-   `OFF` --- clears presence state and turns the relay OFF.
-   `ON` --- currently does not change state; the firmware waits for a
    valid `Range` message.
-   `Range <distance>` --- parses the distance and accepts it only if it
    is between 1 and 300 cm.

For a valid range message, the firmware refreshes the presence timeout,
marks presence as detected, and turns the relay ON.

If no valid range update is received for more than 5 seconds while
presence is active, the firmware clears presence and turns the relay
OFF.



Add your PCB photograph and schematic to `images/` if you want them
displayed in the repository.

## Uploading the Firmware

1.  Install the Arduino IDE and ESP32 board support.
2.  Open `firmware/hmmd_radar_relay/hmmd_radar_relay.ino`.
3.  Select the correct ESP32 board and serial port.
4.  Verify the radar UART wiring and relay control pin.
5.  Upload the sketch.
6.  Open Serial Monitor at 115200 baud.
7.  Test presence detection with the relay disconnected or with a safe
    low-voltage test load first.

## Important Hardware Verification

The supplied PCB schematic appears to associate relay-driver control
with GPIO26 and GPIO27, while this firmware defines the relay output as
GPIO18. Do not assume GPIO18 controls a relay on that PCB. Confirm the
PCB routing or continuity from ESP32 GPIO18 to the relay driver, and
update either the firmware or hardware documentation to match the actual
assembled board.

The schematic also shows two relay channels, whereas this firmware
controls only one relay output.

## Safety

-   Test with low-voltage loads before connecting any mains-powered
    equipment.
-   Verify the relay's exact contact voltage/current ratings and the PCB
    terminal and trace ratings.
-   Mains wiring can cause fatal electric shock or fire. It should only
    be installed by a qualified person with appropriate isolation,
    enclosure, fusing, clearances, and protection.
-   Disconnect power before changing wiring.
-   Do not assume relay contacts provide safety-rated isolation; verify
    the relay and PCB design.

## Known Limitations

-   `RADAR_OUT` is configured but not used in the current logic.
-   The `ON` message is intentionally ignored until a valid `Range`
    message arrives.
-   The code assumes relay activation is active-HIGH.
-   The firmware expects text messages ending in a newline character.
-   The exact HMMD radar model and its message-format specification were
    not provided; confirm that its UART output matches the expected
    message strings.

## License

Choose and add a license before publishing or reusing this project.
