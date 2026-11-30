"""Build an offline browser fixture from the real firmware HTML/CSS/JavaScript.

Run with Python, then open tests/web/build/firmware.html in a browser.
The fixture mocks only transport; rendering, filtering and socket handlers are
the firmware's actual source. It never connects to or writes to a device.
"""

import csv
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SOURCES = "\n".join(
    (ROOT / "HeishaMon" / name).read_text(encoding="utf-8")
    for name in ["htmlcode.h", "webOverview.h", "webTopicMetadata.h"]
)


def asset(name):
    return re.search(
        r"static const char " + name + r'\[\].*?R"====\((.*?)\)===="',
        SOURCES,
        re.S,
    )[1]


catalog = list(
    csv.DictReader((ROOT / "docs/web-topic-labels.csv").open(encoding="utf-8"))
)
samples = {
    0: (1, "On"),
    1: (17.8, "l/min"),
    4: (0, "Heat"),
    5: (27, "°C"),
    6: (32, "°C"),
    7: (34, "°C"),
    8: (38, "Hz"),
    9: (50, "°C"),
    10: (46, "°C"),
    14: (4, "°C"),
    20: (0, "Room"),
    26: (0, "Off"),
    36: (31, "°C"),
    37: (29, "°C"),
    42: (34, "°C"),
    43: (30, "°C"),
    56: (21, "°C"),
    57: (20, "°C"),
    94: (2, "Zone 1 and zone 2 active"),
    100: (1, "Installed"),
}
data = {
    "heatpump": [],
    "heatpump extra": [],
    "heatpump optional": [],
    "heatpumpStatus": {"age": 0, "timeout": 60},
}
for row in catalog:
    prefix, number = re.fullmatch(r"(TOP|XTOP|OPT)(\d+)", row["topic"]).groups()
    value, description = (
        samples.get(int(number), (0, "Reported value"))
        if prefix == "TOP"
        else (0, "Reported value")
    )
    key = {"TOP": "heatpump", "XTOP": "heatpump extra", "OPT": "heatpump optional"}[
        prefix
    ]
    data[key].append(
        {
            "Topic": row["topic"],
            "Name": row["name"],
            "Value": value,
            "Description": description,
        }
    )

transport = """<script>
window.fixture={data:DATA,fail:false,requests:0};
window.fetch=async function(url){fixture.requests++;if(fixture.fail)throw new Error('Fixture connection failure');return {ok:true,json:async function(){return JSON.parse(JSON.stringify(fixture.data));}};};
class FixtureSocket {
  constructor(){this.readyState=1;window.deviceSocket=this;setTimeout(()=>{if(this.onopen)this.onopen();},0);}
  receive(message){this.onmessage({data:JSON.stringify(message)});}
  close(){this.readyState=3;}
}
FixtureSocket.OPEN=1;window.WebSocket=FixtureSocket;
</script>""".replace(
    "DATA", json.dumps(data, ensure_ascii=False)
)
page = "<!doctype html><html lang='en'><head><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'><title>Firmware UI fixture</title>"
page += asset("webCSS") + asset("overviewCSS") + "</head><body>"
page += "<header class='topbar'><a class='topbar-logo'>HeishaMon</a><span>Offline firmware fixture</span></header><main class='main-content'>"
page += asset("webTabnavOpen") + asset("webTabnavClose")
page += asset("overviewBody") + asset("webBodyRootHeatpumpValues")
page += "<div id='Console' class='tab-pane'><textarea id='cli'></textarea></div></main>"
page += transport
for name in ["topicMetadataJS", "overviewJS", "refreshJS", "selectJS", "websocketJS"]:
    page += asset(name)
page += "</body></html>"
out = Path(__file__).with_name("build")
out.mkdir(exist_ok=True)
(out / "firmware.html").write_text(page, encoding="utf-8")
# Check JavaScript syntax with node --check without requiring a DOM dependency.
(out / "firmware.js").write_text(
    "\n".join(re.findall(r"<script>(.*?)</script>", page, re.S)), encoding="utf-8"
)
# The update page contains two target-specific fragments. Keep the ESP32 branch
# for its rendered fixture; both release anchors share the same fork URL.
firmware_source = re.search(
    r"static const char showFirmwarePage\[\].*?(?=\nstatic const char|\Z)",
    SOURCES,
    re.S,
)[0]
firmware_source = re.sub(
    r"#ifdef ESP32\s*(.*?)#else\s*.*?#endif", r"\1", firmware_source, flags=re.S
)
firmware_body = "".join(re.findall(r'R"====\((.*?)\)===="', firmware_source, re.S))
release_transport = """<script>
window.fetch=async function(url){window.releaseUrl=url;return {ok:true,text:async()=> 'The latest production release is v4.4.1'};};
</script>"""
release_page = "<!doctype html><html lang='en'><head><meta charset='utf-8'><meta name='viewport' content='width=device-width,initial-scale=1'><title>Firmware release fixture</title>"
release_page += asset("webCSS") + "</head><body><span id='sideVersion'>v4.4.1</span>"
release_page += release_transport + firmware_body + "</body></html>"
(out / "release.html").write_text(release_page, encoding="utf-8")
print(out / "firmware.html")
