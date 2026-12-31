#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace sead { class Matrix33f; }

void makeRotationY(sead::Matrix33f* out, s32 angleY); // 004D8A88
void makeMatrixY(sead::Matrix34f* matrix, s32 angleY, sead::Vector3f* position); // 004D8AEC
