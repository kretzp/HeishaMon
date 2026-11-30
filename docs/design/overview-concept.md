# Overview tab proposal · Discussion 1067

Source: https://github.com/heishamon/HeishaMon/discussions/1067 (read 2026-11-30, including replies).

For installers and service technicians: see the current hydraulic operating state at a glance, directly from HeishaMon without a broker or another computer. The preview includes both the Overview tab and topic labels and filters in the Heatpump tab.

## Layout contract

Add Overview immediately after Heatpump; retain Heatpump as the initial tab. Reuse shared CSS and light/dark themes. English labels match the current firmware interface. Desktop target 1440×900, phone target 390×844. Four compact key values precede a schematic with outlet, target, return and reported three-way valve position. Three sections show zone actual / water target pairs for zones 1 and 2, plus tank actual / target for DHW. On phones sections stack vertically. No editing or write controls; service users inspect current state here.

Use text and CSS borders for the schematic, with direction labels as well as color. No animation, external fonts, graphics libraries, CDN, charts, history or new dependencies. The schematic is functional, not a reconstruction of actual pipework. Water actual/target values must never be confused with room temperatures or compensation offsets.

## Existing topic mapping

| Display | Existing topics |
| --- | --- |
| Compressor | TOP8 Compressor_Freq |
| Outside | TOP14 Outside_Temp |
| Flow | TOP1 Pump_Flow |
| Outlet / target / return | TOP6 Main_Outlet_Temp / TOP7 Main_Target_Temp / TOP5 Main_Inlet_Temp |
| ΔT | Browser computes TOP6 minus TOP5, only when both values are valid |
| Three-way valve | TOP20 ThreeWay_Valve_State |
| Zone 1 actual / water target | TOP56 Z1_Temp / TOP42 Z1_Water_Target_Temp |
| Zone 2 actual / water target | TOP57 Z2_Temp / TOP43 Z2_Water_Target_Temp |
| DHW | TOP10 DHW_Temp / TOP9 DHW_Target_Temp |
| Operating state | TOP0 Heatpump_State, TOP4 Operating_Mode_State, TOP26 Defrosting_State, TOP94 Zones_State |

Decode enum meanings from existing tables. Do not infer valve position from operating mode; they can disagree during transitions. Zone activation is separate from sensor availability; an inactive zone may still have valid readings. Zone actual follows the configured zone sensor; water target remains a separate quantity. Overview uses TOP56/TOP57 without a fallback to TOP36/TOP37; the full topic table retains all four. Model-specific unavailable readings need the decoder's actual validity semantics, not an arbitrary temperature threshold. Avoid an instantaneous COP in the first version because power topic availability and accuracy differ by model.

## ESP implementation proposal

Embed a small static pane in `htmlcode.h` and stream it using the existing root response in `webfunctions.cpp`. Reuse the initial `/json` response and existing `j.data.heishavalues` WebSocket messages. Update a bounded mapping of approximately 20 values, using textContent only when values change. No extra polling, no firmware-side history, no flash writes and no extra MQTT subscriptions. Only update visible overview DOM; retain latest values while hidden. Derive fields once per incoming change.

Freshness must refer to actual heat pump data reception. WebSocket logs and stats indicate device connectivity, not heat pump sensor freshness. Distinguish device disconnection from a live device that receives no new pump datagrams. Reuse an existing appropriate data timestamp if available; otherwise agree a minimal freshness field rather than displaying a misleading 'live' indicator.

Proposed additional uncompressed HTML/CSS/JS budget: ≤10 KiB beyond shared assets. This is a target, not a compiled measurement. Compare flash and free heap on both ESP8266 and ESP32-S3 before merging; compile both targets. The standalone preview includes the entire existing stylesheet and demo controls, which must not ship to the ESP.

## States and preview boundaries

The scenario selector is a design review aid, outside the intended device UI. It demonstrates heating, DHW, defrosting, missing zone 2, loading, no initial data and disconnected/stale values. Initial missing values are dashes, never zero. Disconnected values remain visible with a prominent stale message. Missing zone values keep their labels and show dashes. A permission state does not apply to this read-only proposal; no authenticated action is introduced.

The proposal has no device connection and sends no commands. Overview and Heatpump are interactive previews; Dallas and Console show placeholders. Firmware integration is a subsequent implementation step. Generate it with `python docs/design/build_overview_preview.py`.

## Heatpump labels and table filters

The Heatpump tab keeps a plain topic table with a compact filter row: search, type, level, Reset filters, and a visible/total topic count. Labels sit below the topic name to avoid extra table columns on phones. The preview includes 19 representative topics with explicitly proposed classifications, not a full catalog. All UI copy and documentation are in English.

- Search is case-insensitive and matches topic ID or name, including names entered with spaces instead of underscores. It treats input as literal text, not a regular expression.
- Type choices are All types, Actual value, Target value and Parameter. Actual value includes measurements and reported operating states. Target value denotes a reported setpoint. Parameter denotes configuration. Multiple types can apply to one topic; labels do not imply that a topic is directly writable.
- Level choices are All levels, Basic, Advanced and Expert. Each topic has one level; filtering uses exact matches, not a cumulative ceiling. Basic supports routine inspection; Advanced supports commissioning; Expert supports detailed diagnostics. These are navigation aids, not access permissions.
- Search, type and level are combined with AND. Reset clears all three, including any no-results state. Switching to Overview and back preserves filters for this page session. Reload starts with all topics visible; there is no persistence.
- A zero-result filter keeps the headings and controls visible and offers reset guidance. Missing readings must keep their row and labels, using a dash. Filtering never enables/disables acquisition, commands, MQTT publishing or rules.

Create rows and their search strings once in the browser. Each filter change performs one linear pass and toggles the existing rows' hidden property; it does not rebuild the table or make network requests. At this scale a debounce, search index and filtering framework are unnecessary. Existing live updates must still update hidden rows so revealing one immediately shows its latest value.

For firmware integration, store type bits (three flags) plus a two-bit level in one flash-resident byte per topic, indexed by the existing topic tables. A 199-topic main table would require 199 raw metadata bytes, excluding extra/optional topics, emitted markup and executable code. Validate table lengths and explicitly review each classification; never silently default new topics to Expert. Reuse shared label text and browser code. Do not send repeated descriptive classification strings in every live update. The exact delivery format and compiled flash/RAM cost remain to be measured; the Overview's ≤10 KiB target does not establish a combined firmware size guarantee.

This proposal adds no settings, local storage, dependencies, polling, broker requirement or flash writes. Its demo dataset, scenario selector and Python generator do not ship to the ESP. The production integration must cover main, extra and optional topics using their existing IDs and handle unknown metadata without losing topic rows.
