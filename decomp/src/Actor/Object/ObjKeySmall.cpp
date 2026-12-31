#include "Actor/Object/ObjKeySmall.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyWirtShieldStates.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Item/ObjFairy.hpp"
#include "Actor/Item/PickupItem.hpp"
#include "Actor/Object/KeySmallState.hpp"
#include "Actor/Object/ObjBoomerangBase.hpp"
#include "Actor/Object/ObjBoomerangBaseParts.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjPendantDelegate.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraParam.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/SweepQuery.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_006A197C[];
extern s32 data_006A1984;
extern s32 data_006A1988;
extern s32 data_006A198C;
extern s32 data_006A1990;
extern s32 data_006A1994;
extern s32 data_006A1998;
extern u8 data_006A199C[];
extern f32 data_00708B94;
extern f32 data_00708BA4;

// Looks for the ground below the key, which lies half a unit deeper in water. The code uses neither argument.
void ObjKeySmall::updateFloor()
{
    sead::Vector3f start;
    s32 end[3];
    s32 query[11];
    f32 x;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<s32>(query, 0x1C) = 0;
    field<s32>(query, 0x20) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x4) = (s32)&mFloorDelegate;
    start = mPosition;
    s32 y = bits(mPosition.y);
    s32 z = bits(mPosition.z);
    field<s32>(end, 0x0) = bits(mPosition.x);
    field<s32>(end, 0x4) = y;
    field<s32>(end, 0x8) = z;
    start.y += 1.0f;
    field<f32>(end, 0x4) = flt(y) - 20.0f;
    field<s32>(query, 0x1C) = (s32)end;
    field<s32>(query, 0x20) = (s32)&start;
    field<s32>(query, 0x14) = 0x9F;
    mFloorY = -3.40282347e38f;
    mIsFloorWater = false;
    sCollisionMgr->checkLine((SweepQuery*)query, 0xF);
    if (mIsFloorWater) mFloorY -= 0.5f;
}

void ObjKeySmall::setState(KeySmallState state)
{
    f32 x;
    if (mState == cKeySmallState_Hidden) {
        mModel->setVisible(true);
        mShadow->setVisible(true);
    }
    switch (state) {
    case cKeySmallState_Wait:
        updateFloor();
        break;
    case cKeySmallState_Hidden:
        mModel->setVisible(false);
        mShadow->setVisible(false);
        break;
    case cKeySmallState_Fall:
        updateFloor();
        mStartsCamera = true;
        break;
    case cKeySmallState_Pulled:
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        break;
    case cKeySmallState_Landed: default:
        break;
    }
    mState = state;
}

s32 ObjKeySmall::onSignal(s32 signal)
{
    setState(cKeySmallState_Fall);
    return 0;
}

void ObjKeySmall::onGet()
{
    sSoundMgr->playSE(sead::SafeString("SE_S_GET_KEY_SMALL"), NULL);
    mIsTaken = false;
    mIsDead = true;
    setFlag(1, true);
}

void ObjKeySmall::updateModel()
{
    f32 x;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale.x = 1.0f;
    model2->mScale.y = 1.0f;
    model2->mScale.z = 1.0f;
    mModel->updateMatrix();
    mShadow->followActor();
}

bool ObjKeySmall::onHit(ContactInfo* contact)
{
    ColliderAttr* otherAttr;
    f32 x;
    if (!isFlagOn(1) && mState != cKeySmallState_Hidden) {
        otherAttr = contact->mOtherAttr;
        if (!otherAttr) return (s32)otherAttr;
        HitKind hitKind = otherAttr->mHitKind;
        if (hitKind == cHitKind_HookShot) {
            if (mPullerId != 0) goto L77;
            otherAttr = (ColliderAttr*)sActorMgr->mTable.findById(contact->mOtherId);
            ColliderAttr* colliderAttr = otherAttr;
            if (!colliderAttr) return (s32)otherAttr;
            ObjHookShot* objHookShot = sead::DynamicCast<ObjHookShot>((ActorBase*)colliderAttr);
            if (!objHookShot || !objHookShot->startReturn()) goto L77;
        } else {
            if (hitKind != cHitKind_Boomerang) {
                if (hitKind != cHitKind_Body || *sPlayerMgr->mCarriedId != 0) goto L77;
                mIsTaken = true;
                mModel->setVisible(false);
                mShadow->setVisible(false);
                return true;
            }
            if (mPullerId != 0) goto L77;
            otherAttr = (ColliderAttr*)sActorMgr->mTable.findById(contact->mOtherId);
            ColliderAttr* colliderAttr2 = otherAttr;
            if (!colliderAttr2) return (s32)otherAttr;
            ObjBoomerangBase* objBoomerangBase = sead::DynamicCast<ObjBoomerangBase>((ActorBase*)colliderAttr2);
            if (!objBoomerangBase || !objBoomerangBase->startReturn()) goto L77;
        }
        mPullerId = contact->mOtherId;
        mPullMove.x = 0.0f;
        mPullMove.y = 0.0f;
        mPullMove.z = 0.0f;
        setState(cKeySmallState_Pulled);
    }
L77:;
    otherAttr = NULL;
    return (s32)otherAttr;
}

