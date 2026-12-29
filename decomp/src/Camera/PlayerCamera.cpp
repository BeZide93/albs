#include "Camera/PlayerCameraLookAroundRate.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/AreaCameraOffset.hpp"
#include "Actor/AreaChangeScene.hpp"
#include "Actor/AreaFixedCamera.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/SandDiverParts.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerMgrCameraInfo.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMove.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Actor/TagCameraOffset.hpp"
#include "Actor/TagSwitchSoundPlayer.hpp"
#include "Camera/AreaFixedAngleCamera.hpp"
#include "Camera/CameraController.hpp"
#include "Camera/CameraFollowParam.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraStackView.hpp"
#include "Camera/FissureSide.hpp"
#include "Camera/FissureView.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCamera.hpp"
#include "Camera/S_00734244.hpp"
#include "Camera/S_007342A4.hpp"
#include "Camera/S_007AF3DC.hpp"
#include "Camera/SceneCameraParam.hpp"
#include "Camera/StairsCamera.hpp"
#include "Camera/TagTowerCamera.hpp"
#include "Camera/TowerCameraParam.hpp"
#include "Camera/VsGanonView.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrCheckLists.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapePlane.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/SweepQuery.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Field/Course.hpp"
#include "Field/IsInField.hpp"
#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Gfx/DirectProjection.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LookAtCamera.hpp"
#include "Gfx/PerspectiveProjectionParts.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Library/FallbackFont.hpp"
#include "Math/Angle.hpp"
#include "Math/AngleTables.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern s32 data_0069460C;
extern s32 data_00694610;
extern s32 data_00694614;
extern s32 data_00694618;
extern u8 data_0069461C[];
extern s32 data_00694620;
extern s32 data_00708920;
extern u8 data_00709D38[];
extern u8 data_00709D40[];
extern s32 data_00727768;
extern u8 data_007277CC[];
extern sead::Vector3f sNoTagOffset;
extern s32 data_0073423C;
extern s32 data_00734240;
extern S_00734244* data_00734244;
extern u8 data_00734248[];
extern s32 data_0073429C;
extern s32 data_007342A0;
extern S_007342A4* data_007342A4;
extern u8 data_007342A8[];
extern s32 data_007AF3D4;
extern s32 data_007AF3D8;
extern S_007AF3DC* data_007AF3DC;
extern u8 data_007AF3E0[];

void MainCamera::startShortBlend()
{
    if (mBlendFrames < 0) {
        mBlendFrames = 0xF;
        mBlendKind = 0;
        mBlendDuration = 0xF;
    }
}

void MainCamera::requestSceneParam(bool isWallMode)
{
    mSceneParamRequest = 0;
    if (isWallMode) {
        mSceneParamRequest = 2;
    } else {
        mSceneParamRequest = 1;
    }
}

void PlayerCameraZoom::setMode(bool isWallMode, bool isAtOnce)
{
    if (mIsWallMode != isWallMode) {
        mIsWallMode = isWallMode;
        PlayerCamera* camera = mCamera;
        if (!isWallMode) {
            mTargetDistance = camera->mParam->mDistance + sCameraMgr->mAddDistance;
            mTargetFovy = flt(camera->mParam->mFovy);
        } else {
            mTargetDistance = camera->getWallDistance();
            mTargetFovy = mCamera->getWallFovy();
        }
        mFrames = isAtOnce ? 1 : 0xA;
        mDelay = 0;
    }
}

void PlayerCameraZoom::reset()
{
    mIsWallMode = false;
    PlayerCamera* camera = mCamera;
    f32 x = camera->mParam->mDistance + sCameraMgr->mAddDistance;
    mTargetDistance = x;
    mDistance = x;
    f32 fovy = flt(camera->mParam->mFovy);
    mTargetFovy = fovy;
    mFovy = fovy;
    mFrames = 0;
    mDelay = 0;
}

void PlayerCameraZoom::calc()
{
    s32 frames = mFrames;
    if (frames > 0) {
        s32 delay = mDelay;
        if (delay > 0) {
            mDelay = delay - 1;
        } else {
            f32 distance = mDistance;
            mDistance = distance + (mTargetDistance - distance) * (1.0f / (f32)(frames <= 1 ? 1 : frames));
            f32 fovy = mFovy;
            mFovy = fovy + (mTargetFovy - fovy) * (1.0f / (f32)(frames <= 1 ? 1 : frames));
            mFrames = frames - 1;
        }
    }
}

f32 PlayerCameraOffset::getAreaOffsetSpeed()
{
    return 0.08f;
}

void CameraFocus::add(sead::Vector3f* position, s32 priority)
{
    addInDistance(position, priority, 3.0f);
}

void CameraFocus::addInDistance(sead::Vector3f* position, s32 priority, f32 maxDistance)
{
    f32 y;
    f32 z;
    f32 x = position->x;
    if (mPriority == 0) {
        mMin.x = x;
        mMin.y = position->y;
        mMin.z = position->z;
        mMax.x = position->x;
        mMax.y = position->y;
        mMax.z = position->z;
    } else {
        f32 x2 = mMin.x;
        if (!(x2 > x)) x = x2;
        mMin.x = x;
        y = mMin.y;
        f32 y2 = position->y;
        if (y > y2) y = y2;
        mMin.y = y;
        z = mMin.z;
        f32 z2 = position->z;
        if (z > z2) z = z2;
        mMin.z = z;
        f32 x3 = mMax.x;
        f32 x4 = position->x;
        if (!(x3 > x4)) x3 = x4;
        mMax.x = x3;
        f32 y3 = mMax.y;
        f32 y4 = position->y;
        if (!(y3 > y4)) y3 = y4;
        mMax.y = y3;
        f32 z3 = mMax.z;
        f32 z4 = position->z;
        if (!(z3 > z4)) z3 = z4;
        mMax.z = z3;
    }
    f32 maxDistance2 = mMaxDistance;
    s32 priority2 = mPriority;
    f32 x5 = maxDistance;
    if ((u32)priority2 >= (u32)priority) priority = priority2;
    mPriority = priority;
    if (!(maxDistance2 < x5)) maxDistance = maxDistance2;
    mMaxDistance = maxDistance;
}

PlayerCameraLookAroundRate::PlayerCameraLookAroundRate()
{
    mRate = 0.11f;
    mMinSpeed = 0.005f;
    mMaxSpeed = 0.7f;
}

bool CameraFocus::keepPlayerInView(sead::Vector3f* outOffset, sead::Vector3f* at, sead::Vector3f* position, f32 height, PlayerCameraOffset* offset)
{
    sead::Vector2f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 b1c;
    bool v;
    f32 x;
    F2 q1;
    q1 = offset->getViewLimit(&b1c);
    f32 viewLimit2 = q1.v[0];
    f32 viewLimit3 = q1.v[1];
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
    f32 y = playerPosition->y;
    f32 z = playerPosition->z;
    vector.x = playerPosition->x;
    vector.y = y;
    vector.z = z;
    vector.y = y + height;
    v = sCameraMgr->isInViewFrom(&vector4, at, position, viewLimit2, viewLimit3, b1c, &vector, sPlayerMgr2->mPlayerVelocity);
    if (!v) {
        s32 v3 = vector4.x == sVector2Ones.x && vector4.y == sVector2Ones.y ? 1 : 0;
        if ((v3 ^ 1) != 0) {
            vector3.setSub(vector, *at);
            vector2 = vector3;
            vector3.x *= vector4.x;
            vector3.z *= vector4.y;
            vector2.setSub(vector2, vector3);
            outOffset->x = vector2.x;
            outOffset->y = vector2.y;
            outOffset->z = vector2.z;
            return false;
        }
    }
    outOffset->x = 0.0f;
    outOffset->y = 0.0f;
    outOffset->z = 0.0f;
    return true;
}

bool CameraFocus::lookAround(sead::Vector3f* at)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    if (sSceneMgr->mSceneKind == cSceneKind_MainGame) {
        Course course = sStageMgr->mLocation.mCourse;
        if (course != cCourse_CrossBattle && course != cCourse_TestCrossBattle) {
            f32 x = sead::Vector3f::zero.x;
            u32 padHold = sPadMgr->mPads[2].mBase.mPadHold;
            f32 y = sead::Vector3f::zero.y;
            f32 z = sead::Vector3f::zero.z;
            s32 v2 = (padHold & 0x40000) >> 0x12;
            s32 v = (padHold & 0x40000) >> 0x11 & 1;
            vector3.x = x;
            vector3.y = y;
            vector3.z = z;
            if (v2 != 0) x -= 1.0f;
            s32 v3 = (padHold & 0x80000) >> 0x13;
            s32 v4 = (padHold & 0x10000) >> 16;
            s32 v5 = (padHold & 0x20000) >> 0x11;
            if (v2 != 0) vector3.x = x;
            if (v3 != 0) vector3.x = x + 1.0f;
            if (v4 != 0) vector3.z = z - 1.0f;
            if (v5 != 0) vector3.z += 1.0f;
            s32 v6 = v2 ^ v3 | v4 ^ v5;
            if (v6 != 0) {
                vector3.normalize();
                vector3.x *= 10.0f;
                vector3.z *= 7.0f;
                vector.setAdd(vector3, *at);
                vector2 = vector;
                addInDistance(&vector2, 0x2710, 10.0f);
                v6 = 1;
            }
            return v6;
        }
    }
    return false;
}

void CameraFocus::clear()
{
    mMin.x = 3.40282347e38f;
    mMin.y = 3.40282347e38f;
    mMin.z = 3.40282347e38f;
    mMax.x = -3.40282347e38f;
    mMax.y = -3.40282347e38f;
    mMax.z = -3.40282347e38f;
    mPriority = 0;
    mRate = 0.0f;
    mMaxDistance = 0.0f;
}

void CameraFocus::apply(sead::Vector3f* at, f32* distance, bool isRateUpdated, bool isCleared, bool isLookAround)
{
    s32 b60[13];
    f32 newRate;
    if (isRateUpdated) {
        s32 priority = mPriority;
        f32 targetRate = priority != 0 ? 1.0f : 0.0f;
        if ((u32)priority <= 1) priority = 1;
        f32 rateFactor = 1.0f;
        f32 x3 = (f32)(u32)priority * 0.05f;
        f32 rate = mRate;
        if (!(rateFactor < x3)) rateFactor = x3;
        f32 rateStep = (targetRate - rate) * rateFactor;
        if (!(rateStep > 0.0f)) rateStep = -rateStep;
        if (rateStep < 0.005f) {
            rateStep = 0.005f;
        } else if (rateStep > 3.40282347e38f) {
            rateStep = 3.40282347e38f;
        }
        if (!(rate < targetRate)) {
            if (!(rate > targetRate)) goto L44;
            newRate = rate - rateStep;
            if (newRate <= targetRate || newRate > rate) goto L36;
        } else {
            newRate = rate + rateStep;
            if (targetRate <= newRate || rate > newRate) goto L36;
        }
        mRate = newRate;
        goto L44;
    L36:;
        mRate = targetRate;
    }
L44:;
    if (isLookAround) mRate = 1.0f;
    if (mRate > 0.0f) {
        field<f32>(b60, 0x0) = 3.40282347e38f;
        field<f32>(b60, 0x4) = 3.40282347e38f;
        field<f32>(b60, 0x8) = 3.40282347e38f;
        field<f32>(b60, 0xC) = -3.40282347e38f;
        field<f32>(b60, 0x10) = -3.40282347e38f;
        field<f32>(b60, 0x14) = -3.40282347e38f;
        ((sead::Vector3f*)b60)->setSub(mMin, *at);
        ((sead::Vector3f*)((s32)b60 + 0xC))->setSub(mMax, *at);
        f32 x14 = field<f32>(b60, 0x0);
        f32 x15 = sead::Vector3f::zero.x;
        if (x14 > x15) x14 = x15;
        field<f32>(b60, 0x0) = x14;
        f32 y = sead::Vector3f::zero.y;
        f32 x16 = field<f32>(b60, 0x4);
        if (x16 > y) x16 = y;
        field<f32>(b60, 0x4) = x16;
        f32 z = sead::Vector3f::zero.z;
        f32 x17 = field<f32>(b60, 0x8);
        if (x17 > z) x17 = z;
        field<f32>(b60, 0x8) = x17;
        f32 x18 = sead::Vector3f::zero.x;
        f32 x19 = field<f32>(b60, 0xC);
        if (!(x19 > x18)) x19 = x18;
        field<f32>(b60, 0xC) = x19;
        f32 y2 = sead::Vector3f::zero.y;
        f32 x20 = field<f32>(b60, 0x10);
        if (!(x20 > y2)) x20 = y2;
        field<f32>(b60, 0x10) = x20;
        f32 z2 = sead::Vector3f::zero.z;
        f32 x21 = field<f32>(b60, 0x14);
        if (!(x21 > z2)) x21 = z2;
        field<f32>(b60, 0x14) = x21;
        if (!isLookAround) {
            field<f32>(b60, 0x18) = (x14 + x19) * 0.5f;
            field<f32>(b60, 0x1C) = (x16 + x20) * 0.5f;
            field<f32>(b60, 0x20) = (x17 + x21) * 0.5f;
        } else {
            ((sead::Vector3f*)((s32)b60 + 0x18))->setSub(mMin, *at);
        }
        ((sead::Vector3f*)((s32)b60 + 0x18))->setMul(*(sead::Vector3f*)((s32)b60 + 0x18), mRate);
        f32 x29 = field<f32>(b60, 0x18);
        f32 x30 = field<f32>(b60, 0x1C);
        f32 x31 = field<f32>(b60, 0x20);
        f32 x32 = __builtin_sqrtf(x29 * x29 + x30 * x30 + x31 * x31);
        if (x32 > 0.0f) {
            f32 moveLength = !isLookAround ? x32 - 0.5f : x32;
            if (moveLength > 0.0f) {
                f32 maxDistance = mMaxDistance;
                if (!(moveLength < maxDistance)) moveLength = maxDistance;
                ((sead::Vector3f*)((s32)b60 + 0x18))->setMul(*(sead::Vector3f*)((s32)b60 + 0x18), moveLength / x32);
                at->setAdd(*at, *(sead::Vector3f*)((s32)b60 + 0x18));
            }
            f32 overLength = x32 - 1.5f;
            if (!isLookAround && overLength > 0.0f) {
                f32 addDistance = overLength * 1.5f;
                if (!(addDistance < 5.0f)) addDistance = 5.0f;
                *distance += addDistance;
            }
        }
    }
    if (isCleared) {
        mPriority = 0;
        mMaxDistance = 0.0f;
    }
}

void PlayerMgr::lockStick()
{
    mPlayer->mInput->lockStick();
}

void PlayerCamera::reset(s32 angleY)
{
    f32 x;
    mIsWallMode = false;
    mIsJustStarted = true;
    mRoomLimitOffset.x = 0.0f;
    mRoomLimitOffset.y = 0.0f;
    mRoomLimitOffset.z = 0.0f;
    mFollowRate = 1.0f;
    mIsModeChanged = false;
    mStartAngleY = angleY;
    unk100 = 0.0f;
    mFloorHeight = 0.0f;
    PlayerWallInfo* wallInfo = sPlayerMgr->mWallInfo;
    if (bits(wallInfo->mScale) == 0x3F800000) {
        mAngleY = angleY;
    } else {
        toggleWallMode();
        mIsEnteringWall = false;
        mFissureView = cFissureView_Search;
        mAngleY = getAngle(wallInfo->mNormal.x, wallInfo->mNormal.z);
        mWallDistance = mZoom.mDistance;
        mWallAtHeight = mAtHeight;
        mWallFovy = mZoom.mFovy;
        mCollisionPush.x = 0.0f;
        mCollisionPush.y = 0.0f;
        mCollisionPush.z = 0.0f;
    }
    s32 v3 = !mIsWallMode ? degToAngle(mParam->mAngleX) : degToAngle(mWallParam->mAngleX);
    mAngleX = v3;
    mCurrentAngleX = v3;
    mTargetAngleX = v3;
    s32 angleY2 = mAngleY;
    mCurrentAngleY = angleY2;
    mTargetAngleY = angleY2;
    unk3C = 0;
    mWallAngleOffsetY = 0;
    mOffset.reset(false);
    mZoom.reset();
    mFocus.clear();
    mLookAroundFocus.clear();
    mVsGanonIndex = -1;
    mHasGanonPosition = false;
    mVsGanonAddDistance = 0.0f;
    mKeepsWallView = false;
    mIsWallViewKept = false;
    mTowerCamera = NULL;
}

// Three cases: around a tower, in a wall (toward the wall's normal, halfway to the neighbor wall's) and otherwise back to 0.
void PlayerCamera::calcAngleY(PlayerCameraInfo* player, sead::Vector3f* at)
{
    s32 b58[7];
    s32 v14;
    bool isUraOmoteOut;
    f32 towerRadiusRate;
    f32 z;
    f32 towerTurnRate;
    s32 v4;
    f32 x;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (bits(player->mWallInfo->mScale) == 0x3F800000 && !player->mIsPreWallIn) {
        if (mIsWallViewKept) {
            s16 vsGanonIndex = mVsGanonIndex;
            if (vsGanonIndex >= 0 && vsGanonIndex < 1) goto L1D;
        }
        mUraOmoteOutFrames = -1;
        mTargetAngleY = 0;
        TagTowerCamera* towerCamera = mTowerCamera;
        if (!towerCamera) {
            if (!mParam->mIsAngleFixed) {
                approach(&mCurrentAngleY, 0, 0.15f);
                goto L23D;
            }
            chase(&mCurrentAngleY, 0, degToAngle(90.0f));
            goto L23D;
        }
        sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
        TowerCameraParam* towerParam = towerCamera->getParam();
        if ((!mTurnsAroundTower && !(playerPosition->y <= towerParam->mBottomHeight)) || !mHasTowerPosition) {
            mTowerTurnRate = 0.0f;
            goto L23D;
        }
        ((sead::Vector3f*)b58)->setSub(mTowerPosition, *at);
        if (!mTurnsAroundTower) {
            mTargetAngleY = towerParam->mBottomAngleY;
            towerTurnRate = flt(toInt((f32)towerParam->mTurnSpeed * 0.5f));
            v4 = bits(towerTurnRate);
        } else {
            s32 angle = getAngle(field<f32>(b58, 0x0), field<f32>(b58, 0x8));
            mTargetAngleY = angle;
            mTargetAngleY = angle + towerParam->mAngleYOffset;
            f32 fullTurnPlayerSpeed = towerParam->mFullTurnPlayerSpeed;
            sead::Vector3f* playerVelocity = sPlayerMgr->mPlayerVelocity;
            f32 x6 = playerVelocity->x;
            z = playerVelocity->z;
            f32 playerSpeed = __builtin_sqrtf(x6 * x6 + z * z);
            f32 speedRate = 1.0f;
            if (!(fullTurnPlayerSpeed < 0.0f)) {
                speedRate = 0.0f;
                if (!(fullTurnPlayerSpeed > 0.0f)) {
                    if (speedRate < playerSpeed) speedRate = 1.0f;
                } else {
                    speedRate = playerSpeed / fullTurnPlayerSpeed;
                }
            }
            f32 x9 = (f32)towerParam->mTurnSpeed;
            if (speedRate > 1.0f) speedRate = 1.0f;
            towerRadiusRate = mTowerRadiusRate;
            towerTurnRate = flt(toInt(towerRadiusRate * (f32)toInt(x9 * speedRate)));
            v4 = bits(towerTurnRate);
        }
        s32 currentAngleY = mCurrentAngleY;
        chase(&mCurrentAngleY, mTargetAngleY, v4);
        s32 currentAngleY2 = mCurrentAngleY;
        s32 turn = currentAngleY2 - currentAngleY;
        if (turn != 0) {
            towerRadiusRate = towerParam->mTurnRateStep;
            towerTurnRate = mTowerTurnRate;
            if (turn > 0) goto L1E5;
        } else if (turn >= 0) {
            towerTurnRate = mTowerTurnRate;
            f32 x10 = towerTurnRate;
            if (!(x10 > 0.0f)) {
                if (!(x10 < 0.0f)) goto L1E7;
                towerRadiusRate = towerParam->mTurnRateStep;
                goto L1E5;
            }
            towerRadiusRate = towerParam->mTurnRateStep;
        }
        towerTurnRate -= towerRadiusRate;
        goto L1E1;
    L1E5:;
        towerTurnRate += towerRadiusRate;
    L1E1:;
        mTowerTurnRate = towerTurnRate;
    L1E7:;
        if (towerTurnRate < -1.0f) {
            towerTurnRate = -1.0f;
        } else if (towerTurnRate > 1.0f) {
            towerTurnRate = 1.0f;
        }
        s32 turnBefore = currentAngleY2 - currentAngleY;
        mTowerTurnRate = towerTurnRate;
        mCurrentAngleY = currentAngleY;
        if (currentAngleY2 - currentAngleY >= 0) {
            if (0.0f <= towerTurnRate) goto L1FC;
            if (turnBefore > 0) goto L1FB;
        }
        if (towerTurnRate <= 0.0f) goto L1FC;
    L1FB:;
        currentAngleY2 = currentAngleY - turnBefore;
    L1FC:;
        if (!(towerTurnRate > 0.0f)) towerTurnRate = -towerTurnRate;
        approach(&mCurrentAngleY, currentAngleY2, towerTurnRate);
        field<s32>(b58, 0xC) = mCurrentAngleY - mTargetAngleY;
        s32 angleToTarget = absAngle((s32*)((s32)b58 + 0xC));
        if ((u32)towerParam->mSlowAngle > (u32)angleToTarget) {
            s32 currentAngleY4 = mCurrentAngleY;
            mCurrentAngleY = currentAngleY;
            approach(&mCurrentAngleY, currentAngleY4, (f32)(u32)angleToTarget / (f32)towerParam->mSlowAngle);
            goto L23D;
        }
        field<s32>(b58, 0x10) = mCurrentAngleY - (mTargetAngleY + (s32)(s32)0x80000000);
        s32 angleToOpposite = absAngle((s32*)((s32)b58 + 16));
        if ((u32)angleToOpposite >= (u32)towerParam->mOppositeSlowAngle) goto L23D;
        s32 currentAngleY3 = mCurrentAngleY;
        mCurrentAngleY = currentAngleY;
        approach(&mCurrentAngleY, currentAngleY3, (f32)(u32)angleToOpposite / (f32)towerParam->mOppositeSlowAngle);
        goto L23D;
    }
L1D:;
    v14 = (mUraOmoteOutFrames >> 0x1F) + 1;
    isUraOmoteOut = sPlayerMgr2->isPlayerState(0x62);
    if (!isUraOmoteOut) {
        mUraOmoteOutFrames = -1;
    } else if (v14 == 0) {
        mUraOmoteOutFrames = 0;
    } else {
        mUraOmoteOutFrames = (u16)mUraOmoteOutFrames + 1;
    }
    if (mIsWallMode) {
        f32 speed = player->mSpeed;
        s32 playerAngle = mHasFixedPosition && mIsFixedCameraOnActor && mIsEnteringWall ? 0 : *sPlayerMgr->mPlayerAngle;
        PlayerWallInfo* wallInfo = player->mWallInfo;
        field<s32>(b58, 0x0) = getAngle(wallInfo->mNormal.x, wallInfo->mNormal.z);
        if (mIsWallViewKept) {
            s16 vsGanonIndex2 = mVsGanonIndex;
            if (vsGanonIndex2 >= 0 && vsGanonIndex2 < 1) {
                ((sead::Vector3f*)((s32)b58 + 4))->setSub(mVsGanonCenter, *sPlayerMgr->mPlayerPosition);
                field<s32>(b58, 0x0) = getAngle(field<f32>(b58, 0x4), field<f32>(b58, 0xC));
            }
        }
        if (mIsWallMode && mHasFixedPosition && mIsFixedCameraOnActor && mIsEnteringWall) {
            ((sead::Vector3f*)((s32)b58 + 4))->setSub(mFixedPosition, mFixedCameraActorPosition);
            field<s32>(b58, 0x0) = getAngle(field<f32>(b58, 0x4), field<f32>(b58, 0xC));
        }
        if (mUraOmoteOutFrames < 0xA) {
            if (mFissureView != cFissureView_On && !mIsEnteringWall) {
                s16 vsGanonIndex3 = mVsGanonIndex;
                if (vsGanonIndex3 < 0 || vsGanonIndex3 >= 1 || !mIsWallViewKept) {
                    PlayerWallInfo* wallInfo2 = player->mWallInfo;
                    s32 neighborWall = (s32)(playerAngle - field<s32>(b58, 0x0) > 0 ? (u8*)wallInfo2 + 0x30 : (u8*)wallInfo2 + 0x18);
                    s32 angle18 = getAngle(field<f32>(neighborWall, 0xC), field<f32>(neighborWall, 0x14));
                    lerpAngle((s32*)b58, field<s32>(b58, 0x0), angle18, 0.5f);
                }
            }
        } else {
            s32 sideAngle = (s32)(field<s32>(b58, 0x0) < 0 ? (void*)(s32)0xC0000000 : (void*)0x40000000);
            mUraOmoteOutAngleY = sideAngle;
            field<s32>(b58, 0x0) = sideAngle;
        }
        s32 wallAngle_ = getWallAngle(player);
        FissureSide fissureSide = mFissureSide;
        if (mFissureView == cFissureView_Off) {
            if (fissureSide != cFissureSide_Front && fissureSide != cFissureSide_Back) {
                if (fissureSide != cFissureSide_None) goto LA1;
                s16 uraOmoteOutFrames = mUraOmoteOutFrames;
                if (uraOmoteOutFrames < 0 || uraOmoteOutFrames >= 0xA) goto LA1;
            }
        } else if (fissureSide != cFissureSide_Front && fissureSide != cFissureSide_Back) {
            goto LA1;
        }
        field<s32>(b58, 0x0) = wallAngle_;
    LA1:;
        field<s32>(b58, 0x10) = playerAngle - (mUraOmoteOutFrames >= 0xA ? field<s32>(b58, 0x0) : wallAngle_);
        s32 angleToWall = absAngle((s32*)((s32)b58 + 16));
        if (mIsWallMode && mHasFixedPosition && mIsFixedCameraOnActor && mIsEnteringWall) {
            field<s32>(b58, 0x14) = playerAngle - field<s32>(b58, 0x0);
            angleToWall = absAngle((s32*)((s32)b58 + 0x14));
        }
        field<s32>(b58, 0x18) = mTargetAngleY - mWallAngleOffsetY - unk3C;
        s32 normalAngle = field<s32>(b58, 0x0);
        f32 offsetFactor = (u32)angleToWall < 0x40000000 ? 0.4f : 0.7f;
        bool isWallMode = mIsWallMode;
        s32 targetOffset = mUraOmoteOutFrames >= 0xA ? 0 : toInt((f32)(wallAngle_ - normalAngle) * offsetFactor);
        if (isWallMode && mHasFixedPosition) {
            ((sead::Vector3f*)((s32)b58 + 4))->setSub(mFixedPosition, *at);
            s32 angle23 = getAngle(field<f32>(b58, 0x4), field<f32>(b58, 0xC));
            targetOffset = angle23 - field<s32>(b58, 0x0);
        }
        mWallAngleOffsetY = mWallAngleOffsetY - (field<s32>(b58, 0x0) - field<s32>(b58, 0x18));
        if (speed < 0.0f) {
            mWallAngleOffsetY = targetOffset;
        } else {
            f32 turnRate = mTurnsSlowly ? 0.04f : 0.065f;
            if ((u32)angleToWall >= 0x3F49F49F) {
                if ((u32)angleToWall > 0x40B60B60) {
                    turnRate = 0.15f;
                    mTurnsSlowly = false;
                }
            } else {
                turnRate = 0.04f;
                mTurnsSlowly = true;
            }
            if (mUraOmoteOutFrames < 0xA) {
                if (mFissureView == cFissureView_On) {
                    chaseRate(&mWallAngleOffsetY, targetOffset, 0, degToAngle(2.0f), 1.0f);
                } else if (!mIsWallMode || !mHasFixedPosition || mIsEnteringWall || !mIsFixedCameraChanged) {
                    chaseRate(&mWallAngleOffsetY, targetOffset, degToAngle(1.0f), degToAngle(2.1f), turnRate * speed);
                } else {
                    chase(&mWallAngleOffsetY, targetOffset, degToAngle(4.5f));
                }
            } else {
                mTurnsSlowly = false;
                chaseRate(&mWallAngleOffsetY, targetOffset, 0, degToAngle(1.5f), 1.0f);
            }
        }
        chase(&unk3C, toInt((f32)(field<s32>(b58, 0x0) - playerAngle) * 0.0f * 0.011111111f), degToAngle(0.0f));
        if (!mIsEnteringWall) mTargetAngleY = mWallAngleOffsetY + field<s32>(b58, 0x0) + unk3C;
        if (mHasGanonPosition && mIsWallMode) {
            s16 vsGanonIndex4 = mVsGanonIndex;
            if (vsGanonIndex4 >= 0 && vsGanonIndex4 < 1) {
                if (!mIsEnteringWall) {
                    chase(&mVsGanonAngleY, mVsGanonTargetAngleY, sVsGanonViews[vsGanonIndex4].mTurnSpeed);
                    mTargetAngleY = mVsGanonAngleY;
                } else {
                    s32 targetAngleY = mTargetAngleY;
                    mVsGanonTargetAngleY = targetAngleY;
                    mVsGanonAngleY = targetAngleY;
                }
            }
        }
    }
    chase(&mCurrentAngleY, mTargetAngleY, degToAngle(90.0f));
L23D:;
    mAngleY = mCurrentAngleY;
}

void PlayerCamera::addFocus(sead::Vector3f* position, s32 priority)
{
    s16 vsGanonIndex = mVsGanonIndex;
    if (vsGanonIndex >= 0 && vsGanonIndex < 1 && mIsWallMode) return;
    mFocus.add(position, priority);
}

void PlayerCamera::addFocusInDistance(sead::Vector3f* position, s32 priority, f32 maxDistance)
{
    s16 vsGanonIndex = mVsGanonIndex;
    if (vsGanonIndex >= 0 && vsGanonIndex < 1 && mIsWallMode) return;
    mFocus.addInDistance(position, priority, maxDistance);
}

// Returns whether the camera jumps to its new place instead of moving there.
bool PlayerCamera::startMode(CameraView* view, PlayerCameraInfo* player)
{
    s32 b5074;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 b60;
    s32 b5c;
    f32 x;
    s32 angle22;
    sead::Vector3f* wallPosition_;
    f32 y;
    s32 targetAngleY;
    f32 z;
    mIsModeChanged = false;
    mFloorHeight = player->mFloorHeight;
    mOffset.reset(false);
    PlayerWallInfo* wallInfo = player->mWallInfo;
    if (!mIsWallMode) {
        wallPosition_ = NULL;
    } else {
        wallPosition_ = sPlayerMgr->getWallPosition();
    }
    bool isWallMode = mIsWallMode;
    mHasFixedPosition = false;
    mHasReachedFixedDistance = false;
    mHasFixedAngle = false;
    if (isWallMode) {
        if (bits(wallInfo->mScale) != 0x3F800000 || player->mIsPreWallIn) {
            findFixedCamera(wallPosition_, getAngle(wallInfo->mNormal.x, wallInfo->mNormal.z));
            if (!mIsWallMode) goto L60;
        }
        if (!mHasFixedPosition) {
            mTargetAngleX = mHasFixedAngle ? mFixedAngleX : degToAngle(mWallParam->mAngleX);
        } else {
            vector.setSub(mFixedPosition, view->mAt);
            f32 x10 = vector.x;
            z = vector.z;
            mTargetAngleX = getAngle(vector.y, __builtin_sqrtf(x10 * x10 + z * z));
            if (!mIsWallMode) goto L66;
        }
        if (bits(wallInfo->mScale) == 0x3F800000 && !player->mIsPreWallIn) goto L119;
        if (!mHasFixedPosition) {
            mTargetAngleY = getAngle(wallInfo->mNormal.x, wallInfo->mNormal.z);
            sPlayerMgr->getWallPosition();
            vector2.setSub(view->mPosition, view->mAt);
            s32 viewAngle = getAngle(vector2.x, vector2.z);
            b5c = viewAngle - mTargetAngleY;
            b60 = absAngle(&b5c);
            s16 vsGanonIndex = mVsGanonIndex;
            if (vsGanonIndex < 0 || vsGanonIndex >= 1) {
                s32 v3 = absAngle(&b60);
                s32 v4 = absAngle(&sMaxWallStartAngle);
                if ((u32)v3 <= (u32)v4) goto L117;
                lerpAngle(&mTargetAngleY, viewAngle, mTargetAngleY, (f32)(u32)sMaxWallStartAngle * 8.381903e-8f / ((f32)(u32)b60 * 8.381903e-8f));
                s32 v7 = absAngle(&b60);
                if (0x7F49F49F > (u32)v7) goto L117;
                f32 savedAngleX = flt(mAngleX);
                f32 savedAngleY = flt(mAngleY);
                mAngleX = mTargetAngleX;
                mAngleY = mTargetAngleY;
                f32 atX = view->mAt.x;
                y = view->mAt.y;
                f32 atZ = view->mAt.z;
                view->mAt = *wallPosition_;
                view->mAt.y = y;
                s32 isFree = calcWallPosition(view, player, true, mZoom.getWallDistance());
                (f32&)mAngleX = savedAngleX;
                (f32&)mAngleY = savedAngleY;
                view->mAt.x = atX;
                view->mAt.y = y;
                view->mAt.z = atZ;
                if (isFree != 0) goto L117;
                f32 x24 = (f32)mTargetAngleY * -1.0f;
                s32 mirroredAngle = toInt(x24);
                if ((f32)mirroredAngle != x24 && !(0.0f <= x24)) mirroredAngle--;
                mTargetAngleY = mirroredAngle;
                MapRoom* currentMapRoom = sMapMgr->getCurrentMapRoom();
                if (!(wallPosition_->x < currentMapRoom->mCenter.x)) goto L117;
                mAngleX = mTargetAngleX;
                mAngleY = mTargetAngleY;
                view->mAt = *wallPosition_;
                view->mAt.y = y;
                bool isMirroredFree = calcWallPosition(view, player, true, mZoom.getWallDistance());
                if (!isMirroredFree) {
                    f32 x29 = (f32)mTargetAngleY * -1.0f;
                    s32 v13 = toInt(x29);
                    if ((f32)v13 != x29 && !(0.0f <= x29)) v13--;
                    mTargetAngleY = v13;
                }
                (f32&)mAngleX = savedAngleX;
                (f32&)mAngleY = savedAngleY;
                view->mAt.x = atX;
                view->mAt.y = y;
                view->mAt.z = atZ;
                goto L117;
            }
            vector3.setSub(*wallPosition_, mVsGanonCenter);
            angle22 = getAngle(vector3.x, vector3.z) + (s32)(s32)0x80000000;
        } else {
            if (mIsFixedCameraOnActor) {
                vector5.setSub(mFixedPosition, mFixedCameraActorPosition);
                mTargetAngleY = getAngle(vector5.x, vector5.z);
                goto L117;
            }
            vector4.setSub(mFixedPosition, *wallPosition_);
            angle22 = getAngle(vector4.x, vector4.z);
        }
        mTargetAngleY = angle22;
    L117:;
        unk3C = 0;
        mWallAngleOffsetY = 0;
        goto L119;
    }
L60:;
    mTargetAngleX = degToAngle(mParam->mAngleX);
L66:;
    if (mParam->mIsAngleFixed) mTargetAngleY = mStartAngleY;
L119:;
    s32 v14 = 0;
    if (!mIsWallMode) {
        b5074 = mAngleY;
        s32 isCut = absAngle(&b5074);
        if ((u32)isCut < (u32)sModeCutAngle) goto L131;
        v14 = 1;
        sPlayerMgr->lockStick();
    } else {
        if (player->mIsPreWallIn) goto L131;
        v14 = 1;
    }
    targetAngleY = mTargetAngleY;
    mCurrentAngleX = mTargetAngleX;
    mCurrentAngleY = targetAngleY;
L131:;
    mZoom.setMode(mIsWallMode, v14);
    f32 atHeight = mAtHeight;
    f32 fovy = mZoom.mFovy;
    mWallDistance = mZoom.mDistance;
    mWallAtHeight = atHeight;
    mWallFovy = fovy;
    mCollisionPush.x = 0.0f;
    mCollisionPush.y = 0.0f;
    mCollisionPush.z = 0.0f;
    return v14;
}

