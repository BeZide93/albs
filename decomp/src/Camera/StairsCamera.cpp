#include "Camera/StairsCamera.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraBase.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/CameraRequest.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

// Returns for how many frames the camera goes back afterwards.
s32 CameraBase::requestStairs(CameraRequest* request, bool isUp, bool isArrival)
{
    sead::Vector3f limit2;
    f32 cos;
    f32 sin;
    sead::Vector3f target;
    CameraParam param;
    sead::Vector3f limit;
    f32 x19;
    s32 kind;
    ActorBase** p3;
    ActorBase* stairs = NULL;
    ActorMgr* sActorMgr2 = sActorMgr;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    f32 playerX = playerPosition->x;
    f32 playerY = playerPosition->y;
    f32 playerZ = playerPosition->z;
    ActorBase** p = sActorMgr2->findNextActor(cActorId_AreaChangeScene, sActorMgr2->mTable.mActors);
    ActorBase** p2 = p;
    ActorBase** end = sActorMgr->mTable.mEnd;
    if (p != end) {
        do {
            ActorBase* areaChange = *p2;
            if ((data_00726658 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00726658) != 0) (f32&)data_0072665C = 1.0227248e-38f;
            if (!areaChange || !areaChange->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_0072665C)) areaChange = NULL;
            if (areaChange) {
                s16 args = areaChange->mArgs[1];
                if (!isArrival) {
                    if (!isUp) goto L40;
                } else if (isUp) {
                    goto L40;
                }
                kind = 2;
                goto L41;
            L40:;
                kind = 3;
            L41:;
                if (args == kind) {
                    f32 x6 = playerX - field<f32>(areaChange, 0x3D0);
                    f32 x7 = playerY - field<f32>(areaChange, 0x3D4);
                    f32 x8 = playerZ - field<f32>(areaChange, 0x3D8);
                    f32 distanceSquared = x6 * x6 + x7 * x7 + x8 * x8;
                    if (!stairs || x19 > distanceSquared) {
                        x19 = distanceSquared;
                        stairs = areaChange;
                    }
                }
            }
            p3 = sActorMgr->findNextActor(cActorId_AreaChangeScene, &p2[1]);
            p2 = p3;
        } while (p3 != end);
    }
    s32 box = field<s32>(field<s32>(stairs, 0x40C), 0x18) + 0x34;
    f32 centerX = (field<f32>(box, 0x0) + field<f32>(box, 0xC)) * 0.5f;
    f32 centerY = (field<f32>(box, 0x4) + field<f32>(box, 0x10)) * 0.5f;
    f32 centerZ = (field<f32>(box, 0x8) + field<f32>(box, 0x14)) * 0.5f;
    target.x = centerX;
    target.y = centerY;
    target.z = centerZ;
    f32 halfDepth = field<f32>(box, 0x14) - centerZ;
    s32 angle = field<s32>(stairs, 0x3E8) + (s32)(s32)0x80000000;
    sinCos(&sin, &cos, angle);
    f32 x23 = cos * halfDepth;
    limit.x = sin * halfDepth;
    limit.y = 0.0f;
    limit.z = x23;
    target.setAdd(target, limit);
    s32 paramIndex = isUp ? 0x23 : 0x24;
    target.y = playerY;
    CameraParam* cameraParam = &sCameraParams[paramIndex];
    s32 angleX = cameraParam->mAngleX;
    s32 angleY = cameraParam->mAngleY;
    f32 distance = cameraParam->mDistance;
    f32 levelDistance = cameraParam->mStereoParam.mLevelDistance;
    f32 factor = cameraParam->mStereoParam.mFactor;
    s32 v7 = field<s32>(cameraParam, 0x18);
    f32 x28 = cameraParam->mAtOffset.x;
    param.mFovy = cameraParam->mFovy;
    param.mAngleX = angleX;
    param.mAngleY = angleY;
    param.mDistance = distance;
    param.mStereoParam.mLevelDistance = levelDistance;
    param.mStereoParam.mFactor = factor;
    field<s32>(&param, 0x18) = v7;
    param.mAtOffset.x = x28;
    f32 y2 = cameraParam->mAtOffset.y;
    f32 z2 = cameraParam->mAtOffset.z;
    field<s32>(&param, 0x28) = field<s32>(cameraParam, 0x28);
    param.mAtOffset.y = y2;
    param.mAtOffset.z = z2;
    if (angle == 0) param.mAtOffset.x = x28 + (mAt.x - centerX);
    param.mAngleY = angleY + angle;
    limit2.x = -1.0f;
    limit2.y = 0.0f;
    limit2.z = -1.0f;
    moveTo(request, &target, &param, !isArrival ? param.mStartFrames : 0, 0, &limit2);
    return param.mEndFrames;
}
