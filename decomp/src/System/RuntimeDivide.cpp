#include "System/RuntimeDivide.hpp"

#include "Library/FallbackFont.hpp"
#include "Library/SndVoiceImpl.hpp"
#include "Library/ThreadSync.hpp"
#include "Library/UnitHeap.hpp"
#include "Raw.hpp"
#include "System/DivideByZero.hpp"
#include "Types.hpp"

extern u64 divide(u32 dividend, u32 divisor) __asm__("func_00110710");
extern u8 data_006EFD10[];

void __aeabi_memclr(void* dst, u32 size)
{
    _memset_w(dst, size, 0);
}

// Also gives the remainder, in the second register.
s32 __aeabi_idivmod(s32 dividend, s32 divisor)
{
    s32 v5;
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v9;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 v15;
    s32 v;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 v19;
    s32 v20;
    s32 v21;
    s32 v22;
    s32 v23;
    s32 v24;
    s32 v25;
    s32 v26;
    s32 v27;
    s32 v30;
    s32 v31;
    s32 v32;
    s32 v33;
    s32 v34;
    s32 v35;
    s32 v36;
    s32 v37;
    s32 v38;
    s32 v39;
    s32 v40;
    s32 v41;
    s32 v42;
    s32 v43;
    s32 v44;
    s32 v45;
    s32 v46;
    s32 v47;
    s32 v48;
    s32 v49;
    s32 v50;
    s32 v51;
    s32 v52;
    s32 v53;
    s32 v54;
    s32 v55;
    s32 v56;
    s32 v57;
    s32 v58;
    s32 v59;
    s32 v60;
    s32 v61;
    s32 v62;
    s32 v2;
L0_0:;
    if ((dividend | divisor) < 0) goto L50;
    goto L2;
L50:;
    v = divisor & (s32)0x80000000;
    if (v < 0) goto L51_1;
    goto L52;
L51_1:;
    divisor = -divisor;
L52:;
    v2 = v ^ dividend >> 0x1F;
    if ((u32)dividend >> 0x1F != 0) goto L53_1;
    goto L54;
L53_1:;
    dividend = -dividend;
L54:;
    if ((u32)dividend >> 4 < (u32)divisor) goto L74;
L56:;
    if ((u32)dividend >> 8 < (u32)divisor) goto L68;
L58:;
    divisor <<= 6;
    v |= (s32)0xFC000000;
    if ((u32)dividend >> 8 < (u32)divisor) goto L68;
L5C:;
    divisor <<= 6;
    v |= 0x3F00000;
    if ((u32)dividend >> 8 < (u32)divisor) goto L68;
L60:;
    divisor <<= 6;
    v |= 0xFC000;
    if ((u32)dividend >> 8 >= (u32)divisor) goto L63_1;
    goto L65;
L63_1:;
    divisor <<= 6;
    v |= 0x3F00;
L65:;
    if (0 >= (u32)divisor) goto L85;
    goto L68;
L85:;
    if (v2 >> 0x1F < 0) goto L86_1;
    goto L87_850;
L86_1:;
    __aeabi_idiv0(0);
    return 0;
L87_850:;
    __aeabi_idiv0(0);
    return 0;
L68:;
    v5 = (u32)dividend >> 7;
    v6 = divisor;
    if ((u32)v5 >= (u32)v6) goto L69_1;
    goto L6A;
L69_1:;
    dividend = dividend - (divisor << 7);
L6A:;
    v7 = v * 2 + ((u32)v5 >= (u32)v6);
    v8 = (u32)dividend >> 6;
    v9 = divisor;
    if ((u32)v8 >= (u32)v9) goto L6C_1;
    goto L6D;
L6C_1:;
    dividend = dividend - (divisor << 6);
L6D:;
    v10 = v7 * 2 + ((u32)v8 >= (u32)v9);
    v11 = (u32)dividend >> 5;
    v12 = divisor;
    if ((u32)v11 >= (u32)v12) goto L6F_1;
    goto L70;
L6F_1:;
    dividend = dividend - (divisor << 5);
L70:;
    v13 = v10 * 2 + ((u32)v11 >= (u32)v12);
    v14 = (u32)dividend >> 4;
    v15 = divisor;
    if ((u32)v14 >= (u32)v15) goto L72_1;
    goto L73;
L72_1:;
    dividend = dividend - (divisor << 4);
L73:;
    v = v13 * 2 + ((u32)v14 >= (u32)v15);
L74:;
    v16 = (u32)dividend >> 3;
    v17 = divisor;
    if ((u32)v16 >= (u32)v17) goto L75_1;
    goto L76;
L75_1:;
    dividend = dividend - (divisor << 3);
L76:;
    v18 = v * 2 + ((u32)v16 >= (u32)v17);
    v19 = (u32)dividend >> 2;
    v20 = divisor;
    if ((u32)v19 >= (u32)v20) goto L78_1;
    goto L79;
L78_1:;
    dividend = dividend - (divisor << 2);
L79:;
    v = v18 * 2 + ((u32)v19 >= (u32)v20);
    if ((s32)((join(v18, 0) + join(v18, 0) + join(((u32)v19 >= (u32)v20), 0)) >> 32) != 0) goto L67_1;
    goto L7B;
L67_1:;
    divisor = (u32)divisor >> 6;
    goto L68;
L7B:;
    v21 = (u32)dividend >> 1;
    v22 = divisor;
    if ((u32)v21 >= (u32)v22) goto L7C_1;
    goto L7D;
L7C_1:;
    dividend = dividend - (divisor << 1);
L7D:;
    v23 = v * 2 + ((u32)v21 >= (u32)v22);
    v24 = dividend;
    v25 = divisor;
    if ((u32)v24 < (u32)v25) goto L7F_1;
    goto L80;
L7F_1:;
L80:;
    v26 = v23 * 2 + ((u32)v24 >= (u32)v25);
    v27 = (u32)v2 >> 0x1E & 1;
    if (v2 >> 0x1F < 0) goto L82_1;
    goto L83;
L82_1:;
    v26 = -v26;
L83:;
    if (v27 != 0) goto L83_1;
    goto L84;
L83_1:;
L84:;
    return v26;
L2:;
    if ((u32)dividend >> 1 < (u32)divisor) goto L49;
    goto L4;
L49:;
    if ((u32)dividend < (u32)divisor) goto L4D;
    goto L4B;
L4D:;
    return 0;
L4B:;
    return 1;
L4:;
    s32 v28 = 0;
    if ((u32)dividend >> 4 < (u32)divisor) goto L3C;
L7:;
    if ((u32)dividend >> 8 < (u32)divisor) goto L30;
L9:;
    if ((u32)dividend >> 0xC < (u32)divisor) goto L23;
LB:;
    if ((u32)dividend >> 16 < (u32)divisor) goto L17;
LD:;
    divisor <<= 8;
    v28 |= (s32)0xFF000000;
    if ((u32)dividend >> 16 >= (u32)divisor) goto L10_1;
    goto L12;
L10_1:;
    v28 |= 0xFF0000;
    divisor <<= 8;
L12:;
    if ((u32)dividend >> 0xC < (u32)divisor) goto L23;
L14:;
    if (0 >= (u32)divisor) goto L87;
    goto L17;
L87:;
    __aeabi_idiv0(0);
    return 0;
L17:;
    v30 = (u32)dividend >> 0xF;
    v31 = divisor;
    if ((u32)v30 >= (u32)v31) goto L18_1;
    goto L19;
L18_1:;
    dividend = dividend - (divisor << 0xF);
L19:;
    v32 = v28 * 2 + ((u32)v30 >= (u32)v31);
    v33 = (u32)dividend >> 0xE;
    v34 = divisor;
    if ((u32)v33 >= (u32)v34) goto L1B_1;
    goto L1C;
L1B_1:;
    dividend = dividend - (divisor << 0xE);
L1C:;
    v35 = v32 * 2 + ((u32)v33 >= (u32)v34);
    v36 = (u32)dividend >> 0xD;
    v37 = divisor;
    if ((u32)v36 >= (u32)v37) goto L1E_1;
    goto L1F;
L1E_1:;
    dividend = dividend - (divisor << 0xD);
L1F:;
    v38 = v35 * 2 + ((u32)v36 >= (u32)v37);
    v39 = (u32)dividend >> 0xC;
    v40 = divisor;
    if ((u32)v39 >= (u32)v40) goto L21_1;
    goto L22;
L21_1:;
    dividend = dividend - (divisor << 0xC);
L22:;
    v28 = v38 * 2 + ((u32)v39 >= (u32)v40);
L23:;
    v41 = (u32)dividend >> 0xB;
    v42 = divisor;
    if ((u32)v41 >= (u32)v42) goto L24_1;
    goto L25;
L24_1:;
    dividend = dividend - (divisor << 0xB);
L25:;
    v43 = v28 * 2 + ((u32)v41 >= (u32)v42);
    v44 = (u32)dividend >> 0xA;
    v45 = divisor;
    if ((u32)v44 >= (u32)v45) goto L27_1;
    goto L28;
L27_1:;
    dividend = dividend - (divisor << 0xA);
L28:;
    v46 = v43 * 2 + ((u32)v44 >= (u32)v45);
    v47 = (u32)dividend >> 9;
    v48 = divisor;
    if ((u32)v47 >= (u32)v48) goto L2A_1;
    goto L2B;
L2A_1:;
    dividend = dividend - (divisor << 9);
L2B:;
    v49 = v46 * 2 + ((u32)v47 >= (u32)v48);
    v50 = (u32)dividend >> 8;
    v51 = divisor;
    if ((u32)v50 >= (u32)v51) goto L2D_1;
    goto L2E;
L2D_1:;
    dividend = dividend - (divisor << 8);
L2E:;
    v28 = v49 * 2 + ((u32)v50 >= (u32)v51);
    if ((s32)((join(v49, 0) + join(v49, 0) + join(((u32)v50 >= (u32)v51), 0)) >> 32) != 0) goto L16_1;
    goto L30;
L16_1:;
    divisor = (u32)divisor >> 8;
    goto L17;
L30:;
    v52 = (u32)dividend >> 7;
    v53 = divisor;
    if ((u32)v52 >= (u32)v53) goto L31_1;
    goto L32;
L31_1:;
    dividend = dividend - (divisor << 7);
L32:;
    v54 = v28 * 2 + ((u32)v52 >= (u32)v53);
    v55 = (u32)dividend >> 6;
    v56 = divisor;
    if ((u32)v55 >= (u32)v56) goto L34_1;
    goto L35;
L34_1:;
    dividend = dividend - (divisor << 6);
L35:;
    v57 = v54 * 2 + ((u32)v55 >= (u32)v56);
    v58 = (u32)dividend >> 5;
    v59 = divisor;
    if ((u32)v58 >= (u32)v59) goto L37_1;
    goto L38;
L37_1:;
    dividend = dividend - (divisor << 5);
L38:;
    v60 = v57 * 2 + ((u32)v58 >= (u32)v59);
    v61 = (u32)dividend >> 4;
    v62 = divisor;
    if ((u32)v61 >= (u32)v62) goto L3A_1;
    goto L3B;
L3A_1:;
    dividend = dividend - (divisor << 4);
L3B:;
    v28 = v60 * 2 + ((u32)v61 >= (u32)v62);
L3C:;
    s32 v63 = (u32)dividend >> 3;
    s32 v64 = divisor;
    if ((u32)v63 >= (u32)v64) goto L3D_1;
    goto L3E;
L3D_1:;
    dividend = dividend - (divisor << 3);
L3E:;
    s32 v65 = v28 * 2 + ((u32)v63 >= (u32)v64);
    s32 v66 = (u32)dividend >> 2;
    s32 v67 = divisor;
    if ((u32)v66 >= (u32)v67) goto L40_1;
    goto L41;
L40_1:;
    dividend = dividend - (divisor << 2);
L41:;
    s32 v68 = v65 * 2 + ((u32)v66 >= (u32)v67);
    s32 v69 = (u32)dividend >> 1;
    s32 v70 = divisor;
    if ((u32)v69 >= (u32)v70) goto L43_1;
    goto L44;
L43_1:;
    dividend = dividend - (divisor << 1);
L44:;
    s32 v71 = v68 * 2 + ((u32)v69 >= (u32)v70);
    s32 v72 = dividend;
    s32 v73 = divisor;
    if ((u32)v72 < (u32)v73) goto L46_1;
    goto L47;
L46_1:;
L47:;
    return v71 * 2 + ((u32)v72 >= (u32)v73);
}

