.. _hardware:

Hardware
########

Supported gateway boards
------------------------

The repository contains builds for these display equipped gateways:

* **Lolin ESP32 D32 Pro** with 2.4-inch TFT.
* **Lolin ESP32-S3 Pro** with 2.4-inch TFT and SD card support.
* **Waveshare ESP32-S3** with 2.8-inch TFT and SD card support.
* **Waveshare ESP32-S3** with 4.3-inch RGB TFT and SD card support.
* **Waveshare ESP32-S3-LCD-1.54** with a 1.54-inch square TFT and three
  buttons (no touch) and microSD support.

Supported targets
-----------------

Each PlatformIO environment builds one firmware image. Use only the image that
matches the board exactly.

.. list-table::
   :header-rows: 1
   :widths: 18 14 16 14 14 24

   * - Environment
     - Display
     - Input
     - SD card
     - Layouts
     - Firmware file
   * - ``gateway32pro-tft`` (Lolin D32 Pro)
     - 240 × 320 ILI9341
     - XPT2046 touch
     - No
     - 0, 1, 2
     - ``firmware32pro-tft.bin``
   * - ``gateway32s3pro-tft-sd`` (Lolin S3 Pro)
     - 240 × 320 ILI9341
     - XPT2046 touch
     - SPI
     - 0, 1, 2
     - ``firmware32s3pro-tft-sd.bin``
   * - ``gateway32s3wave-tft28-sd`` (Waveshare 2.8")
     - 240 × 320 ST7789
     - CST328 touch
     - SD_MMC
     - 0, 1, 2
     - ``firmware32s3wave-tft28-sd.bin``
   * - ``gateway32s3wave-tft43-sd`` (Waveshare 4.3")
     - 800 × 480 RGB
     - GT911 touch
     - SPI (via expander)
     - 0, 1, 2
     - ``firmware32s3wave-tft43-sd.bin``
   * - ``gateway32s3wave-lcd154`` (Waveshare 1.54")
     - 240 × 240 ST7789
     - 3 buttons
     - SD_MMC
     - 0, 1, 2
     - ``firmware32s3wave-lcd154-sd.bin``

The ``gateway32-unit`` environment only builds the unit tests and is not a
firmware for a device. All firmware builds include BLE scanning, the web
interface and the HTTP, MQTT and InfluxDB push targets. The Lolin D32 Pro build
can crash intermittently with BLE enabled (Arduino 2 limitation).

Display layouts
---------------

The firmware picks the layouts that match the screen size. The **Display
Layout** setting under **Device → Hardware** stores a number from 0 to 2; it is
the position within the layouts of the connected screen.

* 240 × 320 screens: **Overview** (0) and **Device focused** (1).
* 800 × 480 screen: the larger versions of the same two layouts.
* 240 × 240 screen: **Dashboard** (0, one large value) and **Large value** (1).
* All screens: **Gauge** (2), an arc showing where the gravity sits between the
  configured minimum and maximum. It adapts to the screen size.

Gravity is shown as SG with three decimals (for example ``1.050 SG``).

Buttons (Waveshare 1.54-inch)
-----------------------------

This board has no touch controller, so the three buttons are used:

* **Next** (GPIO 4) and **Previous** (GPIO 0) step between devices.
* **Layout** (GPIO 5) cycles through the three layouts.

The pins are defined in ``src/main_gateway.hpp``. Each button is only enabled
if its ``BUTTON_*_PIN`` is defined. Pressing a button restarts the automatic
four second page cycle. A layout chosen with the button is kept until the
layout setting in the web interface is changed or the device restarts.

The 4.3-inch Waveshare board uses an RGB display interface and an I/O expander
for board signals. Its display and SD setup differs from the SPI TFT boards.
Use only firmware built for the exact board variant.

The PlatformIO environments identify the firmware variants. In particular,
``gateway32pro-tft`` enables the Lolin ESP32 D32 Pro display but does not
enable SD logging; ``gateway32s3pro-tft-sd`` enables both the Lolin S3 display
and SPI SD support; ``gateway32s3wave-tft28-sd`` uses an SD_MMC connection; and
``gateway32s3wave-tft43-sd`` uses SPI SD on the Waveshare 4.3-inch board. A
board's physical SD socket does not by itself mean every firmware build enables
it.

Placement
---------

Place the gateway where it has reliable Wi-Fi coverage and can receive BLE
advertisements from the brewing devices. Metal enclosures, closed cabinets,
and distance can reduce radio range. For stable operation, use a suitable USB
power supply for the selected board and attached display.

Storage
-------

The SD-enabled builds write measurement history to CSV files on the card. The
web interface exposes the data under **Measurements → View** as graphs and
tables, and **Other → Tools → Secure Digital (SD)** lists card files. The
firmware uses an active ``/data.csv`` file and rotates it to numbered files
when it grows beyond 16 KB. The **Max number of log files on SD card** setting
controls the number of numbered rotated files retained in addition to the
active file. For example, a setting of 4 can retain ``/data.csv`` and
``/data1.csv`` through ``/data4.csv``. The SD log interval is configured
separately under **Measurements → Settings**; it limits how often data from
each BLE device is written. GravityMon and PressureMon Wi-Fi reports are
logged as they arrive and are not throttled by this BLE interval.

The card connection differs by board. The Lolin S3 and Waveshare 4.3-inch
variants use SPI SD, while the Waveshare 2.8-inch and 1.54-inch variants use
the ESP32 SD_MMC interface in one-bit mode (the 1.54-inch board uses GPIO 16,
15 and 17 for CLK, CMD and D0). The Lolin S3 TFT and SD support are designed
to work together in the current firmware. The 2.8-inch SD_MMC connection and
the 4.3-inch I/O-expander chip-select arrangement are board-specific; do not
use those pins or assumptions for another board or an external module.

For first checks, insert the card before powering the gateway, open **Other →
Tools**, and confirm that SD is mounted and files are listed. Then check
**Measurements → View**. If the view reports no card, inspect the firmware's
serial log for SD initialization or mount retry messages. The firmware retries
mounting periodically on the current SD-enabled builds. Logging is unavailable
while the card is not mounted; normal BLE receiving and push behavior can still
be used without SD logging.

Some supported gateways also have an integrated TFT:

* The Lolin ESP32 D32 Pro, Lolin ESP32-S3 Pro, and Waveshare 2.8-inch models
  use 240 × 320 SPI displays.
* The Waveshare 4.3-inch model uses an 800 × 480 RGB display with separate
  display and touch hardware and PSRAM-backed display buffers.
* The Waveshare 1.54-inch model uses a 240 × 240 SPI display with buttons
  instead of touch.
* The display cycles through received measurements about every four seconds.
  The layouts are selected under **Device → Hardware**. Touch and swipe controls vary with the panel and
  firmware variant; the browser UI remains the place to change settings and
  inspect full measurement history.

Board definitions and pin assignments are maintained in the repository's
``boards`` directory and ``platformio.ini``. These files are the reference for
hardware revisions and custom builds.

