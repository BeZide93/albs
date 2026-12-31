#include "Collision/GroundContact.hpp"

#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerApple.hpp"
#include "Collision/Material.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void GroundContact::add(ContactInfo* contact, bool isFromWall)
{
    f32 z;
    u8 flags;
    f32 y;
    f32 z2;
    if (!isFromWall) {
        f32 depth = contact->mDepth;
        if (!(depth < mDepth)) {
            mDepth = depth;
            f32 x = contact->mNormal.x;
            if (x >= -0.001f && x <= 0.001f) {
                z = contact->mNormal.z;
                if (z >= -0.001f && z <= 0.001f) {
                    mFlags |= 0xC;
                    goto L30;
                }
            }
            mFlags |= 1;
            flags = mFlags;
            mFlags = (lsl(1, contact->mAttribute & 0x1F) & 0x78) != 0 ? flags | 2 : flags | 4;
            y = contact->mNormal.y;
            z2 = contact->mNormal.z;
            mNormal.x = contact->mNormal.x;
            mNormal.y = y;
            mNormal.z = z2;
        L30:;
            mActorId = contact->mOtherId;
            mCodes = lsl(1, contact->mAttribute & 0x1F) | mCodes;
            mMaterial = (Material)((u32)(contact->mAttribute & 0x7E0) >> 5);
            s32 v = (u32)(contact->mAttribute & 0xB000) >> 0xC;
            if ((u32)v >= 4) v = 0;
            mKind = v;
        }
    } else if (contact->mNormal.y <= 0.0f) {
        mActorId = contact->mOtherId;
        mCodes = mCodes | lsl(1, contact->mAttribute & 0x1F);
        mMaterial = (Material)((u32)(contact->mAttribute & 0x7E0) >> 5);
        mIsFromWall = true;
    }
}

void GroundContact::reset()
{
    mFlags = 0;
    mCodes = 0;
    mNormal.x = 0.0f;
    mNormal.y = 1.0f;
    mNormal.z = 0.0f;
    mActorId = 0;
    mMaterial = cMaterial_Default;
    mKind = 0;
    mDepth = -99999.0f;
    mIsFromWall = false;
}

void PlayerApple::startEating()
{
    mFrames = 0;
    mScale.mValue = 0.8f;
    mScale.mVelocity = 0.0f;
}