void PlayerCamera::findFixedCamera(sead::Vector3f* playerPosition, s32 wallAngle)
{
    ActorBase** p6;
    ActorBase* p22;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** end = sActorMgr2->mTable.mEnd;
    ActorBase** p = sActorMgr2->findNextActor(cActorId_AreaFixedCamera, sActorMgr2->mTable.mActors);
    ActorBase** p2 = p;
    if (p != end) {
        for (;;) {
            p22 = *p2;
            p22 = sead::DynamicCast<AreaFixedCamera>(p22);
            if (p22) {
                bool camera = ((AreaFixedCamera*)p22)->getCamera(&mFixedPosition, &mIsFixedCameraOnActor, &mFixedCameraActorPosition, playerPosition, wallAngle);
                mHasFixedPosition = camera;
                if (camera) break;
            }
            ActorBase** p3 = sActorMgr->findNextActor(cActorId_AreaFixedCamera, &p2[1]);
            p2 = p3;
            if (p3 == end) goto L4B;
        }
        s32 fixedCameraId = mFixedCameraId;
        s32 id = p22->mId;
        if (fixedCameraId != 0 && id != fixedCameraId) {
            mHasReachedFixedDistance = false;
            mIsFixedCameraChanged = true;
        }
        mFixedCameraId = id;
        return;
    }
L4B:;
    mFixedCameraId = 0;
    mIsFixedCameraChanged = false;
    ActorMgr* sActorMgr3 = sActorMgr;
    ActorBase** p4 = sActorMgr3->findNextActor(cActorId_AreaFixedAngleCamera, sActorMgr3->mTable.mActors);
    ActorBase** p5 = p4;
    if (p4 != end) {
        do {
            ActorBase* p52 = *p5;
            ActorBase* actorBase = p52;
            p52 = sead::DynamicCast<AreaFixedAngleCamera>(p52);
            ActorBase* actorBase2 = p52;
            if (actorBase2) {
                bool camera7 = ((AreaFixedAngleCamera*)actorBase2)->getCamera(&mFixedAngleX, &mFixedDistance, playerPosition, wallAngle);
                mHasFixedAngle = camera7;
                if (camera7) break;
            }
            p6 = sActorMgr->findNextActor(cActorId_AreaFixedAngleCamera, &p5[1]);
            p5 = p6;
        } while (p6 != end);
    }
}

void PlayerCamera::hold()
{
    mIsHeld = true;
    mIsHoldRequested = true;
}

void PlayerCamera::release()
{
    if (!mIsHeld) return;
    mIsHoldRequested = true;
    mFollowRate = 0.0f;
    mIsHeld = false;
    mReleaseFrames = 0;
    mOffset.reset(true);
}

// Puts the camera where it belongs for what it looks at.
void PlayerCamera::calcPosition(CameraView* view, PlayerCameraInfo* player, bool isModeChanged, f32 distance, bool isAtOnce)
{
    if (!mIsWallMode) {
        mEdgeSide = 2;
        unk268 = 0;
        calcViewPosition(&view->mPosition, &view->mAt, mAngleX, mAngleY, distance);
    } else if (!isModeChanged) {
        calcWallPosition(view, player, false, distance);
    } else {
        calcWallPositionAtOnce(view, player, false, distance);
    }
    if (mIsWallMode) {
        unk100 = 0.0f;
    } else {
        SceneCameraParam* param = mParam;
        if (param->mIsHeightFixed && (!mUsesAddedDistance || !sCameraMgr->mIgnoresFixedHeight) && (!mTowerCamera || !mTurnsAroundTower)) {
            f32 addDistance2 = getAddDistance(true);
            f32 x13 = addDistance2 + (param->mDistance + mFloorHeight);
            if (!mIsAtFixedHeight) {
                if (view->mPosition.y >= x13) {
                    view->mPosition.y = x13;
                    mIsAtFixedHeight = true;
                }
            } else if (x13 > view->mAt.y) {
                view->mPosition.y = x13;
            }
        }
    }
}

void PlayerCamera::calcWallEntry(CameraView* view, PlayerCameraInfo* player, bool isModeChanged, f32 distance, f32 rate, f32 minStep, f32 maxStep, bool isAtOnce)
{
    s32 bd4[43];
    f32 x;
    copy<3>((void*)((s32)bd4 + 0x54), view);
    if (!isModeChanged) {
        calcWallPosition(view, player, false, distance);
    } else {
        calcWallPositionAtOnce(view, player, false, distance);
    }
    ((sead::Vector3f*)((s32)bd4 + 0x3C))->setSub(view->mPosition, view->mAt);
    ((sead::Vector3f*)((s32)bd4 + 0x30))->setSub(*(sead::Vector3f*)((s32)bd4 + 0x54), view->mAt);
    f32 x17 = field<f32>(bd4, 0x3C);
    f32 x18 = field<f32>(bd4, 0x44);
    field<f32>(bd4, 0x0) = x17;
    field<f32>(bd4, 0x4) = 0.0f;
    field<f32>(bd4, 0x8) = x18;
    f32 x19 = field<f32>(bd4, 0x30);
    f32 x20 = field<f32>(bd4, 0x38);
    field<f32>(bd4, 0xC) = x19;
    field<f32>(bd4, 0x10) = 0.0f;
    field<f32>(bd4, 0x14) = x20;
    f32 x21 = field<f32>(bd4, 0x34);
    f32 x22 = __builtin_sqrtf(x19 * x19 + 0.0f * 0.0f + x20 * x20);
    f32 x23 = x21 + (field<f32>(bd4, 0x40) - x21) * rate;
    crossProduct((sead::Vector3f*)((s32)bd4 + 0x48), (sead::Vector3f*)bd4, (sead::Vector3f*)((s32)bd4 + 0xC));
    f32 x28 = field<f32>(bd4, 0x48);
    f32 x29 = field<f32>(bd4, 0x4C);
    f32 x30 = field<f32>(bd4, 0x50);
    s32 v5 = getAngle(__builtin_sqrtf(x28 * x28 + x29 * x29 + x30 * x30), x17 * x19 + 0.0f * 0.0f + x18 * x20);
    field<s32>(bd4, 0x60) = 0;
    lerpAngle((s32*)((s32)bd4 + 0x60), v5, 0, rate);
    if (!mIsEntryTurnDone) {
        f32 x35 = sVector2Zero.x;
        f32 y = sVector2Zero.y;
        f32 x36 = (field<f32>(bd4, 0x8) - x35) * (field<f32>(bd4, 0xC) - y) - (field<f32>(bd4, 0x14) - x35) * (field<f32>(bd4, 0x0) - y);
        if (!(x36 < 0.0f)) {
            if (!(x36 > 0.0f)) goto L81;
            if (!mIsFirstEntryFrame) {
                if (!mIsEntryTurnPositive) goto LBB;
                goto L81;
            }
            mIsEntryTurnPositive = true;
        } else {
            f32 x37 = (f32)field<s32>(bd4, 0x60) * -1.0f;
            s32 v8 = toInt(x37);
            if ((f32)v8 != x37 && !(0.0f <= x37)) v8--;
            field<s32>(bd4, 0x60) = v8;
            if (!mIsFirstEntryFrame) {
                if (mIsEntryTurnPositive) goto LBB;
                goto L81;
            }
            mIsEntryTurnPositive = false;
        }
        mIsFirstEntryFrame = false;
        goto L81;
    LBB:;
        mIsEntryTurnDone = true;
        goto L84;
    L81:;
        if (!mIsEntryTurnDone) goto L85;
    }
L84:;
    field<s32>(bd4, 0x60) = 0;
L85:;
    makeQuat((sead::Quatf*)((s32)bd4 + 0x9C), &sead::Vector3f::ey, (f32)(u32)field<s32>(bd4, 0x60) * 1.4629181e-9f);
    makeMatrix((sead::Matrix33f*)((s32)bd4 + 0x64), (sead::Quatf*)((s32)bd4 + 0x9C));
    transformVector((sead::Vector3f*)((s32)bd4 + 0x1C), (sead::Matrix33f*)((s32)bd4 + 0x64), (sead::Vector3f*)bd4);
    f32 x50 = field<f32>(bd4, 0x1C);
    f32 x51 = field<f32>(bd4, 0x20);
    f32 x52 = field<f32>(bd4, 0x24);
    f32 x53 = __builtin_sqrtf(x50 * x50 + x51 * x51 + x52 * x52);
    if (x53 > 0.0f) {
        f32 x54 = (x22 + (__builtin_sqrtf(x17 * x17 + 0.0f * 0.0f + x18 * x18) - x22) * rate) / x53;
        field<f32>(bd4, 0x1C) = x50 * x54;
        field<f32>(bd4, 0x20) = x51 * x54;
        field<f32>(bd4, 0x24) = x52 * x54;
    }
    s32 v12 = field<s32>(bd4, 0x24);
    field<s32>(bd4, 0x90) = field<s32>(bd4, 0x1C);
    field<f32>(bd4, 0x94) = x23;
    field<s32>(bd4, 0x98) = v12;
    view->mPosition.setAdd(view->mAt, *(sead::Vector3f*)((s32)bd4 + 0x90));
    unk168 = field<s32>(bd4, 0x90);
    unk16C = field<f32>(bd4, 0x94);
    unk170 = field<s32>(bd4, 0x98);
    unk16C -= -0.8f;
}

void PlayerCamera::toggleWallMode()
{
    s32 v = !mIsWallMode ? 1 : 0;
    mIsWallMode = v;
    s16 vsGanonIndex = mVsGanonIndex;
    if (vsGanonIndex >= 0 && vsGanonIndex < 1) {
        if (mKeepsWallView) {
            if (mIsWallViewKept) {
                mIsWallMode = true;
            } else if (v == 0) {
                mIsWallMode = true;
                mIsEnteringWall = false;
                mIsWallViewKept = true;
                return;
            }
        }
        mIsWallViewKept = false;
    }
    bool isWallMode = mIsWallMode;
    mIsModeChanged = true;
    if (isWallMode) mIsFirstWallCalc = true;
    mIsFixedCameraChanged = false;
    sCameraMgr->mCamera->requestSceneParam(isWallMode);
}

void PlayerCamera::setTowerCamera(TagTowerCamera* towerCamera)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 towerCamera2 = (s32)mTowerCamera;
    mTowerCamera = towerCamera;
    if (towerCamera2 != 0) towerCamera2 = 1;
    TagTowerCamera* tagTowerCamera = towerCamera;
    if (tagTowerCamera) towerCamera = (TagTowerCamera*)1;
    if (((s32)towerCamera & ~towerCamera2) != 0) {
        MainCamera* camera = sCameraMgr->mCamera;
        f32 x = camera->mAt.x;
        f32 y = camera->mAt.y;
        vector2.z = camera->mAt.z;
        vector2.x = x;
        vector2.y = y;
        vector.setSub(vector2, mTowerCamera->mPosition);
        mTowerAngle = getAngle(vector.x, vector.z);
    }
}

void PlayerCamera::setVsGanon(s16 index, sead::Vector3f* center, bool keepsWallView)
{
    if (index < 0) {
        mVsGanonIndex = -1;
        mHasGanonPosition = false;
        mVsGanonAddDistance = 0.0f;
        return;
    }
    mVsGanonIndex = index;
    mVsGanonCenter.x = center->x;
    mVsGanonCenter.y = center->y;
    mVsGanonCenter.z = center->z;
    mKeepsWallView = keepsWallView;
}

// In field courses the camera shifts sideways so that the area that leads to the next room stays out of the picture.
void PlayerCamera::keepInsideRoomEdge(CameraView* view, PlayerCameraInfo* player)
{
    s32 b190[89];
    f32 x;
    s32 v18;
    f32 y;
    u8 edgeSide;
    f32 rate;
    if (!player) return;
    bool isField = isInField();
    if (isField && mUraOmoteOutFrames < 0 && mFissureView == cFissureView_Off) {
        AreaChangeScene* areaChangeScene = findAreaChange(&view->mPosition, false);
        if (areaChangeScene) {
            PlayerWallInfo* wallInfo = player->mWallInfo;
            f32 x5 = wallInfo->mNormal.x;
            field<f32>(b190, 0x78) = x5;
            field<s32>(b190, 0x7C) = bits(wallInfo->mNormal.y);
            f32 z = wallInfo->mNormal.z;
            field<f32>(b190, 0x80) = z;
            f32 x6 = view->mPosition.x - view->mAt.x;
            f32 x7 = view->mPosition.z - view->mAt.z;
            y = view->mAt.y;
            f32 y2 = view->mPosition.y;
            field<f32>(b190, 0xE0) = 0.0f;
            field<f32>(b190, 0xE4) = y2 - y;
            field<f32>(b190, 0xE8) = __builtin_sqrtf(x6 * x6 + x7 * x7);
            s32 wallAngle = getAngle(x5, z);
            sead::Vector3f* areaBox = &areaChangeScene->mBody->mShape->mMin;
            s32 edgeAngle = field<f32>(areaBox, 0xC) - areaBox->x > field<f32>(areaBox, 0x14) - areaBox->z ? 0x40000000 : 0;
            field<s32>(b190, 0xC) = wallAngle - edgeAngle;
            s32 angleToEdge = absAngle((s32*)((s32)b190 + 0xC));
            if ((u32)(angleToEdge + (s32)(s32)0xC5B05B04) < 0xB60B609) return;
            if ((u32)angleToEdge > 0x40000000) {
                edgeAngle += (s32)(s32)0x80000000;
                field<s32>(b190, 0x84) = wallAngle - edgeAngle;
                absAngle((s32*)((s32)b190 + 0x84));
            }
            makeQuat((sead::Quatf*)((s32)b190 + 0xF0), &sead::Vector3f::ey, edgeAngle);
            makeRotation((sead::Matrix34f*)((s32)b190 + 0xB0), (sead::Quatf*)((s32)b190 + 0xF0));
            transformPoint((sead::Vector3f*)((s32)b190 + 0xE0), (sead::Matrix34f*)((s32)b190 + 0xB0), (sead::Vector3f*)((s32)b190 + 0xE0));
            ((sead::Vector3f*)((s32)b190 + 0x114))->setAdd(view->mAt, *(sead::Vector3f*)((s32)b190 + 0xE0));
            field<s32>(b190, 0x78) = bits(sead::Vector3f::ez.x);
            field<s32>(b190, 0x7C) = bits(sead::Vector3f::ez.y);
            field<s32>(b190, 0x80) = bits(sead::Vector3f::ez.z);
            transformPoint((sead::Vector3f*)((s32)b190 + 0x78), (sead::Matrix34f*)((s32)b190 + 0xB0), (sead::Vector3f*)((s32)b190 + 0x78));
            s32 halfFovy = toInt(mWallFovy * 0.5f * 11930465.0f);
            f32* p = &sSinCosTable[((u32)halfFovy >> 0x18) * 4];
            s32 halfAngleX = getAngle((*p + p[1] * ((f32)(u32)(halfFovy & 0xFFFFFF) * 5.9604645e-8f)) / (p[2] + p[3] * ((f32)(u32)(halfFovy & 0xFFFFFF) * 5.9604645e-8f)) * 1.6666666f, 1.0f);
            ((sead::Vector3f*)((s32)b190 + 0xA4))->setSub(view->mAt, *(sead::Vector3f*)((s32)b190 + 0x114));
            crossProduct((sead::Vector3f*)((s32)b190 + 0x144), (sead::Vector3f*)((s32)b190 + 0xA4), &sead::Vector3f::ey);
            ((sead::Vector3f*)((s32)b190 + 0x144))->normalize();
            crossProduct((sead::Vector3f*)((s32)b190 + 0x138), (sead::Vector3f*)((s32)b190 + 0x144), (sead::Vector3f*)((s32)b190 + 0xA4));
            ((sead::Vector3f*)((s32)b190 + 0x138))->normalize();
            makeQuat((sead::Quatf*)((s32)b190 + 0x150), (sead::Vector3f*)((s32)b190 + 0x138), halfAngleX);
            makeRotation((sead::Matrix34f*)((s32)b190 + 0xB0), (sead::Quatf*)((s32)b190 + 0x150));
            makeQuat((sead::Quatf*)((s32)b190 + 0x150), (sead::Vector3f*)((s32)b190 + 0x138), -halfAngleX);
            makeRotation((sead::Matrix34f*)((s32)b190 + 0xE0), (sead::Quatf*)((s32)b190 + 0x150));
            transformPoint((sead::Vector3f*)((s32)b190 + 0x120), (sead::Matrix34f*)((s32)b190 + 0xB0), (sead::Vector3f*)((s32)b190 + 0xA4));
            transformPoint((sead::Vector3f*)((s32)b190 + 0x12C), (sead::Matrix34f*)((s32)b190 + 0xE0), (sead::Vector3f*)((s32)b190 + 0xA4));
            mEdgeNormal.x = field<f32>(b190, 0x78);
            mEdgeNormal.y = field<f32>(b190, 0x7C);
            mEdgeNormal.z = field<f32>(b190, 0x80);
            f32 x72 = field<f32>(b190, 0x78);
            field<f32>(b190, 0x88) = x72;
            f32 x73 = field<f32>(b190, 0x7C);
            field<f32>(b190, 0x8C) = x73;
            f32 x74 = field<f32>(b190, 0x80);
            field<f32>(b190, 0x90) = x74;
            field<f32>(b190, 0x94) = x72 * view->mAt.x + x73 * view->mAt.y + x74 * view->mAt.z;
            new ((void*)((s32)b190 + 16)) CollisionShapePlane((Plane*)((s32)b190 + 0x88));
            ((CollisionShape*)((s32)b190 + 16))->update();
            u8 prevSide = mEdgeSide;
            sead::Vector3f* vector3f2 = &areaChangeScene->mBody->mShape->mMin;
            field<s32>(b190, 0x84) = (s32)vector3f2;
            if (prevSide == 1) {
                field<s32>(b190, 0x0) = (s32)b190 + 0x12C;
                field<s32>(b190, 0x4) = (s32)b190 + 0xA4;
                field<s32>(b190, 0x8) = (s32)b190 + 16;
                field<s32>(b190, 0xC) = 1;
                v18 = calcEdgeOffset((sead::Vector3f*)((s32)b190 + 0x98), (sead::BoundBox3f*)field<s32>(b190, 0x84), (sead::Vector3f*)((s32)b190 + 0x114), (sead::Vector3f*)field<s32>(b190, 0x0), (sead::Vector3f*)field<s32>(b190, 0x4), (CollisionShape*)field<s32>(b190, 0x8), field<s32>(b190, 0xC));
                if (v18 != 2) goto L118;
                field<s32>(b190, 0x0) = (s32)b190 + 0x120;
                field<s32>(b190, 0x4) = (s32)b190 + 0xA4;
                field<s32>(b190, 0x8) = (s32)b190 + 16;
                field<s32>(b190, 0xC) = 0;
                v18 = calcEdgeOffset((sead::Vector3f*)((s32)b190 + 0x98), (sead::BoundBox3f*)field<s32>(b190, 0x84), (sead::Vector3f*)((s32)b190 + 0x114), (sead::Vector3f*)field<s32>(b190, 0x0), (sead::Vector3f*)field<s32>(b190, 0x4), (CollisionShape*)field<s32>(b190, 0x8), field<s32>(b190, 0xC));
                if (v18 != 2) goto L118;
            } else {
                field<s32>(b190, 0x0) = (s32)b190 + 0x120;
                field<s32>(b190, 0x4) = (s32)b190 + 0xA4;
                field<s32>(b190, 0x8) = (s32)b190 + 16;
                field<s32>(b190, 0xC) = 0;
                v18 = calcEdgeOffset((sead::Vector3f*)((s32)b190 + 0x98), (sead::BoundBox3f*)vector3f2, (sead::Vector3f*)((s32)b190 + 0x114), (sead::Vector3f*)field<s32>(b190, 0x0), (sead::Vector3f*)field<s32>(b190, 0x4), (CollisionShape*)field<s32>(b190, 0x8), field<s32>(b190, 0xC));
                if (v18 != 2) goto L118;
                field<s32>(b190, 0x0) = (s32)b190 + 0x12C;
                field<s32>(b190, 0x4) = (s32)b190 + 0xA4;
                field<s32>(b190, 0x8) = (s32)b190 + 16;
                field<s32>(b190, 0xC) = 1;
                v18 = calcEdgeOffset((sead::Vector3f*)((s32)b190 + 0x98), (sead::BoundBox3f*)field<s32>(b190, 0x84), (sead::Vector3f*)((s32)b190 + 0x114), (sead::Vector3f*)field<s32>(b190, 0x0), (sead::Vector3f*)field<s32>(b190, 0x4), (CollisionShape*)field<s32>(b190, 0x8), field<s32>(b190, 0xC));
                if (v18 != 2) goto L118;
            }
            edgeSide = mEdgeSide;
            field<s32>(b190, 0x0) = (s32)b190 + 0xA4;
            field<s32>(b190, 0xC) = edgeSide;
            field<s32>(b190, 0x4) = (s32)b190 + 0xA4;
            field<s32>(b190, 0x8) = (s32)b190 + 16;
            v18 = calcEdgeOffset((sead::Vector3f*)((s32)b190 + 0x98), (sead::BoundBox3f*)field<s32>(b190, 0x84), (sead::Vector3f*)((s32)b190 + 0x114), (sead::Vector3f*)field<s32>(b190, 0x0), (sead::Vector3f*)field<s32>(b190, 0x4), (CollisionShape*)field<s32>(b190, 0x8), field<s32>(b190, 0xC));
        L118:;
            s32 v24 = 1;
            if (mEdgeSide != v18) {
                mEdgeSide = v18;
                unk268 = 0;
                mFollowsEdgeAtOnce = false;
                if (!mIsEnteringWall && mHadNoEdgeSide) {
                    v24 = 0;
                    mHadNoEdgeSide = false;
                }
            }
            if (v18 == 2) {
                if (!mIsEdgeResetNeeded && mIsEnteringWall) mHadNoEdgeSide = true;
            } else {
                f32 x99 = field<f32>(b190, 0x98);
                f32 x100 = field<f32>(b190, 0x9C);
                f32 x101 = field<f32>(b190, 0xA0);
                f32 x102 = __builtin_sqrtf(x99 * x99 + x100 * x100 + x101 * x101);
                f32 x103 = x102 - 0.005f;
                if (x103 < 0.0f) x103 = 0.0f;
                if (x102 > 0.0f) {
                    f32 x104 = x103 / x102;
                    field<f32>(b190, 0x98) = x99 * x104;
                    field<f32>(b190, 0x9C) = x100 * x104;
                    field<f32>(b190, 0xA0) = x101 * x104;
                }
                if (!mIsEnteringWall) {
                    s16 v25 = unk268;
                    if (v25 == 0) {
                        if (v24 != 0) {
                            mScreenEdgeOffset.x = 0.0f;
                            mScreenEdgeOffset.y = 0.0f;
                            mScreenEdgeOffset.z = 0.0f;
                        }
                    } else if (v25 < 0) {
                        goto L15D;
                    }
                    unk268 = v25 + 1;
                L15D:;
                    f32 x105 = mFollowsEdgeAtOnce ? 1.0f : 0.001f;
                    s16 v26 = unk268;
                    if (v26 >= 0) {
                        rate = x105;
                        if (!(rate > 1.0f)) {
                            if (bits(rate) != 0x3F800000) goto L177;
                            goto L174;
                        }
                    }
                    rate = 1.0f;
                L174:;
                    if (x105 < 1.0f) goto L17B;
                L177:;
                    if (x105 < 1.0f || v26 < 2) goto L17D;
                L17B:;
                    unk268 = v26 - 1;
                L17D:;
                    if (unk268 < 0) {
                        chaseRate(&mScreenEdgeOffset, *(sead::Vector3f*)((s32)b190 + 0x98), rate, 0.001f, 3.40282347e38f);
                        unk268 = 0x2710;
                    } else {
                        chaseRate(&mScreenEdgeOffset, *(sead::Vector3f*)((s32)b190 + 0x98), rate, 0.001f, 0.09f);
                    }
                    f32 x115 = field<f32>(b190, 0x98);
                    f32 z2 = mScreenEdgeOffset.z;
                    f32 x116 = field<f32>(b190, 0x9C);
                    f32 x117 = field<f32>(b190, 0xA0);
                    f32 y3 = mScreenEdgeOffset.y;
                    f32 x118 = mScreenEdgeOffset.x;
                    if (__builtin_sqrtf(x118 * x118 + y3 * y3 + z2 * z2) > __builtin_sqrtf(x115 * x115 + x116 * x116 + x117 * x117)) {
                        mScreenEdgeOffset.x = x115;
                        mScreenEdgeOffset.y = field<f32>(b190, 0x9C);
                        mScreenEdgeOffset.z = field<f32>(b190, 0xA0);
                    }
                    mFollowRate = 0.0f;
                } else {
                    if (mIsEdgeResetNeeded) {
                        mScreenEdgeOffset.x = 0.0f;
                        mScreenEdgeOffset.y = 0.0f;
                        mScreenEdgeOffset.z = 0.0f;
                        mIsEdgeResetNeeded = false;
                    }
                    if (!mHadNoEdgeSide) {
                        chaseRate(&mScreenEdgeOffset, *(sead::Vector3f*)((s32)b190 + 0x98), 0.01f, 0.01f, 3.0f);
                    } else {
                        mScreenEdgeOffset.x = field<f32>(b190, 0x98);
                        mScreenEdgeOffset.y = field<f32>(b190, 0x9C);
                        mScreenEdgeOffset.z = field<f32>(b190, 0xA0);
                    }
                    unk268 = -1;
                }
                if (!mFollowsEdgeAtOnce) {
                    f32 x123 = field<f32>(b190, 0x98);
                    f32 x124 = field<f32>(b190, 0x9C);
                    f32 x125 = field<f32>(b190, 0xA0);
                    if (__builtin_sqrtf(x123 * x123 + x124 * x124 + x125 * x125) < 0.001f) mFollowsEdgeAtOnce = true;
                }
                view->mPosition.setAdd(view->mPosition, mScreenEdgeOffset);
                view->mAt.setAdd(view->mAt, mScreenEdgeOffset);
                if (!mIsEnteringWall) {
                    s8 edgeFrames = mEdgeFrames;
                    if (edgeFrames < 0xF) mEdgeFrames = edgeFrames + 1;
                }
                f32 x134 = 0.85f + 0.14999998f * ((f32)mEdgeFrames * 0.06666667f);
                if (x134 < 0.9999f) {
                    s8 keepInViewFrames = mKeepInViewFrames;
                    if (keepInViewFrames < 8) mKeepInViewFrames = keepInViewFrames + 1;
                    copy<3>((void*)((s32)b190 + 0xE8), sPlayerMgr->mPlayerPosition);
                    f32 modeAtHeight = mZoom.getModeAtHeight(false);
                    field<f32>(b190, 0xEC) = modeAtHeight + field<f32>(b190, 0xEC);
                    field<s32>(b190, 0x0) = (s32)b190 + 0xE8;
                    field<s32>(b190, 0x4) = 0;
                    bool v33 = sCameraMgr->isInViewFrom((sead::Vector2f*)((s32)b190 + 0xE0), &view->mAt, &view->mPosition, x134, x134, 0.0f, (sead::Vector3f*)field<s32>(b190, 0x0), (sead::Vector3f*)field<s32>(b190, 0x4));
                    if (!v33) {
                        f32 x139 = (f32)mKeepInViewFrames * 0.125f;
                        ((sead::Vector3f*)((s32)b190 + 0xB0))->setSub(view->mAt, *(sead::Vector3f*)((s32)b190 + 0xE8));
                        field<f32>(b190, 0xB4) = 0.0f;
                        s32 v35 = field<s32>(b190, 0xB8);
                        f32 x144 = field<f32>(b190, 0xE0);
                        f32 x145 = field<f32>(b190, 0xE4);
                        field<s32>(b190, 0x0) = field<s32>(b190, 0xB0);
                        field<f32>(b190, 0x4) = 0.0f;
                        field<s32>(b190, 0x8) = v35;
                        if (!(x144 < x145)) x144 = x145;
                        ((sead::Vector3f*)b190)->setMul(*(sead::Vector3f*)b190, x144);
                        ((sead::Vector3f*)((s32)b190 + 0xF4))->setSub(*(sead::Vector3f*)b190, *(sead::Vector3f*)((s32)b190 + 0xB0));
                        copy<3>((void*)((s32)b190 + 0xD4), (void*)((s32)b190 + 0xF4));
                        ((sead::Vector3f*)((s32)b190 + 0xF4))->setMul(*(sead::Vector3f*)((s32)b190 + 0xD4), x139);
                        copy<3>((void*)((s32)b190 + 0xBC), (void*)((s32)b190 + 0xF4));
                        ((sead::Vector3f*)((s32)b190 + 0xF4))->setAdd(*(sead::Vector3f*)((s32)b190 + 0xBC), *(sead::Vector3f*)((s32)b190 + 0xB0));
                        copy<3>(b190, (void*)((s32)b190 + 0xF4));
                        ((sead::Vector3f*)((s32)b190 + 0xC8))->setSub(view->mPosition, view->mAt);
                        view->mAt.setAdd(*(sead::Vector3f*)((s32)b190 + 0xE8), *(sead::Vector3f*)b190);
                        view->mPosition.setAdd(view->mAt, *(sead::Vector3f*)((s32)b190 + 0xC8));
                    }
                }
                mOffset.reset(false);
            }
        }
        mEdgePosition = view->mPosition;
        mEdgeAt = view->mAt;
    }
}

f32 PlayerCamera::calcCircumcircle(sead::Vector3f* outCenter, sead::Vector3f* a, sead::Vector3f* b, sead::Vector3f* c)
{
    sead::Vector3f vector14;
    sead::Vector3f vector13;
    sead::Vector3f vector12;
    sead::Vector3f vector11;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    vector7.setSub(*c, *b);
    vector6.setSub(*a, *c);
    vector3.setSub(*b, *a);
    f32 x13 = vector3.x;
    f32 x14 = vector7.x;
    f32 y = vector7.y;
    f32 y2 = vector3.y;
    f32 z = vector7.z;
    f32 z2 = vector6.z;
    f32 z3 = vector3.z;
    f32 x15 = vector6.x;
    f32 y3 = vector6.y;
    f32 x16 = x15 * x13 + y3 * y2 + z2 * z3;
    f32 x17 = x14 * x15 + y * y3 + z * z2;
    f32 x18 = x13 * x14 + y2 * y + z3 * z;
    f32 x19 = x18 * x17 + x17 * x16;
    f32 x20 = x19 + x16 * x18;
    vector.setMul(*a, x17 * x16 + x16 * x18);
    vector5 = vector;
    vector10.setMul(*b, x16 * x18 + x18 * x17);
    vector9 = vector10;
    vector11.setMul(*c, x19);
    vector2 = vector11;
    vector12.setAdd(vector5, vector9);
    vector8 = vector12;
    vector13.setAdd(vector8, vector2);
    vector4 = vector13;
    vector14.setDiv(vector4, x20 * 2.0f);
    *outCenter = vector14;
    return __builtin_sqrtf((-x16 + -x18) * (-x18 + -x17) * (-x17 + -x16) / x20) * 0.5f;
}

