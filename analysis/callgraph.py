# Print the call tree of game functions from game.c (decompiled by Ghidra).
import re, sys
src = open(sys.argv[1]).read()
funcs = {}
for m in re.finditer(r'// ===== (\S+) @ 1000:([0-9a-f]{4}) \(size=(\d+)\) =====\n(.*?)(?=\n// ===== |\Z)', src, re.S):
    name, off, size, body = m.group(1), m.group(2), int(m.group(3)), m.group(4)
    funcs[name] = (off, size, body)
names = set(funcs)
calls = {n: [] for n in funcs}
for n, (_, _, body) in funcs.items():
    hdr_end = body.find('{')
    for c in re.findall(r'\b([A-Za-z_]\w*)\s*\(', body[hdr_end:]):
        if c in names and c != n and c not in calls[n]:
            calls[n].append(c)
seen = set()
def walk(n, d):
    off, size, _ = funcs[n]
    mark = ' *' if n in seen else ''
    print('  ' * d + f'{n} [{off}, {size}]{mark}')
    if n in seen: return
    seen.add(n)
    for c in calls[n]: walk(c, d + 1)
for root in sys.argv[2:]:
    walk(root, 0)
rest = sorted(set(funcs) - seen, key=lambda n: funcs[n][0])
print('\n# not reached:', ' '.join(f'{n}[{funcs[n][1]}]' for n in rest))
