#include "Library/Empty.hpp"

#include "Raw.hpp"
#include "Types.hpp"

// For numbers that don't fit: the smallest or the largest one that does.
u64 saturateToU64(s32 raw)
{
    s32 v = ~(raw >> 0x1F);
    return join(v, v);
}
