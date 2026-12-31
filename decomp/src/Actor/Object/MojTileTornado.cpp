#include "Actor/Object/MojTileTornado.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MojSwitchStep.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/RupeeBaseStates.hpp"
#include "Actor/Object/RupeeKind.hpp"
#include "Actor/Object/TileTornadoKind.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern RupeeKind sTileTornadoRupeeKinds[6];
extern u8 data_0069DBC8[];

void MojTileTornado::postCalc(s32 result)
{
    ActorBase* actor;
    if (mKind == cTileTornadoKind_Switch && mSwitchId == 0) {
        ActorMgr* actorMgr = sActorMgr;
        ActorBase** end = actorMgr->mTable.mEnd;
        ActorBase** it = actorMgr->mTable.mActors;
        if (it != end) {
            for (;;) {
                actor = *it;
                actor = sead::DynamicCast<Actor>(actor);
                if (actor) {
                    s32 actorId = ((Actor*)*it)->getActorId();
                    if (actorId == cActorId_MojSwitchStep) {
                        f32 tileX = mTilePosition.x;
                        f32 switchX = field<f32>(actor, 0x3D0);
                        f32 switchZ = field<f32>(actor, 0x3D8);
                        if (tileX - 0.5f <= switchX && tileX + 0.5f >= switchX) {
                            f32 tileZ = mTilePosition.z;
                            if (tileZ - 0.5f <= switchZ && switchZ <= tileZ + 0.5f) break;
                        }
                    }
                }
                it = &it[1];
                if (it == end) goto L6E;
            }
            mSwitchId = (*it)->mId;
            actor = sead::DynamicCast<MojSwitchStep>(actor);
            ActorModel* actorModel = (ActorModel*)field<s32>(actor, 0x41C);
            if (actorModel && field<u8>(actor, 0x41A) != 0) actorModel->setVisible(false);
        }
    }
L6E:;
    Actor::postCalc(result);
}

void MojTileTornado::enterFall()
{
    sead::Vector3f move;
    f32 x;
    move.setSub(mPosition, mPrevPosition);
    mVelocity.x = move.x;
    mVelocity.z = move.z;
}

void MojTileTornado::enterRise()
{

}

void MojTileTornado::enterWait()
{

}

void MojTileTornado::enterShake()
{
    f32 x;
    mTilePosition.x = mPosition.x;
    mShakeTimer.mDuration = 5;
    mShakeTimer.mRate = 0.2f;
    mShakeTimer.mTime = 0;
    ActorModel* model = mModel;
    model->setPriority(0xC4);
}

// The higher the tile, the bigger.
void MojTileTornado::updateScale()
{
    f32 height = mPosition.y - mTilePosition.y;
    f32 scale = 1.0f;
    if (!(height <= 0.0f)) scale = height >= 5.0f ? 1.2f : 0.20000005f * (height - 0.0f) / 5.0f + scale;
    mScale.x = scale;
    mScale.y = scale;
    mScale.z = scale;
}

// Shows what was under the tile: a Maiamai if the last argument is 1, a rupee, or a switch.
void MojTileTornado::uncover()
{
    s32 finder[6];
    TileTornadoKind kind = mKind;
    ActorMgr* actorMgr = sActorMgr;
    if (kind == cTileTornadoKind_Normal) {
        if ((u16)mArgs[3] == 1) {
            s32 kinStaId = cActorId_ObjKinSta;
            field<s32>(finder, 0x0) = (s32)data_006E8A20;
            field<s32>(finder, 0x4) = kinStaId;
            s32 x = bits(mStartPosition.x);
            s32 y = bits(mStartPosition.y);
            field<s32>(finder, 0x10) = bits(mStartPosition.z);
            field<s32>(finder, 0x8) = x;
            field<s32>(finder, 0xC) = y;
            field<f32>(finder, 0x14) = 0.5f;
            ActorBase** end = actorMgr->mTable.mEnd;
            ActorBase** found = actorMgr->mTable.findNextIf(finder, actorMgr->mTable.mActors);
            if (found != end) {
                ActorBase* kinSta = *found;
                if (kinSta) ((ObjKinSta*)kinSta)->startBound();
            }
        }
    } else {
        if (kind == cTileTornadoKind_Rupee) {
            field<s32>(finder, 0x0) = -1;
            spawnRupee(&mTilePosition, mRupeeKind, 0, (sead::Vector3f*)&sead::Vector3f::zero, field<s32>(finder, 0x0));
            return;
        }
        if (kind == cTileTornadoKind_Switch) {
            s32 switchId = mSwitchId;
            if (switchId != 0) {
                Actor* switchActor = actorMgr->mTable.findById(switchId);
                MojSwitchStep* switchStep = sead::DynamicCast<MojSwitchStep>(switchActor);
                ActorModel* model = switchStep->mModel;
                if (model && switchStep->mHasPressedMesh) model->setVisible(true);
            }
        }
    }
}

s32 MojTileTornado::onHit(ContactInfo* contact)
{
    if (contact->mOtherAttr->mHitKind == cHitKind_Tornado && (u8)mStateMachine.mState == cState_Wait) {
        mStateMachine.change(cState_Shake);
    } else {
        mHitInfo->add(NULL, contact);
    }
    return 0;
}