void ObjKeySmall::onEventCalc(Event* event)
{
    CameraParam cameraParam;
    sead::Vector3f target;
    f32 y;
    if (!mIsTaken) {
        if (mStartsCamera) {
            s16 args = mArgs[0];
            if (args != 0 && args != 3) {
                mHasCamera = true;
                MainCamera* camera = sCameraMgr->mCamera;
                f32 angleX = flt(sCameraParams[5].mAngleX);
                f32 angleY = flt(sCameraParams[5].mAngleY);
                f32 distance = sCameraParams[5].mDistance;
                f32 levelDistance = sCameraParams[5].mStereoParam.mLevelDistance;
                f32 factor = sCameraParams[5].mStereoParam.mFactor;
                f32 x = data_00708B94;
                f32 x2 = sCameraParams[5].mAtOffset.x;
                cameraParam.mFovy = sCameraParams[5].mFovy;
                (f32&)cameraParam.mAngleX = angleX;
                (f32&)cameraParam.mAngleY = angleY;
                cameraParam.mDistance = distance;
                cameraParam.mStereoParam.mLevelDistance = levelDistance;
                cameraParam.mStereoParam.mFactor = factor;
                field<f32>(&cameraParam, 0x18) = x;
                cameraParam.mAtOffset.x = x2;
                f32 z = sCameraParams[5].mAtOffset.z;
                f32 x3 = data_00708BA4;
                cameraParam.mAtOffset.y = sCameraParams[5].mAtOffset.y;
                cameraParam.mAtOffset.z = z;
                field<f32>(&cameraParam, 0x28) = x3;
                f32 z2 = mPosition.z;
                y = mPosition.y;
                target.x = mPosition.x;
                target.y = y;
                target.z = z2;
                target.y = mFloorY + cameraParam.mAtOffset.y;
                cameraParam.mAngleY = camera->mAngleY;
                CameraEvent* cameraEvent = mCameraEvent;
                cameraEvent->requestWithCamera(&target, &cameraParam, false);
            }
            mStartsCamera = false;
        }
    } else if (!sPlayerMgr->startGetDemo(cGetItem_KeySmall, (ObjPendantDelegate*)&mGetDelegate)) {
        mIsTaken = false;
    }
}

bool ObjKeySmall::isInRange()
{
    s32 isNear = Actor::isInRange();
    if (mState != cKeySmallState_Hidden && !mIsTaken) {
        mModel->setVisible(isNear);
        mShadow->setVisible(isNear);
    }
    return isNear;
}

bool ObjKeySmall::onFloorContact(ContactInfo* contact)
{
    s32 isAccepted;
    s32 isWater;
    u16 attribute = contact->mAttribute;
    if ((attribute & 0x7E0) == 0x180) {
        isWater = 1;
    } else {
        isWater = 0;
        if ((attribute & 0x1F) == 7) {
            isAccepted = 0;
            return isAccepted;
        }
    }
    f32 y = contact->mPosition.y;
    if (mFloorY < y) {
        mFloorY = y;
        mIsFloorWater = isWater;
    }
    isAccepted = 1;
    return isAccepted;
}

bool ObjKeySmall::onMoveContact(ContactInfo* contact)
{
    return true;
}

