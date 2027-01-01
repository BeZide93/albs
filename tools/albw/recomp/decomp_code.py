"""The decompiled game's functions in place of the recompiled ones (build_module.py).

decomp.bin holds decomp/'s functions, compiled for the 3DS's processor and linked at addresses of their own from 0x01000000
on (../decomp.py, which made it, describes it). Here each becomes a region like the recompiled ones (generate.py), entered
at the function's address in the game. What it calls, it calls at the game's addresses, through the dispatcher, so hooks,
save states and the functions that stay recompiled work the same; a game mod that changes a function's code turns the
decompiled one off, as it does a recompiled one.

Functions that the port rewrites instructions of while the game runs (patchable.txt) stay recompiled; what else does is
decided where decomp.bin is made.
"""
import hashlib
import json
import pathlib
import struct
import zlib

import analyze
import generate

HERE = pathlib.Path(__file__).resolve().parent
FILE = HERE / 'decomp.bin'
VERSION = 1


def header(path=FILE):
    """(header, bytes of the pieces) of a decomp.bin, or None if there is none or another version's."""
    try:
        data = path.read_bytes()
    except OSError:
        return None
    if data[:8] != b'ALBSDCMP':
        return None
    version, n, m = struct.unpack_from('<III', data, 8)
    if version != VERSION:
        return None
    return json.loads(zlib.decompress(data[20:20 + n])), zlib.decompress(data[20 + n:20 + n + m])


def identity(path=FILE):
    """What module.json says about the decompiled code a library was built with; '' without a decomp.bin."""
    if not path.is_file():
        return ''
    return hashlib.sha256(path.read_bytes()).hexdigest()[:16]        # (launcher.cpp compares it with the file it ships)


def encode_flow(code, path=FILE):
    """Android packaging can classify decomp.bin once, independently of the player's dump.
    Store only the fields used by put_in, build_region and the emitter. All instructions
    are ARM words. Plain sequential instructions without literals need no record."""
    body = bytearray()
    for (a, thumb), rec in code.insns.items():
        assert not thumb and rec['size'] == 4
        if rec['kind'] == 'seq' and not (rec['ends'] or rec['targets'] or rec['calls'] or rec['literals']):
            continue
        row = [a, rec['kind'], rec['ends'], rec['targets'], rec['calls'], rec['literals'], code.table_targets.get((a, False))]
        body.extend(json.dumps(row, separators=(',', ':')).encode() + b'\n')
    digest = hashlib.sha256(path.read_bytes())
    digest.update(body)
    return b'FLOW1' + digest.digest() + body


def read_flow(path=FILE):
    """A missing, damaged or stale sidecar falls back to normal Capstone decoding."""
    try:
        data = path.with_suffix('.flow').read_bytes()
        digest = hashlib.sha256(path.read_bytes())
        digest.update(memoryview(data)[37:])
        if data[:5] != b'FLOW1' or digest.digest() != data[5:37]:
            return None
        records, tables = {}, {}
        def pairs(items):
            return list(map(tuple, items)) if items else analyze.NONE
        for line in data[37:].splitlines():
            a, kind, ends, targets, calls, literals, table = json.loads(line)
            records[a] = analyze.Record(size=4, kind=kind, ends=ends, targets=pairs(targets),
                                        calls=pairs(calls), literals=pairs(literals))
            if table:
                tables[(a, False)] = pairs(table)
        return records, tables
    except (OSError, ValueError, TypeError):
        return None


