"""How the drafts' angles are written: degToAngle(x), radToAngle(x) for what the game does with a helper of its compiler."""
import re
import struct

DEG, RAD = '11930465.0f', '683565248.0f'
f32 = lambda x: struct.unpack('<f', struct.pack('<f', x))[0]


def number(bits):
    """How a float whose word that is reads."""
    v = struct.unpack('<f', struct.pack('<I', bits & 0xFFFFFFFF))[0]
    if v != v or abs(v) > 1e30:
        return None
    for n in range(1, 12):
        s = f'{v:.{n}g}'
        if f32(float(s)) == v:
            s = f'{float(s):.12f}'.rstrip('0') if abs(v) >= 1e-6 or not v else s
            return (s + '0' if s.endswith('.') else s) + 'f'


def angle(bits):
    """A constant as degrees or radians."""
    v = struct.unpack('<f', struct.pack('<I', bits & 0xFFFFFFFF))[0]
    if v != v or abs(v) > 1 << 40:
        return None
    for unit, name, most in ((11930465.0, 'deg', 3), (683565248.0, 'rad', 2), (11930465.0, 'deg', 5)):
        for n in range(1, most + 1):                                        # as few digits as will do
            d = float(f'{v / unit:.{n}g}')
            if f32(f32(d) * unit) == v:
                s = f'{d:.8f}'.rstrip('0')
                return f'{name}ToAngle({s + "0" if s.endswith(".") else s}f)'
    s = number(bits)
    return s and f'(s32)(s64)({s})'


def closes(s, i):
    d = 0
    for j in range(i, len(s)):
        d += {'(': 1, ')': -1}.get(s[j], 0)
        if not d:
            return j
    return -1


def product(x, k):
    """What is left of x * k without the k, if that is all that x is."""
    if x.endswith(f' * {k}'):
        y = x[:-len(k) - 3]
        depth = 0
        for i, ch in enumerate(y):
            depth += {'(': 1, '[': 1, ')': -1, ']': -1}.get(ch, 0)
            if depth == 0 and re.match(r' (?:[-+<>&|^?]|==|!=|%) ', y[i:]):
                return None
        return y[1:-1] if y[0] == '(' and closes(y, 0) == len(y) - 1 else y
    if x.startswith(f'{k} * ') and re.fullmatch(r'[\w.>-]+(?:<\w+>)?(?:\([^()]*\))?', x[len(k) + 3:]):
        return x[len(k) + 3:]


def rewrite(lines):
    out = []
    for s in lines:
        at = 0
        while (i := s.find('__aeabi_f2lz(', at)) >= 0:
            j = closes(s, i + 12)
            x = s[i + 13:j]
            a, b, whole = i, j + 1, False
            if s[:i].endswith('(s32)(') and s[j + 1:j + 2] == ')':
                a, b, whole = i - 6, j + 2, True
            t = None
            if m := re.fullmatch(r'(?:\(s32\))*(0x[0-9A-F]+|0)', x):
                t = angle(int(m[1], 16)) if whole else (n := number(int(m[1], 16))) and f'(s64){n}'
            elif x.startswith('bits(') and closes(x, 4) == len(x) - 1:
                x = x[5:-1]
                if whole:
                    deg, rad = product(x, DEG), product(x, RAD)
                    t = f'degToAngle({deg})' if deg else f'radToAngle({rad})' if rad else f'(s32)(s64)({x})'
                else:
                    t = f'(s64)({x})'
            if t:
                s = s[:a] + t + s[b:]
                at = a
            else:
                at = j
        out.append(s)
    return out
