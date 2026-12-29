#include "Camera/AreaCameraAddDistance.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionShape.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void AreaCameraAddDistance::calc()
{
    apply();
}

void AreaCameraAddDistance::apply()
{
    CollisionShape* shape;
    if (mFlagNums[0] != 0) {
        shape = (CollisionShape*)isFlagOn(0);
        if (!shape) return;
    }
    shape = (CollisionShape*)isFlagOn(1);
    if (!shape) {
        shape = (CollisionShape*)sPlayerMgr->isPlayerScaled();
        if (!shape) {
            sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
            shape = mShape;
            f32 x = playerPosition->x;
            f32 minX = shape->mMin.x;
            sead::Vector3f* boxMin = &shape->mMin;
            if (minX <= x) {
                f32 z = playerPosition->z;
                f32 minZ = boxMin->z;
                if (minZ <= z + 0.0f) {
                    f32 maxX = shape->mMax.x;
                    sead::Vector3f* boxMax = &shape->mMax;
                    if (maxX >= x - 0.0f) {
                        f32 maxZ = boxMax->z;
                        if (maxZ >= z - 0.0f) {
                            f32 y = playerPosition->y;
                            if (shape->mMin.y <= y + 0.0f && boxMax->y >= y - 0.0f) {
                                s32 side = (u8)(u16)mArgs[2];
                                f32 rate = 1.0f;
                                switch (side) {
                                case 1: case 2:
                                    rate = (z - minZ) / (maxZ - minZ);
                                    if (side != 1) goto L55;
                                    break;
                                case 3: case 4:
                                    rate = (x - minX) / (maxX - minX);
                                    if (side != 4) goto L55;
                                    break;
                                case 0: default:
                                    goto L55;
                                }
                                rate = 1.0f - rate;
                            L55:;
                                sCameraMgr->setAddDistance(mFloatArg * rate);
                                s16 args = mArgs[0];
                                if (args != 0) sCameraMgr->setAddAngleX(toInt((f32)toInt((f32)args * 0.01f * 0.011111111f * 1073741824.0f) * rate));
                                shape = (CollisionShape*)(u16)mArgs[3];
                                if (((s32)shape & 2) != 0) sCameraMgr->ignoreFixedHeight();
                            }
                        }
                    }
                }
            }
        }
    }
}

bool AreaCameraAddDistance::isInRange()
{
    return true;
}

AreaCameraAddDistance::~AreaCameraAddDistance()
{

}
