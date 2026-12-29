#include "Library/LongDivision.hpp"

#include "Raw.hpp"
#include "System/StaticArrays1.hpp"
#include "Types.hpp"

// Unsigned 64-bit division of the compiler's library
s32 func_00115F34(s32 a0, s32 a1, s32 a2, s32 a3)
{
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v = a1;
    s32 v2 = a0;
    s32 v3 = a3 != 0 ? a3 : a2;
    s32 v4 = clz(v3);
    s32 v5 = lsl(v3, v4 + 1);
    if (a3 != 0) {
        v6 = 0x3F;
        v7 = v4;
        v4 = 0x3F - v4;
        if (v6 != v7) goto LD;
    }
    v6 = 0x1F;
    v7 = v4;
    v4 = 0x1F - v4;
LD:;
    if (v6 - v7 < 0) {
        func_00116534();
        return 0;
    }
    if (v != 0) {
        v8 = 0x3F - clz(v);
        if (0x3F != clz(v)) goto L13;
    } else {
        v8 = clz(v2);
    }
    v8 = 0x1F - v8;
L13:;
    s32 v9 = v8 - v4;
    if (v8 - v4 < 0) return 0;
    if (4 - v9 >= 0) {
        s32 v10 = 0;
        s32 v11 = lsl(a3, v9) | lsr(a2, 32 - v9);
        s32 v12 = lsl(a2, v9);
        for (;;) {
            s32 v13 = v2 - v12;
            s32 v15 = v - v11 - (((u32)v2 >= (u32)v12) ^ 1);
            s32 v14 = (s32)((join(v, 0) + join(~v11, 0) + join(((u32)v2 >= (u32)v12), 0)) >> 32);
            v10 = v10 * 2 + (v14 != 0);
            if (v14 != 0) {
                v = v15;
                v2 = v13;
            }
            v9--;
            if ((u32)(v9 + 1) < 1) break;
            s32 v16 = v11 & 1;
            v11 = (u32)v11 >> 1;
            v12 = (u32)v12 >> 1 | (v16 != 0) << 0x1F;
        }
        return v10;
    }
    s32 v17 = v4 - 32;
    if (v17 <= 4) v5 |= lsr(a2, v17);
    s32 v18 = *(s32*)((s32)((u32)v5 >> 0x1C << 2) + 0x1161E4);
    s32 v19 = v4;
    if ((u32)v19 > 0x1F) v4 -= 32;
    s32 v20 = 32 - v4;
    if ((u32)v19 > 0x1F) {
        s32 v21 = (s32)(((s64)((u64)(u32)v18 * (u32)a2)) >> 32);
        s32 v22 = (s32)(join(v21, 0) + (s64)((u64)(u32)v18 * (u32)a3));
        s32 v23 = v18 + (s32)(((s64)((u64)(u32)v18 * (u32)(-(lsl((s32)((join(v21, 0) + (s64)((u64)(u32)v18 * (u32)a3)) >> 32), v20) | lsr(v22, v4)) - ((0 >= (u32)lsl(v22, v20)) ^ 1)))) >> 32);
        s32 v24 = (s32)(((s64)((u64)(u32)v23 * (u32)a2)) >> 32);
        s32 v25 = (s32)(join(v24, 0) + (s64)((u64)(u32)v23 * (u32)a3));
        s32 v26 = v23 + (s32)(((s64)((u64)(u32)v23 * (u32)(-(lsl((s32)((join(v24, 0) + (s64)((u64)(u32)v23 * (u32)a3)) >> 32), v20) | lsr(v25, v4)) - ((0 >= (u32)lsl(v25, v20)) ^ 1)))) >> 32) - 1;
        s32 v27 = lsr((s32)((join((s32)(((s64)((u64)(u32)v26 * (u32)v2)) >> 32), 0) + (s64)((u64)(u32)v26 * (u32)v)) >> 32), v4);
        s32 v28 = (s32)((s64)((u64)(u32)v27 * (u32)a2));
        s32 v29 = v2 - v28;
        s32 v30 = v - (v27 * a3 + (s32)(((s64)((u64)(u32)v27 * (u32)a2)) >> 32)) - (((u32)v2 >= (u32)v28) ^ 1);
        s32 v31 = v30;
        s32 v32 = a3;
        if (v31 == v32) {
            v31 = v29;
            v32 = a2;
        }
        if ((u32)v31 < (u32)v32) return v27;
        s32 v33 = lsr((s32)((join((s32)(((s64)((u64)(u32)v26 * (u32)v29)) >> 32), 0) + (s64)((u64)(u32)v26 * (u32)v30)) >> 32), v4);
        s32 v34 = (s32)((s64)((u64)(u32)v33 * (u32)a2));
        s32 v35 = v30 - (v33 * a3 + (s32)(((s64)((u64)(u32)v33 * (u32)a2)) >> 32)) - (((u32)v29 >= (u32)v34) ^ 1);
        s32 v36 = a3;
        if (v35 == v36) {
            v35 = v29 - v34;
            v36 = a2;
        }
        if ((u32)v35 < (u32)v36) return v27 + v33;
        return v27 + v33 + 1;
    }
    s32 v37 = (s32)((s64)((u64)(u32)v18 * (u32)a2));
    s32 v38 = v18 + (s32)(((s64)((u64)(u32)v18 * (u32)(-(lsl((s32)(((s64)((u64)(u32)v18 * (u32)a2)) >> 32), v20) | lsr(v37, v4)) - ((0 >= (u32)lsl(v37, v20)) ^ 1)))) >> 32);
    s32 v39 = (s32)((s64)((u64)(u32)v38 * (u32)a2));
    s32 v40 = v38 + (s32)(((s64)((u64)(u32)v38 * (u32)(-(lsl((s32)(((s64)((u64)(u32)v38 * (u32)a2)) >> 32), v20) | lsr(v39, v4)) - ((0 >= (u32)lsl(v39, v20)) ^ 1)))) >> 32);
    if (v != 0) {
        s32 v41 = (s32)((s64)((u64)(u32)v40 * (u32)a2));
        v40 = v40 + (s32)(((s64)((u64)(u32)v40 * (u32)(-(lsl((s32)(((s64)((u64)(u32)v40 * (u32)a2)) >> 32), v20) | lsr(v41, v4)) - ((0 >= (u32)lsl(v41, v20)) ^ 1)))) >> 32);
    }
    s32 v42 = (s32)(((s64)((u64)(u32)v40 * (u32)v2)) >> 32);
    s32 v43 = (s32)((join(v42, 0) + (s64)((u64)(u32)v40 * (u32)v)) >> 32);
    s32 v44 = lsr((s32)(join(v42, 0) + (s64)((u64)(u32)v40 * (u32)v)), v4) | lsl(v43, v20);
    s32 v45 = (s32)((s64)((u64)(u32)v44 * (u32)a2));
    s32 v46 = v2 - v45;
    s32 v47 = v - (lsr(v43, v4) * a2 + (s32)(((s64)((u64)(u32)v44 * (u32)a2)) >> 32)) - (((u32)v2 >= (u32)v45) ^ 1);
    if ((u32)v47 < 1 && (u32)v46 < (u32)a2) return v44;
    s32 v48 = (s32)(((s64)((u64)(u32)v40 * (u32)v46)) >> 32);
    s32 v49 = lsr((s32)(join(v48, 0) + (s64)((u64)(u32)v40 * (u32)v47)), v4) | lsl((s32)((join(v48, 0) + (s64)((u64)(u32)v40 * (u32)v47)) >> 32), 32 - v4);
    s32 v50 = v46 - (s32)((s64)((u64)(u32)v49 * (u32)a2));
    if ((u32)v50 < (u32)a2) return v44 + v49;
    s32 v51 = v50 - a2;
    s32 v53 = v51 - a2;
    s32 v52 = v51;
    if ((u32)v52 >= (u32)a2) v51 = v53;
    s32 v54 = v51;
    if ((u32)v54 >= (u32)a2) {
    }
    return v44 + v49 + ((u32)v52 >= (u32)a2) + ((u32)v54 >= (u32)a2) + 1;
}

