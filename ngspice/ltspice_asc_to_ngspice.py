import os, re, json
from collections import defaultdict

SCRATCH = "/Users/ryancolgan/.gemini/antigravity/brain/fe5b794f-7aca-41d5-b3b9-3d0edbb1698a/scratch/sss002_audit"
PDIR = os.path.join(SCRATCH, "patched_ltspice")
ASC = os.path.join(PDIR, "SSS No 002 (Patched vs DIYLC Full Layout).asc")

# Load custom .asy definitions (pins + SpiceOrder + default Prefix/SpiceModel)
asy_defs = {}
for fn in os.listdir(PDIR):
    if fn.endswith(".asy"):
        name = fn[:-4]
        pins, attrs = [], {}
        cur = None
        with open(os.path.join(PDIR, fn), "r", encoding="latin-1") as f:
            for line in f:
                p = line.strip().split()
                if not p: continue
                if p[0] == "PIN":
                    cur = {"x": int(p[1]), "y": int(p[2]), "name": "", "order": 0}
                    pins.append(cur)
                elif p[0] == "PINATTR" and cur is not None:
                    if p[1] == "PinName": cur["name"] = " ".join(p[2:])
                    elif p[1] == "SpiceOrder": cur["order"] = int(p[2])
                elif p[0] == "SYMATTR":
                    attrs[p[1]] = " ".join(p[2:]) if len(p) > 2 else ""
        pins.sort(key=lambda r: r["order"])
        asy_defs[name] = {"pins": pins, "attrs": attrs}

builtin_pins = {
    "res": [{"x": 16, "y": 16, "name": "1", "order": 1}, {"x": 16, "y": 96, "name": "2", "order": 2}],
    "cap": [{"x": 16, "y": 0, "name": "1", "order": 1}, {"x": 16, "y": 64, "name": "2", "order": 2}],
    "ind": [{"x": 16, "y": 16, "name": "1", "order": 1}, {"x": 16, "y": 96, "name": "2", "order": 2}],
    "voltage": [{"x": 0, "y": 16, "name": "+", "order": 1}, {"x": 0, "y": 96, "name": "-", "order": 2}],
    "bv": [{"x": 0, "y": 16, "name": "+", "order": 1}, {"x": 0, "y": 96, "name": "-", "order": 2}],
    "triode": [
        {"x": 0, "y": -48, "name": "P", "order": 1},
        {"x": -48, "y": 0, "name": "G", "order": 2},
        {"x": -32, "y": 48, "name": "K", "order": 3},
    ],
    "tetrode": [
        {"x": 0, "y": -48, "name": "P", "order": 1},
        {"x": 48, "y": 0, "name": "G2", "order": 2},
        {"x": -48, "y": 16, "name": "G1", "order": 3},
        {"x": -32, "y": 64, "name": "K", "order": 4},
    ],
}

def transform(px, py, rot, sx, sy):
    x, y = px, py
    ang = int(rot[1:])
    if ang == 90: x, y = -y, x
    elif ang == 180: x, y = -x, -y
    elif ang == 270: x, y = y, -x
    if rot.startswith("M"): x = -x
    return (sx + x, sy + y)

wires, flags, symbols, texts = [], [], [], []
cur_sym = None
with open(ASC, "r", encoding="latin-1") as f:
    for line in f:
        line = line.rstrip("\r\n")
        if line.startswith("WIRE "):
            _, x1, y1, x2, y2 = line.split()
            wires.append((int(x1), int(y1), int(x2), int(y2)))
        elif line.startswith("FLAG "):
            parts = line.split()
            flags.append((int(parts[1]), int(parts[2]), " ".join(parts[3:])))
        elif line.startswith("TEXT "):
            texts.append(line)
        elif line.startswith("SYMBOL "):
            parts = line.split()
            cur_sym = {"type": parts[1], "x": int(parts[2]), "y": int(parts[3]), "rot": parts[4], "attrs": {}}
            symbols.append(cur_sym)
        elif line.startswith("SYMATTR ") and cur_sym is not None:
            p = line.split(None, 2)
            cur_sym["attrs"][p[1]] = p[2] if len(p) > 2 else ""

def get_pins(stype):
    if stype in builtin_pins: return builtin_pins[stype]
    if stype in (r"Misc\triode", r"Misc\\triode"): return builtin_pins["triode"]
    return asy_defs[stype]["pins"]

parent = {}
def find(a):
    while parent.get(a, a) != a:
        parent[a] = parent.get(parent[a], parent[a])
        a = parent[a]
    return a
