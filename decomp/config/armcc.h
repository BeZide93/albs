// What the matched sources take from the game's compiler (armcc 4.1), for clang. Included before each of them.
#pragma once
#ifdef __cplusplus
#define ARMCC_FN extern "C" inline __attribute__((always_inline))
#else
#define ARMCC_FN static inline __attribute__((always_inline))
#endif
#define __forceinline inline __attribute__((always_inline))
#define __weak __attribute__((weak))
#define __packed __attribute__((packed))
#define __softfp __attribute__((pcs("aapcs")))
// A system call: the section's name tells the checker and the port which one.
#define __svc(n) __attribute__((section(".svc." #n)))
#define __schedule_barrier() __asm__ volatile("" ::: "memory")
#define __memory_changed() __asm__ volatile("" ::: "memory")
#define __sqrtf(x) __builtin_sqrtf(x)
#define __fabsf(x) __builtin_fabsf(x)
#define __clz(x) ((x) ? __builtin_clz(x) : 32)
#define __ldrex(p) __builtin_arm_ldrex(p)
#define __strex(v, p) __builtin_arm_strex(v, p)
#define __clrex() __builtin_arm_clrex()
ARMCC_FN unsigned __current_pc(void) { unsigned r; __asm__("mov %0, pc" : "=r"(r)); return r; }
ARMCC_FN unsigned __uqsub8(unsigned a, unsigned b) { unsigned r; __asm__("uqsub8 %0, %1, %2" : "=r"(r) : "r"(a), "r"(b)); return r; }
ARMCC_FN unsigned armcc_tls(void) { unsigned r; __asm__("mrc p15, 0, %0, c13, c0, 3" : "=r"(r)); return r; }
