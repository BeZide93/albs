#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace sead { class Matrix33f; }

void sinCos(f32* sin, f32* cos, s32 angle); // 00115154
f32 tanOf(s32 angle); // 00115194
void copyMatrix(sead::Matrix33f* out, sead::Matrix33f* in); // 001151CC
void copyRotation(sead::Matrix33f* out, sead::Matrix34f* in); // 001151D8
