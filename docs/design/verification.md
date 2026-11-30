# Firmware verification

Verified on 2026-11-30 against base commit `29b1610`, using the actual firmware assets and Arduino CLI. The reference browser layout is documented in `firmware-review.json`; individual functional results are in `browser-results.json`.

| Check | Result |
| --- | --- |
| ESP8266 compile | PASS; core 3.1.2, repository d1_mini FQBN/options |
| ESP32-S3 compile | PASS; core 3.3.11, repository esp32s3 FQBN/options |
| Actual firmware browser checks | PASS, 39/39 |
| Rules regression scenarios | PASS, 48/48 |
| JavaScript syntax | PASS, extracted scripts checked with `node --check` |
| Topic classification generation | PASS, all 212 names and IDs match decoder tables |
| Desktop/mobile rendering | PASS, 1440x900 and 390x844, light/dark, no horizontal document overflow |
| ECC rendered evidence record | PASS with bundled `check-evidence.js` |
| New header formatting | PASS with clang-format 20.1.5 |
| New Python formatting | PASS with Black 25.1.0 and isort |
| Changed C/C++ lines | Formatted with git-clang-format; unrelated formatting retained |
| Diff whitespace | PASS, `git diff --check` |
| Full repository pre-commit | FAIL: pre-existing whitespace, line-ending and formatting violations; unrelated automatic edits restored |
| Physical board acceptance | NOT PERFORMED; no board flashed or hardware settings changed |

The latest pre-commit release initially could not run with the installed Git 2.29 (`ls-files --deduplicate` unsupported). Pre-commit 3.8.0 ran the repository configuration and exposed the existing violations. This change does not include that repository-wide cleanup.

## Compiler allocation figures

| Target | Final flash/program storage | Final static/global RAM | Comparison |
| --- | ---: | ---: | --- |
| ESP8266 | 733,200 bytes | 41,380 bytes | Base: 720,148 flash and 41,372 RAM; increase 13,052 bytes (12.75 KiB) flash and 8 bytes RAM |
| ESP32-S3 | 1,681,295 bytes | 71,232 bytes | Fits 1,966,080-byte program and 327,680-byte RAM limits; no completed baseline measurement |

ESP8266 IRAM allocation is unchanged at 62,667 bytes (including cache and secondary heap reservations). The flash increase includes Overview, all filters/labels, freshness transport and the fork release-page changes together. Free heap during runtime, simultaneous browser clients and OTA operation have not been measured. Compiler static allocation is not peak heap consumption.

The ESP32 build uses the repository-documented eModbus `v1.7.5stable` and ESP32Async Async TCP 3.6.1, downloaded into the ignored `.build/libraries` directory. No system libraries or board packages were changed. Build paths and binaries are local ignored artifacts, not released firmware.

Rules tests were run through the existing Ubuntu WSL installation from an ignored copy with normalized shell-script line endings; the checked-in CRLF script files were retained. No rules behavior or decoder topic tables were changed.

## Manual browser review

The firmware fixture covers main, extra and optional topics; type/level/search intersections; multiple type labels; no matches and reset; tab filter retention; hidden-row live updates; independent valve and mode states; defrost; unavailable zone sensors; absent DHW tank; stale data; device disconnection; initial no-data; failed snapshots; socket/JSON ordering races; unknown metadata and reconnect recovery. The fork update fixture verifies the requested dynamic sentence, the alternate installed-version message, the release link, and the fork README source without downloading or installing firmware.

Keyboard navigation was exercised with Tab, ArrowDown and Space on the actual native filter controls. Saved screenshots show both panes in mobile and desktop layouts. The remaining target check is an authorized physical ESP8266/ESP32-S3 smoke test with real or captured heat pump traffic, including free heap and watchdog observation.

## Zone actual revision (replacement v4.4.1.1)

Overview now reads TOP56 Z1_Temp and TOP57 Z2_Temp instead of TOP36/TOP37. Zone actual follows the configured zone sensor; TOP42/TOP43 remain explicitly labeled water targets. The 39 browser checks include independent live updates and no fallback to water outlet readings. Existing topic acquisition and classification tables are unchanged. Replacement release binaries are built from the revised tagged source and receive new MD5 sums while keeping version v4.4.1.1.

Replacement release: GitHub Actions run 46518175924 built both targets successfully from 25baf9b and passed Modbus, command and decoder tests. The replacement files retain the same sizes (776,816 bytes ESP8266 and 1,681,584 bytes ESP32), with changed MD5 hashes recorded in binaries/RELEASE-v4.4.1.1.md. Both payloads contain the embedded version v4.4.1.1 and the new TOP56/TOP57 bindings, and contain no old TOP36/TOP37 Overview bindings. The only failed CI step was the optional automatic binaries-PR branch push; main receives the verified files directly. The packaging commit skips redundant CI because it changes only documentation and previously built binary assets.
