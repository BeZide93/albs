#include "Actor/Enemy/ShadowLinkShieldParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkShield.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkStateShield.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjBoomerangBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerTalker.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/AngleTables.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_006994A8;
extern s32 data_006994AC;
extern s32 data_006994B0;
extern s32 data_006994B4;
extern u8 data_006994C0[];
extern s32 data_006994C4;

void ShadowLinkShield::loadModel()
{
    s32 arg[15];
    sead::Heap* prevHeap;
    sead::Heap* heap = unk8.mHeap;
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    if (!heap) {
        prevHeap = (sead::Heap*)1;
    } else {
        prevHeap = sHeapMgr->setCurrentHeap(heap);
    }
    s32 v2 = mOwner->mEntry->mShieldLevel <= 1 ? 0xD : 0xE;
    mModelIndex = v2;
    H3dModel* models = modelResources->mModels[(u8)v2];
    new (((ModelCreateArg*)arg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)arg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)arg)->mModelData = (ModelData*)models;
    ((ModelCreateArg*)arg)->mSource = NULL;
    ((ModelCreateArg*)arg)->mSharesMaterials = true;
    ((ModelCreateArg*)arg)->unk1D = 0;
    ((ModelCreateArg*)arg)->mCommandHeap = NULL;
    ((ModelCreateArg*)arg)->mSkeletonState = NULL;
    ((ModelCreateArg*)arg)->mMaterialStates = NULL;
    ((ModelCreateArg*)arg)->unk2C = 0;
    ((ModelCreateArg*)arg)->unk39 = 0xC4;
    ((ModelCreateArg*)arg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)arg)->unk28 = 0;
    ((ModelCreateArg*)arg)->mModelKind = 1;
    ((ModelCreateArg*)arg)->mFlags = 1;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)arg));
    mModel = actorModel;
    setModelLighting(actorModel, 1);
    mModel->mTiltBackRate = 0.0f;
    updateMatrix();
    sead::Heap* heap3 = prevHeap;
    if ((u32)(s32)prevHeap == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap3);
}

void ShadowLinkShield::onPutAway()
{
    mHasGuarded = false;
    mStateMachine.change(cState_Wait);
}

bool ShadowLinkShield::onContact(ContactInfo* contact)
{
    s32 effect[3];
    sSoundMgr->playShadowLinkSEAt("SE_PL_Shield_GARD", &contact->mPosition);
    xlink::UserInstanceELink* effectUser = mOwner->mEventPlayer.mEffects;
    if (effectUser) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), effectUser, "Shield");
    mAttackerId = contact->mOtherId;
    return false;
}

void ShadowLinkShield::updateModel()
{
    if ((u8)mOwner->mEntry->mShieldLevel == 0) return;
    copyVisibility(mModel);
    copyColors(mModel);
    updateMatrix();
}

void ShadowLinkShield::executeDefense()
{
    s32 query[9];
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0x18) = 0;
    field<s32>(query, 0x1C) = (s32)&mShape;
    field<u8>(query, 0x20) = 0;
    field<s32>(query, 0x4) = (s32)&mContactDelegate;
    field<s32>(query, 0x8) = (s32)&mFilterDelegate;
    field<s32>(query, 0xC) = mOwner->mId;
    field<s32>(query, 0x18) = (s32)mHitAttr;
    ShadowLinkState* currentState = mOwner->mStateMgr->mCurrentState;
    if (!currentState->isState(3)) {
        ShadowLinkState* currentState2 = mOwner->mStateMgr->mCurrentState;
        if (!currentState2->isState(4) && sCollisionMgr->checkHitInRoom((HitQuery*)query, 0x1604)) {
            if (mGuardTimer == 0) {
                mHasGuarded = true;
                startGuard();
            }
            mGuardTimer = 0xF;
        }
    }
}

void ShadowLinkShield::enterWait()
{

}

