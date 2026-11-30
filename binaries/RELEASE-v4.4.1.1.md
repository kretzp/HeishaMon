# HeishaMon fork v4.4.1.1

Release from the **Overview** branch of `kretzp/HeishaMon`. The `main` branch is unchanged.

## Changes

- Add a lightweight, read-only Overview tab with key values, a functional hydraulic diagram, zone/DHW actual and target temperatures, and heat pump data freshness.
- Add topic labels, search, type/level filters, a visible-topic count and reset to the Heatpump table.
- Reuse existing JSON/WebSocket data; browser-side rendering and filtering require no broker or additional libraries.
- Link firmware updates to the kretzp fork and display the fork release information.
- Embed `v4.4.1.1` in the firmware version displayed by the device.

## Installation

- **Small / ESP8266:** `HeishaMon.ino.d1-v4.4.1.1.bin`
- **Large / ESP32-S3:** `HeishaMon.ino.esp32-v4.4.1.1.bin`

Use the matching `.md5` file for the MD5 field on the Firmware Update page. Select the correct board variant, upload the normal `.bin`, and keep power connected until the update and restart finish. Bootloader, partition and merged-flash images are not needed for this web update.

The versioned files and their MD5 sums are also committed under `binaries/model-type-small/` and `binaries/model-type-large/` on **Overview**. The filenames containing `-Release-<md5>` are the original CI build assets; their content is identical to the corresponding versioned binary.

## Scope and verification

Both board variants compile successfully. The feature was validated with 35 browser checks and 48 rules regression scenarios. Physical-board smoke testing has not been performed. Since `main` is unchanged, the existing automatic latest-release lookup at `main/binaries` may still report v4.4.1; the installed device version is v4.4.1.1.

## MD5 checksums

| Board | MD5 |
| --- | --- |
| ESP8266 | `3101498537440b44db2bb805a1386217` |
| ESP32 | `86e4422d89d96794ed063116cfee294b` |

Source commit: `f21fa4a2214dfdef9b6b2fdf99c79418905169e0`. Both CI builds and all pre-build tests passed. The workflow could not create its automatic binaries PR because GitHub Actions PR creation is disabled; the verified files are committed directly on Overview instead.