s32 PlayerCamera::calcWallAngleX()
{
    f32 x = 8.381903e-8f;
    f32 x2 = (f32)(u32)mAngleXStart * x;
    f32 x3 = (f32)(u32)mTargetAngleX * x;
    f32 x4 = x3 - x2;
    if (x4 > 180.0f) {
        x2 += 360.0f;
    } else if (x4 < -180.0f) {
        x3 += 360.0f;
    }
    s32 angleXStartSpeed = mAngleXStartSpeed;
    f32 angleXEndFrame = mAngleXEndFrame;
    f32 x5 = (f32)(u32)angleXStartSpeed;
    if (angleXStartSpeed < 0) {
        x = x5 * x;
        x5 = x - 360.0f;
    }
    f32 angleXFrame = mAngleXFrame;
    if (angleXStartSpeed >= 0) x5 *= x;
    f32 angleXStartFrame = mAngleXStartFrame;
    f32 x6 = (angleXFrame - angleXStartFrame) / (angleXEndFrame - angleXStartFrame);
    f32 x7 = x6 * x6 - x6;
    f32 x8 = x6 * x6 - x7 * x6 * 2.0f;
    return degToAngle(x2 - x8 * x2 + x8 * x3 + (x7 * x6 - x7) * x5 + x7 * x6 * 0.0f);
}

void PlayerCamera::startRoomScroll(sead::Vector3f* outAt, s32* outAngleY)
{
    sead::Vector3f vector11;
    sead::Quatf quatf2;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    s32 b180[26];
    Plane plane;
    sead::Vector3f vector7;
    sead::BoundBox3f boundBox3f;
    sead::Vector3f vector6;
    sead::Matrix34f matrix2;
    sead::Matrix34f matrix;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    sead::Quatf quatf;
    f32 x;
    f32 y;
    f32 z;
    f32 x5;
    f32 z3;
    vector8 = mEdgePosition;
    vector9 = mEdgeAt;
    *outAngleY = 0;
    AreaChangeScene* areaChangeScene = findAreaChange(&vector8, true);
    if (areaChangeScene) {
        sead::Vector3f* vector3f = &areaChangeScene->mBody->mShape->mMin;
        copy<6>(&boundBox3f, vector3f);
        vector5 = vector8;
        s32 v2 = *sPlayerMgr->mPlayerAngle + 0x20000000;
        if ((s32)((u32)v2 >> 0x1E) != 0) {
            if ((s32)((u32)v2 >> 0x1E) == 1) {
                x5 = field<f32>(vector3f, 0xC);
            } else {
                if ((s32)((u32)v2 >> 0x1E) == 2) {
                    z = vector3f->z;
                    goto L31;
                }
                if ((s32)((u32)v2 >> 0x1E) != 3) goto L34;
                x5 = vector3f->x;
            }
            vector5.x = x5;
            goto L34;
        }
        z = field<f32>(vector3f, 0x14);
    L31:;
        vector5.z = z;
    L34:;
        ((sead::Vector3f*)b180)->setSub(vector5, vector8);
        copy<3>(&vector7, b180);
        vector9.setAdd(vector9, vector7);
        f32 x14 = vector5.x;
        vector11.x = x14;
        vector11.y = vector5.y;
        f32 z2 = vector5.z;
        vector11.z = z2;
        if ((s32)((u32)v2 >> 0x1E) != 0) {
            if ((s32)((u32)v2 >> 0x1E) != 1) {
                if ((s32)((u32)v2 >> 0x1E) == 2) goto L50;
                if ((s32)((u32)v2 >> 0x1E) != 3) goto L87;
            }
            f32 x20 = vector9.x;
            if (x20 == x14) goto L87;
            f32 z4 = vector9.z;
            vector9.x = x14;
            f32 x21 = __builtin_sqrtf((x14 - x20) * (x14 - x20) + (z2 - z4) * (z2 - z4));
            f32 x22 = z4 + x21;
            f32 x23 = x22 - z2;
            f32 x24 = z4 - x21 - z2;
            if (!(x23 > 0.0f)) x23 = -x23;
            if (!(x24 > 0.0f)) x24 = -x24;
            if (!(x23 < x24)) x22 = z4 - x21;
            vector11.z = x22;
            goto L87;
        }
    L50:;
        z3 = vector9.z;
        if (z3 != z2) {
            f32 x15 = vector9.x;
            vector9.z = z2;
            f32 x16 = __builtin_sqrtf((x14 - x15) * (x14 - x15) + (z2 - z3) * (z2 - z3));
            f32 x17 = x15 + x16;
            f32 x18 = x17 - x14;
            f32 x19 = x15 - x16 - x14;
            if (!(x18 > 0.0f)) x18 = -x18;
            if (!(x19 > 0.0f)) x19 = -x19;
            if (!(x18 < x19)) x17 = x15 - x16;
            vector11.x = x17;
        }
    L87:;
        s32 v3 = toInt(mWallFovy * 0.5f * 11930465.0f);
        f32* p = &sSinCosTable[((u32)v3 >> 0x18) * 4];
        s32 v4 = getAngle((*p + p[1] * ((f32)(u32)(v3 & 0xFFFFFF) * 5.9604645e-8f)) / (p[2] + p[3] * ((f32)(u32)(v3 & 0xFFFFFF) * 5.9604645e-8f)) * 1.6666666f, 1.0f);
        vector6.setSub(vector9, vector11);
        crossProduct(&vector10, &vector6, &sead::Vector3f::ey);
        vector10.normalize();
        crossProduct(&vector, &vector10, &vector6);
        vector.normalize();
        makeQuat(&quatf, &vector, v4);
        makeRotation(&matrix2, &quatf);
        makeQuat(&quatf2, &vector, -v4);
        makeRotation(&matrix, &quatf2);
        transformPoint(&vector3, &matrix2, &vector6);
        transformPoint(&vector2, &matrix, &vector6);
        f32 x69 = mEdgeNormal.x;
        plane.mNormal.x = x69;
        y = mEdgeNormal.y;
        plane.mNormal.y = y;
        f32 z5 = mEdgeNormal.z;
        plane.mNormal.z = z5;
        plane.mDistance = x69 * vector9.x + y * vector9.y + z5 * vector9.z;
        new (b180) CollisionShapePlane(&plane);
        ((CollisionShape*)b180)->update();
        if (mEdgeSide == 1) {
            calcEdgeOffset(&vector4, &boundBox3f, &vector11, &vector3, &vector6, (CollisionShape*)b180, 0);
        } else {
            calcEdgeOffset(&vector4, &boundBox3f, &vector11, &vector2, &vector6, (CollisionShape*)b180, 1);
        }
        vector9.setAdd(vector9, vector4);
        s32 angle5 = getAngle(mEdgeNormal.x, mEdgeNormal.z);
        *outAngleY = angle5 - sCameraMgr->mCamera->mAngleY;
        mTargetAngleY = angle5;
        mFollowsEdgeAtOnce = true;
    }
    outAt->x = vector9.x;
    outAt->y = vector9.y;
    outAt->z = vector9.z;
}

void PlayerCamera::setVsGanonAddDistance(f32 distance)
{
    mVsGanonAddDistance = distance;
}

void PlayerCamera::setGanonPosition(sead::Vector3f* position)
{
    mHasGanonPosition = true;
    mGanonPosition.x = position->x;
    mGanonPosition.y = position->y;
    mGanonPosition.z = position->z;
}

void PlayerCamera::resume()
{
    mOffset.reset(false);
    mOffset.mIsJustResumed = true;
    mCurrentAngleX = mTargetAngleX;
    mCurrentAngleY = mTargetAngleY;
    CameraMgr* sCameraMgr2 = sCameraMgr;
    if (sCameraMgr2 && sCameraMgr2->mHasResumeAngleY) {
        s32 resumeAngleY = sCameraMgr2->mResumeAngleY;
        sCameraMgr2->mHasResumeAngleY = false;
        mCurrentAngleY = resumeAngleY;
        mTurnsAroundTower = true;
        mTargetAngleY = resumeAngleY;
        mAngleY = resumeAngleY;
    }
    f32 followRate = mFollowRate;
    mFollowRate = 1.0f;
    mIsJustStarted = true;
    mResumeFollowRate = followRate;
}

void PlayerCamera::start(CameraView* view, s32 angleY, PlayerCameraInfo* player)
{
    sead::Vector3f vector;
    f32 x;
    f32 distance2;
    mAtHeight = mZoom.getAtHeight(player);
    reset(angleY);
    mVsGanonTargetAngleY = 0;
    mVsGanonAngleY = 0;
    mAddDistanceFrames = -1;
    mAddDistanceDuration = 1.0f;
    sead::Vector3f* position = player->mPosition;
    view->mAt.x = position->x;
    view->mAt.y = position->y;
    view->mAt.z = position->z;
    if (mIsWallMode && mHasFixedPosition) mOffset.reset(false);
    mOffset.get(&vector, !mIsWallMode ? 1 : 0, NULL);
    view->mAt.setAdd(view->mAt, vector);
    view->mAt.y = view->mAt.y + (mIsWallMode ? mWallAtHeight : mAtHeight);
    if (!mIsWallMode) {
        SceneCameraParam* param = mParam;
        if (param->mIsHeightFixed && (!mUsesAddedDistance || !sCameraMgr->mIgnoresFixedHeight)) {
            f32 distance = param->mDistance;
            f32 addDistance2 = getAddDistance(false);
            distance2 = distance + addDistance2 + player->mFloorHeight - view->mAt.y;
            if (distance2 > 0.0f) goto L48;
            distance2 = -distance2;
            goto L48;
        }
    }
    distance2 = mZoom.mDistance;
L48:;
    applyRoomLimit(&view->mAt, &view->mAt, NULL, distance2);
    calcPosition(view, NULL, true, mZoom.mDistance, true);
    view->mFovy = mZoom.mFovy;
}

bool PlayerCamera::onViewContact(ContactInfo* contact)
{
    f32 x;
    u16 attribute = contact->mAttribute;
    if ((attribute & 0x800) == 0 && (attribute & 0x1F) != 6 && (attribute & 0x7E0) != 0x1C0) {
        s32 v = (s32)sActorMgr->mTable.findById(contact->mOtherId);
        if (v != 0) {
            s32 actorId = ((Actor*)v)->getActorId();
            if (actorId == cActorId_MapFloatRoom || actorId == cActorId_MapFloatFloor || actorId == cActorId_MapFloatAlways || actorId == cActorId_MapPartsMove || actorId == cActorId_ObjSandPillar || actorId == cActorId_MojLavaUp || contact->mNormal.x * mViewDirection.x + contact->mNormal.y * mViewDirection.y + contact->mNormal.z * mViewDirection.z >= -0.1f) return false;
            x = contact->mPosition.x - mViewLineStart.x;
            f32 x2 = contact->mPosition.y - mViewLineStart.y;
            s32 v2 = 0;
            f32 x3 = contact->mPosition.z - mViewLineStart.z;
            f32 nearestContactDistanceSq = mNearestContactDistanceSq;
            f32 x4 = x * x + x2 * x2 + x3 * x3;
            if (0.0f > nearestContactDistanceSq || nearestContactDistanceSq > x4) {
                v2 = 1;
                f32 x5 = mIsCheckingSides ? 0.62f : 0.2f;
                if (x5 * x5 > x4) {
                    u16 attribute2 = contact->mAttribute;
                    if ((attribute2 & 0x1F) == 4) {
                        s32 v3 = (u32)(attribute2 & 0x7E0) >> 5;
                        if (v3 == 5 || v3 == 2) return false;
                    }
                }
            }
            if (mStopsAtFirstContact) sCollisionMgr->mIsCheckStopped = true;
            if (v2 == 0) return false;
            mNearestContactDistanceSq = x4;
            mNearestContact = contact->mPosition;
            v = 1;
        }
        return v;
    }
    return false;
}

// While no focus is set the loop runs once; with one it runs again if the player would leave the picture.
static f32 sinOf(s32 angle)
{
    f32* entry = &sSinCosTable[((u32)angle >> 24) * 4];
    return entry[0] + entry[1] * ((angle & 0xFFFFFF) * (1.0f / 0x1000000));
}

static f32 abs(f32 value)
{
    return value > 0.0f ? value : -value;
}

template <class T>
static T clamp(T value, T min, T max)
{
    return value < min ? min : value > max ? max : value;
}

static f32 length(const sead::Vector3f& vector)
{
    return __builtin_sqrtf(vector.x * vector.x + vector.y * vector.y + vector.z * vector.z);
}

static bool isZero(const sead::Vector3f& vector)
{
    return vector.x == 0.0f && vector.y == 0.0f && vector.z == 0.0f;
}

static void moveToward(sead::Vector3f* value, const sead::Vector3f& target, f32 rate)
{
    value->x += (target.x - value->x) * rate;
    value->y += (target.y - value->y) * rate;
    value->z += (target.z - value->z) * rate;
}

static void moveToward(f32* value, f32 target, f32 step)
{
    if (*value < target) {
        f32 next = *value + step;
        *value = target <= next || *value > next ? target : next;
    } else if (*value > target) {
        f32 next = *value - step;
        *value = next <= target || next > *value ? target : next;
    }
}

static bool isAcute(s32 angle)
{
    return (u32)absAngle(&angle) < (u32)degToAngle(90.0f);
}

static f32 divideAngle(u32 angle, s32 divisor)
{
    return (f32)(angle / divisor) + (f32)(angle % divisor) / (f32)divisor;
}

static bool isEmpty(const CameraFocus& focus)
{
    return focus.mMin.x > focus.mMax.x || focus.mMin.y > focus.mMax.y || focus.mMin.z > focus.mMax.z;
}

// The kinds where the camera goes ahead of the player.
static bool hasOffset(u8 kind)
{
    return kind == 0 || kind == 4 || kind == 5 || kind == 6;
}

static bool isVsGanon(const PlayerCamera* camera)
{
    return camera->mVsGanonIndex >= 0 && camera->mVsGanonIndex < 1;
}

static bool isHeightFixed(const PlayerCamera* camera)
{
    return camera->mParam->mIsHeightFixed && !(camera->mUsesAddedDistance && sCameraMgr->mIgnoresFixedHeight);
}

// How far the camera is from a point below it when it stays at one height above the floor.
static f32 getFixedHeightDistance(PlayerCamera* camera, f32 y)
{
    return abs(camera->getAddDistance(true) + (camera->mParam->mDistance + camera->mFloorHeight) - y);
}

static f32 getTowerAtHeight(const TowerCameraParam* param)
{
    f32 y = sPlayerMgr->mPlayerPosition->y;
    if (y <= param->mBottomHeight) return param->mLowAtHeight;
    if (param->mBottomHeight + param->mBlendHeight >= y) {
        return param->mLowAtHeight + (param->mAtHeight - param->mLowAtHeight) * ((y - param->mBottomHeight) / param->mBlendHeight);
    }
    return param->mAtHeight;
}

static void updateAddDistance(PlayerCamera* camera)
{
    f32 prevAddDistance = camera->mAddDistance;
    camera->mAddDistance = camera->getAddDistance(false);
    camera->mCurrentAddDistance = camera->getAddDistance(true);
    f32 prevAddAngleX = camera->mAddAngleX;
    camera->mAddAngleX = camera->getAddAngleX(false);
    camera->mCurrentAddAngleX = camera->getAddAngleX(true);
    bool wasHeightFixed = camera->mIsHeightFixed;
    camera->mIsHeightFixed = isHeightFixed(camera);

    if (camera->mAddDistanceFrames == -1) {
        camera->mAddDistanceFrames = -2;
    } else if (camera->mAddDistance != prevAddDistance || camera->mAddAngleX != prevAddAngleX || camera->mIsHeightFixed != wasHeightFixed) {
        camera->mAddDistanceDuration = camera->mAddDistanceFrames >= 0 ? 30.0f : 1.0f;
        camera->mStartAddDistance = prevAddDistance;
        camera->mAddDistanceFrames = 0;
        camera->mCurrentAddDistance = camera->getAddDistance(true);
        camera->mStartAddAngleX = prevAddAngleX;
        camera->mCurrentAddAngleX = camera->getAddAngleX(true);
    } else if (camera->mAddDistanceFrames < 0) {
        camera->mAddDistanceDuration = 1.0f;
        camera->mAddDistanceFrames = 0;
    } else {
        camera->mAddDistanceFrames++;
    }
}

static void updateFissureSide(PlayerCamera* camera, PlayerCameraInfo* player, FissureSide prevSide)
{
    sead::Vector3f* position = sPlayerMgr->mPlayerPosition;
    s32 angle = *sPlayerMgr->mPlayerAngle;
    switch (camera->mFissureView) {
    case cFissureView_Search: {
        s32 side = sCameraMgr->findFissure(position, angle, NULL, 6.7599993f, true);
        if (side == cFissureSide_None || side == cFissureSide_Near) side = sCameraMgr->findFissure(position, angle + 0x80000000, NULL, 13.25f, false);
        if (side == cFissureSide_Front || side == cFissureSide_Back) {
            camera->mFissureView = cFissureView_On;
            camera->mFissureSide = (FissureSide)side;
            camera->mFissureFrames = 0;
        }
        break;
    }
    case cFissureView_On:
        camera->mFissureSide = prevSide;
        if (camera->mFissureFrames < 0xFF) camera->mFissureFrames++;
        break;
    default: {
        s32 wallAngle = getAngle(player->mWallInfo->mNormal.x, player->mWallInfo->mNormal.z);
        camera->mFissureSide = (FissureSide)sCameraMgr->findFissure(position, angle, &wallAngle, 13.25f, false);
        if (camera->mFissureSide == cFissureSide_None && (prevSide == cFissureSide_Front || prevSide == cFissureSide_Back)) camera->mLastFissureSide = prevSide;
        break;
    }
    }
}

// Sets the angle that the camera is to look down at; true if it is the one along a wall.
static bool updateTargetAngleX(PlayerCamera* camera, const CameraView* view)
{
    if (camera->mIsWallMode) {
        if (camera->mUraOmoteOutFrames >= 30 || camera->mFissureView == cFissureView_Search || (camera->mFissureView == cFissureView_On && camera->mFissureFrames < 5)) {
            camera->mTargetAngleX = sFissureAngleX;
            return false;
        }
        if (camera->mHasFixedPosition) {
            sead::Vector3f way;
            way.setSub(camera->mFixedPosition, view->mAt);
            camera->mTargetAngleX = getAngle(way.y, __builtin_sqrtf(way.x * way.x + way.z * way.z));
            return false;
        }
        if (camera->mHasFixedAngle) {
            camera->mTargetAngleX = camera->mFixedAngleX;
            return false;
        }
        camera->mTargetAngleX = camera->mIsEnteringWall ? degToAngle(camera->mWallParam->mAngleX) : camera->mWallAngleX;
        if (isVsGanon(camera)) camera->mTargetAngleX += sVsGanonViews[camera->mVsGanonIndex].mAngleX;
        return !camera->mIsEnteringWall;
    }

    if (camera->mTowerCamera != NULL) {
        if (camera->mHasTowerPosition) camera->mTargetAngleX = camera->mTowerCamera->getParam()->mAngleX;
        return false;
    }
    camera->mTargetAngleX = degToAngle(camera->mParam->mAngleX);
    s32 addAngleX = camera->getAddAngleX(true);
    if (addAngleX != 0) camera->mTargetAngleX = clamp(camera->mTargetAngleX + addAngleX, degToAngle(-89.9f), degToAngle(89.9f));
    return false;
}

// Along a wall the angle follows a curve; a new target makes it longer.
static void updateWallAngleX(PlayerCamera* camera, s32 prevTargetAngleX)
{
    s32 prevAngleX = camera->mCurrentAngleX;
    if (camera->mTargetAngleX != prevTargetAngleX) {
        s32 change = prevTargetAngleX - camera->mTargetAngleX;
        camera->mAngleXEndFrame += divideAngle(absAngle(&change), sWallAngleXSpeed);
        if (camera->mAngleXEndFrame - camera->mAngleXFrame < 5.0f) camera->mAngleXEndFrame = camera->mAngleXFrame + 5.0f;
        if (camera->mAngleXEndFrame - camera->mAngleXFrame > 30.0f) camera->mAngleXEndFrame = camera->mAngleXFrame + 30.0f;
        camera->mAngleXStartFrame = camera->mAngleXFrame;
        camera->mAngleXStart = camera->mCurrentAngleX;
        camera->mAngleXStartSpeed = camera->mAngleXSpeed;
        camera->mAngleXFrame += 1.0f;
    } else {
        if (!(camera->mAngleXEndFrame > 0.0f)) return;
        camera->mAngleXFrame += 1.0f;
        if (camera->mAngleXFrame >= camera->mAngleXEndFrame) {
            camera->mCurrentAngleX = camera->mTargetAngleX;
            camera->mAngleXSpeed = 0;
            camera->mAngleXStartSpeed = 0;
            camera->mAngleXFrame = 0.0f;
            camera->mAngleXStartFrame = 0.0f;
            camera->mAngleXEndFrame = 0.0f;
            return;
        }
    }
    camera->mCurrentAngleX = camera->calcWallAngleX();
    camera->mAngleXSpeed = camera->mCurrentAngleX - prevAngleX;
}

static bool isOnMovingGround()
{
    s32 groundId = sPlayerMgr->getGroundActorId();
    if (groundId == 0) return false;
    Actor* ground = sActorMgr->mTable.findById(groundId);
    if (ground == NULL) return false;
    s32 actorId = ground->getActorId();
    return actorId == cActorId_MapFloatRoom || actorId == cActorId_MapFloatFloor || actorId == cActorId_MapFloatAlways || actorId == cActorId_MapPartsMove;
}

// Whether the player is at the edge of the picture and goes on out of it.
static bool isLeavingView(const PlayerCamera* camera, const sead::Vector3f& move)
{
    if (!(move.x * move.x + move.z * move.z > 0.0f)) return false;
    s32 sides = sCameraMgr->getOutsideFlags(sPlayerMgr->mPlayerPosition, 0.667f);
    if (sides == 0) return false;
    s32 angle = camera->mAngleY - getAngle(move.x, move.z);
    if (sides & 4) {
        if (isAcute(angle + degToAngle(-90.0f))) return true;
    } else if (sides & 8) {
        if (isAcute(angle + degToAngle(90.0f))) return true;
    }
    if (sides & 2) return isAcute(angle);
    return (sides & 1) && isAcute(angle + 0x80000000);
}

// After it was held the camera gets back to the player little by little, faster while the player moves.
static void updateFollowRate(PlayerCamera* camera, const PlayerCameraInfo* player)
{
    if (!(camera->mFollowRate < 1.0f)) return;
    if ((player->mKind == 4 || player->mKind == 5) && (camera->mIsHeld || !camera->mIsHoldRequested)) {
        camera->mFollowRate = 1.0f;
        return;
    }

    sead::Vector3f move;
    sPlayerMgr->getMove(&move);
    f32 moveLengthSq = move.x * move.x + move.y * move.y + move.z * move.z;
    bool isFollowing = true;
    if (moveLengthSq > 0.0004f) {
        camera->mReleaseFrames = 0xFF;
    } else if (camera->mIsHeld || (!camera->mIsHoldRequested && camera->mReleaseFrames >= 5)) {
        camera->mReleaseFrames = 0xFF;
        isFollowing = isOnMovingGround();
    } else {
        camera->mReleaseFrames++;
        if (moveLengthSq < 0.0015f) moveLengthSq = 0.0015f;
    }

    if (isFollowing || isLeavingView(camera, move)) {
        f32 step = __builtin_sqrtf(moveLengthSq) * 0.3f;
        if (step > 0.2f) step = 0.2f;
        f32 rate = camera->mFollowRate + step;
        camera->mFollowRate = rate > 1.0f ? 1.0f : rate;
    } else {
        camera->mFollowRate *= 0.98f;
    }
}

// The camera on the line from the tower through the player.
static void calcTowerPosition(PlayerCamera* camera, const PlayerCameraInfo* player, sead::Vector3f* at)
{
    TowerCameraParam* param = camera->mTowerCamera->getParam();
    TagTowerCamera* tower = camera->mTowerCamera;
    sead::Vector3f* position = sPlayerMgr->mPlayerPosition;
    f32 x = position->x - tower->mPosition.x;
    f32 z = position->z - tower->mPosition.z;
    f32 radius = __builtin_sqrtf(x * x + z * z);
    camera->mTurnsAroundTower = position->y > param->mBottomHeight && param->mInnerRadius <= radius;
    if (camera->mTurnsAroundTower) {
        f32 rate = 1.0f;
        if (param->mOuterRadius > param->mInnerRadius) {
            rate = (radius - param->mInnerRadius) / (param->mOuterRadius - param->mInnerRadius);
            if (rate > 1.0f) rate = 1.0f;
        }
        camera->mTowerRadiusRate = rate;
    }

    f32 y = at->y;
    *at = tower->mPosition;
    at->y = getTowerAtHeight(param) + y;

    sead::Vector3f toTower;
    toTower.setSub(camera->mTowerCamera->mPosition, *player->mPosition);
    if (camera->mTurnsAroundTower) camera->mTowerAngle = getAngle(toTower.x, toTower.z);

    sead::Matrix34f turn;
    makeRotation(&turn, 0, camera->mTowerAngle, 0);
    sead::Matrix34f move = { {
        { 1.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f, param->mDistance },
    } };
    sead::Matrix34f tilt;
    makeRotation(&tilt, -param->mAngleX, 0, 0);
    multiplyMatrix(&tilt, &tilt, &move);
    sead::Matrix34f matrix;
    multiplyMatrix(&matrix, &turn, &tilt);
    sead::Vector3f offset = { matrix.m[0][3], matrix.m[1][3], matrix.m[2][3] };
    camera->mTowerPosition.setAdd(*at, offset);
    camera->mHasTowerPosition = true;
    camera->unk249 = 0;
    camera->mIsAtFixedHeight = false;
}

static f32 calcDistance(PlayerCamera* camera, f32 atHeight)
{
    f32 distance = camera->mZoom.mDistance;
    if (!camera->mIsWallMode) {
        if (isHeightFixed(camera)) {
            distance = getFixedHeightDistance(camera, atHeight);
            if (sCameraMgr->mIsAddDistanceChanged || sCameraMgr->mIsAddAngleXChanged || sCameraMgr->mIgnoresFixedHeight) sCameraMgr->mCamera->startShortBlend();
        } else if (camera->mParam->mIsHeightFixed && camera->mAddDistanceFrames >= 0) {
            f32 rate = camera->mAddDistanceFrames / camera->mAddDistanceDuration;
            if (!(rate >= 1.0f)) {
                f32 fixedDistance = getFixedHeightDistance(camera, atHeight);
                distance = fixedDistance + (distance - fixedDistance) * rate;
            }
        }
        camera->mDistance = distance;
    }

    if (camera->mTowerCamera == NULL) {
        camera->mTowerDistance = 0.0f;
        return distance;
    }
    TowerCameraParam* param = camera->mTowerCamera->getParam();
    if (camera->mTowerDistance != 0.0f) {
        moveToward(&camera->mTowerDistance, param->mDistance, param->mDistanceStep);
        return camera->mTowerDistance;
    }
    moveToward(&distance, param->mDistance, 0.08f);
    camera->mTowerDistance = distance;
    return distance;
}

// What there is to see around the player pulls the camera; false if there is nothing.
static bool lookAround(PlayerCamera* camera, PlayerCameraInfo* player, sead::Vector3f* at, f32* distance)
{
    sead::Vector3f base = *at;
    sead::Vector3f move = sead::Vector3f::zero;
    if (camera->mTowerCamera == NULL) camera->mLookAroundFocus.lookAround(at);
    if (camera->mIsFirstCalcDone) {
        if (isEmpty(camera->mLookAroundFocus)) {
            camera->mLookAroundFocus.apply(at, distance, true, true, false);
        } else {
            camera->mLookAroundFocus.apply(at, distance, false, false, true);
            move.setSub(*at, base);
            sead::Vector3f position, offset;
            calcViewPosition(&position, at, camera->mTargetAngleX, camera->mTargetAngleY, *distance);
            camera->mLookAroundFocus.keepPlayerInView(&offset, at, &position, camera->mZoom.getModeAtHeight(false), &camera->mOffset);
            at->setAdd(*at, offset);
            camera->mLookAroundFocus.mPriority = 0;
            camera->mLookAroundFocus.mMaxDistance = 0.0f;
        }
    }
    if (isEmpty(camera->mLookAroundFocus) || (player->mFlags & 4)) return false;

    camera->applyRoomLimit(at, player->mPosition, &base, *distance);
    f32 moveLength = length(move);
    if (camera->mIsJustStarted && moveLength == 0.0f) {
        if (length(camera->mLookAroundOffset) > 0.05f) camera->mFollowRate = camera->mResumeFollowRate;
    } else {
        camera->mLookAroundLength = moveLength;
    }
    if (camera->mFollowRate < 1.0f && camera->mLookAroundLength > 0.0f) {
        sead::Vector3f way = { at->x - base.x, at->y - base.y, at->z - base.z };
        f32 rate = length(way) / camera->mLookAroundLength;
        if (camera->mFollowRate < rate) camera->mFollowRate = rate > 1.0f ? 1.0f : rate;
    }
    return true;
}

static f32 getAtRate(const PlayerCamera* camera, const CameraFollowParam& param)
{
    f32 rate = (1.0f - __builtin_sqrtf(1.0f - param.mRate)) * camera->mFollowRate;
    if (rate != rate) return 1.0f;
    if (rate < 0.2f && camera->mUsesAddedDistance && camera->mAddDistanceFrames >= 0 && sCameraMgr->mAddAngleX != camera->mStartAddAngleX
        && camera->mAddDistanceDuration > camera->mAddDistanceFrames) {
        return 0.2f;
    }
    return rate;
}

static void lookAtTower(PlayerCamera* camera, CameraView* view)
{
    TowerCameraParam* param = camera->mTowerCamera->getParam();
    sead::Vector3f way;
    way.setSub(view->mAt, view->mPosition);
    f32 newLength = param->mDistance;
    f32 sin = sinOf(camera->mAngleX);
    if (sin != 0.0f) newLength += getTowerAtHeight(param) / sin;
    f32 oldLength = length(way);
    if (oldLength > 0.0f) {
        f32 scale = newLength / oldLength;
        way.x *= scale;
        way.y *= scale;
        way.z *= scale;
    }
    view->mAt.setAdd(view->mPosition, way);
}

// Looks at the player from the side of the arena that Ganon isn't at.
static void lookAtVsGanon(PlayerCamera* camera, CameraView* view)
{
    if (!camera->mHasGanonPosition) {
        camera->mVsGanonTargetAngleY = 0;
        camera->mVsGanonAngleY = 0;
        return;
    }
    sead::Vector3f playerWay, ganonWay;
    playerWay.setSub(*sPlayerMgr->mPlayerPosition, camera->mVsGanonCenter);
    ganonWay.setSub(camera->mGanonPosition, camera->mVsGanonCenter);
    s32 playerAngle = getAngle(playerWay.x, playerWay.z);
    s32 angle = playerAngle - getAngle(ganonWay.x, ganonWay.z);
    s32 angleSize = angle;
    angleSize = absAngle(&angleSize);
    s32 maxAngle = sVsGanonViews[camera->mVsGanonIndex].mMaxAngle;
    s32 turn;
    if ((u32)maxAngle > (u32)angleSize) {
        turn = (u32)angleSize / 2;
    } else {
        turn = maxAngle * ((f32)(0x80000000 - angleSize) / (f32)(0x80000000 - maxAngle)) * 0.5f;
    }
    if (angle > 0) turn = -turn;
    camera->mVsGanonTargetAngleY = playerAngle + turn + 0x80000000;

    sead::Matrix34f rotation;
    makeRotation(&rotation, 0, camera->mVsGanonAngleY, 0);
    sead::Vector3f at = { 0.0f, 0.0f, -__builtin_sqrtf(playerWay.x * playerWay.x + playerWay.z * playerWay.z) };
    transformPoint(&at, &rotation, &at);
    f32 y = view->mAt.y;
    view->mAt.setAdd(camera->mVsGanonCenter, at);
    view->mAt.y = y;
}

// The entry into a wall is over once the player moves along it.
static void updateWallEntry(PlayerCamera* camera)
{
    sead::Vector3f* position = sPlayerMgr->mPlayerPosition;
    if (sPlayerMgr->mWallInfo->mScale != 0.0f) {
        camera->mWallEntryPosition = *position;
        return;
    }
    f32 x = camera->mWallEntryPosition.x - position->x;
    f32 y = camera->mWallEntryPosition.y - position->y;
    f32 z = camera->mWallEntryPosition.z - position->z;
    if (x * x + y * y + z * z >= 0.000009f && !(camera->mHasFixedPosition && camera->mIsFixedCameraOnActor)) {
        camera->mIsEnteringWall = false;
        camera->mTurnsSlowly = false;
        camera->mCurrentAngleX = camera->mAngleX;
        camera->mCurrentAngleY = camera->mAngleY;
        camera->mWallAngleX = camera->mAngleX;
        camera->mAngleXStart = camera->mAngleX;
        camera->mAngleXStartFrame = 0.0f;
        camera->mAngleXFrame = 0.0f;
        camera->mAngleXSpeed = 0;
        camera->mAngleXStartSpeed = 0;
        camera->mAngleXEndFrame = 0.0f;
    }
}

