import json
from pathlib import Path
import yaml
root = Path(__file__).resolve().parents[1] / "usr/share/openmediavault"
for f in (root / "workbench").rglob("*.yaml"):
    assert yaml.safe_load(f.read_text())["version"] == "1.0"
component = yaml.safe_load(next((root / "workbench/component.d").glob("*.yaml")).read_text())
commands = [a["execute"]["taskDialog"]["config"]["request"]["params"]["command"] for a in component["data"]["config"]["actions"]]
schema = json.loads((root / "datamodels/rpc.ugreenledcontrol.json").read_text())
assert commands == schema[0]["params"]["properties"]["command"]["enum"] == ["day", "night", "off", "restart"]
print("Static manifest checks passed")
