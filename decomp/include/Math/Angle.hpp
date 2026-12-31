// Angles are whole numbers: the full circle is 2 to the 32nd.
#pragma once

#include "Types.hpp"

inline s32 degToAngle(f32 degrees) { return (s32)(s64)(degrees * 11930465.0f); }

inline s32 radToAngle(f32 radians) { return (s32)(s64)(radians * 683565248.0f); }