void PlayerCamera::calc(CameraView* view, PlayerCameraInfo* player)
{
    bool isZoomResetRequested = sCameraMgr->mIsZoomResetRequested;
    sCameraMgr->mIsZoomResetRequested = false;
    if (isZoomResetRequested) mZoom.reset();
    updateAddDistance(this);
    if (mIsWallViewKept && isVsGanon(this) && !mKeepsWallView) toggleWallMode();
    if (mIsHeld && !mIsHoldRequested) view->mAt = mHeldPosition;

    FissureSide prevFissureSide = mFissureSide;
    mFissureSide = cFissureSide_None;
    if (mIsWallMode) {
        if (mFissureView != cFissureView_Off || mUraOmoteOutFrames < 10) updateFissureSide(this, player, prevFissureSide);
    } else if (mTowerCamera != NULL) {
        f32 y = player->mPosition->y;
        f32 x = mTowerCamera->mPosition.x;
        f32 z = mTowerCamera->mPosition.z;
        view->mAt.y = y + getTowerAtHeight(mTowerCamera->getParam());
        view->mAt.x = x;
        view->mAt.z = z;
    }

    bool wasFixedCameraOnActor = mIsFixedCameraOnActor;
    if (!mIsWallMode || !mIsEnteringWall) mIsFixedCameraOnActor = false;
    bool isModeChanged = mIsModeChanged;
    f32 prevFovy = view->mFovy;
    if (isModeChanged) {
        startMode(view, player);
        mIsEnteringWall = mIsWallMode;
        if (mIsWallMode) {
            mIsEdgeResetNeeded = true;
            mHadNoEdgeSide = false;
            mIsFirstEntryFrame = true;
            mIsEntryTurnDone = false;
            mEdgeFrames = 0;
            mKeepInViewFrames = 0;
        }
        mFollowRate = 1.0f;
    }
    if (!mIsWallMode) {
        f32 step = abs((player->mFloorHeight - mFloorHeight) * (mIsJustStarted ? 1.0f : 0.1f));
        moveToward(&mFloorHeight, player->mFloorHeight, clamp(step, 0.01f, 3.40282347e38f));
    }
    if (mBlendRate > 0.0f) moveToward(&view->mAt, mBlendAt, mBlendRate);

    s32 prevTargetAngleX = mTargetAngleX;
    bool isWallAngleX = updateTargetAngleX(this, view);
    if (mFissureView == cFissureView_On && mFissureFrames >= 5) {
        chase(&mCurrentAngleX, mTargetAngleX, degToAngle(1.0f));
    } else if (isWallAngleX) {
        updateWallAngleX(this, prevTargetAngleX);
    } else {
        chase(&mCurrentAngleX, mTargetAngleX, mUraOmoteOutFrames < 0 ? degToAngle(2.5f) : degToAngle(0.5f));
    }
    mAngleX = mCurrentAngleX;
    calcAngleY(player, &view->mAt);

    if (hasOffset(player->mKind) || player->mKind == 8) {
        bool hasNoFocus = player->mKind == 8 && isEmpty(mFocus);
        sead::Vector3f at = view->mAt;
        at.y -= mAtHeight;
        if (mIsJustStarted) at.setSub(at, mLookAroundOffset);
        mOffset.calc(player, &at, hasNoFocus);
    } else {
        mOffset.reset(false);
    }
    mZoom.calc();
    mAtHeight += (mZoom.getAtHeight(player) - mAtHeight) * sAtHeightRate;
    updateFollowRate(this, player);

    sead::Vector3f targetAt;
    f32 distance;
    for (bool isFirstTry = true;; isFirstTry = false) {
        targetAt = *player->mPosition;
        if (mIsWallMode && mHasFixedPosition) mOffset.reset(false);
        sead::Vector3f offset;
        mOffset.get(&offset, !mIsWallMode, NULL);
        targetAt.setAdd(targetAt, offset);
        targetAt.y += mIsWallMode ? mWallAtHeight : mAtHeight;
        if (!mIsWallMode && mTowerCamera != NULL) {
            calcTowerPosition(this, player, &targetAt);
        } else {
            mTowerTurnRate = 0.0f;
        }
        distance = calcDistance(this, targetAt.y);

        if (!mIsFirstCalcDone) break;
        if (isEmpty(mFocus)) {
            mFocus.apply(&targetAt, &distance, true, true, false);
            break;
        }
        mFocus.apply(&targetAt, &distance, isFirstTry, false, false);
        if (!mIsWallMode && isFirstTry) {
            sead::Vector3f position;
            calcViewPosition(&position, &targetAt, mTargetAngleX, mTargetAngleY, distance);
            if (!mOffset.keepPlayerInView(&targetAt, &position, mZoom.getModeAtHeight(false))) continue;
        }
        mFocus.mPriority = 0;
        mFocus.mMaxDistance = 0.0f;
        break;
    }
    if (!mIsWallMode && !(player->mFlags & 4)) applyRoomLimit(&targetAt, player->mPosition, NULL, distance);
    if (mIsWallMode || !lookAround(this, player, &targetAt, &distance)) {
        mLookAroundOffset.x = 0.0f;
        mLookAroundOffset.y = 0.0f;
        mLookAroundOffset.z = 0.0f;
    }
    mIsFirstCalcDone = true;

    const CameraFollowParam& followParam = sFollowParams[mIsEnteringWall ? 7 : player->mKind];
    f32 rate = getAtRate(this, followParam);
    sead::Vector3f prevAt = view->mAt;
    if ((!mIsHeld || mIsHoldRequested) && !(mIsWallMode && !mIsEnteringWall && isVsGanon(this) && mHasGanonPosition)) {
        chaseRate(&view->mAt, wasFixedCameraOnActor ? mFixedCameraActorPosition : targetAt, rate, followParam.mMinStep, followParam.mMaxStep);
    }
    if (mBlendRate > 0.0f) moveToward(&view->mAt, prevAt, mBlendRate);

    if (mIsEnteringWall) {
        calcWallEntry(view, player, isModeChanged, distance, rate, followParam.mMinStep, followParam.mMaxStep, (player->mFlags & 2) || isModeChanged);
    } else {
        calcPosition(view, player, isModeChanged, distance, (player->mFlags & 2) || isModeChanged);
        if (mIsWallMode) {
            if (mFissureView == cFissureView_Off) mOffset.stopAtWalls(&view->mAt, player->mPosition);
        } else if (!isEmpty(mLookAroundFocus) && !isZero(mLookAroundOffset) && hasOffset(player->mKind)) {
            sead::Vector3f push = { 0.0f, 0.0f, 0.0f };
            if (sMapMgr->limitCamera(&push, &view->mPosition, player->mPosition) && !isZero(push)) {
                view->mPosition.setAdd(view->mPosition, push);
                view->mAt.setAdd(view->mAt, push);
            }
        }
    }
    if (!mIsWallMode && mTowerCamera != NULL) lookAtTower(this, view);
    if (mIsWallMode && !mIsEnteringWall && isVsGanon(this)) {
        lookAtVsGanon(this, view);
        mOffset.reset(false);
    }

    view->mFovy = mIsWallMode ? mWallFovy : mZoom.mFovy;
    if (mIsEnteringWall) {
        view->mFovy = prevFovy + (view->mFovy - prevFovy) * rate;
        if (!isModeChanged && !player->mIsPreWallIn) updateWallEntry(this);
    }
    mIsJustStarted = false;
    if (mIsHeld && mIsHoldRequested) mHeldPosition = view->mAt;
    mIsHoldRequested = false;
    Event* event = sEventMgr->mCurrent;
    if (!sead::IsDerivedFrom<RoomChangeEvent>(event)) {
        mFissureView = cFissureView_Off;
        if (event == NULL) mTowerCamera = NULL;
    }
    CameraController::calc(view, player);
}

bool PlayerCamera::isPushedBy(ContactInfo* contact)
{
    u16 attribute = contact->mAttribute;
    if ((attribute & 0x800) == 0 && (attribute & 0x1F) != 6 && (attribute & 0x7E0) != 0x1C0) {
        Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId == cActorId_MapFloatRoom || actorId == cActorId_MapFloatFloor || actorId == cActorId_MapFloatAlways || actorId == cActorId_MapPartsMove) return false;
        }
        return true;
    }
    return false;
}

void PlayerCamera::applyRoomLimit(sead::Vector3f* at, sead::Vector3f* playerPosition, sead::Vector3f* base, f32 distance)
{
    sead::Vector3f offset;
    sead::Vector3f lookAround;
    sead::Vector3f position;
    sead::Vector3f vector;
    sead::Vector3f basePosition;
    f32 x;
    s32 isSmooth;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    calcViewPosition(&position, at, mAngleX, mAngleY, distance);
    if (sMapMgr->isCameraLimitSmooth() && !mIsJustStarted && !mOffset.mFollowsAt) {
        isSmooth = 1;
    } else {
        isSmooth = 0;
    }
    if (!base) {
        sMapMgr->limitCamera(&offset, &position, playerPosition);
        if (isSmooth == 0) {
            mRoomLimitOffset = offset;
        } else {
            chaseRate(&mRoomLimitOffset, offset, 0.08f, 0.01f, 0.2f);
        }
        at->setAdd(*at, mRoomLimitOffset);
        return;
    }
    lookAround.setSub(*at, *base);
    if (lookAround.x != 0.0f || lookAround.y != 0.0f || lookAround.z != 0.0f) {
        offset = lookAround;
        basePosition.setSub(position, lookAround);
        vector = basePosition;
        sMapMgr->limitLookAround(&offset, &position, playerPosition, &vector);
    }
    *at = *base;
    new (&vector) PlayerCameraLookAroundRate();
    chaseRate(&mLookAroundOffset, offset, vector.x, vector.y, vector.z);
    at->setAdd(*at, mLookAroundOffset);
}

PlayerCamera::PlayerCamera(s32* id, bool usesAddedDistance)
    : CameraController(id)
{
    f32 x;
    f32 y;
    mStartAngleY = 0;
    mCurrentAngleX = 0;
    mTargetAngleX = 0;
    mCurrentAngleY = 0;
    mTargetAngleY = 0;
    unk3C = 0;
    mWallAngleOffsetY = 0;
    SceneCameraParam* sceneParam = sCameraMgr->mSceneParam;
    mParam = sceneParam;
    s8 isRealStereo = sceneParam->mIsRealStereo;
    SceneCameraParamMgr* sSceneCameraParamMgr2 = sSceneCameraParamMgr;
    bool v = isInField();
    mWallParam = isRealStereo != 0 ? &sSceneCameraParamMgr2->mFlatReal : v ? &sSceneCameraParamMgr2->mFlatApplField : &sSceneCameraParamMgr2->mFlatAppl;
    mZoom.mCamera = this;
    mZoom.reset();
    mFocus.mMin.x = 3.40282347e38f;
    mFocus.mMin.y = 3.40282347e38f;
    mFocus.mMin.z = 3.40282347e38f;
    mFocus.mMax.x = -3.40282347e38f;
    mFocus.mMax.y = -3.40282347e38f;
    mFocus.mMax.z = -3.40282347e38f;
    mFocus.clear();
    mLookAroundFocus.mMin.x = 3.40282347e38f;
    mLookAroundFocus.mMin.y = 3.40282347e38f;
    mLookAroundFocus.mMin.z = 3.40282347e38f;
    mLookAroundFocus.mMax.x = -3.40282347e38f;
    mLookAroundFocus.mMax.y = -3.40282347e38f;
    mLookAroundFocus.mMax.z = -3.40282347e38f;
    mLookAroundFocus.clear();
    mAddDistanceFrames = 0;
    mStartAddDistance = 0.0f;
    mAddDistance = 0.0f;
    mCurrentAddDistance = 0.0f;
    mStartAddAngleX = 0;
    mAddAngleX = 0;
    mCurrentAddAngleX = 0;
    mIsFirstWallCalc = false;
    mIsHeightFixed = false;
    mUsesAddedDistance = usesAddedDistance;
    mIsFirstCalcDone = false;
    mTurnsSlowly = false;
    mIsFixedCameraChanged = false;
    mHasFixedPosition = false;
    mHasFixedAngle = false;
    mFixedAngleX = 0;
    mFixedCameraId = 0;
    mIsFixedCameraOnActor = false;
    mFixedPosition = *&sead::Vector3f::zero;
    mIsEnteringWall = false;
    mIsEdgeResetNeeded = false;
    mHadNoEdgeSide = false;
    mFollowsEdgeAtOnce = false;
    mWallAngleX = 0;
    mAngleXStart = 0;
    mAngleXStartSpeed = 0;
    mAngleXSpeed = 0;
    mDistance = 20.0f;
    mViewContactDelegate.mObject = NULL;
    copy<2>(&mViewContactDelegate.mFunction, (void*)data_0069461C);
    mPushFilterDelegate.mObject = NULL;
    s32 v6 = (s32&)data_0069461C;
    s32 v5 = data_00694620;
    mPushFilterDelegate.mFunction = v6;
    mPushFilterDelegate.mAdjust = v5;
    mIsCheckingSides = false;
    mUraOmoteOutAngleY = 0;
    mUraOmoteOutFrames = -1;
    mFissureView = cFissureView_Off;
    mIsHeld = false;
    mIsHoldRequested = false;
    mReleaseFrames = 0xFF;
    mHasTowerPosition = false;
    unk249 = 1;
    mIsAtFixedHeight = true;
    mTowerDistance = 0.0f;
    mTurnsAroundTower = false;
    mTowerRadiusRate = 1.0f;
    mTowerAngle = 0;
    mTowerTurnRate = 0.0f;
    unk260 = 0;
    mTowerCamera = NULL;
    unk268 = 0;
    mEdgeSide = 2;
    f32 x5 = sead::Vector3f::zero.x;
    y = sead::Vector3f::zero.y;
    mLookAroundOffset.z = sead::Vector3f::zero.z;
    mLookAroundOffset.x = x5;
    mLookAroundOffset.y = y;
    mFissureSide = cFissureSide_None;
    mVsGanonTargetAngleY = 0;
    mVsGanonAngleY = 0;
    mLookAroundLength = 0.0f;
    reset(0);
    s32 v9 = data_0069460C;
    s32 v10 = data_00694610;
    mViewContactDelegate.mObject = this;
    mViewContactDelegate.mFunction = v9;
    mViewContactDelegate.mAdjust = v10;
    s32 v11 = data_00694614;
    s32 v12 = data_00694618;
    mPushFilterDelegate.mObject = this;
    mPushFilterDelegate.mFunction = v11;
    mPushFilterDelegate.mAdjust = v12;
}

void PlayerCamera::end()
{
    CameraController::end();
}

void PlayerCameraOffset::applyLimit()
{
    sead::Vector3f vector2;
    s32 b38[3];
    sead::Vector3f vector;
    f32 x;
    s32 v = 0;
    vector.setAdd(*getTagOffset(), mAreaOffset);
    sead::Vector3f* vector3f = (sead::Vector3f*)b38;
    vector3f->setAdd(mOffset, vector);
    f32 x9 = mLimit.x;
    if ((x9 > 0.0f && field<f32>(b38, 0x0) > x9) || (x9 < 0.0f && field<f32>(b38, 0x0) < x9)) {
        vector3f = (sead::Vector3f*)(u8)v;
        v = (s32)vector3f | 1;
        field<f32>(b38, 0x0) = x9;
    }
    f32 z = mLimit.z;
    if ((z > 0.0f && field<f32>(b38, 0x8) > z) || (z < 0.0f && field<f32>(b38, 0x8) < z)) {
        vector3f = (sead::Vector3f*)(u8)v;
        v = (s32)vector3f | 2;
        field<f32>(b38, 0x8) = z;
    }
    if ((u8)v != 0) {
        vector2.setAdd(*getTagOffset(), mAreaOffset);
        vector3f = (sead::Vector3f*)(u8)v;
        if (((s32)vector3f & 1) != 0) mOffset.x -= vector2.x;
        if (((s32)vector3f & 2) != 0) mOffset.z -= vector2.z;
    }
    mLimit.x = 0.0f;
    mLimit.y = 0.0f;
    mLimit.z = 0.0f;
}

void PlayerCameraOffset::stopAtWalls(sead::Vector3f* at, sead::Vector3f* playerPosition)
{
    sead::Vector3f vector4;
    s32 b74[11];
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    f32 x = at->x - playerPosition->x;
    f32 x2 = at->z - playerPosition->z;
    if (x * x + x2 * x2 != 0.0f) {
        vector3.setSub(*playerPosition, *at);
        vector3.y = 0.0f;
        field<s16>(b74, 0x10) = -1;
        field<s32>(b74, 0x0) = 0;
        field<s32>(b74, 0x4) = 0;
        field<s32>(b74, 0x8) = 0;
        field<s32>(b74, 0xC) = 0;
        field<s32>(b74, 0x14) = 0xFF;
        field<s32>(b74, 0x18) = 0;
        field<s32>(b74, 0x1C) = 0;
        field<s32>(b74, 0x20) = 0;
        field<f32>(b74, 0x24) = 0.0f;
        field<u8>(b74, 0x28) = 0;
        field<u8>(b74, 0x29) = 1;
        vector.setAdd(*at, vector3);
        f32 x11 = at->x;
        y = at->y;
        z = at->z;
        field<s32>(b74, 0x1C) = (s32)at;
        vector2.x = x11;
        vector2.y = y;
        vector2.z = z;
        field<s32>(b74, 0x20) = (s32)&vector;
        field<s32>(b74, 0x14) = 0x19;
        field<s32>(b74, 0x0) = (s32)at;
        field<s32>(b74, 0x4) = 0;
        if (sCollisionMgr->checkLine((SweepQuery*)b74, 3)) {
            vector4.setSub(*at, vector2);
            f32 x20 = vector4.x;
            f32 y2 = vector4.y;
            f32 z2 = vector4.z;
            f32 x21 = x20 * x20 + y2 * y2 + z2 * z2;
            if (x21 > 0.010000001f) {
                if (__builtin_sqrtf(x21) > 0.0f) {
                    f32 x22 = 0.1f / __builtin_sqrtf(x21);
                    vector4.x = x20 * x22;
                    vector4.y = y2 * x22;
                    vector4.z = z2 * x22;
                }
                at->setAdd(vector2, vector4);
            }
            f32 z3 = mOffset.z;
            mOffset.x += vector4.x;
            mOffset.z = z3 + vector4.z;
        }
    }
}

bool PlayerCameraOffset::keepPlayerInView(sead::Vector3f* at, sead::Vector3f* position, f32 height)
{
    sead::Vector2f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    f32 x = 0.0f;
    sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
    f32 y = playerPosition->y;
    f32 z = playerPosition->z;
    vector2.x = playerPosition->x;
    vector2.y = y;
    vector2.z = z;
    f32 x2 = 1.0f;
    vector2.y = y + height;
    sead::Vector3f* playerVelocity = sPlayerMgr2->mPlayerVelocity;
    Course course = sStageMgr->mLocation.mCourse;
    Course v = course;
    s32 v2 = 7;
    if (v != v2) {
        v = course;
        v2 = 0x25;
    }
    u8 playerKind = mPlayerKind;
    s32 v3 = v == v2 ? 1 : 0;
    if (playerKind == 4 || playerKind == 5 || playerKind == 6 || playerKind == 8) {
        if (v3 != 0) x2 = 0.6f;
    } else if (v3 != 0) {
        x = 0.02f;
    }
    bool v4 = sCameraMgr->isInViewFrom(&vector4, at, position, 0.93f, x2, x, &vector2, playerVelocity);
    if (!v4) {
        s32 v6 = vector4.x == sVector2Ones.x && vector4.y == sVector2Ones.y ? 1 : 0;
        if ((v6 ^ 1) != 0) {
            vector3.setSub(vector2, *at);
            vector = vector3;
            vector3.x *= vector4.x;
            vector3.z *= vector4.y;
            vector.setSub(vector, vector3);
            f32 z2 = mOffset.z;
            mOffset.x += vector.x;
            mOffset.z = z2 + vector.z;
            return false;
        }
    }
    return true;
}

void PlayerCameraOffset::reset(bool isJustReleased)
{
    mOffset.x = 0.0f;
    mOffset.y = 0.0f;
    mOffset.z = 0.0f;
    mRate = sOffsetStartRate;
    mPlayerKind = 0;
    mIsJustResumed = false;
    mFollowsAt = false;
    mIsJustReleased = isJustReleased;
}

static f32 cosOf(s32 angle)
{
    f32* entry = &sSinCosTable[((u32)angle >> 24) * 4];
    return entry[2] + entry[3] * ((angle & 0xFFFFFF) * (1.0f / 0x1000000));
}

