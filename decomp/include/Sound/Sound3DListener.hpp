#pragma once

#include "Library/Util/LinkListNode.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class Sound3DListener; } }

// 0x6c bytes, as far as is known
class nw::snd::Sound3DListener
{
public:
    Sound3DListener(); // 0010C5EC
    void reset(); // 00409200
    void setMatrix(sead::Matrix34f* matrix); // 00409258

    sead::Matrix34f mMatrix; // 0
    sead::Vector3f mPosition; // 30
    sead::Vector3f mVelocity; // 3C
    f32 mInteriorSize; // 48
    f32 mMaxVolumeDistance; // 4C
    f32 mUnitDistance; // 50
    u32 mUserParam; // 54
    f32 mUnitBiquadFilterValue; // 58
    f32 mMaxBiquadFilterValue; // 5C
    bool mIsReset; // 60
    u8 unk61[0x3];
    nw::ut::internal::LinkListNode mListNode; // 64
};
