#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightFollower.hpp"
#include "Gfx/LightMgr.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// The number of the light is not used: all lights of a slot have one position.
void LightMgr::setLightPosition(s32 slotIndex, s32 lightIndex, sead::Vector3f* position)
{
    LightSlot* slot = &mSlots[safeIndex(slotIndex, 0x33)];
    slot->mPosition.x = position->x;
    slot->mPosition.y = position->y;
    slot->mPosition.z = position->z;
}

void LightFollower::preCalc()
{

}

void LightFollower::jumpTo(sead::Vector3f* playerPosition)
{
    sead::Vector3f vector2;
    sead::Vector3f offset;
    sead::Vector3f vector;
    vector.setMul(mDirection, mDistance);
    offset = vector;
    vector2.setAdd(offset, *playerPosition);
    mPositions[0] = vector2;
}

void LightFollower::calc()
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f offset;
    sead::Vector3f vector;
    f32 x;
    f32 targetX;
    f32 targetY;
    f32 targetZ;
    if (mEntryNum != 0 && (mFlags & 2) != 0) {
        preCalc();
        calcParams();
        u16 flags = mFlags;
        f32 wholeRate = 1.0f;
        if ((flags & 1) == 0) mRate = mTargetRate;
        s32 settings = (s32)((u8*)sLightMgr + 0xF00);
        s8 isBlending = field<s8>(settings, 0xAA);
        s8 isJumping = field<s8>(settings, 0xA9);
        if (isBlending != 0) {
            mFrameNum = 0x14;
            mStep = 0.05f;
            mFrame = 0;
        }
        if (isJumping != 0) {
            mFrameNum = 0;
            mStep = 0.0f;
            mFrame = 0;
        }
        if (isJumping != 0) {
            if ((mFlags & 16) != 0) goto L7D;
        } else {
            s32 isStarting = (flags & 4) == 0 ? 1 : 0;
            if ((isStarting & ~isBlending) == 0 && (flags & 1) != 0) {
                if ((mFlags & 16) != 0) goto L7D;
            } else {
                sead::Vector3f* cameraPosition = sCameraMgr->getPosition();
                if ((mFlags & 8) != 0) {
                    targetX = cameraPosition->x;
                    targetY = cameraPosition->y;
                    targetZ = cameraPosition->z;
                } else {
                    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
                    vector.setSub(*cameraPosition, *playerPosition);
                    f32 toCameraZ = vector.z;
                    f32 toCameraX = vector.x;
                    f32 toCameraY = vector.y;
                    f32 distance = __builtin_sqrtf(toCameraX * toCameraX + toCameraY * toCameraY + toCameraZ * toCameraZ);
                    if (distance > 0.0f) {
                        f32 scale = wholeRate / distance;
                        mDirection.z = toCameraZ * scale;
                        mDirection.x = toCameraX * scale;
                        mDirection.y = toCameraY * scale;
                    }
                    vector2.setMul(mDirection, mDistance);
                    offset = vector2;
                    vector3.setAdd(offset, *playerPosition);
                    targetX = vector3.x;
                    targetY = vector3.y;
                    targetZ = vector3.z;
                }
                s32 frame = mFrame;
                s32 frameNum = mFrameNum;
                if ((u32)frameNum <= (u32)frame) {
                    u16 flags2 = mFlags;
                    if ((flags2 & 1) == 0) {
                        f32 x25 = mPositions[0].x;
                        mPositions[0].x = x25 + (targetX - x25) * wholeRate;
                        f32 y3 = mPositions[0].y;
                        mPositions[0].y = y3 + (targetY - y3) * wholeRate;
                        f32 z3 = mPositions[0].z;
                        mPositions[0].z = z3 + (targetZ - z3) * wholeRate;
                        if ((mFlags & 16) != 0) goto L7D;
                    } else if ((flags2 & 4) == 0) {
                        f32 rate = mRate;
                        f32 x26 = mPositions[0].x;
                        mPositions[0].x = x26 + (targetX - x26) * rate;
                        f32 y4 = mPositions[0].y;
                        mPositions[0].y = y4 + (targetY - y4) * rate;
                        f32 z4 = mPositions[0].z;
                        mPositions[0].z = z4 + (targetZ - z4) * rate;
                        if ((mFlags & 16) != 0) goto L7D;
                    } else {
                        f32 x27 = mPositions[0].x;
                        mPositions[0].x = x27 + (targetX - x27) * wholeRate;
                        f32 y5 = mPositions[0].y;
                        mPositions[0].y = y5 + (targetY - y5) * wholeRate;
                        f32 z5 = mPositions[0].z;
                        mPositions[0].z = z5 + (targetZ - z5) * wholeRate;
                        if ((mFlags & 16) != 0) goto L7D;
                    }
                } else {
                    s32 endFrame = frameNum;
                    s32 nextFrame = 0;
                    if (endFrame != nextFrame) {
                        endFrame = frame + 1;
                        nextFrame = 0;
                        if (endFrame != nextFrame) {
                            endFrame = frameNum;
                            nextFrame = frame + 1;
                            goto L68;
                        }
                    }
                    wholeRate = 0.0f;
                L68:;
                    mFrame = frame + 1;
                    if ((u32)endFrame <= (u32)nextFrame) {
                        f32 x28 = mPositions[0].x;
                        mPositions[0].x = x28 + (targetX - x28) * wholeRate;
                        f32 y6 = mPositions[0].y;
                        mPositions[0].y = y6 + (targetY - y6) * wholeRate;
                        f32 z6 = mPositions[0].z;
                        mPositions[0].z = z6 + (targetZ - z6) * wholeRate;
                        if ((mFlags & 16) != 0) goto L7D;
                    } else {
                        f32 blendRate = (f32)(u32)(frame + 1) * mStep;
                        f32 x30 = mPositions[0].x;
                        mPositions[0].x = x30 + (targetX - x30) * blendRate;
                        f32 y7 = mPositions[0].y;
                        mPositions[0].y = y7 + (targetY - y7) * blendRate;
                        f32 z7 = mPositions[0].z;
                        mPositions[0].z = z7 + (targetZ - z7) * blendRate;
                        if ((mFlags & 16) != 0) goto L7D;
                    }
                }
            }
        }
        mPositions[1] = mPositions[0];
    L7D:;
        if ((mFlags & 32) == 0) mPositions[2] = mPositions[0];
        for (s32 i = 0; mEntryNum > i; i++) {
            sead::Vector3f* lightPosition = &mPositions[0];
            void* entry = mEntries;
            if ((u32)mEntryNum > (u32)i) entry = (u8*)entry + i * 4;
            s8 positionKind = field<s8>(entry, 0x3);
            u8 lightIndex = field<u8>(entry, 0x2);
            u16 slotIndex = field<u16>(entry, 0x0);
            if ((u32)positionKind < 3) lightPosition = &lightPosition[positionKind];
            sLightMgr->setLightPosition(slotIndex, lightIndex, lightPosition);
        }
        s32 newFlags = mFlags | 1;
        mFlags = newFlags;
        mFlags = isJumping != 0 ? newFlags | 4 : newFlags & ~4;
    }
}

void LightFollower::calcParams()
{
    mDistance = mKind != 1 ? 4.8f : 0.0f;
    mTargetRate = 0.08f;
}