static f32 dot(const sead::Vector3f& a, const sead::Vector3f& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static f32 lengthOf(const sead::Vector3f& vector)
{
    return __builtin_sqrtf(dot(vector, vector));
}

static bool isMerged(const PlayerCameraInfo* player)
{
    return player->mWallInfo->mScale != 1.0f;
}

// The kinds that look as far ahead as the camera can.
static bool isLookingFar(u8 kind)
{
    return kind == 4 || kind == 5 || kind == 6;
}

static bool isMoving(const PlayerCameraInfo* player)
{
    if (player->mSpeed > 0.0f && !(player->mFlags & 1)) return true;
    return player->mCarryMove.x != 0.0f || player->mCarryMove.y != 0.0f || player->mCarryMove.z != 0.0f;
}

// How far the camera goes ahead of the player: less to the sides than up and down.
static f32 getMaxLength(s32 angle)
{
    f32 sin, cos;
    sinCos(&sin, &cos, angle);
    f32 x = sin * 2.0f;
    f32 z = cos * 2.5f;
    return __builtin_sqrtf(x * x + z * z);
}

static void scaleToLength(sead::Vector3f* vector, f32 newLength)
{
    f32 oldLength = lengthOf(*vector);
    if (oldLength > 0.0f) {
        f32 scale = newLength / oldLength;
        vector->x *= scale;
        vector->y *= scale;
        vector->z *= scale;
    }
}

static void chase(sead::Vector3f* value, const sead::Vector3f& target, f32 step)
{
    sead::Vector3f way;
    way.setSub(target, *value);
    f32 distance = lengthOf(way);
    if (distance <= step) {
        *value = target;
        return;
    }
    f32 scale = 1.0f / distance;
    way.x *= scale;
    way.y *= scale;
    way.z *= scale;
    value->setMulAdd(step, way, *value);
}

// Along a wall the offset gets to the line that the player looks along sooner than to its end.
static void chaseMerged(sead::Vector3f* offset, const sead::Vector3f& target, f32 rate)
{
    sead::Vector3f last = *offset;
    chaseRate(offset, target, rate, 0.01f, 0.5f);

    sead::Vector3f way;
    way.setSub(*offset, last);
    f32 step = way.normalize();
    if (!(step > 0.0f)) return;

    sead::Vector3f line = target;
    line.y = 0.0f;
    line.normalize();
    s32 lineAngle = angleOf(line);
    f32 cos = dot(line, way);
    if (!(cos > -1.0f && cos < 1.0f)) return;

    f32 sideStep = __builtin_sqrtf(1.0f - cos * cos) * step;
    s32 angle = lineAngle + degToAngle(90.0f) - angleOf(way);
    sead::Vector3f side;
    if ((u32)absAngle(&angle) >= (u32)degToAngle(90.0f)) {
        side.x = -line.z;
        side.y = 0.0f;
        side.z = line.x;
    } else {
        side.x = line.z;
        side.y = 0.0f;
        side.z = -line.x;
    }

    sead::Vector3f oldCross, newCross, sideMove;
    crossProduct(&oldCross, offset, &line);
    sideMove.setMul(side, sideStep * 5.0f);
    offset->setAdd(*offset, sideMove);
    crossProduct(&newCross, offset, &line);
    if (dot(oldCross, newCross) < 0.0f) {       // past the line: back onto it
        sead::Vector3f onLine;
        onLine.setMul(line, dot(*offset, line));
        offset->x = onLine.x;
        offset->z = onLine.z;
    }
}

void PlayerCameraOffset::calc(PlayerCameraInfo* player, sead::Vector3f* at, bool hasNoFocus)
{
    if (mTagSearchNum < 2) {
        TagCameraOffset* tag = sead::DynamicCast<TagCameraOffset>(*sActorMgr->findNextActor(cActorId_TagCameraOffset, sActorMgr->mTable.mActors));
        if (tag == NULL) {
            mTagSearchNum++;
        } else if (tag->mIsActive) {
            mTagOffset = tag->mOffset;
            mRoom = tag->getRoom();
            tag->mIsDead = true;
            mTagSearchNum = 0xFF;
        }
    }

    f32 maxLength = 1.25f;
    if (isMerged(player) || player->mKind != 0) mLooksFar = false;
    bool hadNoFocus = mHadNoFocus;
    mHadNoFocus = false;
    mFollowsAt = false;

    sead::Vector3f areaOffset;
    if (!sCameraMgr->getAreaOffset(&areaOffset, sPlayerMgr->mPlayerPosition)) {
        sead::Vector3f offset;
        offset.setAdd(*getTagOffset(), mAreaOffset);
        if (offset.x == 0.0f && offset.y == 0.0f && offset.z == 0.0f) applyLimit();
    }

    if (isLookingFar(player->mKind) && !mIsJustReleased) {
        s32 angle = sPlayerMgr->getStateAngle();
        if (player->mKind == 5) angle = (*sPlayerMgr->mPlayerAngle + degToAngle(22.5f)) & 0xE0000000;    // one of eight directions
        f32 sin, cos;
        sinCos(&sin, &cos, angle);
        f32 farLength = player->mKind == 5 ? 2.0f : 2.5f;
        mOffset.x = sin * farLength;
        mOffset.z = cos * farLength;
        mLimit = mOffset;
        mRate = sOffsetStartRate;
        mLooksFar = true;
        mIsKind5 = player->mKind == 5;
        mFollowsAt = mPlayerKind != 4 && mPlayerKind != 5;
    } else if (player->mKind == 8 && hasNoFocus) {
        mOffset.x = 0.0f;
        mOffset.z = 0.0f;
        applyLimit();
        mRate = sOffsetStartRate;
        mHadNoFocus = true;
        mFollowsAt = mPlayerKind != 8;
    } else if (mIsJustResumed || (mPlayerKind == 8 ? hadNoFocus : mPlayerKind != 0 && !isLookingFar(mPlayerKind) && player->mKind == 0)) {
        // Goes on from where the camera looks.
        mOffset.setSub(*at, *player->mPosition);
        if (mOffset.y < -0.5f) {
            mOffset.y = -0.5f;
        } else if (mOffset.y > 0.5f) {
            mOffset.y = 0.5f;
        }
        sead::Vector3f offset;
        offset.setAdd(*getTagOffset(), mAreaOffset);
        mOffset.setSub(mOffset, offset);
        if (!isMerged(player)) maxLength = getMaxLength(angleOf(mOffset));
        limitLength(&mOffset, maxLength);
        mFollowsAt = true;
    } else {
        if (isMoving(player)) {
            sead::Vector3f target;
            if (isMerged(player)) {
                makeVector(&target, player->mAngle, player->mSpeed * maxLength);
                target.y = 0.0f;
            } else {
                f32 sin, cos;
                sinCos(&sin, &cos, player->mAngle);
                target.x = sin * 2.0f;
                target.y = 0.0f;
                target.z = cos * 2.5f;
                maxLength = lengthOf(target);
                target.setMul(target, player->mSpeed);
            }
            sead::Vector3f carryOffset = { player->mCarryMove.x * 35.0f, 0.0f, player->mCarryMove.z * 25.0f };
            target.setAdd(target, carryOffset);
            if (!mLooksFar) {
                f32 limit = (player->mSpeed <= 1.0f ? 1.0f : player->mSpeed) * maxLength;
                if (limit * limit < target.x * target.x + target.z * target.z) scaleToLength(&target, limit);
            }

            if (isMerged(player)) {
                chaseMerged(&mOffset, target, mRate);
            } else {
                chaseRate(&mOffset, target, mRate, 0.01f, 0.5f);
            }
            mRate += ((isMerged(player) ? sWallOffsetRate : sOffsetRate) - mRate) * sOffsetRateChange;

            if (!isMerged(player)) maxLength = getMaxLength(angleOf(mOffset));
            if (mLooksFar && mOffset.x * mOffset.x + mOffset.z * mOffset.z <= maxLength * maxLength) mLooksFar = false;
        } else {
            mRate = sOffsetStartRate;
            if (mLooksFar) {
                // The farther the offset still is, the slower the start.
                f32 farLength = mIsKind5 ? 2.0f : 2.5f;
                if (farLength < maxLength) farLength = maxLength;
                f32 offsetLength = __builtin_sqrtf(mOffset.x * mOffset.x + mOffset.z * mOffset.z);
                if (!isMerged(player)) maxLength = getMaxLength(angleOf(mOffset));
                f32 rate = 0.0f;
                if (offsetLength > maxLength) {
                    if (offsetLength >= farLength) {
                        rate = 1.0f;
                    } else if (farLength - maxLength != 0.0f) {
                        rate = (offsetLength - maxLength) / (farLength - maxLength);
                    }
                }
                mRate = sOffsetStartRate + (0.01f - sOffsetStartRate) * rate;
            }
        }
        applyLimit();
    }

    mPlayerKind = player->mKind;
    mIsJustResumed = false;
    mIsJustReleased = false;
    chase(&mAreaOffset, areaOffset, getAreaOffsetSpeed());

    if (mTagFrames < 45) {
        mTagFrames++;
        sead::Vector3f tagOffset;
        tagOffset.setMul(mTagOffset, (cosOf((u32)(mTagFrames * (1.0f / 45) * 0x80000000u)) - 1.0f) * -0.5f);
        mCurrentTagOffset = tagOffset;
    }
}

PlayerCameraOffset::PlayerCameraOffset()
{
    mLooksFar = false;
    mIsKind5 = false;
    mHadNoFocus = true;
    mTagSearchNum = 0;
    mRoom = -1;
    mTagFrames = 0;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mTagOffset.x = sead::Vector3f::zero.x;
    mTagOffset.y = y;
    mTagOffset.z = z;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mCurrentTagOffset.x = sead::Vector3f::zero.x;
    mCurrentTagOffset.y = y2;
    mCurrentTagOffset.z = z2;
    f32 y3 = sead::Vector3f::zero.y;
    f32 z3 = sead::Vector3f::zero.z;
    mAreaOffset.x = sead::Vector3f::zero.x;
    mAreaOffset.y = y3;
    mAreaOffset.z = z3;
    f32 y4 = sead::Vector3f::zero.y;
    f32 z4 = sead::Vector3f::zero.z;
    mLimit.x = sead::Vector3f::zero.x;
    mLimit.y = y4;
    mLimit.z = z4;
    mOffset.x = 0.0f;
    mOffset.y = 0.0f;
    mOffset.z = 0.0f;
    mRate = sOffsetStartRate;
    mPlayerKind = 0;
    mIsJustResumed = false;
    mFollowsAt = false;
    mIsJustReleased = false;
}

// A move between minRate and maxRate radii long is checked in steps of the radius, so that nothing is jumped over.
bool CollisionMgr::checkSphereInSteps(SphereSweepQuery* query, s32 layerMask, f32 minRate, f32 maxRate)
{
    s32 b31dc[15];
    sead::Vector3f vector13;
    sead::Vector3f vector12;
    sead::Vector3f vector11;
    sead::Vector3f vector10;
    s32 collisionShapeSphere2[23];
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    s32 collisionShapeSphere[23];
    s32 b144[11];
    sead::Vector3f vector7;
    sead::BoundBox3f boundBox3f2;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    s32 ba0[4];
    sead::BoundBox3f boundBox3f;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 stepLength;
    f32 x74;
    s32 z4;
    s32 v30;
    s32 v31;
    s32 v32;
    s32 v2;
    f32 x;
    f32 movedLength;
    s32 j;
    f32 x87;
    f32 y4;
    f32 z5;
    Actor* actor;
    s32 v34;
    s32 v35;
    sead::ListImpl* listImpl3;
    s32 v36;
    s32 v37;
    sead::BoundBox3f* boundBox3f3;
    s32 v38;
    s32 isStepHit;
    s32 v40;
    s32 k;
    s32 v41;
    s32 v42;
    s32 v43;
    sead::BoundBox3f* boundBox3f4;
    s32 v44;
    s32 v45;
    sead::ListImpl* listImpl4;
    s32 v46;
    s32 v47;
    sead::BoundBox3f* boundBox3f5;
    s32 v48;
    sead::Vector3f* vector3f3;
    sead::Vector3f* vector3f;
    sead::Vector3f* vector3f2;
    CollisionLists* roomBodies;
    f32 x19;
    f32 y3;
    f32 z3;
    f32 y2;
    f32 z2;
    s32 v5;
    s32 v4;
    sead::ListImpl* listImpl;
    sead::ListNode* next;
    s32 v8;
    sead::Vector3f* correction;
    s32 v9;
    f32 length;
    f32 radius;
    f32 x9;
    f32 y;
    f32 z;
    sead::Vector3f* end;
    s32 v13;
    s32 i;
    s32 v14;
    s32 v15;
    s32 v16;
    s32 v17;
    sead::Vector3f* correction2;
    s32 v18;
    sead::ListImpl* listImpl2;
    sead::ListNode* next2;
    s32 v20;
    sead::Vector3f* correction3;
    s32 v21;
    s32 v25;
    sead::Vector3f* correction4;
    sead::Vector3f* correction5;
    f32 x70;
    s64 q1;
    s64 q2;
L0_0:;
    boundBox3f2.set(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    s16 room = query->mRoom;
    s32 v = 0;
    if (room < 0) goto LAA;
L15:;
    if (room != 0xFF) goto L2A;
L18:;
    actor = sActorMgr->mTable.findById(query->mOwnerId);
    if (!actor) goto L23;
L20:;
    room = actor->mRoom;
    if (room >= 0) goto L28;
L23:;
    room = sMapMgr->mRooms->mCurrentRoom;
L28:;
    if (room < 0) goto LAA;
L2A:;
    roomBodies = &sMapMgr->mRooms->mRooms[room].mCollisionLists;
    if (!roomBodies) goto LAA;
    goto L34;
LAA:;
    v2 = checkSphere(query, layerMask, 2.0f, 4.0f);
    goto LB0;
L34:;
    vector7.setSub(*query->mEnd, *query->mStart);
    x9 = vector7.x;
    y = vector7.y;
    z = vector7.z;
    length = __builtin_sqrtf(x9 * x9 + y * y + z * z);
    radius = query->mRadius;
    query->mLength = length;
    if (!(length > radius * minRate) || !(length <= radius * maxRate)) goto L1B9;
    goto L4B;
L1B9:;
    new (((CollisionShapeSphere*)collisionShapeSphere2)) CollisionShapeSphere();
    vector9.setAdd(query->mOrigin, *query->mEnd);
    y2 = vector9.y;
    z2 = vector9.z;
    ((CollisionShapeSphere*)collisionShapeSphere2)->mPosition.x = vector9.x;
    ((CollisionShapeSphere*)collisionShapeSphere2)->mPosition.y = y2;
    ((CollisionShapeSphere*)collisionShapeSphere2)->mPosition.z = z2;
    vector12.setAdd(query->mOrigin, *query->mStart);
    x19 = vector12.x;
    y3 = vector12.y;
    z3 = vector12.z;
    ((CollisionShapeSphere*)collisionShapeSphere2)->mLastPosition.x = x19;
    ((CollisionShapeSphere*)collisionShapeSphere2)->mLastPosition.y = y3;
    ((CollisionShapeSphere*)collisionShapeSphere2)->mLastPosition.z = z3;
    ((CollisionShapeSphere*)collisionShapeSphere2)->mPrevPosition.x = x19;
    ((CollisionShapeSphere*)collisionShapeSphere2)->mPrevPosition.y = y3;
    ((CollisionShapeSphere*)collisionShapeSphere2)->mPrevPosition.z = z3;
    ((CollisionShapeSphere*)collisionShapeSphere2)->mRadius = query->mRadius;
    if (((s32&)data_00709D40 & 1) != 0) goto L1E1;
    goto L1D2;
L1E1:;
    v4 = 5;
    if ((layerMask & lsl(1, 5)) == 0) goto L286;
    goto L1E8;
L1D2:;
    v5 = __cxa_guard_acquire((s32*)data_00709D40);
    if (v5 == 0) goto L1E1_1D20;
    goto L1D7;
L1E1_1D20:;
    v4 = 5;
    if ((layerMask & lsl(1, 5)) == 0) goto L286;
    goto L1E8;
L1D7:;
    data_0073429C = 0;
    data_007342A0 = 0;
    data_007342A4 = NULL;
    ((sead::PtrArrayImpl*)&data_0073429C)->setBuffer(9, (void*)data_007342A8);
    v4 = 5;
    if ((layerMask & lsl(1, 5)) == 0) goto L286;
L1E8:;
    listImpl = &roomBodies->mBodies[safeIndex(v4, 6)];
    next = roomBodies->mBodies[safeIndex(v4, 6)].mStartEnd.mNext;
    if ((s32)next == (s32)listImpl) goto L20F;
L1F6:;
L1F9:;
    v8 = field<s32>(next, 0x8);
    sCheckedBody = (CollisionBody*)v8;
    if (query->mOwnerId == field<s32>(v8, 0x20) || field<u8>(v8, 0x44) == 0) goto L20B;
L201:;
    correction = query->mCorrection;
    if (correction) goto L206_1;
    goto L207;
L206_1:;
    correction = (sead::Vector3f*)&boundBox3f2;
L207:;
    v9 = vcall<s32>(v8, 0x8, (s32)correction, (s32)query, (s32)((CollisionShapeSphere*)collisionShapeSphere2));
    if (v9 != 0) goto L20A_1;
    goto L20B;
L20A_1:;
    v = 1;
L20B:;
    sCheckedBody = NULL;
    next = next->mNext;
    if ((s32)next != (s32)listImpl) goto L1F9;
L20F:;
    data_0073429C = 0;
    end = query->mEnd;
    if (!end) goto L219;
L215:;
    collectCells(end, (sead::PtrArrayImpl*)&data_0073429C, v4);
L219:;
    v13 = data_0073429C;
    i = 0;
    if (v13 <= 0) goto L243;
L21D:;
    v14 = data_0073429C;
    v15 = (u32)v14 > (u32)i ? data_007342A4[i].unk0 : 0;
    v16 = field<s32>((u32)v14 > (u32)i ? data_007342A4[i].unk0 : 0, 0x4);
    if (v16 == v15) goto L240;
L22A:;
    v17 = field<s32>(v16, 0x8);
    sCheckedBody = (CollisionBody*)v17;
    if (query->mOwnerId == field<s32>(v17, 0x20) || field<u8>(v17, 0x44) == 0) goto L23C;
L232:;
    correction2 = query->mCorrection;
    if (correction2) goto L237_1;
    goto L238;
L237_1:;
    correction2 = (sead::Vector3f*)&boundBox3f2;
L238:;
    v18 = vcall<s32>(v17, 0x8, (s32)correction2, (s32)query, (s32)((CollisionShapeSphere*)collisionShapeSphere2));
    if (v18 != 0) goto L23B_1;
    goto L23C;
L23B_1:;
    v = 1;
L23C:;
    sCheckedBody = NULL;
    v16 = field<s32>(v16, 0x4);
    if (v16 != v15) goto L22A;
L240:;
    i++;
    if (i < v13) goto L21D;
L243:;
    listImpl2 = &mGlobalLists.mBodies[safeIndex(v4, 6)];
    next2 = mGlobalLists.mBodies[safeIndex(v4, 6)].mStartEnd.mNext;
    if ((s32)next2 != (s32)listImpl2) goto L250_1;
    goto L269;
L250_1:;
L253:;
    v20 = field<s32>(next2, 0x8);
    sCheckedBody = (CollisionBody*)v20;
    if (query->mOwnerId == field<s32>(v20, 0x20) || field<u8>(v20, 0x44) == 0) goto L265;
L25B:;
    correction3 = query->mCorrection;
    if (correction3) goto L260_1;
    goto L261;
L260_1:;
    correction3 = (sead::Vector3f*)&boundBox3f2;
L261:;
    v21 = vcall<s32>(v20, 0x8, (s32)correction3, (s32)query, (s32)((CollisionShapeSphere*)collisionShapeSphere2));
    if (v21 != 0) goto L264_1;
    goto L265;
L264_1:;
    v = 1;
L265:;
    sCheckedBody = NULL;
    next2 = next2->mNext;
    if ((s32)next2 != (s32)listImpl2) goto L253;
L269:;
    if (!query->mCorrection || v4 > 2 || v4 <= 0) goto L286;
L271:;
    vector13.setAdd(query->mOrigin, *query->mEnd);
    ((CollisionShapeSphere*)collisionShapeSphere2)->mPosition = vector13;
    ((CollisionShapeSphere*)collisionShapeSphere2)->mPosition.setAdd(((CollisionShapeSphere*)collisionShapeSphere2)->mPosition, *(sead::Vector3f*)&boundBox3f2);
    ((CollisionShapeSphere*)collisionShapeSphere2)->mPosition.setAdd(((CollisionShapeSphere*)collisionShapeSphere2)->mPosition, boundBox3f2.mMax);
    ((CollisionShapeSphere*)collisionShapeSphere2)->update();
L286:;
    v25 = v4 - 1;
    v4 = v25;
    if (v25 >= 0) goto L1E3_2860;
    goto L28A;
L1E3_2860:;
    if ((layerMask & lsl(1, v25)) == 0) goto L286;
    goto L1E8;
L28A:;
    if (v != 0) goto L28B_1;
    goto L295;
L28B_1:;
    correction4 = query->mCorrection;
    if (!correction4) goto L295;
L28E:;
    correction4->setAdd(*correction4, *(sead::Vector3f*)&boundBox3f2);
    correction5 = query->mCorrection;
    correction5->setAdd(*correction5, boundBox3f2.mMax);
L295:;
    v2 = v;
    goto LB0;
L4B:;
    movedLength = 0.0f;
    field<s32>(b144, 0x0) = 0;
    field<s32>(b144, 0x8) = 0;
    field<s32>(b144, 0xC) = 0;
    field<s32>(ba0, 0xC) = layerMask;
    field<s32>(b144, 0x4) = 0;
    field<s16>(b144, 0x10) = -1;
    field<s32>(b144, 0x14) = 0xFF;
    field<s32>(b144, 0x18) = 0;
    field<s32>(b144, 0x1C) = 0;
    field<s32>(b144, 0x20) = 0;
    field<f32>(b144, 0x24) = movedLength;
    field<u8>(b144, 0x28) = 0;
    field<u8>(b144, 0x29) = 1;
    memcpy(b31dc, b144, 0x2A);
    field<f32>(b31dc, 0x2C) = movedLength;
    vector8 = *&sead::Vector3f::zero;
    memcpy(b31dc, query, 0x3C);
    boundBox3f.set(movedLength, movedLength, movedLength, movedLength, movedLength, movedLength);
    stepLength = field<f32>(b31dc, 0x2C) * 2.0f;
    x70 = sKclMinThickness - 0.1f;
    isStepHit = 0;
    vector5 = vector10;
    if (stepLength > x70) goto L93_1;
    goto L94;
L93_1:;
    stepLength = x70;
L94:;
    vector5.setMul(vector5, stepLength);
    copy<3>(&vector4, (void*)field<s32>(b31dc, 0x1C));
    v30 = field<s32>(b31dc, 0x20);
    v31 = field<s32>(v30, 0x4);
    v32 = field<s32>(v30, 0x0);
    x74 = field<f32>(v30, 0x8);
    vector6.y = flt(v31);
    vector6.x = flt(v32);
    vector6.z = x74;
    z4 = bits(vector6.z);
    field<s32>(ba0, 0x0) = v32;
    field<s32>(ba0, 0x4) = v31;
    field<s32>(ba0, 0x8) = z4;
    if ((data_00727768 & 1) != 0 || __cxa_guard_acquire((s32*)&data_00727768) == 0) goto LC3;
LB9:;
    data_007AF3D4 = 0;
    data_007AF3D8 = 0;
    data_007AF3DC = NULL;
    ((sead::PtrArrayImpl*)&data_007AF3D4)->setBuffer(9, (void*)data_007AF3E0);
LC3:;
    movedLength += stepLength;
    if (!(field<f32>(b31dc, 0x24) <= movedLength)) goto LDA;
    goto LC8;
LDA:;
    ((sead::Vector3f*)ba0)->setAdd(*(sead::Vector3f*)ba0, vector5);
    goto LDE;
LC8:;
    copy<3>(ba0, &vector4);
LDE:;
    new (((CollisionShapeSphere*)collisionShapeSphere)) CollisionShapeSphere();
    vector3.setAdd(*(sead::Vector3f*)((s32)b31dc + 0x30), *(sead::Vector3f*)ba0);
    vector11 = vector3;
    vector2.setAdd(*(sead::Vector3f*)((s32)b31dc + 0x30), vector6);
    j = 5;
    x87 = vector2.x;
    y4 = vector2.y;
    z5 = vector2.z;
    ((CollisionShapeSphere*)collisionShapeSphere)->mLastPosition.x = x87;
    ((CollisionShapeSphere*)collisionShapeSphere)->mLastPosition.y = y4;
    ((CollisionShapeSphere*)collisionShapeSphere)->mLastPosition.z = z5;
    ((CollisionShapeSphere*)collisionShapeSphere)->mPrevPosition.x = x87;
    ((CollisionShapeSphere*)collisionShapeSphere)->mPrevPosition.y = y4;
    ((CollisionShapeSphere*)collisionShapeSphere)->mPrevPosition.z = z5;
    ((CollisionShapeSphere*)collisionShapeSphere)->mRadius = field<f32>(b31dc, 0x2C);
LFB:;
    v34 = lsl(1, j);
    if ((field<s32>(ba0, 0xC) & v34) == 0) goto L19A;
L100:;
    v35 = j;
    listImpl3 = &roomBodies->mBodies[0];
    if ((u32)v35 < 6) goto L103_1;
    goto L106;
L103_1:;
    v34 = j * 3;
    listImpl3 = &listImpl3[j];
L106:;
    v36 = field<s32>(roomBodies, ((u32)v35 < 6 ? v34 : 0) * 4 + 0xB8);
    if ((u32)v36 == (u32)(s32)listImpl3) goto L125;
L10C:;
L10F:;
    v37 = field<s32>(v36, 0x8);
    sCheckedBody = (CollisionBody*)v37;
    v34 = field<s32>(v37, 0x20);
    if (field<s32>(b31dc, 0xC) != v34) goto L114_1;
    goto L121;
L114_1:;
    v34 = field<u8>(v37, 0x44);
    if (v34 == 0) goto L121;
L117:;
    boundBox3f3 = (sead::BoundBox3f*)field<s32>(b31dc, 0x0);
    if (boundBox3f3) goto L11C_1;
    goto L11D;
L11C_1:;
    boundBox3f3 = &boundBox3f;
L11D:;
    q1 = vcall<s64>(v37, 0x8, (s32)boundBox3f3, (s32)b31dc, (s32)((CollisionShapeSphere*)collisionShapeSphere));
    v38 = (s32)q1;
    v34 = (s32)(q1 >> 32);
    if (v38 != 0) goto L120_1;
    goto L121;
L120_1:;
    isStepHit = 1;
L121:;
    sCheckedBody = NULL;
    v36 = field<s32>(v36, 0x4);
    if ((u32)v36 != (u32)(s32)listImpl3) goto L10F;
L125:;
    data_007AF3D4 = 0;
    if ((s32)ba0 == 0) goto L130;
L12B:;
    collectCells((sead::Vector3f*)ba0, (sead::PtrArrayImpl*)&data_007AF3D4, j);
L130:;
    v40 = data_007AF3D4;
    k = 0;
    if (v40 <= 0) goto L15A;
L134:;
    v34 = data_007AF3D4;
    v41 = (u32)v34 > (u32)k ? data_007AF3DC[k].unk0 : 0;
    v42 = field<s32>((u32)v34 > (u32)k ? data_007AF3DC[k].unk0 : 0, 0x4);
    if (v42 == v41) goto L157;
L141:;
    v43 = field<s32>(v42, 0x8);
    sCheckedBody = (CollisionBody*)v43;
    v34 = field<s32>(v43, 0x20);
    if (field<s32>(b31dc, 0xC) != v34) goto L146_1;
    goto L153;
L146_1:;
    v34 = field<u8>(v43, 0x44);
    if (v34 == 0) goto L153;
L149:;
    boundBox3f4 = (sead::BoundBox3f*)field<s32>(b31dc, 0x0);
    if (boundBox3f4) goto L14E_1;
    goto L14F;
L14E_1:;
    boundBox3f4 = &boundBox3f;
L14F:;
    q2 = vcall<s64>(v43, 0x8, (s32)boundBox3f4, (s32)b31dc, (s32)((CollisionShapeSphere*)collisionShapeSphere));
    v44 = (s32)q2;
    v34 = (s32)(q2 >> 32);
    if (v44 != 0) goto L152_1;
    goto L153;
L152_1:;
    isStepHit = 1;
L153:;
    sCheckedBody = NULL;
    v42 = field<s32>(v42, 0x4);
    if (v42 != v41) goto L141;
L157:;
    k++;
    if (k < v40) goto L134;
L15A:;
    v45 = j;
    listImpl4 = &mGlobalLists.mBodies[0];
    if ((u32)v45 < 6) goto L15D_1;
    goto L160;
L15D_1:;
    v34 = j * 3;
    listImpl4 = &listImpl4[j];
L160:;
    v46 = field<s32>(this, ((u32)v45 < 6 ? v34 : 0) * 4 + 0xC8);
    if ((u32)v46 != (u32)(s32)listImpl4) goto L165_1;
    goto L17E;
L165_1:;
L168:;
    v47 = field<s32>(v46, 0x8);
    sCheckedBody = (CollisionBody*)v47;
    if (field<s32>(b31dc, 0xC) == field<s32>(v47, 0x20) || field<u8>(v47, 0x44) == 0) goto L17A;
L170:;
    boundBox3f5 = (sead::BoundBox3f*)field<s32>(b31dc, 0x0);
    if (boundBox3f5) goto L175_1;
    goto L176;
L175_1:;
    boundBox3f5 = &boundBox3f;
L176:;
    v48 = vcall<s32>(v47, 0x8, (s32)boundBox3f5, (s32)b31dc, (s32)((CollisionShapeSphere*)collisionShapeSphere));
    if (v48 != 0) goto L179_1;
    goto L17A;
L179_1:;
    isStepHit = 1;
L17A:;
    sCheckedBody = NULL;
    v46 = field<s32>(v46, 0x4);
    if ((u32)v46 != (u32)(s32)listImpl4) goto L168;
L17E:;
    if (field<s32>(b31dc, 0x0) == 0 || j > 2 || j <= 0) goto L19A;
L185:;
    vector.setAdd(*(sead::Vector3f*)((s32)b31dc + 0x30), *(sead::Vector3f*)ba0);
    ((CollisionShapeSphere*)collisionShapeSphere)->mPosition = vector;
    ((CollisionShapeSphere*)collisionShapeSphere)->mPosition.setAdd(((CollisionShapeSphere*)collisionShapeSphere)->mPosition, *(sead::Vector3f*)&boundBox3f);
    ((CollisionShapeSphere*)collisionShapeSphere)->mPosition.setAdd(((CollisionShapeSphere*)collisionShapeSphere)->mPosition, boundBox3f.mMax);
    ((CollisionShapeSphere*)collisionShapeSphere)->update();
L19A:;
    j--;
    if (j >= 0) goto LFB;
L19C:;
    if (isStepHit == 0) goto L1B4;
    goto L19E;
L1B4:;
    if (!(field<f32>(b31dc, 0x24) <= movedLength)) goto LC3;
    goto L1B2;
L19E:;
    if (field<s32>(b31dc, 0x0) == 0) goto L1B2;
L1A1:;
    ((sead::Vector3f*)((CollisionShapeSphere*)collisionShapeSphere))->setSub(*(sead::Vector3f*)ba0, vector4);
    vector3f = (sead::Vector3f*)field<s32>(b31dc, 0x0);
    vector3f->setAdd(*vector3f, *(sead::Vector3f*)&boundBox3f);
    vector3f2 = (sead::Vector3f*)field<s32>(b31dc, 0x0);
    vector3f2->setAdd(*vector3f2, boundBox3f.mMax);
    vector3f3 = (sead::Vector3f*)field<s32>(b31dc, 0x0);
    vector3f3->setAdd(*vector3f3, *(sead::Vector3f*)((CollisionShapeSphere*)collisionShapeSphere));
L1B2:;
    v2 = isStepHit;
LB0:;
    return v2;
}

void CollisionMgr::cachePolygons(SweepQuery* queries, s32 queryNum, void* sphere, s32 layerMask, s32 a5)
{
    s32 v8;
    Actor* actor;
    s32 v14;
    s32 j;
    s32 v15;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 i;
    CollisionLists* collisionLists;
    s32 v3;
    s32 v5;
    s32 v7;
    sead::ListImpl* listImpl;
    s32 v9;
L0_0:;
    s16 room = queries->mRoom;
    if (room < 0) goto L30;
L8:;
    if (room != 0xFF) goto L1E;
LB:;
    actor = sActorMgr->mTable.findById(queries->mOwnerId);
    if (!actor) goto L17;
L14:;
    room = actor->mRoom;
    if (room >= 0) goto L1C;
L17:;
    room = sMapMgr->mRooms->mCurrentRoom;
L1C:;
    if (room < 0) goto L30;
L1E:;
    collisionLists = &sMapMgr->mRooms->mRooms[room].mCollisionLists;
    if (!collisionLists) goto L30;
    goto L28;
L30:;
    cachePolygons(queries, queryNum, (CollisionShape*)sphere, layerMask, a5);
    goto L36;
L28:;
    if (((s32&)data_00709D38 & 1) == 0) goto L3A;
    goto L49;
L3A:;
    v3 = __cxa_guard_acquire((s32*)data_00709D38);
    if (v3 == 0) goto L49_3A0;
    goto L3F;
L49_3A0:;
    i = 5;
    v5 = layerMask;
    if ((v5 & lsl(1, i)) == 0) goto LA0;
    goto L4E;
L3F:;
    data_0073423C = 0;
    data_00734240 = 0;
    data_00734244 = NULL;
    ((sead::PtrArrayImpl*)&data_0073423C)->setBuffer(9, (void*)data_00734248);
    i = 5;
    v5 = layerMask;
    if ((v5 & lsl(1, i)) == 0) goto LA0;
    goto L4E;
L49:;
    i = 5;
    v5 = layerMask;
    if ((v5 & lsl(1, i)) == 0) goto LA0;
L4E:;
    v7 = i;
    listImpl = &collisionLists->mBodies[0];
    if ((u32)v7 < 6) goto L51_1;
    goto L54;
L51_1:;
    v5 = i * 3;
    listImpl = &listImpl[i];
L54:;
    v8 = field<s32>(collisionLists, ((u32)v7 < 6 ? v5 : 0) * 4 + 0xB8);
    if ((u32)v8 == (u32)(s32)listImpl) goto L6F;
L5A:;
    v9 = field<s32>(v8, 0x8);
    sCheckedBody = (CollisionBody*)v9;
    if (queries->mOwnerId == field<s32>(v9, 0x20) || field<u8>(v9, 0x44) == 0 || !((CollisionBody*)v9)->hasModel()) goto L6B;
L66:;
    ((CollisionBody*)field<s32>(v8, 0x8))->checkKclSweep(queries, queryNum, (CollisionShape*)sphere, a5);
L6B:;
    sCheckedBody = NULL;
    v8 = field<s32>(v8, 0x4);
    if ((u32)v8 != (u32)(s32)listImpl) goto L5A;
L6F:;
    data_0073423C = 0;
    collectCells((sead::Vector3f*)((u8*)sphere + 0x4), (sead::PtrArrayImpl*)&data_0073423C, i);
    v14 = data_0073423C;
    j = 0;
    if (v14 <= 0) goto LA0;
L7B:;
    v15 = data_0073423C;
    v16 = (u32)v15 > (u32)j ? data_00734244[j].unk0 : 0;
    v17 = field<s32>((u32)v15 > (u32)j ? data_00734244[j].unk0 : 0, 0x4);
    if (v17 == v16) goto L9D;
L88:;
    v18 = field<s32>(v17, 0x8);
    sCheckedBody = (CollisionBody*)v18;
    if (queries->mOwnerId == field<s32>(v18, 0x20) || field<u8>(v18, 0x44) == 0 || !((CollisionBody*)v18)->hasModel()) goto L99;
L94:;
    ((CollisionBody*)field<s32>(v17, 0x8))->checkKclSweep(queries, queryNum, (CollisionShape*)sphere, a5);
L99:;
    sCheckedBody = NULL;
    v17 = field<s32>(v17, 0x4);
    if (v17 != v16) goto L88;
L9D:;
    j++;
    if (j < v14) goto L7B;
LA0:;
    i--;
    if (i >= 0) goto L4A_A00;
    goto L36;
L4A_A00:;
    v5 = layerMask;
    if ((v5 & lsl(1, i)) == 0) goto LA0;
    goto L4E;
L36:;
}

void CollisionMgr::cachePolygonsNear(SphereSweepQuery* query, s32 layerMask, s32 a3)
{
    s32 bb8[41];
    f32 x;
    new (bb8) CollisionShapeSphere();
    ((sead::Vector3f*)((s32)bb8 + 0x98))->setAdd(query->mOrigin, *query->mEnd);
    copy<3>((void*)((s32)bb8 + 4), (void*)((s32)bb8 + 0x98));
    ((sead::Vector3f*)((s32)bb8 + 0x98))->setAdd(query->mOrigin, *query->mStart);
    s32 v = field<s32>(bb8, 0x98);
    s32 v2 = field<s32>(bb8, 0x9C);
    s32 v3 = field<s32>(bb8, 0xA0);
    field<s32>(bb8, 0x1C) = v;
    field<s32>(bb8, 0x20) = v2;
    field<s32>(bb8, 0x24) = v3;
    field<s32>(bb8, 0x10) = v;
    field<s32>(bb8, 0x14) = v2;
    field<s32>(bb8, 0x18) = v3;
    field<s32>(bb8, 0x58) = bits(query->mRadius);
    f32 contactDelegate = flt((s32)query->mContactDelegate);
    f32 filterDelegate = flt((s32)query->mFilterDelegate);
    f32 ownerId = flt(query->mOwnerId);
    f32 x9 = field<f32>(query, 0x10);
    f32 codeMask = flt(query->mCodeMask);
    f32 hitAttr = flt((s32)query->mHitAttr);
    f32 end = flt((s32)query->mEnd);
    field<f32>(bb8, 0x5C) = flt((s32)query->mCorrection);
    field<f32>(bb8, 0x60) = contactDelegate;
    field<f32>(bb8, 0x64) = filterDelegate;
    field<f32>(bb8, 0x68) = ownerId;
    field<f32>(bb8, 0x6C) = x9;
    field<f32>(bb8, 0x70) = codeMask;
    field<f32>(bb8, 0x74) = hitAttr;
    field<f32>(bb8, 0x78) = end;
    f32 length = query->mLength;
    f32 x10 = field<f32>(query, 0x28);
    f32 radius = query->mRadius;
    f32 x11 = query->mOrigin.x;
    f32 y = query->mOrigin.y;
    f32 z = query->mOrigin.z;
    field<f32>(bb8, 0x7C) = flt((s32)query->mStart);
    field<f32>(bb8, 0x80) = length;
    field<f32>(bb8, 0x84) = x10;
    field<f32>(bb8, 0x88) = radius;
    field<f32>(bb8, 0x8C) = x11;
    field<f32>(bb8, 0x90) = y;
    field<f32>(bb8, 0x94) = z;
    cachePolygons((SweepQuery*)((s32)bb8 + 0x5C), 1, bb8, layerMask, a3);
}

bool MapRoom::limitCamera(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition)
{
    s32 cameraLimitArea = (s32)mCameraLimitArea;
    if (cameraLimitArea != 0) {
        vcall<void>(cameraLimitArea, 0xC, (s32)offset, (s32)cameraPosition, (s32)playerPosition);
        cameraLimitArea = 1;
    }
    return cameraLimitArea;
}

bool MapRoom::limitLookAround(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition, sead::Vector3f* baseCameraPosition)
{
    s32 cameraLimitArea = (s32)mCameraLimitArea;
    if (cameraLimitArea != 0) {
        vcall<void>(cameraLimitArea, 0x10, (s32)offset, (s32)cameraPosition, (s32)playerPosition, (s32)baseCameraPosition);
        cameraLimitArea = 1;
    }
    return cameraLimitArea;
}

sead::Vector3f* PlayerMgr::getWallPosition()
{
    return mPlayer->getWallPosition();
}

s32 MapRooms::getRoomAt(sead::Vector3f* position)
{
    s32 roomNum = mRoomNum;
    f32 x = 3.40282347e38f;
    s32 v = -1;
    s32 i = 0;
    if (roomNum > 0) {
        f32 x2 = position->x;
        do {
            s32 v2 = i * 0x143;
            s32 v3 = (s32)((u8*)this + v2 * 4 + 0x1840);
            if (field<f32>(v3, 0x0) <= x2 && x2 <= field<f32>(v3, 0xC)) {
                f32 y = position->y;
                if (y >= field<f32>(v3, 0x4) && y <= field<f32>(v3, 0x10)) {
                    f32 z = position->z;
                    if (z >= field<f32>(v3, 0x8) && z <= field<f32>(v3, 0x14)) {
                        s32 v4 = (s32)((u8*)this + v2 * 4 + 0x183C);
                        f32 x3 = (field<f32>(v4, 0x10) - field<f32>(v4, 0x4)) * 0.5f - (x2 - field<f32>(v4, 0x3C4));
                        f32 x4 = (field<f32>(v4, 0x18) - field<f32>(v4, 0xC)) * 0.5f - (z - field<f32>(v4, 0x3CC));
                        f32 x5 = x3 * x3 + x4 * x4;
                        if (x > x5) {
                            x = x5;
                            v = i;
                        }
                    }
                }
            }
            i++;
        } while (roomNum > i);
    }
    return v;
}

s32 PlayerMgr::getStateAngle()
{
    return mStateMgr->getStateAngle();
}

// One of the two sets of numbers for the camera around a tower (angle, distance, heights, turn rate, radii), or 0 while the flags don't allow it.
TowerCameraParam* TagTowerCamera::getParam()
{
    TowerCameraParam* towerCameraParam;
    if ((mFlagNums[0] == 0 || isFlagOn(0)) && !isFlagOn(1)) {
        s16 paramIndex = mParamIndex;
        if ((u32)paramIndex < 2) {
            towerCameraParam = &sTowerCameraParams[paramIndex];
            return towerCameraParam;
        }
    }
    towerCameraParam = NULL;
    return towerCameraParam;
}

bool AreaFixedCamera::getCamera(sead::Vector3f* outPosition, bool* outIsOnActor, sead::Vector3f* outActorPosition, sead::Vector3f* playerPosition, s32 wallAngle)
{
    s32 b38;
    Actor* actor3;
    Actor* actor;
    CollisionShape* shape = mShape;
    f32 x = playerPosition->x;
    if (shape->mMin.x <= x) {
        f32 z = playerPosition->z;
        if (shape->mMin.z <= z + 0.0f && shape->mMax.x >= x - 0.0f && shape->mMax.z >= z - 0.0f) {
            f32 y = playerPosition->y;
            if (shape->mMin.y <= y + 0.0f && y - 0.0f <= shape->mMax.y && (mFlagNums[0] == 0 || isFlagOn(0)) && !isFlagOn(1)) {
                if ((u16)mArgs[3] != 0) {
                    s32 v = (s32)((u8*)mShape + 0x58);
                    b38 = wallAngle - (field<f32>(v, 0x0) >= field<f32>(v, 0x8) ? 0x40000000 : 0);
                    s32 v2 = bits((f32)(u32)absAngle(&b38) * 4.656613e-10f);
                    if (!(field<f32>(v, 0x0) >= field<f32>(v, 0x8))) {
                        if ((u32)(v2 + (s32)(s32)0xC1800000) > 0xC00000) goto LCC;
                    } else if (v2 <= 0x3E800000 || v2 >= 0x3F400000) {
                        goto LCC;
                    }
                }
                *outIsOnActor = false;
                if (mActorNum == 0 || !mActorPlacementIds) {
                    if (bits(mFloatArg) == 0x3F800000 && sPlayerMgr->isPlayerScaled()) {
                        actor = sActorMgr->mTable.findById(sPlayerMgr->mWallInfo->mActorId);
                        if (!actor) return (s32)actor;
                        s32 actorId = actor->getActorId();
                        if (actorId != cActorId_MapFloatRoom && actorId != cActorId_MapFloatFloor && actorId != cActorId_MapFloatAlways && actorId != cActorId_MapPartsMove) goto LCC;
                    }
                    *outPosition = mCameraPosition;
                } else {
                    Actor* actor2 = sActorMgr->mTable.findById(sPlayerMgr->mWallInfo->mActorId);
                    if (!actor2) goto LCC;
                    s32 i = 0;
                    if (mActorNum <= 0) goto LCC;
                    for (;;) {
                        ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(mActorPlacementIds[i], 0);
                        if (actorBase == actor2) {
                            if (((s32)data_00725B44 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00725B44) != 0) data_00725B48 = (s32)data_006F64F4;
                            if (actor2 && actor2->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_00725B48)) {
                                actor3 = actor2;
                            } else {
                                actor3 = NULL;
                            }
                            if (actor3) break;
                        }
                        i++;
                        if (mActorNum <= i) goto LCC;
                    }
                    outPosition->setAdd(actor3->mPosition, mCameraPosition);
                    *outActorPosition = actor3->mPosition;
                    *outIsOnActor = true;
                }
                return true;
            }
        }
    }
LCC:;
    actor = NULL;
    return (s32)actor;
}

f32 PlayerCameraZoom::getAtHeight(PlayerCameraInfo* player)
{
    return bits(player->mWallInfo->mScale) != 0x3F800000 ? 0.8f : 1.5f;
}

f32 PlayerCameraZoom::getModeAtHeight(bool isWallMode)
{
    return isWallMode ? 0.8f : 1.5f;
}

s32 TagCameraOffset::getRoom()
{
    if ((u16)mArgs[3] == 0) return -1;
    return (s16)sMapMgr->getRoomAt(&mPosition);
}

bool AreaCameraOffset::getOffset(sead::Vector3f* outOffset, sead::Vector3f* position)
{
    CollisionShape* shape = mShape;
    f32 x = position->x;
    if (shape->mMin.x <= x) {
        f32 z = position->z;
        if (shape->mMin.z <= z + 0.0f && shape->mMax.x >= x - 0.0f && shape->mMax.z >= z - 0.0f) {
            f32 y = position->y;
            if (shape->mMin.y <= y + 0.0f && shape->mMax.y >= y - 0.0f) {
                f32 x2 = mOffset.x;
                f32 y2 = mOffset.y;
                outOffset->z = mOffset.z;
                outOffset->x = x2;
                outOffset->y = y2;
                return true;
            }
        }
    }
    return false;
}

s32 PlayerCamera::getAddAngleX(bool isBlended)
{
    s32 usesAddedDistance = mUsesAddedDistance;
    if (usesAddedDistance != 0) usesAddedDistance = sCameraMgr->mAddAngleX;
    if (isBlended) {
        s32 startAddAngleX = mStartAddAngleX;
        if (usesAddedDistance != startAddAngleX) {
            s32 addDistanceFrames = mAddDistanceFrames;
            if (addDistanceFrames >= 0) {
                f32 x = (f32)addDistanceFrames / mAddDistanceDuration;
                if (x < 1.0f) usesAddedDistance = toInt((f32)(usesAddedDistance - startAddAngleX) * x) + startAddAngleX;
            }
        }
    }
    return usesAddedDistance;
}

// Returns the side the offset goes to, 0 or 1, or 2 if there is none.
s32 PlayerCamera::calcEdgeOffset(sead::Vector3f* outOffset, sead::BoundBox3f* area, sead::Vector3f* position, sead::Vector3f* sideDirection, sead::Vector3f* direction, CollisionShape* plane, s32 side)
{
    s32 b2ec[168];
    f32 x;
    s32 v20;
    f32 z;
    s32 v52;
    field<s32>(b2ec, 0x144) = (s32)data_006F0F80;
    field<s32>(b2ec, 0x24) = (s32)data_006F0F80;
    field<f32>(b2ec, 0x40) = 0.0f;
    field<s32>(b2ec, 0x54) = 0;
    field<s32>(b2ec, 0x48) = 0;
    field<u16>(b2ec, 0x44) = 0x1F;
    s32 v = field<s32>(b2ec, 0x144);
    field<s32>(b2ec, 0x58) = 0;
    field<s32>(b2ec, 0x4C) = 0;
    field<u8>(b2ec, 0x5C) = 0;
    field<s32>(b2ec, 0x6C) = v;
    field<f32>(b2ec, 0x88) = 0.0f;
    field<s32>(b2ec, 0x90) = 0;
    field<s32>(b2ec, 0x94) = 0;
    field<u16>(b2ec, 0x8C) = 0x1F;
    field<s32>(b2ec, 0x9C) = 0;
    field<s32>(b2ec, 0xA0) = 0;
    field<u8>(b2ec, 0xA4) = 0;
    copy<3>((void*)((s32)b2ec + 0xC), position);
    copy<3>((void*)((s32)b2ec + 0x18), sideDirection);
    ((sead::Vector3f*)((s32)b2ec + 0x18))->normalize();
    s32 v2 = field<s32>(b2ec, 0xC);
    s32 v3 = field<s32>(b2ec, 0x10);
    s32 v6 = field<s32>(b2ec, 0x14);
    s32 v7 = field<s32>(b2ec, 0x18);
    s32 v4 = field<s32>(b2ec, 0x1C);
    s32 v5 = field<s32>(b2ec, 0x20);
    field<s32>(b2ec, 0x118) = (s32)data_006F0FAC;
    field<s32>(b2ec, 0x11C) = v2;
    field<s32>(b2ec, 0x120) = v3;
    field<s32>(b2ec, 0x124) = v6;
    field<s32>(b2ec, 0x128) = v7;
    field<s32>(b2ec, 0x12C) = v4;
    field<s32>(b2ec, 0x130) = v5;
    s32 v8 = bits(position->x);
    s32 v9 = bits(position->y);
    s32 v10 = bits(position->z);
    copy<3>(b2ec, direction);
    ((sead::Vector3f*)b2ec)->normalize();
    s32 v12 = field<s32>(b2ec, 0x0);
    s32 v13 = field<s32>(b2ec, 0x4);
    s32 v11 = field<s32>(b2ec, 0x8);
    field<s32>(b2ec, 0x25C) = (s32)data_006F0FAC;
    field<s32>(b2ec, 0x260) = v8;
    field<s32>(b2ec, 0x264) = v9;
    field<s32>(b2ec, 0x268) = v10;
    field<s32>(b2ec, 0x26C) = v12;
    field<s32>(b2ec, 0x270) = v13;
    field<s32>(b2ec, 0x274) = v11;
    field<s32>(b2ec, 0xC4) = (s32)plane;
    field<s32>(b2ec, 0xC8) = (s32)b2ec + 0x24;
    ((sead::Vector3f*)((s32)b2ec + 0xDC))->setMul(*(sead::Vector3f*)((s32)b2ec + 0x128), 5000.0f);
    copy<3>((void*)((s32)b2ec + 0xB4), (void*)((s32)b2ec + 0xDC));
    ((sead::Vector3f*)((s32)b2ec + 0xDC))->setSub(*(sead::Vector3f*)((s32)b2ec + 0x11C), *(sead::Vector3f*)((s32)b2ec + 0xB4));
    copy<3>((void*)((s32)b2ec + 0xD0), (void*)((s32)b2ec + 0xDC));
    s32 v15 = checkRayPlane((CollisionShapePlane*)field<s32>(b2ec, 0xC4), (sead::Vector3f*)((s32)b2ec + 0xD0), (sead::Vector3f*)((s32)b2ec + 0x128), (ContactInfo*)field<s32>(b2ec, 0xC8), 10000.0f);
    s32 v16 = direction->x == sideDirection->x && direction->y == sideDirection->y && direction->z == sideDirection->z ? 1 : 0;
    if ((v16 ^ 1) != 0) {
        field<s32>(b2ec, 0xC4) = (s32)b2ec + 0x6C;
        field<s32>(b2ec, 0xCC) = (s32)b2ec + 0x260;
        ((sead::Vector3f*)((s32)b2ec + 0xDC))->setMul(*(sead::Vector3f*)((s32)b2ec + 0x26C), 5000.0f);
        copy<3>((void*)((s32)b2ec + 0xB4), (void*)((s32)b2ec + 0xDC));
        ((sead::Vector3f*)((s32)b2ec + 0xDC))->setSub(*(sead::Vector3f*)field<s32>(b2ec, 0xCC), *(sead::Vector3f*)((s32)b2ec + 0xB4));
        copy<3>((void*)((s32)b2ec + 0xD0), (void*)((s32)b2ec + 0xDC));
        checkRayPlane((CollisionShapePlane*)plane, (sead::Vector3f*)((s32)b2ec + 0xD0), (sead::Vector3f*)((s32)b2ec + 0x26C), (ContactInfo*)field<s32>(b2ec, 0xC4), 10000.0f);
    }
    s32 v19 = 0;
    if (v15 != 0) {
        field<s32>(b2ec, 0x14C) = field<s32>(b2ec, 0x34);
        field<s32>(b2ec, 0x150) = field<s32>(b2ec, 0x38);
        field<s32>(b2ec, 0x154) = field<s32>(b2ec, 0x3C);
        for (;;) {
            f32 x31 = field<f32>(b2ec, 0x14C);
            if (area->mMin.x <= x31 && x31 <= area->mMax.x) {
                f32 x32 = field<f32>(b2ec, 0x150);
                if (area->mMin.y <= x32 && x32 <= area->mMax.y) {
                    f32 x33 = field<f32>(b2ec, 0x154);
                    if (area->mMin.z <= x33 && x33 <= area->mMax.z) {
                        v20 = 1;
                        goto LB0;
                    }
                }
            }
            v20 = 0;
        LB0:;
            s32 v21 = v20 | v19;
            if (v21 != 0) break;
            if (side == 2) goto L24A;
            s32 v22 = 0;
            s32 v23 = direction->x == sideDirection->x && direction->y == sideDirection->y && direction->z == sideDirection->z ? 1 : 0;
            if ((v23 ^ 1) != 0) {
                ((sead::Vector3f*)((s32)b2ec + 0xB4))->setSub(*(sead::Vector3f*)((s32)b2ec + 0x7C), *(sead::Vector3f*)((s32)b2ec + 0x14C));
                f32 x38 = field<f32>(b2ec, 0xB4);
                f32 x39 = field<f32>(b2ec, 0xB8);
                f32 x40 = field<f32>(b2ec, 0xBC);
                f32 x41 = __builtin_sqrtf(x38 * x38 + x39 * x39 + x40 * x40);
                if (x41 < 0.9f) v22 = 1;
                if (x41 > 0.0f) {
                    f32 x42 = 0.9f / x41;
                    field<f32>(b2ec, 0xB4) = x38 * x42;
                    field<f32>(b2ec, 0xB8) = x39 * x42;
                    field<f32>(b2ec, 0xBC) = x40 * x42;
                }
                ((sead::Vector3f*)((s32)b2ec + 0x14C))->setAdd(*(sead::Vector3f*)((s32)b2ec + 0x14C), *(sead::Vector3f*)((s32)b2ec + 0xB4));
                if (v22 == 0) continue;
            }
            v19 = 1;
            field<s32>(b2ec, 0x14C) = field<s32>(b2ec, 0x7C);
            field<s32>(b2ec, 0x150) = field<s32>(b2ec, 0x80);
            field<s32>(b2ec, 0x154) = field<s32>(b2ec, 0x84);
        }
        s32 v24 = side;
        if (v24 != 0) {
            while (v24 != 1) {
                f32 x59 = (area->mMin.y + area->mMax.y) * 0.5f;
                f32 x60 = (area->mMin.x + area->mMax.x) * 0.5f;
                field<f32>(b2ec, 0x194) = (area->mMin.z + area->mMax.z) * 0.5f;
                field<f32>(b2ec, 0x18C) = x60;
                field<f32>(b2ec, 0x190) = x59;
                ((sead::Vector3f*)((s32)b2ec + 0x198))->setSub(*(sead::Vector3f*)((s32)b2ec + 0x14C), *(sead::Vector3f*)((s32)b2ec + 0x18C));
                ((sead::Vector3f*)((s32)b2ec + 0x1A4))->setSub(*position, *(sead::Vector3f*)((s32)b2ec + 0x18C));
                crossProduct((sead::Vector3f*)((s32)b2ec + 0x138), (sead::Vector3f*)((s32)b2ec + 0x198), (sead::Vector3f*)((s32)b2ec + 0x1A4));
                if (!(0.0f <= field<f32>(b2ec, 0x13C))) {
                    v24 = 0;
                    goto LDA;
                }
                v24 = 1;
            }
            crossProduct((sead::Vector3f*)((s32)b2ec + 0x230), (sead::Vector3f*)((u8*)plane + 0x58), &sead::Vector3f::ey);
            makeQuat((sead::Quatf*)((s32)b2ec + 0x134), &sead::Vector3f::ey, (s32)(s32)0xFE93E93E);
            makeRotation((sead::Matrix34f*)((s32)b2ec + 0x15C), (sead::Quatf*)((s32)b2ec + 0x134));
            goto L107;
        }
    LDA:;
        ((sead::Vector3f*)((s32)b2ec + 0x18C))->setMul(sead::Vector3f::ey, -1.0f);
        copy<3>((void*)((s32)b2ec + 0x138), (void*)((s32)b2ec + 0x18C));
        crossProduct((sead::Vector3f*)((s32)b2ec + 0x230), (sead::Vector3f*)((u8*)plane + 0x58), (sead::Vector3f*)((s32)b2ec + 0x138));
        makeQuat((sead::Quatf*)((s32)b2ec + 0x134), &sead::Vector3f::ey, 0x16C16C2);
        makeRotation((sead::Matrix34f*)((s32)b2ec + 0x15C), (sead::Quatf*)((s32)b2ec + 0x134));
    L107:;
        sead::Vector3f* vector3f = &area->mMax;
        s32 v29 = area->mMax.x - area->mMin.x > area->mMax.z - area->mMin.z ? 1 : 0;
        ((sead::Vector3f*)((s32)b2ec + 0x10C))->setSub(*(sead::Vector3f*)((s32)b2ec + 0x14C), *position);
        transformPoint((sead::Vector3f*)((s32)b2ec + 0x278), (sead::Matrix34f*)((s32)b2ec + 0x15C), (sead::Vector3f*)((s32)b2ec + 0x10C));
        f32 x96 = field<f32>(b2ec, 0x14C);
        f32 x97 = field<f32>(b2ec, 0x150);
        f32 x98 = field<f32>(b2ec, 0x154);
        ((sead::Vector3f*)((s32)b2ec + 0xB4))->setAdd(*position, *(sead::Vector3f*)((s32)b2ec + 0x278));
        field<f32>(b2ec, 0xC4) = field<f32>(b2ec, 0x144);
        field<f32>(b2ec, 0xE0) = 0.0f;
        field<s32>(b2ec, 0xE8) = 0;
        field<u16>(b2ec, 0xE4) = 0x1F;
        field<s32>(b2ec, 0xEC) = 0;
        field<s32>(b2ec, 0xF4) = 0;
        field<s32>(b2ec, 0xF8) = 0;
        field<u8>(b2ec, 0xFC) = 0;
        if (v29 == 0) {
            f32 x103 = area->mMin.x;
            f32 x104 = field<f32>(b2ec, 0xB4) - x103;
            s32 v30 = x96 - x103 < x104 ? 1 : 0;
            ((sead::Vector3f*)((s32)b2ec + 0x134))->setMul(sead::Vector3f::ex, (f32)(x96 - x103 < x104 ? -1 : 1));
            f32 x108 = field<f32>(b2ec, 0x134);
            f32 x109 = field<f32>(b2ec, 0x138);
            f32 x110 = field<f32>(b2ec, 0x13C);
            if (x108 * field<f32>(b2ec, 0x10C) + x109 * field<f32>(b2ec, 0x110) + x110 * field<f32>(b2ec, 0x114) >= 0.0f) goto L24A;
            field<f32>(b2ec, 0x1AC) = x108;
            field<f32>(b2ec, 0x1B0) = x109;
            field<f32>(b2ec, 0x1B4) = x110;
            if (v30 != 0) vector3f = &area->mMin;
            field<f32>(b2ec, 0x1B8) = x108 * vector3f->x + x109 * vector3f->y + x110 * vector3f->z;
            new ((void*)((s32)b2ec + 0x1BC)) CollisionShapePlane((Plane*)((s32)b2ec + 0x1AC));
            ((CollisionShape*)((s32)b2ec + 0x1BC))->update();
            field<f32>(b2ec, 0x18C) = x96;
            field<f32>(b2ec, 0x190) = x97;
            field<f32>(b2ec, 0x194) = x98;
            copy<3>((void*)((s32)b2ec + 0x198), (void*)((s32)b2ec + 0x230));
            ((sead::Vector3f*)((s32)b2ec + 0x198))->normalize();
            s32 v33 = field<s32>(b2ec, 0x18C);
            s32 v34 = field<s32>(b2ec, 0x190);
            s32 v36 = field<s32>(b2ec, 0x194);
            s32 v37 = field<s32>(b2ec, 0x198);
            s32 v38 = field<s32>(b2ec, 0x19C);
            s32 v35 = field<s32>(b2ec, 0x1A0);
            field<s32>(b2ec, 0x284) = (s32)data_006F0FAC;
            field<s32>(b2ec, 0x288) = v33;
            field<s32>(b2ec, 0x28C) = v34;
            field<s32>(b2ec, 0x290) = v36;
            field<s32>(b2ec, 0x294) = v37;
            field<s32>(b2ec, 0x298) = v38;
            field<s32>(b2ec, 0x29C) = v35;
            ((sead::Vector3f*)((s32)b2ec + 0x23C))->setMul(*(sead::Vector3f*)((s32)b2ec + 0x294), 5000.0f);
            copy<3>((void*)((s32)b2ec + 0x134), (void*)((s32)b2ec + 0x23C));
            ((sead::Vector3f*)((s32)b2ec + 0x23C))->setSub(*(sead::Vector3f*)((s32)b2ec + 0x288), *(sead::Vector3f*)((s32)b2ec + 0x134));
            copy<3>((void*)((s32)b2ec + 0x224), (void*)((s32)b2ec + 0x23C));
            bool v39 = checkRayPlane((CollisionShapePlane*)((s32)b2ec + 0x1BC), (sead::Vector3f*)((s32)b2ec + 0x224), (sead::Vector3f*)((s32)b2ec + 0x294), (ContactInfo*)((s32)b2ec + 0xC4), 10000.0f);
            if (!v39) goto L24A;
        } else {
            z = area->mMin.z;
            f32 x130 = field<f32>(b2ec, 0xBC) - z;
            s32 v41 = x98 - z < x130 ? 1 : 0;
            ((sead::Vector3f*)((s32)b2ec + 0x18C))->setMul(sead::Vector3f::ez, (f32)(x98 - z < x130 ? -1 : 1));
            f32 x134 = field<f32>(b2ec, 0x18C);
            f32 x135 = field<f32>(b2ec, 0x190);
            f32 x136 = field<f32>(b2ec, 0x194);
            if (x134 * field<f32>(b2ec, 0x10C) + x135 * field<f32>(b2ec, 0x110) + x136 * field<f32>(b2ec, 0x114) >= 0.0f) goto L24A;
            field<f32>(b2ec, 0x13C) = x134;
            field<f32>(b2ec, 0x140) = x135;
            field<f32>(b2ec, 0x144) = x136;
            if (v41 != 0) vector3f = &area->mMin;
            field<f32>(b2ec, 0x148) = x134 * vector3f->x + x135 * vector3f->y + x136 * vector3f->z;
            new ((void*)((s32)b2ec + 0x1C4)) CollisionShapePlane((Plane*)((s32)b2ec + 0x13C));
            ((CollisionShape*)((s32)b2ec + 0x1C4))->update();
            field<f32>(b2ec, 0x23C) = x96;
            field<f32>(b2ec, 0x240) = x97;
            field<f32>(b2ec, 0x244) = x98;
            copy<3>((void*)((s32)b2ec + 0x248), (void*)((s32)b2ec + 0x230));
            ((sead::Vector3f*)((s32)b2ec + 0x248))->normalize();
            s32 v44 = field<s32>(b2ec, 0x23C);
            s32 v45 = field<s32>(b2ec, 0x240);
            s32 v47 = field<s32>(b2ec, 0x244);
            s32 v48 = field<s32>(b2ec, 0x248);
            s32 v49 = field<s32>(b2ec, 0x24C);
            s32 v46 = field<s32>(b2ec, 0x250);
            field<s32>(b2ec, 0x1A8) = (s32)data_006F0FAC;
            field<s32>(b2ec, 0x1AC) = v44;
            field<s32>(b2ec, 0x1B0) = v45;
            field<s32>(b2ec, 0x1B4) = v47;
            field<s32>(b2ec, 0x1B8) = v48;
            field<s32>(b2ec, 0x1BC) = v49;
            field<s32>(b2ec, 0x1C0) = v46;
            field<s32>(b2ec, 0x138) = (s32)b2ec + 0x1C4;
            ((sead::Vector3f*)((s32)b2ec + 0x284))->setMul(*(sead::Vector3f*)((s32)b2ec + 0x1B8), 5000.0f);
            copy<3>((void*)((s32)b2ec + 0x18C), (void*)((s32)b2ec + 0x284));
            ((sead::Vector3f*)((s32)b2ec + 0x284))->setSub(*(sead::Vector3f*)((s32)b2ec + 0x1AC), *(sead::Vector3f*)((s32)b2ec + 0x18C));
            copy<3>((void*)((s32)b2ec + 0x198), (void*)((s32)b2ec + 0x284));
            bool v50 = checkRayPlane((CollisionShapePlane*)field<s32>(b2ec, 0x138), (sead::Vector3f*)((s32)b2ec + 0x198), (sead::Vector3f*)((s32)b2ec + 0x1B8), (ContactInfo*)((s32)b2ec + 0xC4), 10000.0f);
            if (!v50) goto L24A;
        }
        outOffset->setSub(*(sead::Vector3f*)((s32)b2ec + 0xD4), *(sead::Vector3f*)((s32)b2ec + 0x34));
        ((sead::Vector3f*)((s32)b2ec + 0x134))->setSub(*(sead::Vector3f*)((s32)b2ec + 0xD4), *position);
        if (!(0.0f > field<f32>(b2ec, 0x134) * direction->x + field<f32>(b2ec, 0x138) * direction->y + field<f32>(b2ec, 0x13C) * direction->z)) {
            if (v19 != 0) {
                f32 x164 = field<f32>(b2ec, 0xB4);
                if (!(area->mMin.x <= x164) || !(x164 <= area->mMax.x)) goto L24A;
                f32 x165 = field<f32>(b2ec, 0xB8);
                if (!(area->mMin.y <= x165) || !(x165 <= area->mMax.y)) goto L24A;
                f32 x166 = field<f32>(b2ec, 0xBC);
                if (!(area->mMin.z <= x166) || !(x166 <= area->mMax.z)) goto L24A;
            }
            v52 = v24;
            return v52;
        }
    }
L24A:;
    v52 = 2;
    return v52;
}

f32 PlayerCamera::calcWallViewAngle(bool turnsToWall, PlayerCameraInfo* player, f32 rate)
{
    s32 b18;
    s32 angleY;
    f32 x;
    if (rate == 0.0f) {
        x = (f32)mAngleY;
    } else {
        if (!turnsToWall || !player) {
            angleY = mAngleY;
        } else {
            s32 wallAngle = getWallAngle(player);
            f32 x2 = 0.2f;
            s32 v = mAngleY - wallAngle;
            b18 = *sPlayerMgr->mPlayerAngle - wallAngle;
            s32 v2 = absAngle(&b18);
            if (0x16C16C0 <= (u32)(v2 + (s32)(s32)0xC0B60B60)) x2 = (u32)v2 < 0x40000000 ? 0.15f : 0.25f;
            angleY = mAngleY - toInt((f32)v * rate * x2);
        }
        x = (f32)angleY;
    }
    return x;
}

f32 PlayerCamera::getAddDistance(bool isBlended)
{
    f32 addDistance = 0.0f;
    f32 vsGanonAddDistance = addDistance;
    s16 vsGanonIndex = mVsGanonIndex;
    if (vsGanonIndex >= 0 && vsGanonIndex < 1) vsGanonAddDistance = mVsGanonAddDistance;
    if (mUsesAddedDistance) addDistance = sCameraMgr->mAddDistance;
    if (isBlended) {
        s32 addDistanceFrames = mAddDistanceFrames;
        if (addDistanceFrames >= 0) {
            f32 x = (f32)addDistanceFrames / mAddDistanceDuration;
            if (x <= 1.0f) {
                f32 startAddDistance = mStartAddDistance;
                return startAddDistance + (vsGanonAddDistance + (addDistance - startAddDistance) * x);
            }
        }
    }
    return addDistance + vsGanonAddDistance;
}

f32 PlayerCamera::getWallFovy()
{
    s16 vsGanonIndex = mVsGanonIndex;
    if (vsGanonIndex < 0 || vsGanonIndex >= 1) return flt(mWallParam->mFovy);
    return sVsGanonViews[vsGanonIndex].mFovy;
}

s32 PlayerCamera::getWallAngle(PlayerCameraInfo* player)
{
    s32 wallAngle;
    if (mFissureSide == cFissureSide_None) {
        if (mUraOmoteOutFrames < 0) {
            wallAngle = player->mWallAngle;
            return wallAngle;
        }
        if (mLastFissureSide != cFissureSide_Front) goto L18;
    } else {
        sead::Vector3f* vector3f = &player->mWallInfo->mNormal;
        wallAngle = getAngle(vector3f->x, vector3f->z);
        FissureSide fissureSide = mFissureSide;
        if (fissureSide == cFissureSide_Near) return wallAngle;
        if (fissureSide != cFissureSide_Front) goto L18;
    }
    return 0;
L18:;
    wallAngle = (s32)(s32)0x80000000;
    return wallAngle;
}

AreaChangeScene* PlayerCamera::findAreaChange(sead::Vector3f* position, bool leadsHere)
{
    s32 location[5];
    s32 isHere;
    f32 z;
    f32 distance;
    f32 nearestDistance = -1.0f;
    field<s32>(location, 0xC) = 0;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** p = sActorMgr2->findNextActor(cActorId_AreaChangeScene, sActorMgr2->mTable.mActors);
    ActorBase** p2 = p;
    ActorBase** end = sActorMgr->mTable.mEnd;
    if (p != end) {
        do {
            ActorBase* area = *p2;
            area = sead::DynamicCast<AreaChangeScene>(area);
            if (area) {
                s32 currentRoom = sMapMgr->getCurrentRoom();
                if (currentRoom == area->mRoom && (u8)(u16)area->mArgs[1] == 0) {
                    f32 x6 = field<f32>(area, 0x3D0) - position->x;
                    f32 x7 = field<f32>(area, 0x3D8) - position->z;
                    if (x6 * x6 + x7 * x7 <= 256.0f) {
                        s16 links = area->mLinks[0];
                        field<s32>(location, 0x10) = links;
                        if (links > 0) {
                            s32 i = 0;
                            for (;;) {
                                ActorBase* areaLoad = sActorMgr->mTable.findByPlacementId(field<s32>(location, 0x10), i);
                                if (!areaLoad) goto LB7;
                                ActorBase* actorBase2 = (ActorBase*)areaLoad->checkDerivedRuntimeTypeInfo(AreaLoad::getRuntimeTypeInfoStatic());
                                if (actorBase2) actorBase2 = areaLoad;
                                if (actorBase2) {
                                    field<u16>(location, 0x8) = 0;
                                    field<u8>(location, 0x0) = 0;
                                    field<s32>(location, 0x4) = 0;
                                    field<u8>(location, 0xA) = 0;
                                    bool hasLocation = ((AreaChangeScene*)actorBase2)->getDestination((StageLocation*)location);
                                    if (hasLocation) {
                                        StageMgr* sStageMgr2 = sStageMgr;
                                        s32 v3 = sStageMgr2->mLocation.mCourse;
                                        s32 v4 = field<s8>(location, 0x0);
                                        if (v3 == v4) {
                                            v3 = sStageMgr2->mLocation.mStage;
                                            v4 = field<s32>(location, 0x4);
                                            if (v3 == v4) {
                                                isHere = 1;
                                                goto L82;
                                            }
                                        }
                                        isHere = 0;
                                    L82:;
                                        if (((leadsHere | isHere) & ~(isHere & leadsHere)) == 0) break;
                                    }
                                }
                                i++;
                            }
                            s32 areaBox = field<s32>(field<s32>(area, 0x40C), 0x18) + 0x34;
                            f32 x12 = field<f32>(areaBox, 0xC);
                            f32 x13 = field<f32>(areaBox, 0x0);
                            f32 x14 = field<f32>(areaBox, 0x14);
                            f32 x15 = field<f32>(areaBox, 0x8);
                            s32 isAlongX = x12 - x13 > x14 - x15 ? 1 : 0;
                            sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
                            if (isAlongX == 0) {
                                f32 x16 = playerPosition->x;
                                f32 x17 = x12 - x16;
                                f32 x18 = x13 - x16;
                                if (!(x17 > 0.0f)) x17 = -x17;
                                if (!(x18 > 0.0f)) x18 = -x18;
                                distance = x17 + x18;
                            } else {
                                z = playerPosition->z;
                                f32 x20 = x14 - z;
                                f32 x21 = x15 - z;
                                if (!(x20 > 0.0f)) x20 = -x20;
                                if (!(x21 > 0.0f)) x21 = -x21;
                                distance = x20 + x21;
                            }
                            if (nearestDistance < 0.0f || nearestDistance > distance) {
                                nearestDistance = distance;
                                field<s32>(location, 0xC) = (s32)area;
                            }
                        }
                    }
                }
            }
        LB7:;
            p2 = sActorMgr->findNextActor(cActorId_AreaChangeScene, &p2[1]);
        } while (p2 != end);
    }
    return (AreaChangeScene*)field<s32>(location, 0xC);
}

f32 PlayerCameraZoom::getWallDistance()
{
    return mCamera->getWallDistance();
}

f32 PlayerCamera::getWallDistance()
{
    s16 vsGanonIndex = mVsGanonIndex;
    if (vsGanonIndex < 0 || vsGanonIndex >= 1) return mWallParam->mDistance;
    return sVsGanonViews[vsGanonIndex].mDistance;
}

f32 PlayerCamera::getDistance()
{
    return !mIsWallMode ? -1.0f : mDistance;
}

void PlayerCameraOffset::get(sead::Vector3f* outOffset, bool isLimited, u8* limitFlags)
{
    sead::Vector3f vector;
    f32 z;
    f32 x;
    if (!isLimited) {
        outOffset->x = mOffset.x;
        outOffset->y = mOffset.y;
        outOffset->z = mOffset.z;
        return;
    }
    vector.setAdd(*getTagOffset(), mAreaOffset);
    sead::Vector3f* x5 = outOffset;
    x5->setAdd(mOffset, vector);
    f32 x10 = mLimit.x;
    if ((x10 > 0.0f && outOffset->x > x10) || (x10 < 0.0f && outOffset->x < x10)) {
        if (limitFlags) *limitFlags |= 1;
        x5 = (sead::Vector3f*)bits(mLimit.x);
        outOffset->x = flt((s32)x5);
    }
    z = mLimit.z;
    if ((z > 0.0f && outOffset->z > z) || (z < 0.0f && outOffset->z < z)) {
        if (limitFlags) *limitFlags |= 2;
        x5 = (sead::Vector3f*)bits(mLimit.z);
        outOffset->z = flt((s32)x5);
    }
}

sead::Vector3f* PlayerCameraOffset::getTagOffset()
{
    f32 x;
    if (mRoom >= 0) {
        s32 currentRoom = sMapMgr->getCurrentRoom();
        if (mRoom != currentRoom) {
            if ((data_00708920 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00708920) != 0) {
                sNoTagOffset.x = 0.0f;
                sNoTagOffset.y = 0.0f;
                sNoTagOffset.z = 0.0f;
            }
            return &sNoTagOffset;
        }
    }
    return &mCurrentTagOffset;
}

F2 PlayerCameraOffset::getViewLimit(f32* outSpeedFactor)
{
    u8 playerKind = mPlayerKind;
    f32 x = 1.0f;
    f32 x2 = 0.0f;
    Course course = sStageMgr->mLocation.mCourse;
    s32 v = course == cCourse_CrossBattle || course == cCourse_TestCrossBattle ? 1 : 0;
    if (playerKind == 4 || playerKind == 5 || playerKind == 6 || playerKind == 8) {
        if (v != 0) x = 0.6f;
        if (!outSpeedFactor) return pack(0.93f, x);
    } else {
        if (!outSpeedFactor) return pack(0.93f, x);
        if (v != 0) x2 = 0.02f;
    }
    *outSpeedFactor = x2;
    return pack(0.93f, x);
}

bool AreaFixedAngleCamera::getCamera(s32* outAngleX, f32* outDistance, sead::Vector3f* playerPosition, s32 wallAngle)
{
    s32 b20;
    s32 v2;
    CollisionShape* shape = mShape;
    f32 x = playerPosition->x;
    if (shape->mMin.x <= x) {
        f32 z = playerPosition->z;
        if (shape->mMin.z <= z + 0.0f && shape->mMax.x >= x - 0.0f && shape->mMax.z >= z - 0.0f) {
            f32 y = playerPosition->y;
            if (shape->mMin.y <= y + 0.0f && y - 0.0f <= shape->mMax.y && (mFlagNums[0] == 0 || isFlagOn(0)) && !isFlagOn(1)) {
                if ((u16)mArgs[3] != 0) {
                    s32 v = (s32)((u8*)mShape + 0x58);
                    b20 = wallAngle - (field<f32>(v, 0x0) >= field<f32>(v, 0x8) ? 0x40000000 : 0);
                    f32 x2 = (f32)(u32)absAngle(&b20) * 4.656613e-10f;
                    if (!(field<f32>(v, 0x0) >= field<f32>(v, 0x8))) {
                        if ((u32)(bits(x2) + (s32)(s32)0xC1800000) > 0xC00000) return false;
                    } else if (x2 <= 0.25f || x2 >= 0.75f) {
                        return false;
                    }
                }
                s16 args = mArgs[2];
                if (((args & 1) != 0 || (s32)((u32)(args & 2) >> 1) != 0 || (s32)((u32)(args & 4) >> 2) != 0) && sPlayerMgr->isPlayerScaled()) {
                    v2 = (s32)sActorMgr->mTable.findById(sPlayerMgr->mWallInfo->mActorId);
                    if (v2 == 0) return v2;
                    s32 actorId = ((Actor*)v2)->getActorId();
                    if (actorId != cActorId_ObjSandPillar) {
                        if (actorId == cActorId_MapFloatRoom || actorId == cActorId_MapFloatFloor || actorId == cActorId_MapFloatAlways || actorId == cActorId_MapPartsMove) {
                            if (((u16)mArgs[2] & 1) == 0) return false;
                        } else if (((u16)mArgs[2] & 1) != 0) {
                            return false;
                        }
                    } else {
                        s32 v3 = (u16)mArgs[2] & 4;
                        v2 = (u32)v3 >> 2;
                        if (v2 == 0) return v2;
                    }
                }
                *outAngleX = mAngleX;
                *outDistance = mDistance;
                v2 = 1;
                return v2;
            }
        }
    }
    return false;
}

s32 MapMgr::getRoomAt(sead::Vector3f* position)
{
    MapRooms* rooms = mRooms;
    if (!rooms) return -1;
    return rooms->getRoomAt(position);
}

s32 MapMgr::getCurrentRoom()
{
    s32 index;
    MapRooms* rooms = mRooms;
    if (rooms) {
        s16 currentRoom = rooms->mCurrentRoom;
        if (currentRoom >= 0) {
            MapRoom* mapRoom = &rooms->mRooms[currentRoom];
            if (mapRoom) {
                index = mapRoom->mIndex;
                return index;
            }
        }
    }
    index = -1;
    return index;
}

bool MapMgr::isCameraLimitSmooth()
{
    bool keepsCameraOut;
    MapRooms* rooms = mRooms;
    if (rooms) {
        s16 currentRoom = rooms->mCurrentRoom;
        if (currentRoom >= 0) {
            MapRoom* mapRoom = &rooms->mRooms[currentRoom];
            if (mapRoom) {
                keepsCameraOut = mapRoom->mKeepsCameraOut;
                return keepsCameraOut;
            }
        }
    }
    keepsCameraOut = false;
    return keepsCameraOut;
}

bool MapMgr::limitCamera(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition)
{
    if (mIsCameraLimited) {
        MapRooms* rooms = mRooms;
        if (rooms) {
            s16 currentRoom = rooms->mCurrentRoom;
            if (currentRoom >= 0) {
                MapRoom* mapRoom = &rooms->mRooms[currentRoom];
                if (mapRoom) return mapRoom->limitCamera(offset, cameraPosition, playerPosition);
            }
        }
    }
    return false;
}

bool MapMgr::limitLookAround(sead::Vector3f* offset, sead::Vector3f* cameraPosition, sead::Vector3f* playerPosition, sead::Vector3f* baseCameraPosition)
{
    if (mIsCameraLimited) {
        MapRooms* rooms = mRooms;
        if (rooms) {
            s16 currentRoom = rooms->mCurrentRoom;
            if (currentRoom >= 0) {
                MapRoom* mapRoom = &rooms->mRooms[currentRoom];
                if (mapRoom) return mapRoom->limitLookAround(offset, cameraPosition, playerPosition, baseCameraPosition);
            }
        }
    }
    return false;
}

// outRate says by how much the position has to be scaled to be back within the limits.
bool CameraMgr::isInViewFrom(sead::Vector2f* outRate, sead::Vector3f* at, sead::Vector3f* position, f32 limitX, f32 limitY, f32 speedFactor, sead::Vector3f* target, sead::Vector3f* velocity)
{
    s32 camera[29];
    f32 z;
    f32 usedLimitY = limitY;
    new (camera) sead::LookAtCamera(position, at, &sead::Vector3f::ey);
    vcall<void>(camera, 0x10, (s32)camera + 4);
    transformPoint((sead::Vector3f*)((s32)camera + 0x64), (sead::Matrix34f*)((s32)camera + 4), target);
    sWorldRenderer->getMainProjection()->project((sead::Vector3f*)((s32)camera + 0x58), (sead::Vector3f*)((s32)camera + 0x64));
    if (velocity && speedFactor != 0.0f) {
        f32 screenY = field<f32>(camera, 0x5C);
        if ((screenY > 0.0f && velocity->z < 0.0f) || (screenY < 0.0f && velocity->z > 0.0f)) {
            z = velocity->z;
            if (!(z > 0.0f)) z = -z;
            usedLimitY = usedLimitY - z * 100.0f * speedFactor;
            if (usedLimitY < 0.2f) usedLimitY = 0.2f;
        }
    }
    outRate->x = sVector2Ones.x;
    outRate->y = sVector2Ones.y;
    f32 screenX = field<f32>(camera, 0x58);
    if (!(screenX < -limitX) && !(screenX > limitX)) {
        f32 screenY2 = field<f32>(camera, 0x5C);
        if (!(screenY2 < -usedLimitY) && !(screenY2 > usedLimitY)) return true;
    }
    if (screenX < -limitX || screenX > limitX) {
        f32 rateX = limitX / screenX;
        if (!(rateX > 0.0f)) rateX = -rateX;
        outRate->x = rateX;
    }
    f32 x22 = field<f32>(camera, 0x5C);
    if (x22 < -usedLimitY || x22 > usedLimitY) {
        f32 rateY = usedLimitY / x22;
        if (!(rateY > 0.0f)) rateY = -rateY;
        outRate->y = rateY;
    }
    return false;
}

bool CameraMgr::isInScreen(sead::Vector3f* position, f32 limit)
{
    s32 v;
    if (getOutsideFlagsXY(position, limit, limit) == 0) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

sead::Vector3f* CameraMgr::getAt()
{
    return &mCamera->mAt;
}

sead::Vector3f* CameraMgr::getPosition()
{
    return &mCamera->mPosition;
}

s32 CameraMgr::getOutsideFlags(sead::Vector3f* position, f32 limit)
{
    return getOutsideFlagsXY(position, limit, limit);
}

s32 CameraMgr::getOutsideFlagsXY(sead::Vector3f* position, f32 limitX, f32 limitY)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    sWorldRenderer->getViewCamera()->worldPosToCameraPos(&vector, position);
    sWorldRenderer->getMainProjection()->project(&vector2, &vector);
    f32 x9 = vector2.x;
    f32 y = vector2.y;
    return (x9 < -limitX ? 4 : 0) | (x9 > limitX ? 8 : 0) | (y > limitY ? 1 : 0) | (y < -limitY ? 2 : 0);
}

bool CameraMgr::getAreaOffset(sead::Vector3f* outOffset, sead::Vector3f* position)
{
    for (s32 i = 0; i < 8; i++) {
        s32* p = &mOffsetAreaIds[safeIndex(i, 8)];
        if (*p == 0) break;
        Actor* actor = sActorMgr->mTable.findById(mOffsetAreaIds[safeIndex(i, 8)]);
        Actor* actor2 = actor;
        actor = sead::DynamicCast<AreaCameraOffset>(actor);
        if (actor && ((AreaCameraOffset*)actor)->getOffset(outOffset, position)) return true;
    }
    outOffset->x = 0.0f;
    outOffset->y = 0.0f;
    outOffset->z = 0.0f;
    return false;
}

// Returns 0 for none, 1 for one nearby, 2 for one in front and 3 for one behind.
s32 CameraMgr::findFissure(sead::Vector3f* position, s32 angle, s32* wallAngle, f32 maxDistanceSq, bool isReversed)
{
    s32 b68[3];
    s32 b5c;
    s32 b58[9];
    f32 x1;
    f32 x16;
    f32 x17;
    f32 distanceX;
    s32 fissureIds;
    s32 angleToFissure;
    Actor* fissure;
    s32 angleDiff;
    s32 v;
    f32 distanceZ;
    s32 i = 0;
    field<f32>(b58, 0x1C) = maxDistanceSq;
    field<f32>(b58, 0x20) = x1;
    field<f32>(b58, 0x14) = x16;
    field<f32>(b58, 0x18) = x17;
    b68[2] = (s32)data_006F5D68;
    for (;;) {
        fissureIds = mFissureIds[safeIndex(i, 8)];
        if (fissureIds != 0) {
            fissure = sActorMgr->mTable.findById(mFissureIds[safeIndex(i, 8)]);
            if ((data_00726658 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00726658) != 0) data_0072665C = b68[2];
            if (!fissure || !fissure->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)&data_0072665C)) fissure = NULL;
            if (fissure) {
                ((sead::Vector3f*)b58)->setSub(fissure->mPosition, *position);
                v = 0;
                switch ((u8)(u16)fissure->mArgs[1] == 5 ? (u8)(u16)fissure->mArgs[2] : 0) {
                case 3: case 4: case 7: case 8: case 11: case 12:
                    v = 1;
                    break;
                case 0: case 1: case 2: case 5: case 6: case 9: case 10: default:
                    break;
                }
                if (isReversed) v ^= 1;
                distanceZ = field<f32>(b58, 0x8);
                if (v == 0) {
                    if (distanceZ > 0.0f) goto LFF;
                } else if (0.0f > distanceZ) {
                    goto LFF;
                }
                if (wallAngle) {
                    s32 v2 = field<s32>(b58, 0x0);
                    if ((u32)v2 > (u32)(s32)(s32)0xBF400000) {
                        s32 wallAngle2 = *wallAngle;
                        if (wallAngle2 >= (s32)(s32)0xA0000000 && wallAngle2 <= (s32)(s32)0xE0000000) goto LFF;
                    }
                    if (v2 > 0x3F400000) {
                        s32 wallAngle3 = *wallAngle;
                        if (wallAngle3 >= 0x20000000 && wallAngle3 <= 0x60000000) goto LFF;
                    }
                    s32 wallAngle4 = *wallAngle;
                    if (v == 0) {
                        if ((u32)wallAngle4 >= 0x60000000 && (u32)wallAngle4 <= (u32)(s32)(s32)0xA0000000) goto LFF;
                    } else if (wallAngle4 >= (s32)(s32)0xE0000000 && wallAngle4 <= 0x20000000) {
                        goto LFF;
                    }
                }
                field<f32>(b58, 0x4) = 0.0f;
                distanceX = field<f32>(b58, 0x0);
                if (distanceX * distanceX + distanceZ * distanceZ <= maxDistanceSq) {
                    if (wallAngle) {
                        b5c = *wallAngle - (s32)(distanceX > 0.0f ? (void*)0x40000000 : (void*)(s32)0xC0000000);
                        s32 v13 = absAngle(&b5c);
                        if ((u32)v13 >= 0x416C16C1) goto LFF;
                        break;
                    }
                    if (v == 0) {
                        if ((u32)(angle + (s32)(s32)0x9FFFFFFF) < 0x3FFFFFFF) {
                            if (isReversed) goto L8C;
                            goto LA8;
                        }
                    } else if ((u32)(angle + (s32)(s32)0xE0000000) >= (u32)(s32)(s32)0xC0000001) {
                        if (!isReversed) goto L8C;
                        goto LA8;
                    }
                    if (distanceZ == 0.0f && distanceX == 0.0f) {
                        angleToFissure = 0;
                    } else if (!(distanceZ >= 0.0f)) {
                        if (!(distanceX >= 0.0f)) {
                            if (!(distanceZ <= distanceX)) {
                                angleToFissure = (s32)(s32)0xC0000000 - atanTable(distanceZ / distanceX);
                            } else {
                                angleToFissure = atanTable(distanceX / distanceZ) + (s32)(s32)0x80000000;
                            }
                        } else if (!(-distanceZ >= distanceX)) {
                            angleToFissure = atanTable(-distanceZ / distanceX) + 0x40000000;
                        } else {
                            angleToFissure = (s32)(s32)0x80000000 - atanTable(distanceX / -distanceZ);
                        }
                    } else if (!(distanceX >= 0.0f)) {
                        if (!(distanceZ >= -distanceX)) {
                            angleToFissure = atanTable(distanceZ / -distanceX) + (s32)(s32)0xC0000000;
                        } else {
                            angleToFissure = -atanTable(-distanceX / distanceZ);
                        }
                    } else if (!(distanceZ >= distanceX)) {
                        angleToFissure = 0x40000000 - atanTable(distanceZ / distanceX);
                    } else {
                        angleToFissure = atanTable(distanceX / distanceZ);
                    }
                    b68[0] = angle - angleToFissure;
                    angleDiff = absAngle((s32*)b68);
                    if ((u32)angleDiff > 0x40000000) goto LFF;
                    fissureIds = 1;
                    return fissureIds;
                LA8:;
                    fissureIds = 2;
                    return fissureIds;
                L8C:;
                    fissureIds = 3;
                    return fissureIds;
                }
            }
        LFF:;
            i++;
            if (i < 8) continue;
            fissureIds = 0;
        }
        return fissureIds;
    }
    if (v == 0) goto LA8;
    goto L8C;
}

