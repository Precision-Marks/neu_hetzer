# Print selected functions (by hex offset) from a decompiled C dump, blank lines removed.
import re, sys
src = open(sys.argv[1]).read()
want = set(sys.argv[2:])
for m in re.finditer(r'(// ===== \S+ @ 1000:([0-9a-f]{4}).*?)(?=\n// ===== |\Z)', src, re.S):
    if not want or m.group(2) in want:
        print(re.sub(r'\n\s*\n', '\n', m.group(1)).replace('/* WARNING: Globals starting with \'_\' overlap smaller symbols at the same address */\n', ''))
