#include "Actor/Object/MojSwitchCandle.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerFunctions.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/ObjBombS.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern u8 data_0069D9BC[];
extern u8 data_0069D9C4[];

bool MojSwitchCandle::onHit(ContactInfo* contact)
{
    if ((u16)mArgs[1] != 2) {
        ColliderAttr* otherAttr = contact->mOtherAttr;
        if (otherAttr) {
            HitKind hitKind = otherAttr->mHitKind;
            s32 element = (s8)otherAttr->mElement;
            HitKind v = hitKind;
            s32 v2 = 1;
            if (v != v2) {
                v = hitKind;
                v2 = 0xD;
            }
            if (v != v2) {
                if (hitKind != cHitKind_Rod) {
                    if (hitKind == cHitKind_Tornado || hitKind == cHitKind_Bomb || hitKind == cHitKind_Net || hitKind == cHitKind_Ice) {
                        if (!mIsBurning) return false;
                    } else if (hitKind != cHitKind_Sword || sPlayerMgr->isDashing() || !mIsBurning) {
                        return false;
                    }
                    mStateMachine.change(cState_Wait);
                    playSE(sead::SafeString("SE_SwitchCandle_OFF"), NULL);
                    return false;
                }
                if (element != 1) return false;
            }
            if (mIsBurning) {
                mStateMachine.mTimer = 0;
            } else {
                mStateMachine.change(cState_Burn);
                playSE(sead::SafeString("SE_SwitchCandle_BURN"), NULL);
            }
        }
    }
    return false;
}

void MojSwitchCandle::postCalc(s32 result)
{
    if (mIsBurning) {
        sLightMgr->addLitNum(1, mRoom);
        playSE2(sead::SafeString("SE_SwitchCandle_BURNING"), NULL);
    }
    Actor::postCalc(result);
}

void MojSwitchCandle::enterBurn()
{
    sead::Matrix34f matrix;
    s32 effect[3];
    xlink::EventELink* event2;
    sead::Matrix34f* matrix34f;
    mStateMachine.mTimer = 0;
    setFlag(0, true);
    mCollider->mIsEnabled = true;
    mIsBurning = true;
    if (!mEventPlayer.mEffects) {
        mFireEffect.mEvent = NULL;
        mFireEffect.mId = 0;
    } else {
        xlink::EventELink* event = mFireEffect.mEvent;
        if (event && event->mId == mFireEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "Fire");
        mFireEffect = (*(xlink::HandleELink*)effect);
    }
    if ((u16)mArgs[0] == 1) {
        makeMatrix(&matrix, 0, 0, &mPosition);
        event2 = mFireEffect.mEvent;
        matrix34f = &matrix;
        if (!event2 || event2->mId != mFireEffect.mId) return;
    } else {
        makeMatrix(&matrix, (s32)(s32)0xF8E38E39, 0, &mPosition);
        event2 = mFireEffect.mEvent;
        matrix34f = &matrix;
        if (!event2 || event2->mId != mFireEffect.mId) return;
    }
    event2->setMatrix(matrix34f);
    return;
}

void MojSwitchCandle::enterWait()
{
    if ((u16)mArgs[3] == 0) setFlag(0, false);
    mCollider->mIsEnabled = false;
    mIsBurning = false;
    xlink::EventELink* event = mFireEffect.mEvent;
    if (event && event->mId == mFireEffect.mId) {
        nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
        if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
        event->mFlags = event->mFlags & ~4 | 8;
    }
}

bool MojSwitchCandle::isInRange()
{
    s32 isActive;
    if (mIsBurning) {
        isActive = 1;
    } else {
        s32 isNear = Actor::isInRange();
        mModel->setVisible(isNear);
        isActive = isNear;
        mCollisionBody->mIsEnabled = isNear;
    }
    return isActive;
}

void MojSwitchCandle::updateGroundColor()
{
    s32 param[177];
    s8 state = mStateMachine.mState;
    ActorBase* actorBase = NULL;
    if (state == 0) {
        Actor* groundColor = mGroundColor;
        if (groundColor) {
            groundColor->mIsDead = true;
            mGroundColor = (Actor*)actorBase;
            checkGroundMaterial(mModel);
        }
    } else if (state == 1 && !mGroundColor) {
        ((ActorParam*)param)->mAngleY = (s32)actorBase;
        ((ActorParam*)param)->mAngleZ = (s32)actorBase;
        ((ActorParam*)param)->mAngleX = (s32)actorBase;
        ((ActorParam*)param)->mPlacementType = (s32)actorBase;
        ((ActorParam*)param)->mParentId = (s32)actorBase;
        field<s32>(((ActorParam*)param), 0x2C0) = (s32)actorBase;
        ((ActorParam*)param)->reset();
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_AreaGroundColor);
        ((ActorParam*)param)->mPosition = mPosition;
        ((ActorParam*)param)->mScale.setMul(mStartScale, 3.0f);
        ((ActorParam*)param)->mArgs[0] = 0x19;
        ((ActorParam*)param)->mParentId = mId;
        actorBase = sActorMgr->spawn(((ActorParam*)param), 0);
        mGroundColor = (Actor*)actorBase;
    }
}