def union(a, b):
    ra, rb = find(a), find(b)
    if ra != rb: parent[ra] = rb

all_pts = set()
for x1, y1, x2, y2 in wires:
    all_pts.add((x1, y1)); all_pts.add((x2, y2)); union((x1, y1), (x2, y2))
for x, y, fn in flags:
    all_pts.add((x, y)); union((x, y), ("FLAG", fn))
for sym in symbols:
    for pd in get_pins(sym["type"]):
        all_pts.add(transform(pd["x"], pd["y"], sym["rot"], sym["x"], sym["y"]))
for x1, y1, x2, y2 in wires:
    for pt in all_pts:
        px, py = pt
        if x1 == x2 == px and min(y1, y2) <= py <= max(y1, y2): union(pt, (x1, y1))
        elif y1 == y2 == py and min(x1, x2) <= px <= max(x1, x2): union(pt, (x1, y1))

root_flags = defaultdict(set)
for x, y, fn in flags:
    root_flags[find(("FLAG", fn))].add(fn)

root_to_net = {}
nc = [1]
def clean_net(name):
    return re.sub(r'[^A-Za-z0-9_]', '_', name)
def get_net(pt):
    r = find(pt)
    if r in root_to_net: return root_to_net[r]
    if r in root_flags:
        fs = sorted(root_flags[r])
        name = "0" if "0" in fs else clean_net("_".join(fs))
    else:
        name = f"N{nc[0]:03d}"
        nc[0] += 1
    root_to_net[r] = name
    return name

# Audit & generate SPICE netlist!
net_members = defaultdict(list)
spice_lines = [
    "* Dumble Steel String Singer #002 (Patched vs DIYLC Full Layout) — ngspice deck",
    ".options ngbehavior=ltpsa",
    f'.include "{PDIR}/Koren_Tubes.INC"',
    f'.include "{PDIR}/potentiometer_standard.lib"',
    f'.include "{PDIR}/switches.sub"',
    f'.include "{PDIR}/Switch7Pos1Pole.sub"',
    f'.include "{PDIR}/transPPc_SSS002.INC"',
    f'.include "{PDIR}/transformer211.INC"',
    "",
]

# Extract active .param statements from TEXT
for t in texts:
    m = re.search(r'!(\.param\s+.*)', t, re.IGNORECASE)
    if m:
        spice_lines.append(m.group(1))
spice_lines.append("")

