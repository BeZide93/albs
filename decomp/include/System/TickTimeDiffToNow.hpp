#pragma once

#include "Types.hpp"

namespace sead { class TickSpan; }
namespace sead { class TickTime; }

// 0x8 bytes, as far as is known
class sead::TickSpan
{
public:
    s64 mSpan; // 0
};

void getTimeSince(sead::TickSpan* outSpan, sead::TickTime* start); // 005808BC