// Also gives the remainder, in the second register.
// The compiler calls it for a quotient and a remainder at once: the quotient is the low word, the remainder the high one.
u64 divide(u32 dividend, u32 divisor)
{
    if (divisor == 0) return (u64)dividend << 32 | (u32)__aeabi_idiv0(0);
    u32 quotient = 0;
    for (s32 bit = 31; bit >= 0; --bit) {
        if (dividend >> bit >= divisor) {
            dividend -= divisor << bit;
            quotient |= 1 << bit;
        }
    }
    return (u64)dividend << 32 | quotient;
}

s32 nn::fs::getPriority(s32* session, s32* priority)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x8630000;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) {
        *priority = field<s32>(tls(), 0x88);
        v = field<s32>(tls(), 0x84);
    }
    return v;
}

// The destructor of all of nn::fnd's heaps: takes the heap out of its parent and lets its children go.
// The destructor of nn::fnd::HeapBase, which every heap ends with. Neither a parent nor children may be left.
nn::fnd::UnitHeap* destroyHeapBase(nn::fnd::UnitHeap* heap)
{
    field<const void*>(heap, 0) = data_006EFD10;
    if (heap->mParent != NULL) nndbgPanic();
    if (heap->mChildren != NULL) nndbgPanic();

    while (heap->mChildren != NULL) {
        nn::fnd::IntrusiveLinkedListNode* child = heap->mChildren;
        heap->mChildren = child->mNext;
        child->mNext = NULL;
        child->mPrev = NULL;
    }
    return heap;
}

void func_00110494(void* to, u32 size, s32 value)
{
    s32* word = (s32*)to;
    for (; size >= 4; size -= 4) *word++ = value;
    u8* end = (u8*)word;
    if ((size & 2) != 0) {
        *(u16*)end = value;
        end += 2;
    }
    if ((size & 1) != 0) *end = value;
}
