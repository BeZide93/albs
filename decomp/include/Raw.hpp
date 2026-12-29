// What a source leans on until everything it touches has a type: memory by offset, calls by number, the bits of a float;
// and the processor's instructions that C++ has no words for.
#pragma once

#include <stdarg.h>

#include "Types.hpp"

extern "C" {
void* memcpy(void* to, const void* from, size_t size);
void* memset(void* to, int value, size_t size);
void __aeabi_memset(void* to, size_t size, int value);
void __aeabi_memclr(void* to, size_t size);

// What the compiler calls for an array of objects: a constructor or destructor for each.
void* __aeabi_vec_ctor_nocookie_nodtor(void* array, const void* constructor, s32 size, s32 count);
void __aeabi_vec_dtor(void* array, const void* destructor, s32 size, s32 count);
}

template <class T>
inline T& field(const void* object, s32 offset)
{
    return *(T*)((u8*)object + offset);
}

template <class T>
inline T& field(s32 address, s32 offset)
{
    return *(T*)(address + offset);
}

template <s32 N>
inline void copy(void* to, const void* from)
{
    struct Words {
        u32 word[N];
    };
    *(Words*)to = *(const Words*)from;
}

inline s32 bits(f32 value)
{
    union {
        f32 f;
        s32 i;
    } u;
    u.f = value;
    return u.i;
}

inline f32 flt(s32 value)
{
    union {
        s32 i;
        f32 f;
    } u;
    u.i = value;
    return u.f;
}

// The arguments that a function of any number of them finds at a place.
inline va_list args_at(const void* place)
{
    return *(va_list*)&place;
}

inline va_list args_at(s32 place)
{
    return args_at((const void*)place);
}

// A virtual function by its offset in the table, a member function by a pointer to it: until the class is known.
template <class R>
inline R vcall(const void* object, s32 offset)
{
    return ((R (*)(const void*))(*(void***)object)[offset / 4])(object);
}

template <class R>
inline R vcall(s32 object, s32 offset)
{
    return vcall<R>((const void*)object, offset);
}

template <class R, class A0>
inline R vcall(const void* object, s32 offset, A0 a0)
{
    return ((R (*)(const void*, A0))(*(void***)object)[offset / 4])(object, a0);
}

template <class R, class A0>
inline R vcall(s32 object, s32 offset, A0 a0)
{
    return vcall<R>((const void*)object, offset, a0);
}

template <class R, class A0, class A1>
inline R vcall(const void* object, s32 offset, A0 a0, A1 a1)
{
    return ((R (*)(const void*, A0, A1))(*(void***)object)[offset / 4])(object, a0, a1);
}

template <class R, class A0, class A1>
inline R vcall(s32 object, s32 offset, A0 a0, A1 a1)
{
    return vcall<R>((const void*)object, offset, a0, a1);
}

template <class R, class A0, class A1, class A2>
inline R vcall(const void* object, s32 offset, A0 a0, A1 a1, A2 a2)
{
    return ((R (*)(const void*, A0, A1, A2))(*(void***)object)[offset / 4])(object, a0, a1, a2);
}

template <class R, class A0, class A1, class A2>
inline R vcall(s32 object, s32 offset, A0 a0, A1 a1, A2 a2)
{
    return vcall<R>((const void*)object, offset, a0, a1, a2);
}

template <class R, class A0, class A1, class A2, class A3>
inline R vcall(const void* object, s32 offset, A0 a0, A1 a1, A2 a2, A3 a3)
{
    return ((R (*)(const void*, A0, A1, A2, A3))(*(void***)object)[offset / 4])(object, a0, a1, a2, a3);
}

template <class R, class A0, class A1, class A2, class A3>
inline R vcall(s32 object, s32 offset, A0 a0, A1 a1, A2 a2, A3 a3)
{
    return vcall<R>((const void*)object, offset, a0, a1, a2, a3);
}

template <class R, class A0, class A1, class A2, class A3, class A4>
inline R vcall(const void* object, s32 offset, A0 a0, A1 a1, A2 a2, A3 a3, A4 a4)
{
    return ((R (*)(const void*, A0, A1, A2, A3, A4))(*(void***)object)[offset / 4])(object, a0, a1, a2, a3, a4);
}

template <class R, class A0, class A1, class A2, class A3, class A4>
inline R vcall(s32 object, s32 offset, A0 a0, A1 a1, A2 a2, A3 a3, A4 a4)
{
    return vcall<R>((const void*)object, offset, a0, a1, a2, a3, a4);
}

template <class R, class A0, class A1, class A2, class A3, class A4, class A5>
inline R vcall(const void* object, s32 offset, A0 a0, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5)
{
    return ((R (*)(const void*, A0, A1, A2, A3, A4, A5))(*(void***)object)[offset / 4])(object, a0, a1, a2, a3, a4, a5);
}

