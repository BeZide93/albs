#include "Library/NngxRequestsSize.hpp"

#include "Types.hpp"

// How many bytes a number of requests takes.
s32 nngx::getRequestsSize(s32 num)
{
    return num * 7 << 2;
}