void ShadowLinkShield::startGuard()
{
    ShadowLinkStateMgr* stateMgr = mOwner->mStateMgr;
    bool canGuard = stateMgr->mShieldState.canChangeState(0xA, 1);
    if (canGuard) {
        s8 state = stateMgr->mShieldState.mStateMachine.mState;
        if (state != -1) {
            StateMachine<ShadowLinkStateShield>::Exit* exit = stateMgr->mShieldState.mStateMachine.mExit;
            if (field<s32>(exit, state * 8) == 0) {
                s32 v3 = field<s32>(exit, state * 8 + 0x4);
                if ((v3 & 1) == 0 || v3 == 0) goto L27;
            }
            (stateMgr->mShieldState.mStateMachine.mOwner->*exit[state])(0xA);
        }
    L27:;
        EventPlayer* events = stateMgr->mShieldState.mStateMachine.mEvents;
        s32 state2 = (u8)stateMgr->mShieldState.mStateMachine.mState;
        stateMgr->mShieldState.mStateMachine.mState = 0xA;
        stateMgr->mShieldState.mStateMachine.mTimer = 0;
        stateMgr->mShieldState.mStateMachine.mPrevState = state2;
        if (events) {
            const char* stateName = ((u32)field<s32>(stateMgr, 0x11C) > 0xA ? (sead::SafeString*)(field<s32>(stateMgr, 0x120) + 0x168) : (sead::SafeString*)field<s32>(stateMgr, 0x120))->cstr();
            stateMgr->mShieldState.mStateMachine.mEvents->start(stateName);
        }
        s8 state3 = stateMgr->mShieldState.mStateMachine.mState;
        StateMachine<ShadowLinkStateShield>::Enter* enter = stateMgr->mShieldState.mStateMachine.mEnter;
        if (field<s32>(enter, state3 * 8) == 0) {
            s32 v8 = field<s32>(enter, state3 * 8 + 0x4);
            if ((v8 & 1) == 0 || v8 == 0) goto L56;
        }
        (stateMgr->mShieldState.mStateMachine.mOwner->*enter[state3])();
    }
L56:;
    mHasGuarded = true;
    mScale.mValue = 1.5f;
    mScale.mVelocity = 0.0f;
}

void ShadowLinkShield::exitDefense(s32 next)
{

}

void ShadowLinkShield::enterDefense()
{

}

void ShadowLinkShield::updateMatrix()
{
    sead::Vector3f position;
    f32 x;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    EnemyShadowLink* owner = mOwner;
    s32 rightHandJoint = owner->mLinkModel.mRightHandJoint;
    copyMatrix(&model->mMatrix, &owner->mLinkModel.mModel->mSkeletonState->mMatrices[rightHandJoint]);
    mModel->updateMatrix();
    EnemyShadowLink* owner2 = mOwner;
    s32 centerJoint = owner2->mLinkModel.mCenterJoint;
    sead::Matrix34f* centerMatrix = &owner2->mLinkModel.mModel->mSkeletonState->mMatrices[centerJoint];
    position.x = centerMatrix->m[0][3];
    position.y = centerMatrix->m[1][3];
    position.z = centerMatrix->m[2][3];
    moveByAngle(&position, mOwner->mAngle, 0.3f);
    f32 height = mOwner->mPosition.y + 0.75f;
    mShape.mPosition.x = position.x;
    mShape.mPosition.y = height;
    mShape.mPosition.z = position.z;
    mOwner->isLifeLow();
    mShape.mSize.x = 1.0f;
    mShape.mSize.y = 1.5f;
    mShape.mSize.z = 1.0f;
    mShape.update();
}

bool ShadowLinkShield::filterContact(ContactInfo* contact)
{
    sead::Vector3f direction;
    f32 x;
    s32 angle;
    s32 isGuarded;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    actor = sead::DynamicCast<Actor>(actor);
    s32 otherFlags = contact->mOtherFlags;
    if ((otherFlags & 0x8000) == 0 && (mModelIndex != 0xD || (otherFlags & 0x20000) == 0)) {
        if (actor) {
            ObjBoomerangBase* boomerang = sead::DynamicCast<ObjBoomerangBase>(actor);
            if (boomerang) {
                direction = boomerang->mVelocity;
            } else {
                s32 parentId = actor->mParentId;
                if (parentId == 0) parentId = sPlayerMgr->getPlayerId();
                Actor* foundParent = sActorMgr->mTable.findById(parentId);
                Actor* parent = sead::DynamicCast<Actor>(foundParent);
                EnemyShadowLink* owner = mOwner;
                if (parent) actor = parent;
                direction.setSub(owner->mPosition, actor->mPrevPosition);
            }
            f32 directionZ = direction.z;
            f32 directionX = direction.x;
            if (directionZ == 0.0f && directionX == 0.0f) {
                angle = 0;
            } else if (!(directionZ >= 0.0f)) {
                if (!(directionX >= 0.0f)) {
                    if (!(directionZ <= directionX)) {
                        angle = (s32)(s32)0xC0000000 - atanTable(directionZ / directionX);
                    } else {
                        angle = atanTable(directionX / directionZ) + (s32)(s32)0x80000000;
                    }
                } else if (!(-directionZ >= directionX)) {
                    angle = atanTable(-directionZ / directionX) + 0x40000000;
                } else {
                    angle = (s32)(s32)0x80000000 - atanTable(directionX / -directionZ);
                }
            } else if (!(directionX >= 0.0f)) {
                if (!(directionZ >= -directionX)) {
                    angle = atanTable(directionZ / -directionX) + (s32)(s32)0xC0000000;
                } else {
                    angle = -atanTable(-directionX / directionZ);
                }
            } else if (!(directionZ >= directionX)) {
                angle = 0x40000000 - atanTable(directionZ / directionX);
            } else {
                angle = atanTable(directionX / directionZ);
            }
            if (!isAngleBehind(angle, mOwner->mAngle)) {
                isGuarded = 0;
                mGuardTimer = 0;
                return isGuarded;
            }
        }
        if (mGuardTimer == 0) {
            s32 otherFlags2 = contact->mOtherFlags;
            if ((otherFlags2 & 8) != 0 && (mModelIndex == 0xD || (otherFlags2 & 0x80000) == 0)) {
                mIsPushedBack = true;
            } else {
                mIsPushedBack = false;
            }
            mHasGuarded = true;
            return true;
        }
    }
    isGuarded = 0;
    return isGuarded;
}