void ObjKeySmall::calc()
{
    s32 b20b0[11];
    s32 b2080[15];
    s32 effect[2];
    sead::Vector3f vector;
    f32 x;
    Actor* actor;
    f32 x42;
    f32 y2;
    f32 z2;
    f32 z;
    s32 y3;
    s32 z3;
    f32 floorY;
    f32 y;
    if (mWantsTwinkle && mState != cKeySmallState_Hidden) {
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effects, "Twinkle");
        mWantsTwinkle = false;
    }
    switch (mState) {
    case cKeySmallState_Wait:
        z = mPosition.z;
        copy<2>(&mRestPosition, &mPosition);
        mRestPosition.z = z;
        break;
    case cKeySmallState_Hidden:
        if (isFlagOn(0) && (u16)mArgs[0] == 1) setState(cKeySmallState_Fall);
        break;
    case cKeySmallState_Fall:
        mVelocity.y -= 0.02f;
        mPosition.setAdd(mPosition, mVelocity);
        floorY = mFloorY;
        if (mPosition.y <= floorY) {
            y = mVelocity.y;
            mPosition.y = floorY;
            if (y < -0.07f) {
                if (y < -0.15f) {
                    SoundHandle soundHandle;
                    if (!mIsFloorWater) playSE(sead::SafeString("SE_KeySmall_BOUND"), &soundHandle);
                    if (soundHandle.isAttached()) {
                        f32 volume = -mVelocity.y;
                        if (volume < 0.0f) {
                            volume = 0.0f;
                        } else if (volume > 1.0f) {
                            volume = 1.0f;
                        }
                        soundHandle.setVolume(0, volume);
                    }
                }
                mVelocity.y *= -0.6f;
            } else {
                setState(cKeySmallState_Landed);
                s16 args = mArgs[0];
                if (args != 0 && args != 3 && mHasCamera) {
                    sSoundMgr->playRiddleSound(0);
                    mHasCamera = false;
                }
            }
        }
        break;
    case cKeySmallState_Landed:
        if (!sSoundMgr->isReadingRiddle()) {
            s16 args2 = mArgs[0];
            if (args2 != 0 && args2 != 3) mCameraEvent->requestEnd(sCameraParams[5].mEndFrames);
            setState(cKeySmallState_Wait);
        }
        break;
    case cKeySmallState_Pulled:
        actor = sActorMgr->mTable.findById(mPullerId);
        if (actor) {
            s32 actorId = actor->getActorId();
            if (actorId != cActorId_ObjHookShot) {
                s32 actorId2 = actor->getActorId();
                if (actorId2 != cActorId_ObjBoomerang) {
                    s32 actorId3 = actor->getActorId();
                    if (actorId3 != cActorId_ObjBoomerangRental) {
                        s32 actorId4 = actor->getActorId();
                        if (actorId4 != cActorId_ObjBoomerangHypha) goto L114;
                    }
                }
                if (!((ObjHookShot*)actor)->getPosition(&mPosition)) goto L114;
                mPosition.y -= 0.2f;
            } else {
                Actor* actor2 = (Actor*)actor->checkDerivedRuntimeTypeInfo(ObjHookShot::getRuntimeTypeInfoStatic());
                if (actor2) actor2 = actor;
                if (!actor2 || !((ObjHookShot*)actor2)->getTipPosition(&mPosition, 0.0f)) goto L114;
            }
            mPullMove.setSub(mPosition, mPrevPosition);
            break;
        }
    L114:;
        x42 = mPullMove.x;
        y2 = mPullMove.y;
        z2 = mPullMove.z;
        if (x42 * x42 + y2 * y2 + z2 * z2 > 0.3025f) {
            f32 length = __builtin_sqrtf(x42 * x42 + y2 * y2 + z2 * z2);
            if (length > 0.0f) {
                f32 rate = 0.55f / length;
                f32 x45 = mPullMove.y * rate;
                f32 x46 = mPullMove.z * rate;
                mPullMove.x = x42 * rate;
                mPullMove.y = x45;
                mPullMove.z = x46;
            }
        }
        vector = mPosition;
        mPosition.setAdd(mPosition, mPullMove);
        field<s16>(b20b0, 0x10) = -1;
        field<s32>(b20b0, 0x0) = 0;
        field<s32>(b20b0, 0x4) = 0;
        field<s32>(b20b0, 0x8) = 0;
        field<s32>(b20b0, 0xC) = 0;
        field<s32>(b20b0, 0x14) = 0xFF;
        field<s32>(b20b0, 0x18) = 0;
        field<s32>(b20b0, 0x1C) = 0;
        field<s32>(b20b0, 0x20) = 0;
        field<f32>(b20b0, 0x24) = 0.0f;
        field<u8>(b20b0, 0x28) = 0;
        field<u8>(b20b0, 0x29) = 1;
        memcpy(b2080, b20b0, 0x2A);
        y3 = bits(sead::Vector3f::zero.y);
        z3 = bits(sead::Vector3f::zero.z);
        field<s32>(b2080, 0x30) = bits(sead::Vector3f::zero.x);
        field<s32>(b2080, 0x34) = y3;
        field<s32>(b2080, 0x38) = z3;
        field<s32>(b2080, 0x4) = (s32)&mMoveDelegate;
        field<s32>(b2080, 0x1C) = (s32)&mPosition;
        field<s32>(b2080, 0x20) = (s32)&vector;
        field<s32>(b2080, 0x0) = (s32)&mPosition;
        field<f32>(b2080, 0x2C) = 0.5f;
        field<s32>(b2080, 0xC) = mId;
        field<s32>(b2080, 0x14) = 0x1F;
        clearContacts();
        sCollisionMgr->checkSphere((SphereSweepQuery*)b2080, 0xF, 2.0f, 4.0f);
        setState(cKeySmallState_Fall);
        mStartsCamera = false;
        mPullerId = 0;
        break;
    default:
        break;
    }
    if (mState != cKeySmallState_Hidden) {
        CollisionShape* shape = mShape;
        f32 y4 = mPosition.y;
        f32 z4 = mPosition.z;
        f32 x64 = field<f32>(shape, 0x58);
        shape->mPosition.x = mPosition.x;
        shape->mPosition.y = y4 + x64;
        shape->mPosition.z = z4;
        mShape->update();
        checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x1100, NULL, NULL);
    }
    updateModel();
}

