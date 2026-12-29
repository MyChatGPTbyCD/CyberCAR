from pathlib import Path
import sys


def load_hex(path):
    mem = {}
    base = 0
    for line in Path(path).read_text().splitlines():
        if not line.startswith(":"):
            continue
        b = bytes.fromhex(line[1:])
        n, addr, typ = b[0], (b[1] << 8) | b[2], b[3]
        data = b[4 : 4 + n]
        if typ == 0:
            for j, v in enumerate(data):
                mem[base + addr + j] = v
        elif typ == 2:
            base = ((b[4] << 8) | b[5]) << 4
        elif typ == 4:
            base = ((b[4] << 8) | b[5]) << 16
    return mem


hex_path = Path(sys.argv[1])
mem = load_hex(hex_path)
lo, hi = min(mem), max(mem) + 1
blob = bytes(mem.get(lo + i, 0xFF) for i in range(hi - lo))
print(f"hex range: {lo:#010x}..{hi:#010x}, {len(mem)} bytes, span {hi - lo}")
print("noncontiguous links:", sum(1 for a, b in zip(sorted(mem), sorted(mem)[1:]) if b != a + 1))
print("vector: SP=", hex(int.from_bytes(blob[:4], "little")),
      "Reset=", hex(int.from_bytes(blob[4:8], "little")))
print("first64:", blob[:64].hex())

if len(sys.argv) > 2:
    rb = Path(sys.argv[2]).read_bytes()
    expected = blob
    print(f"readback: {len(rb)} bytes")
    diff = [i for i in range(min(len(rb), len(expected))) if rb[i] != expected[i]]
    print(f"mismatches: {len(diff)}; first: {diff[:10]}")
    if not diff and len(rb) == len(expected):
        print("READBACK MATCH: YES")
    else:
        print("READBACK MATCH: NO")
