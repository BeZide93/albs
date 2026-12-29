#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class ResPane; } }

// 0x54 bytes, as far as is known
class nw::lyt::ResPane
{
public:
    u32 mSignature; // 0
    u32 mSize; // 4
    u8 mFlags; // 8
    u8 mBasePosition; // 9
    u8 mAlpha; // A
    u8 mPartsFlags; // B
    char mName[24]; // C
    char mUserData[8]; // 24
    sead::Vector3f mTranslate; // 2C
    sead::Vector3f mRotate; // 38
    sead::Vector2f mScale; // 44
    sead::Vector2f mPaneSize; // 4C
};
