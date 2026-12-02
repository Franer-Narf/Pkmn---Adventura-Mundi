from pathlib import Path
import hashlib, json, re
root = Path(__file__).resolve().parents[1]
m = json.loads((root / "MANIFEST.json").read_text(encoding="utf-8"))
sha = lambda b: hashlib.sha256(b).hexdigest()
for folder, key in [("docs/personal-edition/v3.2", "master_v32_sha256"), ("historico/v3.1", "master_v31_sha256")]:
    p = root / folder
    b = (p / "DESIGN_MASTER.md").read_bytes()
    assert sha(b) == m[key], folder
    assert b == b"".join((p / n).read_bytes() for n in m["blocks"]), folder
    req = (p / "REQUIREMENTS.md").read_text(encoding="utf-8")
    assert list(map(int,re.findall(r"(?m)^(\d+)\. ",req))) == list(range(1,38)), folder
    assert list(map(int,re.findall(r"(?m)^## (\d+)\.",b.decode("utf-8")))) == list(range(1,29)), folder
    print(folder, "OK: 28 apartados, 32 bloques, 37 RF, SHA-256",sha(b))
for name, expected in m["files"].items():
    assert sha((root/name).read_bytes()) == expected, name
print("Integridad documental y manifiesto OK; no equivale a validación del juego.")
