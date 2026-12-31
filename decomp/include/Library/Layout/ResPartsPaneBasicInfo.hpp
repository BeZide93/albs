#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class ResPartsPaneBasicInfo; } }

// What a layout sets differently for a pane of a part it uses.
// 0x34 bytes, as far as is known
class nw::lyt::ResPartsPaneBasicInfo
{
public:
    char mUserData[8]; // 0
    sead::Vector3f mTranslate; // 8
    sead::Vector3f mRotate; // 14
    sead::Vector2f mScale; // 20
    sead::Vector2f mSize; // 28
    u8 mAlpha; // 30
    u8 unk31[0x3];
};
