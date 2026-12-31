#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class PlayerAnimInfo;

// 0x4 bytes, as far as is known
struct S_0028D580_18
{
    u8 unk0[0x4];
};

extern sead::SafeString sPlayerRootJointName;
extern sead::SafeString sPlayerCenterJointName;
extern sead::SafeString sPlayerChestJointName;
extern sead::SafeString sPlayerHeadJointName;
extern sead::SafeString sPlayerNeckJointName;
extern sead::SafeString sPlayerLeftHandJointName;
extern sead::SafeString sPlayerRightHandJointName;
extern sead::SafeString sPlayerLeftShoulderJointName;
extern sead::SafeString sPlayerLeftLegJointName;
extern sead::SafeString sPlayerRightLegJointName;
extern s32 sPlayerTextureWidth;
extern s32 sPlayerTextureHeight;
extern sead::SafeString sPlayerUpperBodyJointName;
extern sead::SafeString sPlayerLowerBodyJointName;
extern PlayerAnimInfo sPlayerAnimInfos[176];
extern sead::Vector3f sPlayerTextureCenter;