template <class R, class A0, class A1, class A2, class A3, class A4, class A5>
inline R vcall(s32 object, s32 offset, A0 a0, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5)
{
    return vcall<R>((const void*)object, offset, a0, a1, a2, a3, a4, a5);
}

template <class R, class A0, class A1, class A2, class A3, class A4, class A5, class A6>
inline R vcall(const void* object, s32 offset, A0 a0, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6)
{
    return ((R (*)(const void*, A0, A1, A2, A3, A4, A5, A6))(*(void***)object)[offset / 4])(object, a0, a1, a2, a3, a4, a5, a6);
}

template <class R, class A0, class A1, class A2, class A3, class A4, class A5, class A6>
inline R vcall(s32 object, s32 offset, A0 a0, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6)
{
    return vcall<R>((const void*)object, offset, a0, a1, a2, a3, a4, a5, a6);
}

template <class R, class A0, class A1, class A2, class A3, class A4, class A5, class A6, class A7>
inline R vcall(const void* object, s32 offset, A0 a0, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6, A7 a7)
{
    return ((R (*)(const void*, A0, A1, A2, A3, A4, A5, A6, A7))(*(void***)object)[offset / 4])(object, a0, a1, a2, a3, a4, a5, a6, a7);
}

template <class R, class A0, class A1, class A2, class A3, class A4, class A5, class A6, class A7>
inline R vcall(s32 object, s32 offset, A0 a0, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6, A7 a7)
{
    return vcall<R>((const void*)object, offset, a0, a1, a2, a3, a4, a5, a6, a7);
}

template <class R, class A0, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8>
inline R vcall(const void* object, s32 offset, A0 a0, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6, A7 a7, A8 a8)
{
    return ((R (*)(const void*, A0, A1, A2, A3, A4, A5, A6, A7, A8))(*(void***)object)[offset / 4])(object, a0, a1, a2, a3, a4, a5, a6, a7, a8);
}

template <class R, class A0, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8>
inline R vcall(s32 object, s32 offset, A0 a0, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6, A7 a7, A8 a8)
{
    return vcall<R>((const void*)object, offset, a0, a1, a2, a3, a4, a5, a6, a7, a8);
}

template <class R, class A0, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8, class A9>
inline R vcall(const void* object, s32 offset, A0 a0, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6, A7 a7, A8 a8, A9 a9)
{
    return ((R (*)(const void*, A0, A1, A2, A3, A4, A5, A6, A7, A8, A9))(*(void***)object)[offset / 4])(object, a0, a1, a2, a3, a4, a5, a6, a7, a8, a9);
}

template <class R, class A0, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8, class A9>
inline R vcall(s32 object, s32 offset, A0 a0, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6, A7 a7, A8 a8, A9 a9)
{
    return vcall<R>((const void*)object, offset, a0, a1, a2, a3, a4, a5, a6, a7, a8, a9);
}

