#pragma once

#include "Math/Vector.hpp"

void makeWorldBillboard(sead::Matrix34f* out, sead::Matrix34f* view, sead::Matrix34f* world); // 003FBC88
void makeYAxialBillboard(sead::Matrix34f* out, sead::Matrix34f* view, sead::Matrix34f* world); // 003FBD28
bool normalizeVector(sead::Vector3f* out, sead::Vector3f* v); // 003FBE8C