class Code(analyze.Analyzer):
    """The decompiled code as the analyzer sees the game's: every instruction known, none guessed."""

    def __init__(self, head, blob, flow=None):
        self.head = head
        base, size = head['base'], head['end'] - head['base']
        image, at = bytearray(size), 0
        for address, n, _ in head['pieces']:
            image[address - base:address - base + n] = blob[at:at + n]
            at += n + 3 & ~3
        super().__init__(bytes(image), {'text': {'address': base, 'size': size}, 'rodata': {'address': 0, 'pages': 0},
                                        'data': {'address': 0, 'size': 0}})
        self.starts, self.constants = {}, []        # code pieces: address -> size; runs of constants (address, size)
        if flow is not None:
            records, self.table_targets = flow
            sequential = analyze.Record(size=4, kind='seq', ends=False, targets=analyze.NONE,
                                        calls=analyze.NONE, literals=analyze.NONE)
        for address, n, marks in head['pieces']:
            code = []
            for (start, kind), (end, _) in zip(marks, marks[1:] + [[n, '']]):
                if kind == 'a':
                    code.append((address + start, address + end))
                elif end > start:
                    self.constants.append((address + start, end - start))
            if not code:
                continue
            self.starts[address] = n
            self.entries[(address, False)] = 'decomp'
            for lo, hi in code:
                for a in range(lo, hi, 4):
                    rec = records.get(a, sequential) if flow is not None else self.decode(a, False)
                    if rec is None:
                        raise ValueError('decomp.bin: no instruction at 0x%08X' % a)
                    self.insns[(a, False)] = rec
            if flow is not None:
                continue  # Switches were resolved when the kit was built.
            # switches: `ldr pc, [table, index]`, the table among the constants behind the code
            targets = None
            for lo, hi in code:
                for a in range(lo, hi, 4):
                    rec = self.insns[(a, False)]
                    if rec['kind'] == 'ijump' and self.word(a) & 0x0E50F010 == 0x0610F000:
                        if targets is None:
                            words = [self.word(w) for s, e in self.gaps(address, n, code) for w in range(s, e - 3, 4)]
                            targets = sorted({w for w in words if any(s <= w < e for s, e in code)})
                        if targets:
                            rec['kind'] = 'table_ldr'
                            self.table_targets[(a, False)] = [(t, False) for t in targets]

    @staticmethod
    def gaps(address, n, code):
        out, at = [], address
        for lo, hi in code + [(address + n, 0)]:
            if lo > at:
                out.append((at, lo))
            at = hi
        return out

    def calls_out(self):
        """The game's own functions that this code calls, as (address, Thumb). The game may reach one only by running on
        into it from the function before, so the analysis has to be told that it is one (Analyzer.called)."""
        base, end = self.head['base'], self.head['end']
        return sorted({(t, bool(thumb)) for rec in self.insns.values() for t, thumb in rec['calls'] + rec['targets']
                       if not base <= t < end})

    def literal(self, address):
        """A constant that code loads from beside itself: nothing changes it, so the code has its value (emit_arm.py)."""
        return self.word(address)


def load(code_sha256):
    """The Code of the decomp.bin; None when there is none for this game code."""
    found = header()
    return Code(*found, flow=read_flow()) if found and found[0]['code_sha256'] == code_sha256 else None


def put_in(an, regions, code):
    """The regions with the decompiled functions (a Code) in place of the recompiled ones."""
    of = {(r.entry, r.thumb): r for r in regions}
    keep = [a for a, _ in getattr(an, 'patchable', ())]
    new = {}

    def region(at):
        r = new[at] = generate.build_region(code, at, False)
        r.an = code
        return r
    for a, thumb, at, size in code.head['functions']:
        if any(a <= k < a + size for k in keep):
            continue
        r = new.get(at) or region(at)
        r.game = a if r.game is None else r.game
        r.aliases.append((a, thumb))
        old = of.pop((a, bool(thumb)), None)        # (none: code that the analysis found no way to)
        if old:
            r.old.append(old)
    # what those call that has no address in the game: helpers that the game's compiler put inside its functions
    work = list(new.values())
    while work:
        r = work.pop()
        for rec in r.insns.values():
            for t in [t for t, _ in rec['calls'] + rec['targets']] + [code.word(x & ~3) for x, _, _ in rec['literals']]:
                if t in code.starts and t not in new:
                    work.append(region(t))
    code.used = sum(len(r.aliases) for r in new.values())
    return list(of.values()) + [new[k] for k in sorted(new)]


def text_spans(an, region):
    """The game's texts that a function has as its own copies here: [lo, hi) of each, so a mod that changes one turns the
    decompiled function off, too."""
    out = set()
    lo, hi = an.ro
    for old in region.old:
        for rec in old.insns.values():
            for at, _, _ in rec['literals']:
                p = an.word(at & ~3)
                if p is None or not lo <= p < hi:
                    continue
                end = an.code.find(b'\0', p - an.base, p - an.base + 400)
                if end > p - an.base:
                    out.add((p, an.base + end + 1))
    return sorted(out)


def functions(code, regions):
    """[(address, size, hash)] of every piece of code used, for save states (native/runtime/state.c)."""
    out = []
    for r in regions:
        if getattr(r, 'an', None) is code:
            n = code.starts.get(r.entry, 0)
            body = code.code[r.entry - code.base:r.entry - code.base + n]
            out.append((r.entry, n, zlib.crc32(body) or 1))
    return sorted(out)