void ShadowLinkShield::setModelVisible(bool isVisible)
{
    ActorModel* model = mModel;
    if ((u8)mOwner->mEntry->mShieldLevel == 0) {
        model->setVisible(false);
        return;
    }
    model->setVisible(isVisible);
}

void ShadowLinkShield::update()
{
    f32 x;
    if ((u8)mOwner->mEntry->mShieldLevel != 0) {
        s32 guardTimer = mGuardTimer;
        if (guardTimer != 0) mGuardTimer = guardTimer - 1;
        mHasGuarded = false;
        mStateMachine.execute();
        mScale.update(1.0f, 0.08f, 0.7f);
        ActorModel* model = mModel;
        f32 value = mScale.mValue;
        u32 flags = model->mFlags;
        model->mScale.x = value;
        model->mFlags = flags | 0x40000000;
        model->mScale.y = value;
        model->mScale.z = value;
    }
}

void ShadowLinkShield::use(s16 action)
{
    mStateMachine.change(cState_Defense);
}

void ShadowLinkShield::executeWait()
{

}

ShadowLinkShield::ShadowLinkShield(EnemyShadowLink* owner)
    : ShadowLinkWeapon(owner)
{
    f32 x;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mScale.reset(1.0f);
    mAttackerId = 0;
    mHitAttr = NULL;
    mModelIndex = 0xD;
    mHasGuarded = false;
    mIsPushedBack = true;
    mGuardTimer = 0;
    mShape.mPosition.x = 0.0f;
    mShape.mPosition.y = 0.0f;
    mShape.mPosition.z = 0.0f;
    mShape.mPrevPosition.x = 0.0f;
    mShape.mPrevPosition.y = 0.0f;
    mShape.mPrevPosition.z = 0.0f;
    mShape.mLastPosition.x = 0.0f;
    mShape.mLastPosition.y = 0.0f;
    mShape.mLastPosition.z = 0.0f;
    mShape.mAttribute = 0;
    mShape.mFlags = 0;
    mShape.mIsPlaced = false;
    mShape.mMin.x = 3.40282347e38f;
    mShape.mMin.y = 3.40282347e38f;
    mShape.mMin.z = 3.40282347e38f;
    mShape.mMax.x = -3.40282347e38f;
    mShape.mMax.y = -3.40282347e38f;
    mShape.mMax.z = -3.40282347e38f;
    mShape.unk4C = 0;
    mShape.unk50 = 0;
    mShape.mType = cCollisionShapeType_Cylinder;
    mShape.mRadius = 1.0f;
    mShape.mHalfHeight = 1.0f;
    mContactDelegate.mOwner = NULL;
    copy<2>((void*)mContactDelegate.mFunction, (void*)data_006994C0);
    mFilterDelegate.mOwner = NULL;
    s32 v = (s32&)data_006994C0;
    s32 v2 = data_006994C4;
    mFilterDelegate.mFunction[0] = v;
    mFilterDelegate.mFunction[1] = v2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkShield::enterWait, &ShadowLinkShield::executeWait, NULL);
    mStateMachine.registerState(cState_Defense, "cState_Defense", &ShadowLinkShield::enterDefense, &ShadowLinkShield::executeDefense, &ShadowLinkShield::exitDefense);
    mStateMachine.change(cState_Wait);
    mShape.mAttribute = 0xE0;
    mShape.update();
    mHitAttr = mOwner->getHitAttr(1);
    s32 v7 = data_006994A8;
    s32 v8 = data_006994AC;
    mContactDelegate.mOwner = this;
    mContactDelegate.mFunction[0] = v7;
    mContactDelegate.mFunction[1] = v8;
    s32 v9 = data_006994B0;
    s32 v10 = data_006994B4;
    mFilterDelegate.mOwner = this;
    mFilterDelegate.mFunction[0] = v9;
    mFilterDelegate.mFunction[1] = v10;
}