// Signed 64-bit shift to the right of the compiler's library
s64 func_00116224(s32 a0, s32 a1, s32 a2)
{
    if (a2 - 32 >= 0) return join(asr(a1, a2 - 32), a1 >> 0x1F);
    return join(lsr(a0, a2) | lsl(a1, 32 - a2), asr(a1, a2));
}

// Signed 64-bit division of the compiler's library
s32 func_0011624C(s32 a0, s32 a1, s32 a2, s32 a3)
{
    s32 v3;
    s32 v = a1 >> 1 ^ (u32)a3 >> 1;
    if (a1 >> 1 >= 0) {
        if ((a3 & a3) >= 0) goto LA;
    } else {
        s32 v2 = a0;
        a0 = -a0;
        a1 = -a1 - ((0 >= (u32)v2) ^ 1);
        if ((a3 & a3) >= 0) goto LA;
    }
    v3 = a2;
    a2 = -a2;
    a3 = -a3 - ((0 >= (u32)v3) ^ 1);
LA:;
    s32 v4 = (s32)((s64)((u64)join(a0, a1) / (u64)join(a2, a3)));
    if ((v & 0x40000000) != 0) v4 = -v4;
    if ((v & (s32)0x80000000) != 0) {
    }
    return v4;
}

// strncmp of the C library
s32 compareStrings(const char* a, const char* b, s32 length)
{
    char a3;
    char b2;
    s32 v;
    s32 v2;
    s32 v3;
    if ((((s32)a | (s32)b) & 3) == 0) {
        for (;;) {
            if ((u32)length < 4) goto L26;
            v = field<s32>(a, 0x0);
            a = &a[4];
            v2 = field<s32>(b, 0x0);
            b = &b[4];
            length -= 4;
            v3 = uqsub8(0x1010101, v);
            if (v3 != 0) break;
            if (v != v2) return (u32)rev(v) <= (u32)rev(v2) ? -1 : 1;
        }
        s32 v4 = (u8)v - (u8)v2;
        if ((v4 | v3 << 0x18) != 0) return v4;
        s32 v5 = (u16)v - (u16)v2;
        if ((v5 | v3 << 16) != 0) return v5;
        s32 v6 = (v & 0xFFFFFF) - (v2 & 0xFFFFFF);
        if ((v6 | v3 << 8) == 0) v6 = ((u32)v >> 0x18) - ((u32)v2 >> 0x18);
        return v6;
    }
L26:;
    if (length == 0) return 0;
    do {
        a3 = *a;
        const char* p = &a[1];
        b2 = *b;
        const char* p2 = &b[1];
        if (a3 == 0 || a3 != b2) break;
        s32 v7 = length - 1;
        if (v7 == 0) break;
        a3 = *p;
        a = &p[1];
        b2 = *p2;
        b = &p2[1];
        if (a3 == 0 || a3 != b2) break;
        length = v7 - 1;
    } while (length != 0);
    return a3 - b2;
}
