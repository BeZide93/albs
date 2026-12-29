#include "Actor/Object/MojIcePillar.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_0069D230;
extern s32 data_0069D234;
extern u8 data_0069D288[];

void MojIcePillar::executeSleep()
{
    if ((s32)mStateMachine.mTimer >= 7) {
        mHitInfo->reset();
        checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x1200, NULL, NULL);
        HitInfo* hitInfo2 = mHitInfo;
        if (hitInfo2->mKindMask != 0) {
            HitKind kind = hitInfo2->mKind;
            if (kind != cHitKind_Fire) {
                if (kind != cHitKind_Rod) {
                    if (kind == cHitKind_Sword || kind != cHitKind_Bomb) return;
                    playSE(sead::SafeString("SE_IcePillar_BREAK"), NULL);
                    mStateMachine.change(cState_Break);
                    return;
                }
                if (hitInfo2->mElement != 1) return;
            }
            playSE(sead::SafeString("SE_IcePillar_MELT"), NULL);
            mStateMachine.change(cState_Melt);
        }
    }
}

void MojIcePillar::enterMelt()
{
    mCollisionBody->mIsEnabled = false;
    s32 linkedActorId = mLinkedActorId;
    if (linkedActorId == 0) return;
    Actor* actor = sActorMgr->mTable.findById(linkedActorId);
    if (!actor) return;
    actor->onSignal(0);
}

void MojIcePillar::enterBreak()
{
    ((EventPlayerHost&)*this).playBreak();
    mModel->setVisible(false);
    mCollisionBody->mIsEnabled = false;
    s32 linkedActorId = mLinkedActorId;
    if (linkedActorId != 0) {
        Actor* actor = sActorMgr->mTable.findById(linkedActorId);
        if (actor) actor->onSignal(0);
    }
}

void MojIcePillar::enterErase()
{
    mModel->setVisible(false);
}

void MojIcePillar::enterSleep()
{

}

bool MojIcePillar::isInRange()
{
    s32 inRange = Actor::isInRange();
    if ((u8)mStateMachine.mState != cState_Sleep) {
        inRange = 1;
    } else {
        mModel->setVisible(inRange);
        mCollisionBody->mIsEnabled = inRange;
    }
    return inRange;
}

bool MojIcePillar::onHit(ContactInfo* contact)
{
    mHitInfo->add(NULL, contact);
    return false;
}

void MojIcePillar::calc()
{
    checkHitInRoom(mShape, NULL, 0x1200, NULL, NULL);
    mStateMachine.execute();
    if (!mIsLinkSearched) {
        s16 links = mLinks[0];
        mIsLinkSearched = true;
        if (links > 0) {
            ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(links, 0);
            if (actorBase) {
                mLinkedActorId = actorBase->mId;
            } else {
                mIsLinkSearched = false;
            }
        }
    }
}

