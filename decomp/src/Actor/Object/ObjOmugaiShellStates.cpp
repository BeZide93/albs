#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjOmugaiShell.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/SweepQuery.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Types.hpp"

void ObjOmugaiShell::enterWater()
{
    mFallMotion.startWaterDrop();
}

bool ObjOmugaiShell::isInFrontOfWall()
{
    s32 start[3];
    s32 query[11];
    s32 end[3];
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<s32>(query, 0x1C) = 0;
    field<s32>(query, 0x20) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<u8>(query, 0x29) = 1;
    s32 x = bits(mPosition.x);
    s32 y = bits(mPosition.y);
    field<s32>(start, 0x8) = bits(mPosition.z);
    field<s32>(start, 0x0) = x;
    field<s32>(start, 0x4) = y;
    f32 startY = flt(y) + 1.0f;
    field<f32>(start, 0x4) = startY;
    s32 v = field<s32>(start, 0x8);
    field<s32>(query, 0x20) = (s32)start;
    field<s32>(end, 0x0) = x;
    field<f32>(end, 0x4) = startY;
    field<s32>(end, 0x8) = v;
    field<f32>(end, 0x8) = flt(v) - 2.5f;
    field<s32>(query, 0x1C) = (s32)end;
    field<s32>(query, 0x14) = 0x78;
    bool isHit = sCollisionMgr->checkLine((SweepQuery*)query, 3);
    if (isHit) isHit = true;
    return isHit;
}

void ObjOmugaiShell::exitThrown(s32 next)
{
    mCollider.mIsEnabled = false;
}

void ObjOmugaiShell::enterFallEd()
{
    f32 x;
    AnimRequest request(3, 0, false);
    mAnimator->play(&request);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void ObjOmugaiShell::enterFallMd()
{
    f32 x;
    registerInteractCollider();
    AnimRequest request(2, 0, false);
    mAnimator->play(&request);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mHasLanded = false;
}

void ObjOmugaiShell::enterFallSt()
{
    AnimRequest request(1, 0, false);
    mAnimator->play(&request);
    setDetached();
    mPosition.y += 0.1f;
}

void ObjOmugaiShell::enterLifted()
{
    sSoundMgr->playLiftSound(true);
    AnimRequest request(3, 0, false);
    mAnimator->play(&request);
    Animator* animator = mAnimator;
    s32 i = 0;
    f32 endFrame = animator->mTracks->mEndFrame;
    if (animator->mTrackNum > 0) {
        do {
            AnimTrack* track = animator->mTracks;
            if ((u32)animator->mTrackNum > (u32)i) track = &track[i];
            f32* frame = &track->mFrame;
            if (!(1.0f >= 0.0f) && endFrame == 0.0f) {
                f32 lastFrame = frame[3];
                frame[1] = lastFrame;
                *frame = lastFrame;
            } else {
                frame[1] = endFrame;
                *frame = endFrame;
            }
            i++;
            frame[2] = 1.0f;
            frame[4] = 0.0f;
            track->mIsFrameSet = true;
            track->mIsNew = true;
        } while (animator->mTrackNum > i);
    }
}

void ObjOmugaiShell::enterPurple()
{
    f32 x;
    setDetached();
    AnimRequest request(3, 0xA, false);
    mAnimator->play(&request);
    f32 height = mPosition.y + 0.1f;
    mPosition.y = height;
    f32 z = mPosition.z;
    mPrevPosition.x = mPosition.x;
    mPrevPosition.y = height;
    mPrevPosition.z = z;
}

void ObjOmugaiShell::enterThrown()
{
    sSoundMgr->playThrowSound(this, true);
    mCollider.mIsEnabled = true;
    mHasHitOmugai = false;
    mHasLanded = false;
}

void ObjOmugaiShell::enterValley()
{
    mFallMotion.startFall();
}