void MojSwitchCandle::putOut()
{
    if (isFlagOn(0)) setFlag(0, false);
    mStateMachine.change(cState_Wait);
    playSE(sead::SafeString("SE_SwitchCandle_OFF"), NULL);
}

void MojSwitchCandle::calc()
{
    if (mFlagNums[1] != 0 && isFlagOn(1)) mIsLocked = true;
    if (mFlagNums[0] != 0 && ((u16)mArgs[3] != 1 || !mWasLitByFlag)) {
        if (!isFlagOn(0)) {
            if (changeCandleState(&mStateMachine, 0)) playSE(sead::SafeString("SE_SwitchCandle_OFF"), NULL);
        } else if (changeCandleState(&mStateMachine, 1)) {
            playSE(sead::SafeString("SE_SwitchCandle_BURN"), NULL);
            mWasLitByFlag = true;
        }
    }
    mStateMachine.execute();
    updateGroundColor();
}

// The fire doesn't touch a bomb whose fuse already burns.
bool MojSwitchCandle::onFireContact(ContactInfo* contact)
{
    s32 isSolid;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        ObjBombS* bomb = sead::DynamicCast<ObjBombS>(actor);
        if (bomb && (u8)bomb->mStateMachine.mState == cState_Burn) {
            isSolid = 0;
            return isSolid;
        }
    }
    isSolid = 1;
    return isSolid;
}

void MojSwitchCandle::executeBurn()
{
    checkHitInRoom(mHitShape, (ContactDelegate*)&mHitDelegate, 0x1200, NULL, NULL);
    StateMachine<MojSwitchCandle>* staysLit = (StateMachine<MojSwitchCandle>*)mStaysLit;
    if (!staysLit) {
        staysLit = (StateMachine<MojSwitchCandle>*)mIsLocked;
        if (!staysLit) {
            staysLit = &mStateMachine;
            if ((s32)mStateMachine.mTimer > 0x258) {
                staysLit->change(cState_Wait);
                playSE(sead::SafeString("SE_SwitchCandle_OFF"), NULL);
            }
        }
    }
}

void MojSwitchCandle::executeWait()
{
    checkHitInRoom(mHitShape, (ContactDelegate*)&mHitDelegate, 0x1000, NULL, NULL);
}