void MojIcePillar::executeMelt()
{
    f32 b28;
    s32 b24[2];
    s32 framesLeft = 0x5A - mStateMachine.mTimer;
    s32 stepsX = toInt((f32)framesLeft * 3.0f);
    if (stepsX <= 1) stepsX = 1;
    f32 scaleX = mMeltScale.x;
    mMeltScale.x = scaleX + (0.1f - scaleX) * (1.0f / (f32)stepsX);
    f32 scaleY = mMeltScale.y;
    mMeltScale.y = scaleY + (0.1f - scaleY) * (1.0f / (f32)(framesLeft > 1 ? framesLeft : 1));
    s32 stepsZ = toInt((f32)framesLeft * 3.0f);
    if (stepsZ <= 1) stepsZ = 1;
    f32 scaleZ = mMeltScale.z;
    mMeltScale.z = scaleZ + (0.1f - scaleZ) * (1.0f / (f32)stepsZ);
    if ((s32)mStateMachine.mTimer == 0x5A) mStateMachine.change(cState_Erase);
    if (mIsTilted == 0) {
        sinCos(&b28, (f32*)b24, sMojIcePillarModelTilt);
        ActorModel* model = mModel;
        f32 cosTilt = field<f32>(b24, 0x0);
        f32 sinTilt = -b28;
        model->mFlags |= 0x40000000;
        f32 m = mRotation.m[0][0];
        f32 m2 = mRotation.m[1][0];
        f32 m3 = mRotation.m[2][0];
        f32 x12 = m * 0.0f;
        f32 x13 = m2 * 0.0f;
        f32 x14 = m3 * 0.0f;
        f32 m4 = mRotation.m[0][1];
        f32 m5 = mRotation.m[1][1];
        f32 m6 = mRotation.m[2][1];
        f32 m7 = mRotation.m[0][2];
        f32 m8 = mRotation.m[1][2];
        f32 m9 = mRotation.m[2][2];
        model->mMatrix.m[0][0] = m * 1.0f + m4 * 0.0f + m7 * 0.0f;
        model->mMatrix.m[0][1] = x12 + m4 * cosTilt + m7 * -sinTilt;
        model->mMatrix.m[0][2] = x12 + m4 * sinTilt + m7 * cosTilt;
        model->mMatrix.m[1][0] = m2 * 1.0f + m5 * 0.0f + m8 * 0.0f;
        model->mMatrix.m[1][1] = x13 + m5 * cosTilt + m8 * -sinTilt;
        model->mMatrix.m[1][2] = x13 + m5 * sinTilt + m8 * cosTilt;
        model->mMatrix.m[2][0] = m3 * 1.0f + m6 * 0.0f + m9 * 0.0f;
        model->mMatrix.m[2][1] = x14 + m6 * cosTilt + m9 * -sinTilt;
        model->mMatrix.m[2][2] = x14 + m6 * sinTilt + m9 * cosTilt;
        ActorModel* model2 = mModel;
        model2->mFlags |= 0x40000000;
        model2->mMatrix.m[0][3] = mPosition.x;
        model2->mMatrix.m[1][3] = mPosition.y;
        model2->mMatrix.m[2][3] = mPosition.z;
    } else {
        ActorModel* model3 = mModel;
        model3->mFlags |= 0x40000000;
        makeMatrix(&model3->mMatrix, &mRotation, &mPosition);
    }
    ActorModel* model4 = mModel;
    model4->mFlags |= 0x40000000;
    f32 x19 = mStartScale.y * mMeltScale.y;
    f32 x20 = mStartScale.z * mMeltScale.z;
    model4->mScale.x = mStartScale.x * mMeltScale.x;
    model4->mScale.y = x19;
    model4->mScale.z = x20;
    mModel->updateMatrix();
}