template <class R, class A0, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8, class A9, class A10>
inline R vcall(const void* object, s32 offset, A0 a0, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6, A7 a7, A8 a8, A9 a9, A10 a10)
{
    return ((R (*)(const void*, A0, A1, A2, A3, A4, A5, A6, A7, A8, A9, A10))(*(void***)object)[offset / 4])(object, a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
}

template <class R, class A0, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8, class A9, class A10>
inline R vcall(s32 object, s32 offset, A0 a0, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6, A7 a7, A8 a8, A9 a9, A10 a10)
{
    return vcall<R>((const void*)object, offset, a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10);
}

template <class R, class A0, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8, class A9, class A10, class A11>
inline R vcall(const void* object, s32 offset, A0 a0, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6, A7 a7, A8 a8, A9 a9, A10 a10, A11 a11)
{
    return ((R (*)(const void*, A0, A1, A2, A3, A4, A5, A6, A7, A8, A9, A10, A11))(*(void***)object)[offset / 4])(object, a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
}

template <class R, class A0, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8, class A9, class A10, class A11>
inline R vcall(s32 object, s32 offset, A0 a0, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6, A7 a7, A8 a8, A9 a9, A10 a10, A11 a11)
{
    return vcall<R>((const void*)object, offset, a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11);
}

struct AnyClass {
};

template <class R>
inline R pcall(const void* object, const void* member)
{
    return (((AnyClass*)object)->**(R (AnyClass::**)())member)();
}

template <class R>
inline R pcall(s32 object, const void* member)
{
    return pcall<R>((const void*)object, member);
}

template <class R, class A0>
inline R pcall(const void* object, const void* member, A0 a0)
{
    return (((AnyClass*)object)->**(R (AnyClass::**)(A0))member)(a0);
}

template <class R, class A0>
inline R pcall(s32 object, const void* member, A0 a0)
{
    return pcall<R>((const void*)object, member, a0);
}

template <class R, class A0, class A1>
inline R pcall(const void* object, const void* member, A0 a0, A1 a1)
{
    return (((AnyClass*)object)->**(R (AnyClass::**)(A0, A1))member)(a0, a1);
}

template <class R, class A0, class A1>
inline R pcall(s32 object, const void* member, A0 a0, A1 a1)
{
    return pcall<R>((const void*)object, member, a0, a1);
}

template <class R, class A0, class A1, class A2>
inline R pcall(const void* object, const void* member, A0 a0, A1 a1, A2 a2)
{
    return (((AnyClass*)object)->**(R (AnyClass::**)(A0, A1, A2))member)(a0, a1, a2);
}

template <class R, class A0, class A1, class A2>
inline R pcall(s32 object, const void* member, A0 a0, A1 a1, A2 a2)
{
    return pcall<R>((const void*)object, member, a0, a1, a2);
}

template <class R, class A0, class A1, class A2, class A3>
inline R pcall(const void* object, const void* member, A0 a0, A1 a1, A2 a2, A3 a3)
{
    return (((AnyClass*)object)->**(R (AnyClass::**)(A0, A1, A2, A3))member)(a0, a1, a2, a3);
}

template <class R, class A0, class A1, class A2, class A3>
inline R pcall(s32 object, const void* member, A0 a0, A1 a1, A2 a2, A3 a3)
{
    return pcall<R>((const void*)object, member, a0, a1, a2, a3);
}

struct F2 { f32 v[2]; }; struct F3 { f32 v[3]; }; struct F4 { f32 v[4]; };
inline F2 pack(f32 a, f32 b) { F2 r; r.v[0] = a; r.v[1] = b; return r; }
inline F3 pack(f32 a, f32 b, f32 c) { F3 r; r.v[0] = a; r.v[1] = b; r.v[2] = c; return r; }
inline F4 pack(f32 a, f32 b, f32 c, f32 d) { F4 r; r.v[0] = a; r.v[1] = b; r.v[2] = c; r.v[3] = d; return r; }
inline s64 join(s32 lo, s32 hi) { return (s64)((u64)(u32)hi << 32 | (u32)lo); }
inline s32 dlo(f64 d) { return (s32)__builtin_bit_cast(s64, d); }
inline s32 dhi(f64 d) { return (s32)(__builtin_bit_cast(s64, d) >> 32); }
inline f64 mkd(s32 lo, s32 hi) { return __builtin_bit_cast(f64, join(lo, hi)); }
inline s32 lsl(s32 a, s32 n) { n &= 255; return n > 31 ? 0 : a << n; }

// Arrays of the game look at the index: what lies outside gives the first element.
inline s32 safeIndex(s32 i, s32 n) { return (u32)i < (u32)n ? i : 0; }

inline s32 lsr(s32 a, s32 n) { n &= 255; return n > 31 ? 0 : (s32)((u32)a >> n); }
inline s32 asr(s32 a, s32 n) { n &= 255; return a >> (n > 31 ? 31 : n); }
inline s32 ror(s32 a, s32 n) { n &= 31; return n ? (s32)((u32)a >> n | (u32)a << (32 - n)) : a; }
inline s32 clz(s32 v) { return v ? __builtin_clz(v) : 32; }
inline s32 rev(s32 v) { return (s32)__builtin_bswap32(v); }
inline s32 rev16(s32 v) { return (s32)(((u32)v & 0xFF00FF) << 8 | ((u32)v >> 8 & 0xFF00FF)); }
inline s32 revsh(s32 v) { return (s16)__builtin_bswap16((u16)v); }
inline s32 toInt(f32 f) { s32 v; asm("vcvt.s32.f32 %1, %1\n\tvmov %0, %1" : "=r"(v), "+t"(f)); return v; }
inline s32 toUInt(f32 f) { s32 v; asm("vcvt.u32.f32 %1, %1\n\tvmov %0, %1" : "=r"(v), "+t"(f)); return v; }
extern "C" s64 __aeabi_f2lz(s32), __aeabi_f2ulz(s32); extern "C" s32 __aeabi_l2f(s64), __aeabi_ul2f(s64);
template <int N> inline s32 ssat(s32 v) { s32 r; asm("ssat %0, %2, %1" : "=r"(r) : "r"(v), "I"(N)); return r; }
template <int N> inline s32 usat(s32 v) { s32 r; asm("usat %0, %2, %1" : "=r"(r) : "r"(v), "I"(N)); return r; }
template <int N> inline s32 ssat16(s32 v) { s32 r; asm("ssat16 %0, %2, %1" : "=r"(r) : "r"(v), "I"(N)); return r; }
template <int N> inline s32 usat16(s32 v) { s32 r; asm("usat16 %0, %2, %1" : "=r"(r) : "r"(v), "I"(N)); return r; }
#define TWO(name) inline s32 name(s32 a, s32 b) { s32 r; asm volatile(#name " %0, %1, %2" : "=r"(r) : "r"(a), "r"(b) : "cc"); return r; }
TWO(sadd16) TWO(ssub16) TWO(sasx) TWO(ssax) TWO(sadd8) TWO(ssub8) TWO(qadd16) TWO(qsub16) TWO(qadd8) TWO(qsub8) TWO(shadd16) TWO(shsub16) TWO(shadd8) TWO(shsub8)
TWO(uadd16) TWO(usub16) TWO(uasx) TWO(usax) TWO(uadd8) TWO(usub8) TWO(uqadd16) TWO(uqsub16) TWO(uqadd8) TWO(uqsub8) TWO(uhadd16) TWO(uhsub16) TWO(uhadd8) TWO(uhsub8)
TWO(sel) TWO(usad8) TWO(qadd) TWO(qsub) TWO(qdadd) TWO(qdsub)
inline s32 add16(s32 a, s32 b) { return (a + b & 0xFFFF) | (s32)((((u32)a >> 16) + ((u32)b >> 16)) << 16); }
inline s32 uxtb16(s32 a) { return a & 0xFF00FF; }
inline s32 sxtb16(s32 a) { return ((s8)a & 0xFFFF) | (s32)((u32)(s32)(s8)(a >> 16) << 16); }
inline s32 ldrex(s32 p) { s32 r; asm volatile("ldrex %0, [%1]" : "=r"(r) : "r"(p) : "memory"); return r; }
inline s32 ldrexb(s32 p) { s32 r; asm volatile("ldrexb %0, [%1]" : "=r"(r) : "r"(p) : "memory"); return r; }
inline s32 ldrexh(s32 p) { s32 r; asm volatile("ldrexh %0, [%1]" : "=r"(r) : "r"(p) : "memory"); return r; }
inline s32 strex(s32 v, s32 p) { s32 r; asm volatile("strex %0, %1, [%2]" : "=&r"(r) : "r"(v), "r"(p) : "memory"); return r; }
inline s32 strexb(s32 v, s32 p) { s32 r; asm volatile("strexb %0, %1, [%2]" : "=&r"(r) : "r"(v), "r"(p) : "memory"); return r; }
inline s32 strexh(s32 v, s32 p) { s32 r; asm volatile("strexh %0, %1, [%2]" : "=&r"(r) : "r"(v), "r"(p) : "memory"); return r; }
inline void clrex() { asm volatile("clrex" : : : "memory"); }
template <int N, int Used> inline s32 svc(s32& second, s32 a = 0, s32 b = 0, s32 c = 0, s32 d = 0, s32 e = 0, s32 f = 0)
{
    s32 given[] = { a, b, c, d, e, f }; int n = 0;
    register s32 r0 asm("r0"); register s32 r1 asm("r1"); register s32 r2 asm("r2"); register s32 r3 asm("r3"); register s32 r4 asm("r4"); register s32 r5 asm("r5");
    if (Used & 1) r0 = given[n++]; if (Used & 2) r1 = given[n++]; if (Used & 4) r2 = given[n++];
    if (Used & 8) r3 = given[n++]; if (Used & 16) r4 = given[n++]; if (Used & 32) r5 = given[n++];
    if (Used & 16) asm volatile("svc %c6" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3), "+r"(r4), "+r"(r5) : "i"(N) : "memory", "cc", "r12", "lr");
    else asm volatile("svc %c4" : "+r"(r0), "+r"(r1), "+r"(r2), "+r"(r3) : "i"(N) : "memory", "cc", "r12", "lr");
    second = r1; return r0;
}
inline s32 tls() { s32 r; asm("mrc p15, 0, %0, c13, c0, 3" : "=r"(r)); return r; }
template <int N, int M, int O, int P> inline s32 cp15() { s32 v; asm volatile("mrc p15, %c2, %0, c%c1, c%c3, %c4" : "=r"(v) : "i"(N), "i"(O), "i"(M), "i"(P)); return v; }
template <int N, int M, int O, int P> inline void set_cp15(s32 v) { asm volatile("mcr p15, %c2, %0, c%c1, c%c3, %c4" : : "r"(v), "i"(N), "i"(O), "i"(M), "i"(P) : "memory"); }
inline s32 fpscr() { s32 v; asm volatile("vmrs %0, fpscr" : "=r"(v)); return v; }
inline void set_fpscr(s32 v) { asm volatile("vmsr fpscr, %0" : : "r"(v)); }
inline s32 cpsr() { s32 v; asm volatile("mrs %0, cpsr" : "=r"(v)); return v; }