void MojTileTornado::calc()
{
    sead::Vector3f correction;
    f32 x;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    mPosition.setAdd(mPosition, mVelocity);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale = mScale;
    mModel->updateMatrix();
    mShape->mPosition = mPosition;
    mShape->update();
    mShadow->setPosition(&mPosition);
    s8 state = mStateMachine.mState;
    if (state == 2 || state == 3) {
        f32 radius = field<f32>(mShape, 0x58);
        correction.x = 0.0f;
        correction.y = radius;
        correction.z = 0.0f;
        moveAndCollide(&correction, 0xDDF, radius);
    }
    checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x1000, NULL, NULL);
}

void MojTileTornado::executeFall()
{
    f32 x;
    updateScale();
    f32 velocityY = mVelocity.y - 0.02f;
    mVelocity.y = velocityY;
    s32 spinSpeed = mSpinSpeed;
    if (velocityY <= -0.5f) velocityY = -0.5f;
    mVelocity.y = velocityY;
    if (spinSpeed != 0) {
        s32 newSpinSpeed = spinSpeed - sTileTornadoSpinBrake;
        mSpinSpeed = newSpinSpeed;
        if (newSpinSpeed < 0) mSpinSpeed = 0;
        mAngle = mSpinSpeed + mAngle;
    }
    f32 velocityZ = mVelocity.z * 0.97f;
    mVelocity.x *= 0.97f;
    mVelocity.z = velocityZ;
    if (!isOnWall() && !isOnGround()) {
        if (isFallenOut()) mIsDead = true;
        return;
    }
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    ((EventPlayerHost&)*this).playBreak();
    playSE(sead::SafeString("SE_TileTornado_BREAK"), NULL);
    mIsDead = true;
}

void MojTileTornado::executeRise()
{
    sead::Vector3f toPlayer;
    f32 x;
    updateScale();
    f32 velocityY = mVelocity.y + 0.05f;
    mVelocity.y = velocityY;
    if (velocityY > 0.1f) velocityY = 0.1f;
    mVelocity.y = velocityY;
    s32 spinSpeed = sTileTornadoSpinAccel + mSpinSpeed;
    mSpinSpeed = spinSpeed;
    s32 spinSpeedMax = sTileTornadoSpinSpeedMax;
    if ((u32)spinSpeed > (u32)spinSpeedMax) mSpinSpeed = spinSpeedMax;
    mAngle = mSpinSpeed + mAngle;
    s32 orbitSpeed = sTileTornadoOrbitAccel + mOrbitSpeed;
    mOrbitSpeed = orbitSpeed;
    s32 orbitSpeedMax = sTileTornadoOrbitSpeedMax;
    if ((u32)orbitSpeed > (u32)orbitSpeedMax) mOrbitSpeed = orbitSpeedMax;
    toPlayer.setSub(*Actor::getPlayerPosition(), mPosition);
    rotateY(&toPlayer, mOrbitSpeed);
    toPlayer.y = 0.0f;
    f32 height = mPosition.y;
    mPosition.setSub(*Actor::getPlayerPosition(), toPlayer);
    mPosition.y = height;
    ActorMgr* actorMgr = sActorMgr;
    ActorBase** end = actorMgr->mTable.mEnd;
    ActorBase** it = actorMgr->mTable.mActors;
    while (it != end) {
        ActorBase* actor = *it;
        actor = sead::DynamicCast<Actor>(actor);
        if (actor) {
            s32 actorId = ((Actor*)*it)->getActorId();
            if (actorId == cActorId_ObjTornade) goto L69;
        }
        it = &it[1];
    }
    mStateMachine.change(cState_Fall);
L69:;
    if (isOnWall()) {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        ((EventPlayerHost&)*this).playBreak();
        playSE(sead::SafeString("SE_TileTornado_BREAK"), NULL);
        mIsDead = true;
    }
}

void MojTileTornado::executeWait()
{

}

MojTileTornado::MojTileTornado(ActorParam* param)
    : Actor(param), mShape(createShape(0)), mShadow(createShadow(0))
{
    mModel = NULL;
    mStateMachine.mOwner = NULL;
    mShakeTimer.mTime = 0;
    mShakeTimer.mDuration = 0;
    mShakeTimer.mRate = 1.0f;
    mHitInfo = new HitInfo();
    mSpinSpeed = 0;
    mOrbitSpeed = 0;
    mKind = cTileTornadoKind_Normal;
    mRupeeKind = cRupeeKind_Green;
    mScale = *&sead::Vector3f::ones;
    mTilePosition = param->mPosition;
    mSwitchId = 0;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069DBC8);
    mHitDelegate.mOwner = this;
    mShape->mPosition = mPosition;
    mShape->update();
    mShadow->setVisible(false);
    ActorModel* actorModel = createModel(1, 0, 0, true, 0, 0);
    mModel = actorModel;
    actorModel->setPriority(0x24);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mAngle, &mPosition);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale = mScale;
    mModel->updateMatrix();
    mShape->mPosition = mPosition;
    mShape->update();
    mShadow->setPosition(&mPosition);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojTileTornado::enterWait, &MojTileTornado::executeWait, NULL);
    mStateMachine.registerState(cState_Shake, "cState_Shake", &MojTileTornado::enterShake, &MojTileTornado::executeShake, NULL);
    mStateMachine.registerState(cState_Rise, "cState_Rise", &MojTileTornado::enterRise, &MojTileTornado::executeRise, NULL);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &MojTileTornado::enterFall, &MojTileTornado::executeFall, NULL);
    mStateMachine.change(cState_Wait);
    s32 kind = (u8)(u16)param->mArgs[0];
    mKind = (TileTornadoKind)kind;
    if (kind == 1) mRupeeKind = sTileTornadoRupeeKinds[param->mArgs[1]];
}

MojTileTornado::~MojTileTornado()
{

}
