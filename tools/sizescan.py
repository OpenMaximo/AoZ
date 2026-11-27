"""sizescan.py MAX STEP FILE...: rescore every tag of each FILE with a trailing comment of 0..MAX bytes.

mwccps2 breaks register-allocation ties by heap layout, which follows the source
buffer's byte size (as it follows the source and object path lengths, see
fncmp.compile_as), so a unit's size can decide a match. Each size compiles once
and every FUNCTION/DRAFT tag is scored from that object. Prints, per file, the
sizes that gain matches without losing any, best first."""
import re, subprocess, sys
from pathlib import Path
sys.path.insert(0, 'tools')
import fncmp, srcmeta
ROOT = fncmp.ROOT


def score(obj, tags):
    out = {}
    for _, addr, _, _ in tags:
        p = subprocess.run([sys.executable, 'tools/fncmp.py', '-q', '--obj', str(obj), 'x', f'0x{addr:X}'],
                           capture_output=True, text=True, stdin=subprocess.DEVNULL)
        m = re.search(r'DIFF (\d+)', p.stdout + p.stderr)
        out[addr] = 0 if p.returncode == 0 else (int(m.group(1)) if m else 9999)
    return out


mx, step = int(sys.argv[1]), int(sys.argv[2])
for f in sys.argv[3:]:
    src = Path(f); rel = src.resolve().relative_to(ROOT)
    tags = list(srcmeta.tags(src))
    if not tags:
        continue
    text = src.read_text()
    alt = ROOT / 'src/scratch/sizescan' / src.name
    alt.parent.mkdir(parents=True, exist_ok=True)
    base = None
    wins = []
    drafts = [t for t in tags if t[0] == 'DRAFT']
    for k in range(0, mx + 1, step):
        alt.write_text(text + ('/' * (k - 1) + '\n' if k else ''))
        try:
            obj = fncmp.compile_as(alt, rel)
        except SystemExit:
            print(f'{f}: +{k} compile failed', flush=True); continue
        if base is None:
            base = s = score(obj, tags)
            print(f'{f}: {len(tags)} tags, {sum(v == 0 for v in s.values())} match at +0', flush=True)
            continue
        # Score the drafts first; the FUNCTION tags are only rescored at a size that gains one.
        s = score(obj, drafts)
        if not any(v == 0 for v in s.values()):
            continue
        s = score(obj, tags)
        lost = [a for a in s if base[a] == 0 and s[a] != 0]
        gained = [a for a in s if base[a] != 0 and s[a] == 0]
        if gained and not lost:
            wins.append((len(gained), k, gained))
            print(f'{f}: +{k} gains {[hex(a) for a in gained]}', flush=True)
    for n, k, g in sorted(wins, key=lambda w: (-w[0], w[1]))[:5]:
        print(f'{f}: BEST +{k} gains {n}: {[hex(a) for a in g]}', flush=True)