// Tests the line of sight from the middle and then from both sides, and raises the slope until nothing is in the way; the last steps halve the difference. As a test it only returns whether the view is free.
bool PlayerCamera::calcWallPosition(CameraView* view, PlayerCameraInfo* player, bool isTest, f32 distance)
{
    sead::Vector3f vector15;
    sead::Vector3f vector14;
    sead::Vector3f vector13;
    sead::Vector3f vector12;
    sead::Vector3f vector11;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f push2;
    sead::Vector3f vector7;
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    s32 push[3];
    sead::Vector3f vector4;
    s32 b234;
    f32 b230;
    f32 b228;
    f32 b224;
    s32 b218[15];
    s32 b1d8[11];
    s32 b1ac[14];
    sead::Vector3f lineStart;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 b130[17];
    sead::Vector3f lineEnd;
    s32 bd0[11];
    s32 b8c;
    s32 r10;
    s32 r11;
    f32 y8;
    f32 z7;
    s32 isFree;
    f32 y;
    f32 z;
    s32 angleY;
    s32 v26;
    s32 v41;
    s32 angleY3;
    s32 v46;
    f32 x64;
    f32 x65;
    f32 y5;
    f32 z4;
    s32 j;
    f32 x66;
    f32 x67;
    bool isHit;
    f32 hitRate;
    f32 freeDistance;
    s32 v69;
    s32 angleX4;
    s32 v71;
    s32 v72;
    s32 v73;
    f32 wallDistance2;
    f32 newDistance;
    s32 startAngleX = mAngleX;
    f32 fixedRate = 0.1f;
    s32 v2 = sPlayerMgr->isPlayerState(0x62);
    bool isField = isInField();
    bool isWallMode = mIsWallMode;
    s32 maxAngleX = isField ? sMaxFieldWallAngleX : sMaxWallAngleX;
    FissureView fissureView = mFissureView;
    if (isWallMode) {
        s32 paramAngleX = degToAngle(mWallParam->mAngleX);
        if (!mIsEnteringWall) mAngleX = paramAngleX;
        b234 = paramAngleX - maxAngleX;
        s32 v7 = absAngle(&b234);
        if ((u32)v7 <= 16) maxAngleX = paramAngleX;
        if (!isTest && !mIsEnteringWall) {
            mHasFixedPosition = false;
            field<s32>(b1ac, 0x8) = 0;
            field<s32>(b1ac, 0x10) = 0;
            field<u16>(b1ac, 0x20) = 0;
            field<u8>(b1ac, 0x4) = 0;
            field<u16>(b1ac, 0x22) = 0;
            field<s32>(b1ac, 0x24) = 0;
            field<s32>(b1ac, 0x28) = 0;
            field<u8>(b1ac, 0x30) = 0;
            sPlayerMgr->getCameraInfo((PlayerCameraInfo*)((s32)b1ac + 4));
            s32 v8 = field<s32>(b1ac, 0x24) + 8;
            s32 angle = getAngle(field<f32>(v8, 0x0), field<f32>(v8, 0x8));
            findFixedCamera(sPlayerMgr->mPlayerPosition, angle);
            if (!mHasFixedPosition) {
                mHasReachedFixedDistance = false;
                mFixedCameraId = 0;
                mIsFixedCameraChanged = false;
            }
        }
    }
    s32 angleX = mAngleX;
    field<s32>(bd0, 0x0) = 0;
    field<s32>(b130, 0x3C) = angleX;
    s32 bestAngleX = 0;
    field<s32>(bd0, 0x10) = (u32)-1 >> 16 | (u32)r10 >> 16 << 16;
    field<s32>(bd0, 0x4) = 0;
    field<s32>(bd0, 0x8) = 0;
    field<s32>(bd0, 0xC) = 0;
    field<s32>(bd0, 0x14) = 0xFF;
    field<s32>(bd0, 0x18) = 0;
    field<s32>(bd0, 0x1C) = 0;
    field<s32>(bd0, 0x20) = 0;
    f32 bestDistance = 0.0f;
    field<f32>(bd0, 0x24) = 0.0f;
    field<u8>(bd0, 0x28) = 0;
    field<u8>(bd0, 0x29) = 1;
    memcpy(b218, bd0, 0x2A);
    field<f32>(b218, 0x2C) = 0.0f;
    f32 sideRate = 0.0f;
    f32 x8 = 0.0f;
    copy<3>((void*)((s32)b218 + 0x30), (void*)&sead::Vector3f::zero);
    field<s32>(b1d8, 0x0) = 0;
    field<s32>(b1d8, 0x4) = 0;
    field<s32>(b1d8, 0x8) = 0;
    field<s32>(b1d8, 0x10) = (u16)-1 | r11 & (-0x10000);
    field<s32>(b1d8, 0xC) = 0;
    field<s32>(b1d8, 0x14) = 0xFF;
    field<s32>(b1d8, 0x18) = 0;
    field<s32>(b1d8, 0x1C) = 0;
    field<s32>(b1d8, 0x20) = 0;
    field<f32>(b1d8, 0x24) = 0.0f;
    field<u8>(b1d8, 0x28) = 0;
    field<u8>(b1d8, 0x29) = 1;
    s32 v13 = 1;
    s32 v14 = 1;
    s32 v15 = 0;
    mIsCheckingSides = false;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = v15;
    if (isTest || !mIsWallMode || !mHasFixedPosition) {
        f32 x9 = fixedRate;
        s32 v19 = maxAngleX;
        for (;;) {
            field<s32>(b1ac, 0x0) = 0;
            field<s32>(b1ac, 0x34) = 0;
            f32 x10 = 0.0f;
            f32 x11 = view->mAt.x;
            y = view->mAt.y;
            z = view->mAt.z;
            s32 v20 = -1;
            field<s32>(b130, 0x40) = 0;
            s32 v21 = 0;
            vector4.x = x11;
            vector4.y = y;
            vector4.z = z;
            vector4.y = y + -0.8f;
            if (mIsCheckingSides) {
                if (!mIsWallMode || !player) goto L36D;
                f32 x12 = sideRate + 1.0f;
                sideRate = 0.999f <= x12 ? 1.0f : x12;
                f32 x13 = sideRate;
                if (sideRate == 1.0f) v21 = 1;
                if (v13 == 0) {
                    angleY = mAngleY;
                } else {
                    angleY = getWallAngle(player);
                }
                s32 v22 = angleY + 0x40000000;
                s32 v23 = angleY + (s32)(s32)0xC0000000;
                field<s32>(b1ac, 0x4) = player->mAngle - (mAngleY + 0x40000000);
                s32 v24 = absAngle((s32*)((s32)b1ac + 4));
                s32 v25 = v13;
                if ((u32)v24 > 0x40000000) {
                    if (v25 != 0) goto L134;
                } else if (v25 == 0) {
                    goto L134;
                }
                v26 = v22;
                goto L137;
            L134:;
                v26 = v23;
            L137:;
                sinCos(&b228, &b224, v26);
                vector4.x = vector4.x + b228 * x13;
                vector4.z = vector4.z + b224 * x13;
            }
            mAngleX = mHasFixedAngle ? mFixedAngleX : field<s32>(b130, 0x3C);
        L148:;
            for (;;) {
                f32 angleY2 = flt(mAngleY);
                s32 v29 = toInt(calcWallViewAngle(!mIsCheckingSides || v13 == 0 ? 0 : 1, player, sideRate));
                mAngleY = v29;
                if (v14 != 0 || v16 != mAngleX || v17 != v29) {
                    calcViewPosition(&mViewDirection, (sead::Vector3f*)&sead::Vector3f::zero, mAngleX, v29, 1.0f);
                    v14 = 0;
                    v16 = mAngleX;
                    v17 = mAngleY;
                }
                (f32&)mAngleY = angleY2;
                vector5.setMul(mViewDirection, x9);
                f32 y2 = vector5.y;
                f32 z2 = vector5.z;
                vector2.x = vector5.x;
                vector2.y = y2;
                vector2.z = z2;
                lineStart.setAdd(vector4, vector2);
                field<s32>(b1d8, 0x0) = (s32)push;
                field<s32>(b1d8, 0x14) = 0x79;
                f32 x31 = lineStart.x;
                field<s32>(b1d8, 0x20) = (s32)&lineStart;
                field<s32>(b1d8, 0x1C) = (s32)&lineEnd;
                field<s32>(b1d8, 0x4) = (s32)&mViewContactDelegate;
                mViewLineStart.x = x31;
                mViewLineStart.y = lineStart.y;
                mViewLineStart.z = lineStart.z;
                mNearestContactDistanceSq = -1.0f;
                field<f32>(b218, 0x2C) = 1.0f;
                field<s32>(b218, 0x14) = 0x79;
                field<s32>(b218, 0x0) = (s32)&push2;
                field<s32>(b218, 0x4) = 0;
                field<s32>(b218, 0x20) = (s32)&lineStart;
                field<s32>(b218, 0x1C) = (s32)&lineEnd;
                bool hasFixedAngle = mHasFixedAngle;
                if ((hasFixedAngle && !isTest) || mFissureView == cFissureView_Search || mUraOmoteOutFrames >= 0xF) goto L385;
                if (x8 != 0.0f) {
                    if (x8 > 0.0f && v15 == 0 && v18 == 0) {
                        field<s32>(b1ac, 0x4) = 0;
                        field<s32>(b1ac, 0x18) = 0xFF;
                        field<s32>(b1ac, 0x8) = 0;
                        field<s32>(b1ac, 0xC) = 0;
                        field<s32>(b1ac, 0x10) = 0;
                        field<s16>(b1ac, 0x14) = -1;
                        field<s32>(b1ac, 0x1C) = 0;
                        field<s32>(b1ac, 0x20) = 0;
                        field<s32>(b1ac, 0x24) = 0;
                        field<f32>(b1ac, 0x28) = 0.0f;
                        field<u8>(b1ac, 0x2C) = 0;
                        field<u8>(b1ac, 0x2D) = 1;
                        memcpy(b130, (void*)((s32)b1ac + 4), 0x2A);
                        field<f32>(b130, 0x2C) = x8 * 1.04f;
                        s32 x32 = bits(sead::Vector3f::zero.x);
                        s32 y3 = bits(sead::Vector3f::zero.y);
                        field<s32>(b130, 0x38) = bits(sead::Vector3f::zero.z);
                        field<s32>(b130, 0x1C) = (s32)&vector;
                        field<s32>(b130, 0x20) = (s32)&vector;
                        field<s32>(b130, 0x30) = x32;
                        field<s32>(b130, 0x34) = y3;
                        sCollisionMgr->cachePolygonsNear((SphereSweepQuery*)b130, 0xFF, 0);
                        v18 = 1;
                    }
                } else if ((hasFixedAngle & -isTest) == 0 && !mIsFirstWallCalc) {
                    f32 x37 = mZoom.mTargetDistance + 0.3f;
                    calcViewPosition((sead::Vector3f*)((s32)b130 + 0x1C), &vector4, mAngleX, mAngleY, x37);
                    calcViewPosition((sead::Vector3f*)((s32)b130 + 0x28), &vector4, v19, mAngleY, x37);
                    f32 x49 = calcCircumcircle(&vector, (sead::Vector3f*)((s32)b130 + 0x1C), (sead::Vector3f*)((s32)b130 + 0x28), &vector4);
                    s32 i = 0;
                L1E7:;
                    for (;;) {
                        v41 = 1;
                        for (;;) {
                            s32 v42 = !player ? 0 : 1;
                            field<u8>(b130, i + 0x34) = v42;
                            if (v42 != 0) {
                                if (v41 == 0 || !player) {
                                    angleY3 = mAngleY;
                                } else {
                                    angleY3 = getWallAngle(player);
                                }
                                s32 v43 = angleY3 + (s32)(s32)0xC0000000;
                                s32 v44 = angleY3 + 0x40000000;
                                b8c = player->mAngle - (mAngleY + 0x40000000);
                                s32 v45 = absAngle(&b8c);
                                if ((u32)v45 > 0x40000000) {
                                    if (v41 != 0) goto L1EC;
                                } else if (v41 == 0) {
                                    goto L1EC;
                                }
                                v46 = v44;
                                goto L1EF;
                            L1EC:;
                                v46 = v43;
                            L1EF:;
                                s32 v47 = i * 3;
                                sead::Vector3f* vector3f = (sead::Vector3f*)((s32)b1ac + (v47 << 2) + 4);
                                f32 y4 = view->mAt.y;
                                f32 z3 = view->mAt.z;
                                vector3f->x = view->mAt.x;
                                vector3f->y = y4;
                                vector3f->z = z3;
                                vector3f->y = y4 + -0.8f;
                                sinCos((f32*)((s32)b130 + 0x18), &b230, v46);
                                vector3f->x = vector3f->x + field<f32>(b130, 0x18) * 1.0f;
                                vector3f->z = vector3f->z + b230 * 1.0f;
                                s32 v50 = toInt(calcWallViewAngle(true, player, 1.0f));
                                calcViewPosition((sead::Vector3f*)((s32)b130 + (v47 << 2)), vector3f, mAngleX, v50, x37);
                                calcViewPosition((sead::Vector3f*)((s32)b1ac + (v47 << 2) + 0x1C), vector3f, v19, v50, x37);
                            }
                            i++;
                            if (i >= 2) break;
                            if (i == 0) goto L1E7;
                            v41 = 0;
                        }
                        x64 = x49;
                        x65 = vector.x;
                        y5 = vector.y;
                        z4 = vector.z;
                        j = 0;
                        x8 = x64;
                    L225:;
                        do {
                            s8 v55 = field<s8>(b130, j + 0x34);
                            if (v55 == 0) {
                                x66 = 0.0f;
                                x67 = 0.0f;
                            } else {
                                s32 v56 = (s32)b130 + j * 0xC;
                                f32 x68 = x65 - field<f32>(v56, 0x0);
                                f32 x69 = y5 - field<f32>(v56, 0x4);
                                f32 x70 = z4 - field<f32>(v56, 0x8);
                                x66 = __builtin_sqrtf(x68 * x68 + x69 * x69 + x70 * x70);
                                s32 v57 = (s32)b1ac + j * 0xC + 0x1C;
                                f32 x71 = x65 - field<f32>(v57, 0x0);
                                f32 x72 = y5 - field<f32>(v57, 0x4);
                                f32 x73 = z4 - field<f32>(v57, 0x8);
                                x67 = __builtin_sqrtf(x71 * x71 + x72 * x72 + x73 * x73);
                            }
                            if (!(x66 > x67)) x66 = x67;
                            if (x8 < x66) x8 = x66;
                            if (v55 != 0) {
                                s32 v58 = (s32)b1ac + j * 0xC + 4;
                                f32 x74 = x65 - field<f32>(v58, 0x0);
                                f32 x75 = y5 - field<f32>(v58, 0x4);
                                f32 x76 = z4 - field<f32>(v58, 0x8);
                                f32 x77 = __builtin_sqrtf(x74 * x74 + x75 * x75 + x76 * x76);
                                if (x77 > x64) x64 = x77;
                            }
                            j++;
                        } while (j < 2);
                        v15 = 1;
                        if (x64 < x8) goto L293;
                        x8 = x64;
                        goto L293;
                    }
                    x64 = x49;
                    x65 = vector.x;
                    y5 = vector.y;
                    z4 = vector.z;
                    j = 0;
                    x8 = x64;
                    goto L225;
                }
            L293:;
                f32 checkedDistance = distance;
                for (;;) {
                    s32 v59 = field<s32>(b130, 0x40);
                    field<f32>(push, 0x0) = 0.0f;
                    field<f32>(push, 0x4) = 0.0f;
                    if (v59 != 0) checkedDistance = distance;
                    field<f32>(push, 0x8) = 0.0f;
                    ((sead::Vector3f*)((s32)b1ac + 4))->setMul(mViewDirection, checkedDistance);
                    f32 x82 = field<f32>(b1ac, 0x8);
                    f32 x83 = field<f32>(b1ac, 0xC);
                    vector8.x = field<f32>(b1ac, 0x4);
                    vector8.y = x82;
                    vector8.z = x83;
                    lineEnd.setAdd(lineStart, vector8);
                    if (x8 > 0.0f && v15 == 0 && v18 != 0) {
                        field<u8>(b1d8, 0x28) = 1;
                    } else {
                        field<u8>(b1d8, 0x28) = 0;
                    }
                    mStopsAtFirstContact = mAngleX != v19 ? 1 : 0;
                    isHit = sCollisionMgr->checkLine((SweepQuery*)b1d8, 3);
                    if (mHasFixedAngle && isTest) break;
                    if (isHit) {
                        v15 = 0;
                        if (0.0f <= mNearestContactDistanceSq) {
                            hitRate = checkedDistance / distance;
                            ((sead::Vector3f*)((s32)b1ac + 4))->setSub(mNearestContact, lineEnd);
                            x10 = field<f32>(b1ac, 0x4) * mViewDirection.x + field<f32>(b1ac, 0x8) * mViewDirection.y + field<f32>(b1ac, 0xC) * mViewDirection.z;
                            goto L2E1;
                        }
                    }
                    if (!(checkedDistance >= distance)) {
                        checkedDistance += 1.0f;
                        if (!(distance < checkedDistance)) continue;
                        checkedDistance = distance;
                        continue;
                    }
                    hitRate = -1.0f;
                L2E1:;
                    freeDistance = distance;
                    if (field<s32>(b130, 0x40) != 0) goto L352;
                    if (0.0f > hitRate) {
                        s32 angleX3 = mAngleX;
                        bool isCheckingSides = mIsCheckingSides;
                        field<s32>(b1ac, 0x0) = angleX3;
                        if (isCheckingSides) {
                            s32 v66 = bestAngleX;
                            if (angleX3 <= v66) {
                                mAngleX = v66;
                                goto L352;
                            }
                        }
                        s32 v67 = v20;
                        if (v67 >= 0) {
                            if (v67 >= 4) {
                                field<s32>(b130, 0x40) = 1;
                                goto L148;
                            }
                            s32 v68 = field<s32>(b1ac, 0x34) + angleX3;
                            mAngleX = (s32)(v68 + ((u32)v68 >> 0x1F)) >> 1;
                            v69 = v20 + 1;
                        } else {
                            if (field<s32>(b130, 0x3C) == angleX3) goto L352;
                            s32 v70 = field<s32>(b1ac, 0x34) + angleX3;
                            mAngleX = (s32)(v70 + ((u32)v70 >> 0x1F)) >> 1;
                            v69 = 0;
                        }
                        v20 = v69;
                        goto L148;
                    }
                    s32 angleX2 = mAngleX;
                    if (angleX2 == v19) {
                        if (isTest) {
                            isFree = 0;
                            return isFree;
                        }
                        vector10.setMul(mViewDirection, x10);
                        s32 y6 = bits(vector10.y);
                        s32 z5 = bits(vector10.z);
                        field<s32>(b1ac, 0x0) = bits(vector10.x);
                        field<s32>(b1ac, 0x4) = y6;
                        field<s32>(b1ac, 0x8) = z5;
                        vector12.setAdd(lineEnd, *(sead::Vector3f*)b1ac);
                        f32 x105 = vector4.x - vector12.x;
                        f32 x106 = vector4.y - vector12.y;
                        f32 x107 = vector4.z - vector12.z;
                        freeDistance = __builtin_sqrtf(x105 * x105 + x106 * x106 + x107 * x107);
                        goto L352;
                    }
                    s32 v63 = v20;
                    field<s32>(b1ac, 0x34) = angleX2;
                    if (v63 < 0) {
                        s32 v65 = angleX2 + sWallAngleXStep;
                        mAngleX = v65;
                        if (v65 < v19) goto L148;
                        mAngleX = v19;
                        goto L148;
                    }
                    if (v63 >= 4) {
                        field<s32>(b130, 0x40) = 1;
                        mAngleX = field<s32>(b1ac, 0x0);
                        goto L148;
                    }
                    s32 v64 = angleX2 + field<s32>(b1ac, 0x0);
                    mAngleX = (s32)(v64 + ((u32)v64 >> 0x1F)) >> 1;
                    v20++;
                    goto L148;
                }
                isFree = isHit ^ 1;
                return isFree;
            }
        L352:;
            angleX4 = mAngleX;
            v71 = bestAngleX;
            if (angleX4 > v71 || !mIsCheckingSides) {
                bestAngleX = angleX4;
                bestDistance = freeDistance;
                v72 = mIsCheckingSides;
                v73 = 0;
                if (v72 == v73) {
                    mIsCheckingSides = true;
                    goto L369;
                }
            } else if (v71 == angleX4 && bestDistance > freeDistance) {
                bestDistance = freeDistance;
            }
            v72 = v21;
            v73 = 0;
            if (v72 != v73) {
                v72 = v13;
                v73 = 0;
                if (v72 == v73) goto L36D;
                sideRate = 0.0f;
                v13 = 0;
            }
        L369:;
            if ((0 & ~field<s32>(b130, 0x40)) == 0) continue;
        L36D:;
            if (isTest) goto L4AF;
            if (fissureView == cFissureView_Search) {
                bestAngleX = sFissureAngleX;
            } else if (v2 != 0) {
                mTargetAngleX = sMaxFieldWallAngleX;
            }
            mAngleX = bestAngleX;
            break;
        }
    L385:;
        f32 wallDistance = mWallDistance;
        mIsFirstWallCalc = false;
        f32 distanceRate = wallDistance < bestDistance ? 0.05f : 0.3f;
        bool v74 = isInField();
        f32 minDistance = v74 ? 10.0f : 5.5f;
        f32 x110 = 6.5f;
        if (fissureView != cFissureView_Off && (fissureView != cFissureView_On || mFissureFrames < 0x14)) {
            mWallDistance = x110;
        } else {
            if (v2 != 0 && mUraOmoteOutFrames >= 0xF) {
                wallDistance2 = mWallDistance;
                newDistance = wallDistance2 + (x110 - wallDistance2) * distanceRate;
                if (wallDistance2 >= 6.5f) {
                    if (!(newDistance < x110)) {
                        if (!(newDistance > wallDistance2)) goto L3C3;
                        goto L3E7;
                    }
                } else {
                    if (newDistance < wallDistance2) goto L3E7;
                    if (!(newDistance > x110)) goto L3C3;
                }
            } else {
                if (mHasFixedAngle && fissureView == cFissureView_Off) {
                    mWallDistance = mFixedDistance;
                    goto L3EA;
                }
                f32 wallDistance3 = mWallDistance;
                wallDistance2 = wallDistance3 < minDistance ? wallDistance3 : minDistance;
                if (wallDistance3 <= distance || mIsEnteringWall) {
                    newDistance = wallDistance3 + (bestDistance - wallDistance3) * distanceRate;
                    if (newDistance < wallDistance2) goto L3E7;
                    if (!(newDistance > distance)) goto L3C3;
                    newDistance = distance;
                    goto L3C3;
                }
                x110 = wallDistance3;
                newDistance = wallDistance3 + (bestDistance - wallDistance3) * distanceRate;
                if (newDistance < wallDistance2) goto L3E7;
                if (!(newDistance > x110)) goto L3C3;
            }
            newDistance = x110;
            goto L3C3;
        L3E7:;
            newDistance = wallDistance2;
        L3C3:;
            mWallDistance = newDistance;
        }
    L3EA:;
        f32 x112 = 0.8f;
        f32 atHeight = mAtHeight;
        f32 wallDistance4 = mWallDistance;
        if (distance - minDistance != 0.0f) x112 = (atHeight - x112) * (wallDistance4 - minDistance) / (distance - minDistance) + x112;
        mWallAtHeight = x112;
    } else {
        vector7.setSub(mFixedPosition, view->mAt);
        f32 x117 = vector7.x;
        f32 y7 = vector7.y;
        f32 z6 = vector7.z;
        f32 x118 = __builtin_sqrtf(x117 * x117 + y7 * y7 + z6 * z6);
        if (mHasReachedFixedDistance) {
            fixedRate = 1.0f;
        } else {
            f32 wallDistance5 = mWallDistance;
            if (!(wallDistance5 < x118)) {
                if (wallDistance5 - x118 > 0.01f) {
                    if (wallDistance5 - x118 >= 0.1f) goto LE7;
                    fixedRate = -0.9f * (wallDistance5 - x118 - 0.01f) / 0.09f + 1.0f;
                    goto LE2;
                }
            } else if (x118 - wallDistance5 > 0.01f) {
                if (x118 - wallDistance5 >= 0.1f) {
                    fixedRate = 0.05f;
                    goto LE7;
                }
                fixedRate = -0.95f * (x118 - wallDistance5 - 0.01f) / 0.09f + 1.0f;
                goto LE2;
            }
            fixedRate = 1.0f;
            goto LE5;
        LE2:;
            if (bits(fixedRate) != 0x3F800000) goto LE7;
        LE5:;
            mHasReachedFixedDistance = true;
        }
    LE7:;
        f32 wallDistance6 = mWallDistance;
        mWallAtHeight = mAtHeight;
        mWallDistance = wallDistance6 + (x118 - wallDistance6) * fixedRate;
    }
    mWallFovy = mZoom.mFovy;
    if (!mIsEnteringWall) {
        calcViewPosition(&mViewDirection, (sead::Vector3f*)&sead::Vector3f::zero, startAngleX, mAngleY, 1.0f);
    } else {
        calcViewPosition(&mViewDirection, (sead::Vector3f*)&sead::Vector3f::zero, mAngleX, mAngleY, 1.0f);
    }
    vector9.setMul(mViewDirection, mWallDistance);
    y8 = vector9.y;
    z7 = vector9.z;
    vector3.x = vector9.x;
    vector3.y = y8;
    vector3.z = z7;
    view->mPosition.setAdd(view->mAt, vector3);
    push2.x = 0.0f;
    push2.y = 0.0f;
    push2.z = 0.0f;
    if (!mIsWallMode || !mHasFixedPosition) {
        s32 v79 = field<s32>(b218, 0x20);
        field<s32>(b218, 0x1C) = (s32)view;
        f32 x134 = field<f32>(v79, 0x4);
        f32 x135 = field<f32>(v79, 0x8);
        vector14.x = field<f32>(v79, 0x0);
        vector14.y = x134;
        vector14.z = x135;
        field<s32>(b218, 0x20) = (s32)&vector15;
        vector6.setSub(*(sead::Vector3f*)field<s32>(b218, 0x1C), vector14);
        f32 x140 = vector6.x;
        f32 y9 = vector6.y;
        f32 z8 = vector6.z;
        f32 x141 = __builtin_sqrtf(x140 * x140 + y9 * y9 + z8 * z8);
        if (x141 > 0.0f) {
            f32 x142 = 1.6f / x141;
            vector6.x = x140 * x142;
            vector6.y = y9 * x142;
            vector6.z = z8 * x142;
        }
        vector15.setSub(*(sead::Vector3f*)field<s32>(b218, 0x1C), vector6);
        field<s32>(b218, 0x0) = (s32)&push2;
        field<f32>(b218, 0x2C) = 0.8f;
        field<s32>(b218, 0x4) = (s32)&mPushFilterDelegate;
        bool isPushed = sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)b218, 0xF, 2.0f, 4.0f);
        if (isPushed) {
            ((sead::Vector3f*)b1ac)->setMul(mViewDirection, mViewDirection.x * push2.x + mViewDirection.y * push2.y + mViewDirection.z * push2.z);
            f32 x154 = field<f32>(b1ac, 0x4);
            f32 x155 = field<f32>(b1ac, 0x8);
            vector11.x = field<f32>(b1ac, 0x0);
            vector11.y = x154;
            vector11.z = x155;
            push2.setSub(push2, vector11);
            ((sead::Vector3f*)b1ac)->setMul(sead::Vector3f::ey, push2.x * sead::Vector3f::ey.x + push2.y * flt((s32)data_007A9240) + push2.z * flt((s32)data_007A9244));
            f32 x163 = field<f32>(b1ac, 0x4);
            f32 x164 = field<f32>(b1ac, 0x8);
            vector13.x = field<f32>(b1ac, 0x0);
            vector13.y = x163;
            vector13.z = x164;
            push2.setSub(push2, vector13);
        }
        f32 x169 = mCollisionPush.x;
        f32 y10 = mCollisionPush.y;
        f32 z9 = mCollisionPush.z;
        mCollisionPush.x = x169 + (push2.x - x169) * 0.15f;
        mCollisionPush.y = y10 + (push2.y - y10) * 0.15f;
        mCollisionPush.z = z9 + (push2.z - z9) * 0.15f;
        view->mPosition.setAdd(view->mPosition, mCollisionPush);
        if (!mIsWallMode || !mHasFixedPosition) view->mPosition.y += -0.8f;
    }
    keepInsideRoomEdge(view, player);
    if (!mIsEnteringWall) {
        s32 angleX5 = mAngleX;
        mAngleX = startAngleX;
        mWallAngleX = angleX5;
    }