MojSwitchCandle::MojSwitchCandle(ActorParam* param)
    : Actor(param)
{
    s32 b70;
    s32 b60;
    s32 b58[9];
    f32 x;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mBodyShape = createShape(0);
    mHitShape = createShape(1);
    mFireShape = createShape(2);
    mCollisionBody = new CollisionBody();
    mGroundColor = NULL;
    mStaysLit = 0;
    mFireEffect.mEvent = NULL;
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069D9BC);
    mHitDelegate.mOwner = this;
    copy<2>((void*)mFireDelegate.mFunction, (void*)data_0069D9C4);
    mFireDelegate.mOwner = this;
    mIsBurning = false;
    mIsLocked = false;
    mWasLitByFlag = false;
    f32 x17 = mPosition.x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    f32 x18 = getShapeHalfSize(0, 1) + y;
    sead::Vector3f* vector3f = &mBodyShape->mPosition;
    vector3f->x = x17;
    vector3f->y = x18;
    vector3f->z = z;
    mBodyShape->update();
    mCollisionBody->mShape = mBodyShape;
    b70 = mId;
    mCollisionBody->setOwner(&b70);
    mCollisionBody->mShape->mAttribute = 1;
    mCollisionBody->mRoom = (u16)mRoom;
    sCollisionMgr->addStaticBody(mCollisionBody, 2);
    f32 x27 = mPosition.x;
    f32 y2 = mPosition.y;
    f32 z2 = mPosition.z;
    f32 x28 = getShapeHalfSize(0, 1) + 0.5f;
    sead::Vector3f* vector3f2 = &mHitShape->mPosition;
    vector3f2->x = x27;
    vector3f2->y = x28 + y2;
    vector3f2->z = z2;
    mHitShape->update();
    CollisionShape* collisionShape = createShape(2);
    f32 x37 = mPosition.x;
    f32 y3 = mPosition.y;
    f32 z3 = mPosition.z;
    f32 shapeHalfSize11 = getShapeHalfSize(0, 1);
    collisionShape->mPosition.x = x37;
    collisionShape->mPosition.y = shapeHalfSize11 + 1.0f + y3;
    collisionShape->mPosition.z = z3 - 0.2f;
    collisionShape->update();
    mFireShape = collisionShape;
    collisionShape->mFlags |= 0x10000;
    mFireShape->mAttribute = 0x1A0;
    Collider* p2 = new Collider();
    mCollider = p2;
    b60 = mId;
    initCollider(p2, mFireShape, mHitAttr, &b60, mRoom, (ContactDelegate*)&mFireDelegate, 0xFFFF);
    HitAttr* hitAttr = getHitAttr(1);
    setHitAttr(mCollider, hitAttr);
    ActorModel* actorModel = createModel(0, 0, 0, true, 0, 0);
    mModel = actorModel;
    actorModel->mFlags |= 0x40000000;
    makeMatrixY(&actorModel->mMatrix, mAngle, &mPosition);
    mModel->updateMatrix();
    mStaysLit = (u16)param->mArgs[1];
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojSwitchCandle::enterWait, &MojSwitchCandle::executeWait, NULL);
    mStateMachine.registerState(cState_Burn, "cState_Burn", &MojSwitchCandle::enterBurn, &MojSwitchCandle::executeBurn, NULL);
    new (b58) EventPlayerArg(Actor::getEventPlayerName()->cstr(), &((EventPlayerHost&)*this));
    s16 args = mArgs[1];
    s32 v26 = args;
    s32 v27 = 1;
    if (v26 != v27) {
        v26 = args;
        v27 = 2;
    }
    if (v26 == v27) {
        field<s32>(b58, 0x18) = 0;
    } else {
        field<s32>(b58, 0x18) = 1;
    }
    ((EventPlayerHost&)*this).createEventPlayerFromArg((EventPlayerArg*)b58, NULL);
    if (mFlagKinds[0] == 0 || mFlagNums[0] == 0) {
        u16 flagNums = mFlagNums[0];
        if ((u16)mArgs[2] != 0) {
            if (flagNums == 0) goto L19C;
            setFlag(0, true);
            goto L19C;
        }
        if (flagNums != 0) setFlag(0, false);
    } else if (isFlagOn(0)) {
        goto L19C;
    }
    mStateMachine.change(cState_Wait);
    return;
L19C:;
    mStateMachine.change(cState_Burn);
}

MojSwitchCandle::~MojSwitchCandle()
{
    xlink::EventELink* event = mFireEffect.mEvent;
    if (event && event->mId == mFireEffect.mId) {
        event->mFlags = event->mFlags & ~0x44 | 8;
        event->killEmitterSet();
    }
}

// Does nothing when it is in that state already; returns whether the state changed.
bool changeCandleState(StateMachine<MojSwitchCandle>* stateMachine, s8 state)
{
    s32 v;
    s8 state2 = stateMachine->mState;
    if (state2 == state) {
        v = 0;
    } else {
        if (state2 != -1) {
            StateMachine<MojSwitchCandle>::Exit* exit = stateMachine->mExit;
            if (field<s32>(exit, state2 * 8) == 0) {
                s32 v2 = field<s32>(exit, state2 * 8 + 0x4);
                if ((v2 & 1) == 0 || v2 == 0) goto L19;
            }
            (stateMachine->mOwner->*exit[state2])(state);
        }
    L19:;
        EventPlayer* events = stateMachine->mEvents;
        s32 state3 = (u8)stateMachine->mState;
        stateMachine->mState = state;
        stateMachine->mTimer = 0;
        stateMachine->mPrevState = state3;
        if (events) {
            s8 state4 = stateMachine->mState;
            const char* p = ((u32)field<s32>(stateMachine, 0x8) <= (u32)state4 ? (sead::SafeString*)field<s32>(stateMachine, 0xC) : (sead::SafeString*)(field<s32>(stateMachine, 0xC) + state4 * 0x24))->cstr();
            stateMachine->mEvents->start(p);
        }
        s8 state5 = stateMachine->mState;
        StateMachine<MojSwitchCandle>::Enter* enter = stateMachine->mEnter;
        if (field<s32>(enter, state5 * 8) == 0) {
            s32 v7 = field<s32>(enter, state5 * 8 + 0x4);
            if ((v7 & 1) == 0 || v7 == 0) goto L51;
        }
        (stateMachine->mOwner->*enter[state5])();
    L51:;
        v = 1;
    }
    return v;
}
