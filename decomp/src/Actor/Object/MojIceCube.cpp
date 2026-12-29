#include "Actor/Object/MojIceCube.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MojIceCubeDelegate.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void MojIceCube::postCalc(s32 result)
{
    Actor::postCalc(result);
    if ((u8)mStateMachine.mState != cState_Erase) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) {
            ActorModel* model = mModel;
            if (!(mPosition.y + 25.0f > sPlayerMgr2->mPlayerPosition->y)) {
                model->setVisible(false);
                return;
            }
            model->setVisible(true);
        }
    }
}

void MojIceCube::enterMelt()
{
    mCollisionBody->mIsEnabled = false;
    s16 links = mLinks[0];
    if (links > 0) {
        ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(links, 0);
        if (actorBase) {
            Actor* actor = sActorMgr->mTable.findById(actorBase->mId);
            if (actor) actor->onSignal(0);
        }
    }
    ((ActorParam*)&mParamProfile)->markRemoved();
    setFlag(0, true);
}

void MojIceCube::enterWait()
{

}

void MojIceCube::enterErase()
{
    mModel->setVisible(false);
    mCollisionBody->mIsEnabled = false;
}

bool MojIceCube::onHit(ContactInfo* contact)
{
    mHit->add(NULL, contact);
    return false;
}

void MojIceCube::calc()
{
    sead::Vector3f shapePosition;
    sead::Vector3f shapeOffset;
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    CollisionShape* hitShape = mHitShape;
    if (hitShape) {
        f32 halfHeight = field<f32>(hitShape, 0x5C) * 0.5f;
        shapeOffset.x = 0.0f;
        shapeOffset.y = halfHeight;
        shapeOffset.z = 0.0f;
        CollisionShape* hitShape2 = mHitShape;
        shapePosition.setAdd(mPosition, shapeOffset);
        hitShape2->mPosition = shapePosition;
        mHitShape->update();
    }
    CollisionBody* collisionBody = mCollisionBody;
    if (collisionBody) {
        collisionBody->mModel->setPosition(&mPosition);
        mCollisionBody->update();
    }
    ActorModel* model = mModel;
    if (model) {
        model->mFlags |= 0x40000000;
        model->mScale = mScale;
    }
}

void MojIceCube::executeMelt()
{
    s32 framesLeft = 0x5A - mStateMachine.mTimer;
    s32 framesLeftX = framesLeft > 1 ? framesLeft : 1;
    s32 framesLeftY = framesLeft;
    if (framesLeft <= 1) {
        framesLeftY = 1;
        framesLeft = 1;
    }
    f32 scaleX = mScale.x;
    mScale.x = scaleX + (0.1f - scaleX) * (1.0f / (f32)framesLeftX);
    f32 scaleY = mScale.y;
    mScale.y = scaleY + (0.1f - scaleY) * (1.0f / (f32)framesLeftY);
    f32 scaleZ = mScale.z;
    mScale.z = scaleZ + (0.1f - scaleZ) * (1.0f / (f32)framesLeft);
    if ((s32)mStateMachine.mTimer == 0x5A) mStateMachine.change(cState_Erase);
}

void MojIceCube::executeWait()
{
    mHit->reset();
    checkHitInRoom(mHitShape, (ContactDelegate*)&mHitDelegate, 0x1000, NULL, NULL);
    HitInfo* hit = mHit;
    if (hit->mKindMask != 0) {
        HitKind kind = hit->mKind;
        if (kind == cHitKind_Fire || (kind == cHitKind_Rod && hit->mElement == 1)) {
            playSE(sead::SafeString("SE_IceCube_MELT"), NULL);
            mStateMachine.change(cState_Melt);
        }
    }
}

MojIceCube::MojIceCube(ActorParam* param)
    : Actor(param)
{
    mModel = createModel(1, 0, 0, true, 0, 1);
    mCollisionBody = new CollisionBody();
    mHitShape = createShape(0);
    mHit = new HitInfo();
    mScale = param->mScale;
    mHitShape->mAttribute = 0x123;
    mHitDelegate = MojIceCubeDelegate(this, &MojIceCube::onHit);

    mModel->mFlags |= 0x40000000;
    makeMatrixY(&mModel->mMatrix, mAngle, &mPosition);
    mModel->setPriority(0x24);

    if (mCollisionBody != NULL) {
        mCollisionBody->loadModel(sead::FormatFixedSafeString<64>("Actor/BlockIce.kcl"));
        sead::Matrix33f rotation;
        makeRotationXYZ(&rotation, param->mAngleX, param->mAngleY, param->mAngleZ);
        mCollisionBody->mModel->setRotation(&rotation);
        mCollisionBody->mModel->setPosition(&mPosition);
        mCollisionBody->mModel->setScale(&param->mScale);
        s32 actorId = mId;
        mCollisionBody->setOwner(&actorId);
        mCollisionBody->mRoom = mRoom;
        mCollisionBody->update();
        sCollisionMgr->addStaticBody(mCollisionBody, 2);
    }

    mStateMachine.initialize(this, 3);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojIceCube::enterWait, &MojIceCube::executeWait, NULL);
    mStateMachine.registerState(cState_Melt, "cState_Melt", &MojIceCube::enterMelt, &MojIceCube::executeMelt, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &MojIceCube::enterErase, &MojIceCube::executeErase, NULL);
    if (param->mFlagNums[0] != 0 && isFlagOn(0)) {
        mStateMachine.change(cState_Erase);
    } else {
        mStateMachine.change(cState_Wait);
    }

    if (mHitShape != NULL) {
        sead::Vector3f offset = {0.0f, ((CollisionShapeCylinder*)mHitShape)->mSize.y * 0.5f, 0.0f};
        sead::Vector3f position;
        position.setAdd(mPosition, offset);
        mHitShape->mPosition = position;
        mHitShape->update();
    }
    if (mCollisionBody != NULL) {
        mCollisionBody->mModel->setPosition(&mPosition);
        mCollisionBody->update();
    }
    if (mModel != NULL) {
        mModel->mFlags |= 0x40000000;
        mModel->mScale = mScale;
    }
}

MojIceCube::~MojIceCube()
{

}
