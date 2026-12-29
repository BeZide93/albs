#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace sead { class Matrix33f; }

void makeRotationZXY(sead::Matrix33f* out, s32 angleX, s32 angleY, s32 angleZ); // 00491338
void makeMatrix(sead::Matrix33f* out, sead::Quatf* quat); // 00491404
void makeQuat(sead::Quatf* out, sead::Matrix33f* matrix); // 004914B4
void makeRotationXYZ(sead::Matrix33f* out, s32 angleX, s32 angleY, s32 angleZ); // 00491624