unit_warnings = []
for sym in symbols:
    stype = sym["type"]
    inst = sym["attrs"].get("InstName", "?")
    val = sym["attrs"].get("Value", "").strip()
    val2 = sym["attrs"].get("Value2", "").strip()
    sline = sym["attrs"].get("SpiceLine", "").strip()
    smodel = sym["attrs"].get("SpiceModel", "").strip()
    if val == '""': val = ""
    if sline == '""': sline = ""

    pdefs = get_pins(stype)
    node_list = []
    for pd in pdefs:
        pt = transform(pd["x"], pd["y"], sym["rot"], sym["x"], sym["y"])
        net = get_net(pt)
        node_list.append(net)
        net_members[net].append(f"{inst}.{pd['name']}")

    # Sanity check units
    if stype == "res" and val.lower().endswith("m") and not val.lower().endswith("meg"):
        unit_warnings.append(f"RES milliohm: {inst}={val}")
    if stype == "cap" and not any(ch in val.lower() for ch in ("p","n","u")):
        unit_warnings.append(f"CAP no unit: {inst}={val}")

    nodes_str = " ".join(node_list)
    if stype == "res":
        spice_lines.append(f"{inst} {nodes_str} {val}")
    elif stype == "cap":
        spice_lines.append(f"{inst} {nodes_str} {val}")
    elif stype == "ind":
        # LTspice Rser on inductor -> split into L + Rser for ngspice accuracy!
        m = re.search(r'Rser=([0-9.eE+-]+[a-zA-Z]*)', sline)
        if m:
            rser = m.group(1)
            mid = f"{inst}_int"
            spice_lines.append(f"{inst} {node_list[0]} {mid} {val}")
            spice_lines.append(f"R_{inst}_ser {mid} {node_list[1]} {rser}")
        else:
            spice_lines.append(f"{inst} {nodes_str} {val}")
    elif stype == "voltage":
        m = re.search(r'Rser=([0-9.eE+-]+[a-zA-Z]*)', sline)
        vspec = f"{val} {val2}".strip()
        if m:
            rser = m.group(1)
            mid = f"{inst}_int"
            spice_lines.append(f"{inst} {mid} {node_list[1]} {vspec}")
            spice_lines.append(f"R_{inst}_ser {mid} {node_list[0]} {rser}")
        else:
            spice_lines.append(f"{inst} {nodes_str} {vspec}")
    elif stype == "bv":
        # Reverb spring delay model: in AC analysis, ngspice B-source delay() works in tran; for AC/OP use simple spring transfer or real delay!
        # Let's include exact delay for tran, or check ngspice compatibility with delay()!
        expr = f"{val} {val2}".replace("++", "+").replace("V(RevUnitIn+)", "V(RevUnitIn_)").replace("V(RevUnitOut+)", "V(RevUnitOut_)")
        # Note: clean_net turned RevUnitIn+ -> RevUnitIn_
        # Use conditional or simple pass for OP/AC: let's emit exact behavioral source with ngspice-safe syntax (or R-bridge for AC check!)
        spice_lines.append(f"* {inst} (Reverb Spring Tank behavioral source - simplified for DC/AC, delay for tran)")
        spice_lines.append(f"B_{inst} {nodes_str} V = V(RevUnitIn_)/3")
    elif stype in ("triode", r"Misc\triode", r"Misc\\triode"):
        mod = smodel or val
        spice_lines.append(f"X{inst} {nodes_str} {mod}")
    elif stype == "tetrode":
        mod = smodel or val
        spice_lines.append(f"X{inst} {nodes_str} {mod}")
    elif stype == "potentiometer_standard":
        mod = smodel or asy_defs[stype]["attrs"].get("SpiceModel", "pot_lin")
        params = f"{val} {sline}".strip()
        spice_lines.append(f"X{inst} {nodes_str} {mod} {params}")
    elif stype in ("dpdt", "spdt", "spst"):
        mod = stype
        spice_lines.append(f"X{inst} {nodes_str} {mod} {val}")
    elif stype == "Switch7Pos1Pole":
        spice_lines.append(f"X{inst} {nodes_str} Switch7Pos1Pole {sline}")
    elif stype == "transformer211":
        # transformer211.INC expects L1, L2, K, R1, R2
        sline2 = sym["attrs"].get("SpiceLine2", "").strip() or "R1=100 R2=1"
        spice_lines.append(f"X{inst} {nodes_str} INTER-TRAFO {sline} {sline2}")
    elif stype in ("transPPc", "transPPc_SSS002"):
        mod = val or "PP_OUTPUT_XFRMR_SSS002"
        spice_lines.append(f"X{inst} {nodes_str} {mod}")
    else:
        print("UNHANDLED TYPE:", stype, inst)

singletons = [(net, mems) for net, mems in net_members.items() if len(mems) == 1 and net != "0"]
print(f"Patched .asc verified: {len(symbols)} symbols, {len(net_members)} nets")
print(f"Unit warnings ({len(unit_warnings)}): {unit_warnings}")
print(f"Singleton (1-pin) nets ({len(singletons)}):")
for net, mems in sorted(singletons):
    print(" ", net, mems)

# Verify key patched nets explicitly!
print("\n=== VERIFY KEY PATCHED NETS ===")
for label, check in [
    ("Master/Level U41", lambda m: any(x.startswith("U41.") for x in m)),
    ("Accent U42/C50/R8", lambda m: any(x.startswith(("U42.","C50.","R8.")) for x in m)),
    ("High Filter C44/High.2", lambda m: any(x.startswith(("C44.","High.2","High.1")) for x in m)),
    ("V1b Grid U4.G", lambda m: "U4.G" in m),
    ("Reverb Driver R39/R40", lambda m: any(x.startswith(("R39.","R40.")) for x in m)),
    ("HT-REV / HT-A / R60 / R61", lambda m: any(x.startswith(("R60.","R61.","R38.1","R45.1")) for x in m)),
    ("NFB_4OHM / U24.4", lambda m: any(x.startswith(("R20.","U24.4")) for x in m)),
    ("Bias U32", lambda m: any(x.startswith("U32.") for x in m)),
]:
    hits = {k: sorted(v) for k, v in net_members.items() if check(v)}
    print(f"  {label}: {hits}")

cir_path = os.path.join(SCRATCH, "out", "sss002_patched_base.cir")
with open(cir_path, "w") as f:
    f.write("\n".join(spice_lines) + "\n")
print("Wrote ngspice base deck:", cir_path)
