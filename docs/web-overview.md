# Overview and topic filters

Both ESP8266 and ESP32-S3 serve the same interface directly from HeishaMon. No MQTT broker, additional host, JavaScript package or internet connection is required to use Overview or the topic filters.

## Overview

Select **Overview**, beside **Heatpump**, for a read-only service view:

- Compressor frequency, outside temperature, water flow and outlet/return temperature difference.
- A functional hydraulic diagram showing outlet, target, return and the reported three-way valve position.
- Configured zone actual temperatures for zones 1 and 2, their separately labeled water target temperatures, and actual and target DHW tank temperatures.
- Reported operating mode, with Off and Defrosting states, and a separate data freshness message.

Heatpump remains the initial tab. The diagram does not describe the installation's physical pipework. Zone selection, valve position and operating mode are separate reported states; a valve directed to the tank does not by itself prove that the compressor is heating DHW. The zone notes describe selection rather than inferred pump operation.

**ZONE ACTUAL** uses **TOP56 `Z1_Temp`** and **TOP57 `Z2_Temp`**, reflecting the configured zone sensor. These replace TOP36/TOP37 in Overview only. They are not labeled as water outlet temperatures or assumed to always be room temperatures. **WATER TARGET** still uses TOP42 `Z1_Water_Target_Temp` and TOP43 `Z2_Water_Target_Temp`. Zone actual and water target may refer to different physical quantities depending on sensor configuration, so their difference is not a control error. TOP36/TOP37 remain available in the Heatpump table, MQTT and JSON; there is no fallback to those topics if TOP56/TOP57 are unavailable.

Missing topics, invalid numeric values, unknown enum descriptions and the decoder's -128 °C unavailable reading show a dash. Before the first complete main datagram, Overview and the main topic table show dashes instead of decoded startup zeros. The view cannot detect every model-specific missing sensor that the underlying protocol represents as an otherwise plausible value. Existing disabled topic groups can leave Overview fields unavailable; filters do not change those group settings.

Freshness measures the age of the last complete main heat pump datagram, including unchanged datagrams. Stale data is flagged after `max(60, 3 * waitTime)` seconds. An open WebSocket or incoming log message does not establish fresh heat pump data. Device disconnection has a separate message and keeps the previous values visible. After socket reconnection the browser reloads one JSON snapshot to recover missed changes. A failed initial load provides reload guidance; a failed refresh preserves the previous values.

## Heatpump filters

The Heatpump table has Search, Type and Level controls, a Reset filters button, and a visible/total count. Text labels appear below each topic name. All three filters combine with AND.

| Control | Behavior |
| --- | --- |
| Search | Case-insensitive literal substring of the topic ID or name. Spaces can replace underscores in names. |
| Type | All types, Actual value, Target value, Parameter. A topic can have multiple types. |
| Level | All levels, Basic, Advanced, Expert. Matches the selected level exactly. |
| Reset filters | Clears search, type and level. |

Actual value includes measured values and reported operating states. Target value denotes a reported setpoint. Parameter denotes configuration. Basic supports routine inspection, Advanced commissioning and Expert detailed diagnostics. These labels are navigation aids, not access permissions or a declaration that a topic is writable.

Filters cover the main, extra and optional topics present in the existing JSON response. A zero-match result explains how to recover. Unknown metadata remains visible as Unclassified with default filters. Filters survive tab switches and snapshot reloads within the page; a page reload resets them. There is no persistent setting or flash write. Hidden rows continue to receive live values. Filtering does not change data acquisition, MQTT publishing, commands, rules or existing topic-group configuration.

## Implementation and maintenance

`HeishaMon/webOverview.h` holds static CSS, markup and plain browser JavaScript. `htmlcode.h` integrates the tab, filter controls and existing socket callbacks; `webfunctions.cpp` streams the assets. The browser builds table rows once per snapshot, caches their search strings, and filters with a linear pass that toggles `hidden`. No regular expressions are compiled from user input. Display values use `textContent` rather than HTML injection. The browser caches only 18 Overview topics, batches renders with `requestAnimationFrame`, and skips Overview DOM updates while its tab is hidden. Hidden table updates skip the existing highlight/reflow effect.

`docs/web-topic-labels.csv` explicitly classifies all 212 current topics: 199 main, 6 extra and 7 optional. Update this catalog when decoder topics change, then run:

```text
python scripts/generate_web_topic_metadata.py
python scripts/generate_web_topic_metadata.py --check
```

The generator checks names, IDs and coverage against the decoder tables. The generated `webTopicMetadata.h` packs three type bits and a two-bit level into one base-32 character per topic. Thus the raw classification payload is 212 characters, plus shared script syntax; there is no per-topic firmware RAM array and no metadata in live topic messages.

Two small firmware globals track main datagram reception. The existing full `/json` response gains an additive field:

```json
"heatpumpStatus": {"age": 0, "timeout": 60}
```

`age` is seconds since main data reception, or -1 before first reception. `timeout` is the stale threshold in seconds. The existing periodic WebSocket statistics cycle sends a small accompanying message using the same meanings:

```json
{"data":{"heatpump":{"age":0,"timeout":60}}}
```

This adds no polling, new connection, history buffer, MQTT topic or flash persistence. The single-value `/json?topic=...` API stays unchanged. Newer socket values and freshness received during a snapshot request take precedence over that snapshot.

## Fork release page

Both board variants link **releases page** to `https://github.com/kretzp/HeishaMon/tree/main/binaries`. The browser's release lookup, checksum and firmware download also use that fork's `main/binaries` directory. Successful lookup displays `This Heishamon runs on a fork by kretzp (vX.Y.Z).`, where the number is read from the fork's release README. If the installed version differs, it is shown separately. The existing upload/checksum checks remain in place. Internet access is needed in the browser only for this release lookup/download.

## Verification

The offline fixture extracts the actual firmware assets and mocks JSON/WebSocket transport only:

```text
python tests/web/build_fixture.py
node --check tests/web/build/firmware.js
```

Open `tests/web/build/firmware.html` in a browser. Evaluate the function from `tests/web/browser_checks.js` to exercise filters, metadata, live updates, freshness, missing data, snapshot races and reconnection. These files are development tools and are not served by the ESP. Saved rendered examples and the ECC evidence record are in `docs/design/evidence/` and `docs/design/firmware-review.json`.

Compile both targets using the repository build scripts. Compare flash/static RAM against the same checkout and toolchain without the feature. Compiler allocation figures do not measure free heap under load. A physical-board test is still needed for peak heap, simultaneous clients, serial reception, watchdog behavior and OTA upload. No device has been flashed by this change.