L4AF:;
    isFree = 1;
    return isFree;
}

bool PlayerCamera::calcWallPositionAtOnce(CameraView* view, PlayerCameraInfo* player, bool isTest, f32 distance)
{
    sead::Vector3f vector21;
    sead::Vector3f vector20;
    sead::Vector3f vector19;
    sead::Vector3f vector18;
    sead::Vector3f vector17;
    sead::Vector3f vector16;
    sead::Vector3f vector15;
    sead::Vector3f vector14;
    sead::Vector3f vector13;
    sead::Vector3f vector12;
    sead::Vector3f vector11;
    f32 b2220;
    f32 b1258;
    f32 b1250;
    sead::Vector3f vector10;
    sead::Vector3f vector9;
    sead::Vector3f vector8;
    sead::Vector3f vector7;
    PlayerCameraInfo playerCameraInfo;
    s32 b220;
    s32 b218;
    s32 b210[3];
    sead::Vector3f vector6;
    sead::Vector3f vector5;
    s32 b1e4[15];
    s32 b1a0[11];
    s32 b174[11];
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    s32 b118[15];
    s32 bd0[11];
    sead::Vector3f vector;
    s32 r10;
    s32 r11;
    s32 v63;
    f32 y;
    s32 z;
    s32 angleY;
    s32 v29;
    s32 v43;
    s32 angleY3;
    s32 v48;
    f32 x62;
    f32 x63;
    f32 y5;
    f32 z4;
    s32 j;
    f32 x64;
    f32 x65;
    f32 x;
    bool v61;
    f32 x88;
    f32 x93;
    s32 v68;
    s32 angleX3;
    s32 v69;
    s32 v70;
    s32 v71;
    f32 x106;
    f32 x107;
    f32 y9;
    f32 z8;
    s32 v = mAngleX;
    s32 v2 = sPlayerMgr->isPlayerState(0x62);
    bool v3 = isInField();
    bool isWallMode = mIsWallMode;
    s32 v4 = v3 ? sMaxFieldWallAngleX : sMaxWallAngleX;
    FissureView v5 = mFissureView;
    if (isWallMode) {
        s32 v6 = degToAngle(mWallParam->mAngleX);
        if (!mIsEnteringWall) mAngleX = v6;
        b218 = v6 - v4;
        s32 v7 = absAngle(&b218);
        if ((u32)v7 <= 16) v4 = v6;
        if (!isTest && !mIsEnteringWall) {
            mHasFixedPosition = false;
            playerCameraInfo.mPosition = NULL;
            playerCameraInfo.mAngle = 0;
            playerCameraInfo.mFlags = 0;
            playerCameraInfo.mKind = 0;
            playerCameraInfo.mRoom = 0;
            playerCameraInfo.mWallInfo = NULL;
            playerCameraInfo.mWallAngle = 0;
            playerCameraInfo.mIsPreWallIn = false;
            sPlayerMgr->getCameraInfo(&playerCameraInfo);
            sead::Vector3f* vector3f = &playerCameraInfo.mWallInfo->mNormal;
            s32 angle = getAngle(vector3f->x, vector3f->z);
            findFixedCamera(sPlayerMgr->mPlayerPosition, angle);
            mHasReachedFixedDistance = false;
            if (!mHasFixedPosition) {
                mFixedCameraId = 0;
                mIsFixedCameraChanged = false;
            }
        }
    }
    s32 v10 = mAngleX;
    s32 v11 = 0;
    field<s32>(bd0, 0x10) = (u32)r10 >> 16 << 16 | (u32)-1 >> 16;
    f32 x5 = 0.0f;
    field<s32>(bd0, 0x0) = 0;
    field<s32>(bd0, 0x4) = 0;
    field<s32>(bd0, 0x8) = 0;
    field<s32>(bd0, 0xC) = 0;
    field<s32>(bd0, 0x14) = 0xFF;
    field<s32>(bd0, 0x18) = 0;
    f32 x6 = x5;
    field<s32>(bd0, 0x1C) = 0;
    field<s32>(bd0, 0x20) = 0;
    field<f32>(bd0, 0x24) = x5;
    field<u8>(bd0, 0x28) = 0;
    field<u8>(bd0, 0x29) = 1;
    memcpy(b118, bd0, 0x2A);
    field<f32>(b118, 0x2C) = x5;
    f32 x7 = x5;
    copy<3>((void*)((s32)b118 + 0x30), (void*)&sead::Vector3f::zero);
    field<s32>(b1a0, 0x0) = 0;
    field<s32>(b1a0, 0x4) = 0;
    field<s32>(b1a0, 0x8) = 0;
    field<s32>(b1a0, 0x10) = (u16)-1 | r11 & (-0x10000);
    field<s32>(b1a0, 0xC) = 0;
    field<s32>(b1a0, 0x14) = 0xFF;
    field<s32>(b1a0, 0x18) = 0;
    field<s32>(b1a0, 0x1C) = 0;
    field<s32>(b1a0, 0x20) = 0;
    field<f32>(b1a0, 0x24) = x5;
    field<u8>(b1a0, 0x28) = 0;
    field<u8>(b1a0, 0x29) = 1;
    s32 v13 = 1;
    s32 v14 = 1;
    s32 v15 = 0;
    mIsCheckingSides = false;
    s32 v16 = 0;
    s32 v17 = 0;
    s32 v18 = v15;
    if (isTest || !mIsWallMode || !mHasFixedPosition) {
        s32 v19 = v4;
        for (;;) {
            s32 v20 = 0;
            s32 v21 = 0;
            y = view->mAt.y;
            z = bits(view->mAt.z);
            s32 v22 = 0;
            s32 v23 = -1;
            s32 v24 = 0;
            playerCameraInfo.mCarryMove.y = view->mAt.x;
            playerCameraInfo.mCarryMove.z = y;
            field<s32>(&playerCameraInfo, 0x1C) = z;
            f32 x8 = 0.0f;
            playerCameraInfo.mCarryMove.z = y + -0.8f;
            if (mIsCheckingSides) {
                if (!mIsWallMode || !player) goto L33B;
                f32 x9 = x7 + 1.0f;
                x7 = 0.999f <= x9 ? 1.0f : x9;
                f32 x10 = x7;
                if (x7 == 1.0f) v24 = 1;
                if (v13 == 0) {
                    angleY = mAngleY;
                } else {
                    angleY = getWallAngle(player);
                }
                s32 v25 = angleY + 0x40000000;
                s32 v26 = angleY + (s32)(s32)0xC0000000;
                b220 = player->mAngle - (mAngleY + 0x40000000);
                s32 v27 = absAngle(&b220);
                s32 v28 = v13;
                if ((u32)v27 > 0x40000000) {
                    if (v28 != 0) goto L104;
                } else if (v28 == 0) {
                    goto L104;
                }
                v29 = v25;
                goto L107;
            L104:;
                v29 = v26;
            L107:;
                sinCos(&b1258, &b1250, v29);
                playerCameraInfo.mCarryMove.y = playerCameraInfo.mCarryMove.y + b1258 * x10;
                field<f32>(&playerCameraInfo, 0x1C) = field<f32>(&playerCameraInfo, 0x1C) + b1250 * x10;
            }
            mAngleX = mHasFixedAngle ? mFixedAngleX : v10;
        L118:;
            for (;;) {
                f32 angleY2 = flt(mAngleY);
                f32 x17 = flt(toInt(calcWallViewAngle(!mIsCheckingSides || v13 == 0 ? 0 : 1, player, x7)));
                (f32&)mAngleY = x17;
                if (v14 != 0 || v16 != mAngleX || v17 != bits(x17)) {
                    calcViewPosition(&mViewDirection, (sead::Vector3f*)&sead::Vector3f::zero, mAngleX, bits(x17), 1.0f);
                    v14 = 0;
                    v16 = mAngleX;
                    v17 = mAngleY;
                }
                (f32&)mAngleY = angleY2;
                vector9.setMul(mViewDirection, 0.1f);
                f32 y2 = vector9.y;
                f32 z2 = vector9.z;
                vector6.x = vector9.x;
                vector6.y = y2;
                vector6.z = z2;
                vector2.setAdd(*(sead::Vector3f*)&playerCameraInfo.mCarryMove.y, vector6);
                field<s32>(b1a0, 0x0) = (s32)b210;
                field<s32>(b1a0, 0x14) = 0x79;
                field<s32>(b1a0, 0x4) = (s32)&mViewContactDelegate;
                f32 x29 = vector2.x;
                field<s32>(b1a0, 0x20) = (s32)&vector2;
                field<s32>(b1a0, 0x1C) = (s32)&vector4;
                mViewLineStart.x = x29;
                mViewLineStart.y = vector2.y;
                mViewLineStart.z = vector2.z;
                mNearestContactDistanceSq = -1.0f;
                field<f32>(b118, 0x2C) = 1.0f;
                field<s32>(b118, 0x14) = 0x79;
                field<s32>(b118, 0x20) = (s32)&vector2;
                field<s32>(b118, 0x1C) = (s32)&vector4;
                field<s32>(b118, 0x0) = (s32)&vector8;
                field<s32>(b118, 0x4) = 0;
                bool hasFixedAngle = mHasFixedAngle;
                if ((hasFixedAngle && !isTest) || mFissureView == cFissureView_Search || mUraOmoteOutFrames >= 0xF) goto L353;
                if (x5 != 0.0f) {
                    if (x5 > 0.0f && v15 == 0 && v18 == 0) {
                        field<s32>(b174, 0x0) = 0;
                        field<s32>(b174, 0x14) = 0xFF;
                        field<s32>(b174, 0x4) = 0;
                        field<s32>(b174, 0x8) = 0;
                        field<s32>(b174, 0xC) = 0;
                        field<s16>(b174, 0x10) = -1;
                        field<s32>(b174, 0x18) = 0;
                        field<s32>(b174, 0x1C) = 0;
                        field<s32>(b174, 0x20) = 0;
                        field<f32>(b174, 0x24) = 0.0f;
                        field<u8>(b174, 0x28) = 0;
                        field<u8>(b174, 0x29) = 1;
                        memcpy(b1e4, b174, 0x2A);
                        field<f32>(b1e4, 0x2C) = x5 * 1.04f;
                        s32 x30 = bits(sead::Vector3f::zero.x);
                        s32 y3 = bits(sead::Vector3f::zero.y);
                        field<s32>(b1e4, 0x38) = bits(sead::Vector3f::zero.z);
                        field<s32>(b1e4, 0x1C) = (s32)&vector3;
                        field<s32>(b1e4, 0x20) = (s32)&vector3;
                        field<s32>(b1e4, 0x30) = x30;
                        field<s32>(b1e4, 0x34) = y3;
                        sCollisionMgr->cachePolygonsNear((SphereSweepQuery*)b1e4, 0xFF, 0);
                        v18 = 1;
                    }
                } else if ((hasFixedAngle & -isTest) == 0 && !mIsFirstWallCalc) {
                    f32 x35 = mZoom.mTargetDistance + 0.3f;
                    calcViewPosition(&vector7, (sead::Vector3f*)&playerCameraInfo.mCarryMove.y, mAngleX, mAngleY, x35);
                    calcViewPosition(&vector, (sead::Vector3f*)&playerCameraInfo.mCarryMove.y, v19, mAngleY, x35);
                    f32 x47 = calcCircumcircle(&vector3, &vector7, &vector, (sead::Vector3f*)&playerCameraInfo.mCarryMove.y);
                    s32 i = 0;
                L1B3:;
                    for (;;) {
                        v43 = 1;
                        for (;;) {
                            s32 v44 = !player ? 0 : 1;
                            field<u8>(b1e4, i + 0x34) = v44;
                            if (v44 != 0) {
                                if (v43 == 0 || !player) {
                                    angleY3 = mAngleY;
                                } else {
                                    angleY3 = getWallAngle(player);
                                }
                                s32 v45 = angleY3 + (s32)(s32)0xC0000000;
                                s32 v46 = angleY3 + 0x40000000;
                                field<s32>(b1e4, 0x38) = player->mAngle - (mAngleY + 0x40000000);
                                s32 v47 = absAngle((s32*)((s32)b1e4 + 0x38));
                                if ((u32)v47 > 0x40000000) {
                                    if (v43 != 0) goto L1B8;
                                } else if (v43 == 0) {
                                    goto L1B8;
                                }
                                v48 = v46;
                                goto L1BB;
                            L1B8:;
                                v48 = v45;
                            L1BB:;
                                s32 v49 = i * 3;
                                sead::Vector3f* vector3f2 = (sead::Vector3f*)((s32)b1e4 + (v49 << 2) + 0x1C);
                                f32 y4 = view->mAt.y;
                                f32 z3 = view->mAt.z;
                                vector3f2->x = view->mAt.x;
                                vector3f2->y = y4;
                                vector3f2->z = z3;
                                vector3f2->y = y4 + -0.8f;
                                sinCos(&b2220, (f32*)b1e4, v48);
                                vector3f2->x = vector3f2->x + b2220 * 1.0f;
                                vector3f2->z = vector3f2->z + field<f32>(b1e4, 0x0) * 1.0f;
                                s32 v52 = toInt(calcWallViewAngle(true, player, 1.0f));
                                calcViewPosition((sead::Vector3f*)((s32)b174 + (v49 << 2) + 4), vector3f2, mAngleX, v52, x35);
                                calcViewPosition((sead::Vector3f*)((s32)b1e4 + (v49 << 2) + 4), vector3f2, v19, v52, x35);
                            }
                            i++;
                            if (i >= 2) break;
                            if (i == 0) goto L1B3;
                            v43 = 0;
                        }
                        x5 = x47;
                        x62 = x47;
                        x63 = vector3.x;
                        y5 = vector3.y;
                        z4 = vector3.z;
                        j = 0;
                    L1F1:;
                        do {
                            s8 v57 = field<s8>(b1e4, j + 0x34);
                            if (v57 == 0) {
                                x64 = 0.0f;
                                x65 = 0.0f;
                            } else {
                                s32 v58 = (s32)b174 + j * 0xC + 4;
                                f32 x66 = x63 - field<f32>(v58, 0x0);
                                f32 x67 = y5 - field<f32>(v58, 0x4);
                                f32 x68 = z4 - field<f32>(v58, 0x8);
                                x64 = __builtin_sqrtf(x66 * x66 + x67 * x67 + x68 * x68);
                                s32 v59 = (s32)b1e4 + j * 0xC + 4;
                                f32 x69 = x63 - field<f32>(v59, 0x0);
                                f32 x70 = y5 - field<f32>(v59, 0x4);
                                f32 x71 = z4 - field<f32>(v59, 0x8);
                                x65 = __builtin_sqrtf(x69 * x69 + x70 * x70 + x71 * x71);
                            }
                            if (!(x64 > x65)) x64 = x65;
                            if (x5 < x64) x5 = x64;
                            if (v57 != 0) {
                                s32 v60 = (s32)b1e4 + j * 0xC + 0x1C;
                                f32 x72 = x63 - field<f32>(v60, 0x0);
                                f32 x73 = y5 - field<f32>(v60, 0x4);
                                f32 x74 = z4 - field<f32>(v60, 0x8);
                                f32 x75 = __builtin_sqrtf(x72 * x72 + x73 * x73 + x74 * x74);
                                if (x75 > x62) x62 = x75;
                            }
                            j++;
                        } while (j < 2);
                        v15 = 1;
                        if (x62 < x5) goto L261;
                        x5 = x62;
                        goto L261;
                    }
                    x5 = x47;
                    x62 = x47;
                    x63 = vector3.x;
                    y5 = vector3.y;
                    z4 = vector3.z;
                    j = 0;
                    goto L1F1;
                }
            L261:;
                f32 x76 = distance;
                for (;;) {
                    field<f32>(b210, 0x0) = 0.0f;
                    field<f32>(b210, 0x4) = 0.0f;
                    if (v22 != 0) x76 = distance;
                    field<f32>(b210, 0x8) = 0.0f;
                    vector14.setMul(mViewDirection, x76);
                    f32 y6 = vector14.y;
                    f32 z5 = vector14.z;
                    field<f32>(b1e4, 0x0) = vector14.x;
                    field<f32>(b1e4, 0x4) = y6;
                    field<f32>(b1e4, 0x8) = z5;
                    vector4.setAdd(vector2, *(sead::Vector3f*)b1e4);
                    if (x5 > 0.0f && v15 == 0 && v18 != 0) {
                        field<u8>(b1a0, 0x28) = 1;
                    } else {
                        field<u8>(b1a0, 0x28) = 0;
                    }
                    mStopsAtFirstContact = mAngleX != v19 ? 1 : 0;
                    v61 = sCollisionMgr->checkLine((SweepQuery*)b1a0, 3);
                    if (mHasFixedAngle && isTest) break;
                    if (v61) {
                        v15 = 0;
                        if (0.0f <= mNearestContactDistanceSq) {
                            x88 = x76 / distance;
                            vector16.setSub(mNearestContact, vector4);
                            x8 = vector16.x * mViewDirection.x + vector16.y * mViewDirection.y + vector16.z * mViewDirection.z;
                            goto L2AF;
                        }
                    }
                    if (!(x76 >= distance)) {
                        x76 += 1.0f;
                        if (!(distance < x76)) continue;
                        x76 = distance;
                        continue;
                    }
                    x88 = -1.0f;
                L2AF:;
                    x93 = distance;
                    if (v22 != 0) goto L320;
                    if (0.0f > x88) {
                        s32 angleX2 = mAngleX;
                        v21 = angleX2;
                        if (mIsCheckingSides) {
                            s32 v66 = v11;
                            if (angleX2 <= v66) {
                                mAngleX = v66;
                                goto L320;
                            }
                        }
                        s32 v67 = v23;
                        if (v67 >= 0) {
                            if (v67 >= 4) {
                                v22 = 1;
                                goto L118;
                            }
                            mAngleX = (s32)(v20 + angleX2 + ((u32)(v20 + angleX2) >> 0x1F)) >> 1;
                            v68 = v23 + 1;
                        } else {
                            if (v10 == angleX2) goto L320;
                            mAngleX = (s32)(v20 + angleX2 + ((u32)(v20 + angleX2) >> 0x1F)) >> 1;
                            v68 = 0;
                        }
                        v23 = v68;
                        goto L118;
                    }
                    s32 angleX = mAngleX;
                    if (angleX == v19) {
                        if (isTest) {
                            v63 = 0;
                            return v63;
                        }
                        vector18.setMul(mViewDirection, x8);
                        f32 y7 = vector18.y;
                        f32 z6 = vector18.z;
                        vector13.x = vector18.x;
                        vector13.y = y7;
                        vector13.z = z6;
                        vector20.setAdd(vector4, vector13);
                        f32 x101 = playerCameraInfo.mCarryMove.y - vector20.x;
                        f32 x102 = playerCameraInfo.mCarryMove.z - vector20.y;
                        f32 x103 = field<f32>(&playerCameraInfo, 0x1C) - vector20.z;
                        x93 = __builtin_sqrtf(x101 * x101 + x102 * x102 + x103 * x103);
                        goto L320;
                    }
                    s32 v64 = v23;
                    v20 = angleX;
                    if (v64 < 0) {
                        s32 v65 = angleX + sWallAngleXStep;
                        mAngleX = v65;
                        if (v65 < v19) goto L118;
                        mAngleX = v19;
                        goto L118;
                    }
                    if (v64 < 4) {
                        mAngleX = (s32)(angleX + v21 + ((u32)(angleX + v21) >> 0x1F)) >> 1;
                        v23++;
                        goto L118;
                    }
                    v22 = 1;
                    mAngleX = v21;
                    goto L118;
                }
                v63 = v61 ^ 1;
                return v63;
            }
        L320:;
            angleX3 = mAngleX;
            v69 = v11;
            if (angleX3 > v69 || !mIsCheckingSides) {
                v11 = angleX3;
                x6 = x93;
                v70 = mIsCheckingSides;
                v71 = 0;
                if (v70 == v71) {
                    mIsCheckingSides = true;
                    goto L337;
                }
            } else if (v69 == angleX3 && x6 > x93) {
                x6 = x93;
            }
            v70 = v24;
            v71 = 0;
            if (v70 != v71) {
                v70 = v13;
                v71 = 0;
                if (v70 == v71) goto L33B;
                x7 = 0.0f;
                v13 = 0;
            }
        L337:;
            if ((0 & ~v22) == 0) continue;
        L33B:;
            if (isTest) goto L47A;
            if (v5 == cFissureView_Search) {
                v11 = sFissureAngleX;
            } else if (v2 != 0) {
                mTargetAngleX = sMaxFieldWallAngleX;
            }
            mAngleX = v11;
            break;
        }
    L353:;
        mIsFirstWallCalc = false;
        bool v72 = isInField();
        f32 x104 = v72 ? 10.0f : 5.5f;
        f32 x105 = 6.5f;
        if (v5 != cFissureView_Off && (v5 != cFissureView_On || mFissureFrames < 0x14)) {
            mWallDistance = x105;
        } else {
            if (v2 != 0 && mUraOmoteOutFrames >= 0xF) {
                f32 wallDistance = mWallDistance;
                x106 = wallDistance;
                x107 = wallDistance + (x105 - x106) * 1.0f;
                if (wallDistance >= 6.5f) {
                    if (!(x107 < x105)) {
                        if (!(x107 > x106)) goto L38C;
                        goto L3B3;
                    }
                } else {
                    if (x107 < x106) goto L3B3;
                    if (!(x107 > x105)) goto L38C;
                }
            } else {
                if (mHasFixedAngle && v5 == cFissureView_Off) {
                    mWallDistance = mFixedDistance;
                    goto L3B6;
                }
                f32 wallDistance2 = mWallDistance;
                x106 = wallDistance2 < x104 ? wallDistance2 : x104;
                if (wallDistance2 <= distance || mIsEnteringWall) {
                    x107 = wallDistance2 + (x6 - wallDistance2) * 1.0f;
                    if (x107 < x106) goto L3B3;
                    if (!(x107 > distance)) goto L38C;
                    x107 = distance;
                    goto L38C;
                }
                x105 = x106;
                x106 = wallDistance2;
                x107 = wallDistance2 + (x6 - wallDistance2) * 1.0f;
                if (!(x107 < x105)) {
                    if (!(x107 > x106)) goto L38C;
                    goto L3B3;
                }
            }
            x107 = x105;
            goto L38C;
        L3B3:;
            x107 = x106;
        L38C:;
            mWallDistance = x107;
        }
    L3B6:;
        f32 x108 = 0.8f;
        f32 atHeight = mAtHeight;
        f32 wallDistance3 = mWallDistance;
        if (distance - x104 != 0.0f) x108 = (atHeight - x108) * (wallDistance3 - x104) / (distance - x104) + x108;
        mWallAtHeight = x108;
    } else {
        vector15.setSub(mFixedPosition, view->mAt);
        f32 x113 = vector15.x;
        f32 y8 = vector15.y;
        f32 z7 = vector15.z;
        f32 wallDistance4 = mWallDistance;
        mWallAtHeight = mAtHeight;
        mWallDistance = wallDistance4 + (__builtin_sqrtf(x113 * x113 + y8 * y8 + z7 * z7) - wallDistance4) * x5;
    }
    mWallFovy = mZoom.mFovy;
    if (!mIsEnteringWall) {
        calcViewPosition(&mViewDirection, (sead::Vector3f*)&sead::Vector3f::zero, v, mAngleY, 1.0f);
    } else {
        calcViewPosition(&mViewDirection, (sead::Vector3f*)&sead::Vector3f::zero, mAngleX, mAngleY, 1.0f);
    }
    vector17.setMul(mViewDirection, mWallDistance);
    y9 = vector17.y;
    z8 = vector17.z;
    vector5.x = vector17.x;
    vector5.y = y9;
    vector5.z = z8;
    view->mPosition.setAdd(view->mAt, vector5);
    vector8.x = 0.0f;
    vector8.y = 0.0f;
    vector8.z = 0.0f;
    if (!mIsWallMode || !mHasFixedPosition) {
        s32 v77 = field<s32>(b118, 0x20);
        field<s32>(b118, 0x1C) = (s32)view;
        copy<3>(&vector10, (void*)v77);
        field<s32>(b118, 0x20) = (s32)&vector12;
        vector19.setSub(*(sead::Vector3f*)field<s32>(b118, 0x1C), vector10);
        f32 x133 = vector19.x;
        f32 y10 = vector19.y;
        f32 z9 = vector19.z;
        f32 x134 = __builtin_sqrtf(x133 * x133 + y10 * y10 + z9 * z9);
        if (x134 > 0.0f) {
            f32 x135 = 1.6f / x134;
            vector19.x = x133 * x135;
            vector19.y = y10 * x135;
            vector19.z = z9 * x135;
        }
        vector12.setSub(*(sead::Vector3f*)field<s32>(b118, 0x1C), vector19);
        field<s32>(b118, 0x0) = (s32)&vector8;
        field<f32>(b118, 0x2C) = 0.8f;
        field<s32>(b118, 0x4) = (s32)&mPushFilterDelegate;
        bool v78 = sCollisionMgr->checkSphereInSteps((SphereSweepQuery*)b118, 0xF, 2.0f, 4.0f);
        if (v78) {
            vector11.setMul(mViewDirection, mViewDirection.x * vector8.x + mViewDirection.y * vector8.y + mViewDirection.z * vector8.z);
            f32 y11 = vector11.y;
            s32 z10 = bits(vector11.z);
            playerCameraInfo.mCarryMove.y = vector11.x;
            playerCameraInfo.mCarryMove.z = y11;
            field<s32>(&playerCameraInfo, 0x1C) = z10;
            vector8.setSub(vector8, *(sead::Vector3f*)&playerCameraInfo.mCarryMove.y);
            vector21.setMul(sead::Vector3f::ey, vector8.x * sead::Vector3f::ey.x + vector8.y * flt((s32)data_007A9240) + vector8.z * flt((s32)data_007A9244));
            f32 y12 = vector21.y;
            s32 z11 = bits(vector21.z);
            playerCameraInfo.mCarryMove.y = vector21.x;
            playerCameraInfo.mCarryMove.z = y12;
            field<s32>(&playerCameraInfo, 0x1C) = z11;
            vector8.setSub(vector8, *(sead::Vector3f*)&playerCameraInfo.mCarryMove.y);
        }
        f32 z12 = mCollisionPush.z;
        f32 x158 = mCollisionPush.x;
        f32 y13 = mCollisionPush.y;
        mCollisionPush.x = x158 + (vector8.x - x158) * 0.15f;
        mCollisionPush.y = y13 + (vector8.y - y13) * 0.15f;
        mCollisionPush.z = z12 + (vector8.z - z12) * 0.15f;
        view->mPosition.setAdd(view->mPosition, mCollisionPush);
        if (!mIsWallMode || !mHasFixedPosition) view->mPosition.y += -0.8f;
    }
    keepInsideRoomEdge(view, player);
    if (!mIsEnteringWall) {
        s32 angleX4 = mAngleX;
        mAngleX = v;
        mWallAngleX = angleX4;
    }
L47A:;
    v63 = 1;
    return v63;
}