ObjKeySmall::ObjKeySmall(ActorParam* param)
    : Actor(param)
{
    mModel = NULL;
    mState = cKeySmallState_Wait;
    mShape = NULL;
    mHitDelegate.mOwner = NULL;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_006A199C);
    mShadow = NULL;
    mRestPosition = param->mPosition;
    mFloorY = param->mPosition.y;
    mCameraEvent = NULL;
    mPullerId = 0;
    mIsTaken = false;
    mStartsCamera = false;
    mHasCamera = false;
    copy<2>((void*)mGetDelegate.mFunction, (void*)data_006A197C);
    mGetDelegate.mOwner = this;
    s32 v = data_006A1984;
    s32 v2 = data_006A1988;
    mMoveDelegate.mOwner = this;
    mMoveDelegate.mFunction[0] = v;
    mMoveDelegate.mFunction[1] = v2;
    s32 v3 = data_006A198C;
    s32 v4 = data_006A1990;
    mFloorDelegate.mOwner = this;
    mFloorDelegate.mFunction[0] = v3;
    mFloorDelegate.mFunction[1] = v4;
    if (isFlagOn(1)) {
        mIsDead = true;
    } else {
        CollisionShape* collisionShape = createShape(0);
        CollisionShapeSphere* collisionShapeSphere = sead::DynamicCast<CollisionShapeSphere>(collisionShape);
        mShape = collisionShapeSphere;
        collisionShapeSphere->mAttribute = 7;
        mShadow = createShadow(0);
        void* p = operator new(0x108);
        if (!p) {
            mCameraEvent = (CameraEvent*)p;
        } else {
            new (p) CameraEvent("\217\254\214\256\203\103\203\170\203\223\203\147" /* 小鍵イベント */, mId, 0, true);
            mCameraEvent = (CameraEvent*)p;
        }
        mModel = createModel(0, 0, 0, true, 0, 0);
        updateModel();
        s32 v12 = data_006A1994;
        s32 v13 = data_006A1998;
        mHitDelegate.mOwner = this;
        mHitDelegate.mFunction[0] = v12;
        mHitDelegate.mFunction[1] = v13;
        s16 args = param->mArgs[0];
        if (args == 1) {
            if (isFlagOn(0)) goto L94;
        } else if (args != 2) {
            if (args == 3) goto L94;
            setState(cKeySmallState_Wait);
            goto L88;
        }
        setState(cKeySmallState_Hidden);
        goto L88;
    L94:;
        setState(cKeySmallState_Wait);
        mPosition.y = mFloorY;
        updateModel();
    L88:;
        registerEventReceiver();
        mWantsTwinkle = true;
    }
}

ObjKeySmall::~ObjKeySmall()
{

}
