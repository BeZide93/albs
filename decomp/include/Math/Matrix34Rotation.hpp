#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace sead { class Matrix33f; }

void multiplyRotation(sead::Matrix34f* out, sead::Matrix34f* matrix, sead::Matrix33f* rotation); // 00492078
void makeMatrixXYZ(sead::Matrix34f* out, s32* angles, sead::Vector3f* position); // 0049216C
