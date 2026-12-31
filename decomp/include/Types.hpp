// The basic types and what the game's compiler had built in.
#pragma once

typedef signed char s8;
typedef unsigned char u8;
typedef short s16;
typedef unsigned short u16;
typedef int s32;
typedef unsigned int u32;
typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef wchar_t char16; // of two bytes: -fshort-wchar
typedef __SIZE_TYPE__ size_t;

#ifndef NULL
#define NULL 0
#endif

#define CHECK_SIZEOF(type, size) typedef char type##_has_the_right_size[sizeof(type) == (size) ? 1 : -1]

// A constructor's argument that is made only to be handed to the parent's constructor.
template <class T>
inline T* handedUp(const T& made)
{
    return const_cast<T*>(&made);
}
