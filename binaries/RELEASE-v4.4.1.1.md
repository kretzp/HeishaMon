# HeishaMon fork v4.4.1.1

Release from the **Overview** branch of `kretzp/HeishaMon`, merged into **main** and published as a normal release.

## Changes

- Add a lightweight, read-only Overview tab with key values, a functional hydraulic diagram, zone/DHW actual and target temperatures, and heat pump data freshness.
- Add topic labels, search, type/level filters, a visible-topic count and reset to the Heatpump table.
- Reuse existing JSON/WebSocket data; browser-side rendering and filtering require no broker or additional libraries.
- Link firmware updates to the kretzp fork and display the fork release information.
- Embed `v4.4.1.1` in the firmware version displayed by the device.
- Updated replacement build: Overview uses TOP56 `Z1_Temp` and TOP57 `Z2_Temp` for zone actual temperatures instead of TOP36/TOP37. Water targets TOP42/TOP43 retain their separate labels. The Heatpump table, MQTT and JSON still expose all topics.

## Installation

- **Small / ESP8266:** `HeishaMon.ino.d1-v4.4.1.1.bin`
- **Large / ESP32-S3:** `HeishaMon.ino.esp32-v4.4.1.1.bin`

Use the matching `.md5` file for the MD5 field on the Firmware Update page. Select the correct board variant, upload the normal `.bin`, and keep power connected until the update and restart finish. Bootloader, partition and merged-flash images are not needed for this web update.

This replaces the original v4.4.1.1 assets while keeping the same version number. If v4.4.1.1 is already installed, upload the replacement binary manually: the version comparison alone cannot detect this revision. Use the new matching MD5 file; the old checksums do not apply.

The versioned files and their MD5 sums are also committed under `binaries/model-type-small/` and `binaries/model-type-large/` on **main**. The filenames containing `-Release-<md5>` are the original CI build assets; their content is identical to the corresponding versioned binary.

## Scope and verification

The replacement Overview was validated with 39 browser checks, including independent TOP56/TOP57 updates and no fallback to TOP36/TOP37. Physical-board smoke testing has not been performed. The automatic latest-release lookup at `main/binaries` and the installed device version both report v4.4.1.1.

## MD5 checksums

| Board | MD5 |
| --- | --- |
| ESP8266 | `3101498537440b44db2bb805a1386217` |
| ESP32 | `86e4422d89d96794ed063116cfee294b` |

The v4.4.1.1 tag identifies the replacement source. The release assets and the versioned files under binaries/ are byte-identical; their current MD5 sums are listed above.
