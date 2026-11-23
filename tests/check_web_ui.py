"""Checks that the web UI compiled into the firmware matches the sources.

Run after wasm/build.sh and web/build.py. Compares the page inside the committed
TWANG32/src/app/web_ui.h (decompressed, so different zlib builds don't matter) with
the freshly built build/web/index.html, and the committed default campaign header
with the regenerated one.
"""
import gzip, pathlib, re, subprocess, sys

root = pathlib.Path(__file__).resolve().parent.parent

def committed(path):
    return subprocess.run(["git", "show", f"HEAD:{path}"], cwd=root, check=True, capture_output=True, text=True).stdout

def array_bytes(header, name):
    body = header.split(name, 1)[1]
    body = body[body.index("{") + 1: body.index("}")]
    return bytes(int(x, 16) for x in re.findall(r"0x([0-9a-fA-F]{2})", body))

ok = True
page = gzip.decompress(array_bytes(committed("TWANG32/src/app/web_ui.h"), "WEB_UI_GZ"))
if page != (root / "build/web/index.html").read_bytes():
    print("TWANG32/src/app/web_ui.h is out of date: run wasm/build.sh and web/build.py, then commit it")
    ok = False
if committed("TWANG32/src/app/default_campaign.h") != (root / "TWANG32/src/app/default_campaign.h").read_text():
    print("TWANG32/src/app/default_campaign.h is out of date: run web/build.py, then commit it")
    ok = False
print("web UI in the firmware matches the sources" if ok else "")
sys.exit(0 if ok else 1)