MojIcePillar::MojIcePillar(ActorParam* param)
    : Actor(param)
{
    f32 b1058;
    f32 b1054;
    sead::Vector3f vector;
    s32 b4c;
    sead::Vector3f up;
    f32 x;
    CollisionShape* shape;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mShape = NULL;
    mCollisionBody = new CollisionBody();
    mHitInfo = new HitInfo();
    mMeltScale.x = 1.0f;
    mMeltScale.y = 1.0f;
    mMeltScale.z = 1.0f;
    mLinkedActorId = 0;
    mIsLinkSearched = false;
    mHitDelegate.mOwner = NULL;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069D288);
    (s32&)vector.x = 1;
    ActorModel* actorModel = createModel(0, 0, 0, bits(vector.x), 0, 0);
    mModel = actorModel;
    actorModel->setPriority(0x24);
    s32 v6 = data_0069D230;
    s32 v7 = data_0069D234;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[0] = v6;
    mHitDelegate.mFunction[1] = v7;
    makeRotationXYZ(&mRotation, param->mAngleX, param->mAngleY, param->mAngleZ);
    up = *&sead::Vector3f::ey;
    transformVector(&up, &mRotation, &up);
    if (up.y < 0.9f) {
        mIsTilted = 1;
        CollisionShape* collisionShape = createShape(0);
        mShape = collisionShape;
        f32 x29 = field<f32>(collisionShape, 0x5C);
        vector.x = 0.0f;
        vector.y = x29 * 0.5f;
        vector.z = 0.0f;
        transformVector(&vector, &mRotation, &vector);
        collisionShape->mPosition = param->mPosition;
        collisionShape->mPosition.setAdd(collisionShape->mPosition, vector);
        copyMatrix((sead::Matrix33f*)((u8*)collisionShape + 0x64), &mRotation);
        shape = mShape;
    } else {
        mIsTilted = 0;
        shape = createShape(1);
        mShape = shape;
    }
    field<u16>(&vector, 0x0) = 0x124;
    shape->mAttribute = 0x124;
    shape->mFlags &= ~0x1F00;
    if (mIsTilted == 0) {
        sinCos(&b1058, &b1054, sMojIcePillarModelTilt);
        ActorModel* model = mModel;
        f32 sinTilt = -b1058;
        f32 cosTilt = b1054;
        model->mFlags |= 0x40000000;
        f32 m = mRotation.m[0][0];
        f32 m2 = mRotation.m[1][0];
        f32 m3 = mRotation.m[2][0];
        f32 x52 = m * 0.0f;
        f32 x53 = m2 * 0.0f;
        f32 x54 = m3 * 0.0f;
        f32 m4 = mRotation.m[0][1];
        f32 m5 = mRotation.m[1][1];
        f32 m6 = mRotation.m[2][1];
        f32 m7 = mRotation.m[0][2];
        f32 m8 = mRotation.m[1][2];
        f32 m9 = mRotation.m[2][2];
        model->mMatrix.m[0][0] = m * 1.0f + m4 * 0.0f + m7 * 0.0f;
        model->mMatrix.m[0][1] = x52 + m4 * cosTilt + m7 * -sinTilt;
        model->mMatrix.m[0][2] = x52 + m4 * sinTilt + m7 * cosTilt;
        model->mMatrix.m[1][0] = m2 * 1.0f + m5 * 0.0f + m8 * 0.0f;
        model->mMatrix.m[1][1] = x53 + m5 * cosTilt + m8 * -sinTilt;
        model->mMatrix.m[1][2] = x53 + m5 * sinTilt + m8 * cosTilt;
        model->mMatrix.m[2][0] = m3 * 1.0f + m6 * 0.0f + m9 * 0.0f;
        model->mMatrix.m[2][1] = x54 + m6 * cosTilt + m9 * -sinTilt;
        model->mMatrix.m[2][2] = x54 + m6 * sinTilt + m9 * cosTilt;
        ActorModel* model2 = mModel;
        model2->mFlags |= 0x40000000;
        model2->mMatrix.m[0][3] = mPosition.x;
        model2->mMatrix.m[1][3] = mPosition.y;
        model2->mMatrix.m[2][3] = mPosition.z;
    } else {
        ActorModel* model3 = mModel;
        model3->mFlags |= 0x40000000;
        makeMatrix(&model3->mMatrix, &mRotation, &mPosition);
    }
    ActorModel* model4 = mModel;
    model4->mFlags |= 0x40000000;
    f32 x59 = mStartScale.y * mMeltScale.y;
    f32 x60 = mStartScale.z * mMeltScale.z;
    model4->mScale.x = mStartScale.x * mMeltScale.x;
    model4->mScale.y = x59;
    model4->mScale.z = x60;
    mModel->updateMatrix();
    mCollisionBody->mShape = mShape;
    b4c = mId;
    mCollisionBody->setOwner(&b4c);
    mCollisionBody->mRoom = (u16)mRoom;
    mCollisionBody->update();
    sCollisionMgr->addStaticBody(mCollisionBody, 2);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Sleep, "cState_Sleep", &MojIcePillar::enterSleep, &MojIcePillar::executeSleep, NULL);
    mStateMachine.registerState(cState_Melt, "cState_Melt", &MojIcePillar::enterMelt, &MojIcePillar::executeMelt, NULL);
    mStateMachine.registerState(cState_Break, "cState_Break", &MojIcePillar::enterBreak, &MojIcePillar::executeBreak, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &MojIcePillar::enterErase, &MojIcePillar::executeErase, NULL);
    mStateMachine.change(cState_Sleep);
}

MojIcePillar::~MojIcePillar()
{

}
