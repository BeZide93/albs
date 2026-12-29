#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void getDirectionVector4(s32 direction, sead::Vector3f* out); // 00436700
void getDirectionVector(s32 direction, sead::Vector3f* out); // 0043672C
s32 getActorExtraNameIndex(const sead::SafeString& name); // 00436758
