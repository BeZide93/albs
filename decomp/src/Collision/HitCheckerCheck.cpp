#include "Collision/HitCheckerCheck.hpp"

#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/HitChecker.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern s32 data_0070A59C;
extern sead::Vector3f* data_007368D4;
extern sead::Vector3f* data_007368D8;
extern sead::Vector3f* data_007368DC;
extern u8 data_007368E0[];
extern u8 data_00736910[];

void HitChecker::setPosition(sead::Vector3f* position, sead::Vector3f* scale)
{
    sead::Vector3f center;
    sead::Vector3f size;
    sead::Vector3f centerSum;
    f32 x;
    if (mShape) {
        if ((data_0070A59C & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070A59C) != 0) {
            s32 x5 = bits(sead::Vector3f::ones.x);
            sead::Vector3f* vector3f = data_007A9258;
            data_007368DC = data_007A925C;
            data_007368D4 = (sead::Vector3f*)x5;
            data_007368D8 = vector3f;
            nn::math::MTX34Copy((sead::Matrix34f*)data_007368E0, &sIdentityMatrix);
            nn::math::MTX34Copy((sead::Matrix34f*)data_00736910, &sIdentityMatrix);
        }
        centerSum.setAdd(*position, mOffset);
        center = centerSum;
        f32 x18 = mSize.x * scale->x;
        f32 x19 = mSize.y * scale->y;
        size.z = mSize.z * scale->z;
        size.x = x18;
        size.y = x19;
        mShape->setTransform(&size, (sead::Matrix34f*)data_007368E0, &center);
    }
}

bool HitChecker::check()
{
    s32 isHit;
    HitInfo* hitInfo = mHitInfo;
    if (hitInfo) {
        hitInfo->clear();
        mActor->checkHitInRoom(mShape, mDelegate, mLayerMask, NULL, mHitAttr);
        if (mHitInfo->mKindMask != 0) {
            isHit = 1;
            return isHit;
        }
    }
    isHit = 0;
    return isHit;
}
