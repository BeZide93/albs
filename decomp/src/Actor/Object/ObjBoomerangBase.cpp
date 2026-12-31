#include "Actor/Object/ObjBoomerangBaseParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfileKinds.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/InteractActorTypes.hpp"
#include "Actor/Item/ObjFairy.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassPot.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjBoomerangBase.hpp"
#include "Actor/Object/ObjBoomerangBase_40C.hpp"
#include "Actor/Object/ObjBowOfLight.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPot.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/TagSwitchSoundPlayer.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Field/Course.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34Rotation.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "Types.hpp"

extern s32 data_006A0DB0;
extern s32 data_006A0DB4;
extern s32 data_006A0DB8;
extern s32 data_006A0DBC;
extern s32 data_006A0DC0;
extern s32 data_006A0DC4;
extern s32 data_006A0DC8;
extern s32 data_006A0DCC;
extern s32 data_006A0E00;
extern s32 data_006A0E04;

void ObjBoomerangBase::playReflect()
{
    s32 effect[3];
    xlink::EventELink* event = mReflectEffect.mEvent;
    if (event && event->mId == mReflectEffect.mId) {
        s32 flags = event->mFlags;
        if ((flags & 4) != 0 || (flags & 64) != 0) return;
        nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
        if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) return;
    }
    playSE(sead::SafeString("SE_Boomerang_REFLECT"), NULL);
    if (!mEventPlayer.mEffects) {
        mReflectEffect.mEvent = NULL;
        mReflectEffect.mId = 0;
    } else {
        xlink::EventELink* event2 = mReflectEffect.mEvent;
        if (event2 && event2->mId == mReflectEffect.mId) event2->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "ReactInvalid");
        mReflectEffect = (*(xlink::HandleELink*)effect);
    }
    xlink::EventELink* event3 = mReflectEffect.mEvent;
    if (event3 && event3->mId == mReflectEffect.mId) event3->setPosition(&mPosition);
}

void ObjBoomerangBase::executeReverse()
{
    sead::Vector3f toParent;
    sead::Vector3f position;
    sead::Vector3f offset;
    f32 x;
    f32 z;
    playSE2(sead::SafeString("SE_Boomerang_FLY"), NULL);
    if (mHoverFrames != 0) {
        offset.x = 0.0f;
        offset.y = 0.5f;
        offset.z = 0.0f;
        if (((InteractActor*)this)->moveWithCollision(NULL, &offset, 0xD9F, 0.5f) != 0) {
            mHoverFrames = 0;
            playReflect();
        }
        s32 hoverFrames = mHoverFrames;
        if (hoverFrames != 0) {
            mHoverFrames = hoverFrames - 1;
            f32 speed2 = mSpeed;
            mSpeed = speed2 + -speed2 * 0.1f;
            return;
        }
    }
    Actor* actor = sActorMgr->mTable.findById(mParentId);
    position = mPosition;
    if (!actor) {
        toParent.x = 0.0f;
        toParent.y = 0.0f;
        toParent.z = 0.0f;
    } else {
        Actor* actor2 = (Actor*)actor->checkDerivedRuntimeTypeInfo((sead::RuntimeTypeInfo::Interface*)Actor::getRuntimeTypeInfoStatic());
        if (actor2) actor2 = actor;
        toParent.setSub(actor2->mPosition, position);
    }
    f32 x21 = toParent.x;
    z = toParent.z;
    if (x21 * x21 + z * z >= 0.0625f) {
        f32 speed = mSpeed;
        mSpeed = speed + (mMaxSpeed - speed) * 0.1f;
        s32 targetAngle = angleOf(toParent);
        chaseRate(&mAngle, targetAngle, 0, sBoomerangMaxTurn, 1.0f);
        return;
    }
    mIsDead = true;
    if (actor) {
        s32 actorId = actor->getActorId();
        SoundMgr* sSoundMgr2 = sSoundMgr;
        if (actorId != cActorId_EnemyShadowLink) {
            sSoundMgr2->playSystemSE("SE_PL_Boomerang_CHATCH", NULL);
            return;
        }
        sSoundMgr2->playShadowLinkSE("SE_PL_Boomerang_CHATCH", NULL);
    }
}

// Turns back unless the material or the actor lets the boomerang through.
bool ObjBoomerangBase::bounceOff(ContactInfo* contact)
{
    s32 bounces;
    s32 attribute = field<s32>(contact, 0x20);
    s32 v2 = 0;
    s32 material = (u32)(attribute & 0x7E0) >> 5;
    if ((lsl(1, attribute & 0x1F) & 2) != 0) v2 = 1;
    mEventPlayer.setMaterial(material);
    switch (material) {
    case 0:
        bounces = 1;
        break;
    case 1: case 2: case 3: case 5: case 6: case 7: case 8: case 9: case 10: case 15: case 21: case 23:
        mWallMaterial = material;
        playReflect();
        bounces = 1;
        break;
    case 4:
        if (v2 == 0) return false;
        bounces = 1;
        goto L39;
    case 11: case 12: case 13: case 14: case 16: case 17: case 18: case 19: case 20: case 22: default:
        bounces = 0;
        break;
    }
    if (bounces == 0) return false;
L39:;
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_MojFloorBreakHera || actorId == cActorId_MojFloorBreakDokuro || actorId == cActorId_MojFloorBreakDark || actorId == cActorId_MojFloorBreakWater || actorId == cActorId_MojFloorBreakGanon || actorId == cActorId_MojTileTornado) return false;
    }
    if (bounces == 1) {
        mStateMachine.change(cState_Reverse);
        return true;
    }
    return false;
}

void ObjBoomerangBase::enterMove()
{
    s32 v;
    f32 flyRate;
    if (!mIsLv2) {
        mSpinSpeed = sBoomerangSpinSpeed;
        mSpeed = 0.3f;
        mMaxSpeed = 0.3f;
        v = 0;
        flyRate = 0.028571429f;
        mFlyTimer.mDuration = 0x23;
    } else {
        mSpinSpeed = sBoomerangSpinSpeedLv2;
        mSpeed = 0.37f;
        mMaxSpeed = 0.37f;
        flyRate = 0.04f;
        v = 0;
        mFlyTimer.mDuration = 0x19;
    }
    mFlyTimer.mRate = flyRate;
    mFlyTimer.mTime = v;
    mShape->mRadius = 0.7f;
    mModel->setVisible(true);
    mShadow->setVisible(true);
}

void ObjBoomerangBase::startLavaEffect(ContactInfo* contact)
{
    s32 handle[2];
    sead::Matrix34f matrix;
    s32 angles[4];
    if (!mIsLavaEffectOn) {
        s32 angle = mAngle;
        s32 sBoomerangLavaEffectAngle2 = sBoomerangLavaEffectAngle;
        angles[0] = 0;
        angles[1] = angle + sBoomerangLavaEffectAngle2;
        angles[2] = 0;
        makeMatrixXYZ(&matrix, (s32*)angles, &contact->mPosition);
        if (!mEventPlayer.mEffects) {
            mLavaEffect.mEvent = NULL;
            mLavaEffect.mId = 0;
        } else {
            xlink::EventELink* event = mLavaEffect.mEvent;
            if (event && event->mId == mLavaEffect.mId) event->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), mEventPlayer.mEffects, "IntoLavaUpSide");
            mLavaEffect = (*(xlink::HandleELink*)handle);
        }
        xlink::EventELink* event2 = mLavaEffect.mEvent;
        if (event2 && event2->mId == mLavaEffect.mId) event2->setMatrix(&matrix);
        mIsLavaEffectOn = true;
    }
}

void ObjBoomerangBase::enterReverse()
{
    mHoverFrames = 0;
    mModel->setVisible(true);
    mShadow->setVisible(true);
}

void ObjBoomerangBase::updateModel()
{
    sead::Matrix33f rotation;
    f32 x;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrixY(&model->mMatrix, mSpinAngle, &mPosition);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale = mScale;
    mModel->updateMatrix();
    makeRotationXYZ(&rotation, 0, mSpinAngle, 0);
    mShadow->setPosition(&mPosition);
    mShadow->setRotation(&rotation);
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    sead::Vector3f* vector3f = &mShape->mPosition;
    vector3f->x = mPosition.x;
    vector3f->y = y;
    vector3f->z = z;
    mShape->update();
}

// For an item that the boomerang has caught.
bool ObjBoomerangBase::startReturn()
{
    if ((u8)mStateMachine.mState != cState_Move) {
        mHoverFrames = 0;
    } else {
        mStateMachine.change(cState_Reverse);
    }
    return true;
}

bool ObjBoomerangBase::onMoveContact(ContactInfo* contact)
{
    s32 angleDifference;
    Actor* hoverFrames;
    if ((u8)mStateMachine.mState == cState_Reverse) {
        hoverFrames = (Actor*)mHoverFrames;
        if (!hoverFrames) return (s32)hoverFrames;
    }
    hoverFrames = sActorMgr->mTable.findById(contact->mOtherId);
    Actor* actor = hoverFrames;
    if (actor) {
        f32 y = contact->mNormal.y;
        if (!(y > 0.0f)) y = -y;
        if (y <= 0.99f) {
            actor->getActorId();
            Actor* actor2 = sActorMgr->mTable.findById(contact->mOtherId);
            if (actor2) {
                s32 otherActorId = actor2->getActorId();
                if (otherActorId == cActorId_MojLavaUp && (contact->mAttribute & 0x7E0) == 0x1A0) startLavaEffect(contact);
                if (otherActorId == cActorId_MassPotLight || otherActorId == cActorId_MassPotSkull || otherActorId == cActorId_MassRockSDark) goto L3B;
            }
            u16 attribute = contact->mAttribute;
            if ((attribute & 0x7E0) == 0x160 && (lsl(1, attribute & 0x1F) & 16) != 0) startLavaEffect(contact);
            if (onContact(contact)) {
                s32 normalAngle = angleOf(contact->mNormal);
                angleDifference = mAngle - normalAngle + (s32)(s32)0x80000000;
                s32 hitAngle = absAngle(&angleDifference);
                if (sBoomerangMaxHitAngle > hitAngle) {
                    bool isBounced = bounceOff(contact);
                    if (isBounced) isBounced = true;
                    return isBounced;
                }
            }
            mIsLavaEffectOn = false;
            return false;
        }
    L3B:;
        hoverFrames = NULL;
    }
    return (s32)hoverFrames;
}

void ObjBoomerangBase::calc()
{
    f32 cosine;
    f32 sine;
    sead::Vector3f backStep;
    sead::Vector3f trailPosition;
    f32 x;
    mSpinAngle -= mSpinSpeed;
    cosine = 0.0f;
    sine = 0.0f;
    sinCos(&sine, &cosine, mAngle);
    f32 speed = mSpeed;
    f32 x5 = speed * cosine;
    mVelocity.x = speed * sine;
    mVelocity.y = 0.0f;
    mVelocity.z = x5;
    mPosition.setAdd(mPosition, mVelocity);
    f32 x10 = cosine * 1.5f;
    backStep.x = sine * 1.5f;
    backStep.y = 0.0f;
    backStep.z = x10;
    trailPosition.setSub(mPosition, backStep);
    mPrevPosition = trailPosition;
    mStateMachine.execute();
    updateModel();
}

bool ObjBoomerangBase::onHit(ContactInfo* contact)
{
    s32 v = lsl(1, contact->mAttribute & 0x1F);
    if ((v & 0xD80) == 0 && (v & 32) == 0) {
        if ((contact->mOtherFlags & 64) == 0) {
            if (!bounceOff(contact)) return true;
            if ((u8)mStateMachine.mState != cState_Move) goto L13;
        } else if ((u8)mStateMachine.mState != cState_Move) {
            goto L13;
        }
        mStateMachine.change(cState_Reverse);
        return true;
    L13:;
        mHoverFrames = 0;
    }
    return true;
}

void ObjBoomerangBase::executeMove()
{
    sead::Vector3f aheadPosition;
    sead::Vector3f offset;
    f32 x;
    aheadPosition.x = 0.0f;
    aheadPosition.y = 0.0f;
    aheadPosition.z = 2.0f;
    playSE2(sead::SafeString("SE_Boomerang_FLY"), NULL);
    f32 speed = mSpeed;
    mSpeed = speed + -speed * 0.05f;
    rotateY(&aheadPosition, mAngle);
    aheadPosition.setAdd(aheadPosition, mPosition);
    u32 time = mFlyTimer.mTime;
    if (time < mFlyTimer.mDuration) {
        mFlyTimer.mTime = (s32)time + 1;
        bool isInView = isSphereInView(sWorldRenderer, &aheadPosition, 0.0f);
        if (isInView || mIsCrossBattle) {
            offset.x = 0.0f;
            offset.y = 0.1f;
            offset.z = 0.0f;
            s32 hitWall = ((InteractActor*)this)->moveWithCollision(NULL, &offset, 0xD9F, 0.1f);
            if (hitWall != 0) mStateMachine.change(cState_Reverse);
            return;
        }
    }
    mStateMachine.change(cState_Reverse);
    s32 actorId = getActorId();
    mHoverFrames = actorId != cActorId_ObjBoomerangHypha ? 0x1E : 0x28;
}

ObjBoomerangBase::ObjBoomerangBase(ActorParam* param)
    : Actor(param), mShape((CollisionShapeSphere*)createShape(0)), mShadow(createShadow(0))
{
    s32 ownerId;
    s32 modelArg[15];
    s32 v = data_006A0DB0;
    s32 v2 = data_006A0DB4;
    mListenerDelegate.mListener = &((ObjBoomerangBase_40C&)*this);
    mListenerDelegate.mFunction[0] = v;
    mListenerDelegate.mFunction[1] = v2;
    mModel = NULL;
    s32 v3 = data_006A0DB8;
    s32 v4 = data_006A0DBC;
    mMoveDelegate.mOwner = this;
    mMoveDelegate.mFunction[0] = v3;
    mMoveDelegate.mFunction[1] = v4;
    mScale = param->mScale;
    mFirstPosition = mPosition;
    mStateMachine.mOwner = NULL;
    mSpeed = 0.0f;
    mMaxSpeed = 0.0f;
    mSpinAngle = 0;
    mSpinSpeed = 0;
    mFlyTimer.mTime = 0;
    mFlyTimer.mDuration = 0;
    mFlyTimer.mRate = 1.0f;
    mHoverFrames = 0;
    unk498 = 0;
    mHitInfo = new HitInfo();
    mReflectEffect.mEvent = NULL;
    mLavaEffect.mEvent = NULL;
    mIsLavaEffectOn = false;
    Course course = sStageMgr->mLocation.mCourse;
    mIsCrossBattle = course == cCourse_CrossBattle || course == cCourse_TestCrossBattle ? 1 : 0;
    mHitDelegate.mOwner = NULL;
    s32 v8 = data_006A0E00;
    s32 v9 = data_006A0E04;
    mHitDelegate.mFunction[0] = v8;
    mHitDelegate.mFunction[1] = v9;
    Actor* actor6 = sActorMgr->mTable.findById(mParentId);
    if (!actor6) {
        mIsDead = true;
    } else {
        s32 actorId = getActorId();
        if (actorId == cActorId_ObjBoomerangHypha) {
            mIsLv2 = true;
            mEventPlayer.setVariation(2);
        } else {
            mIsLv2 = false;
            s32 actorId2 = getActorId();
            if (actorId2 != cActorId_ObjBoomerangRental) {
                mEventPlayer.setVariation(1);
            } else {
                mEventPlayer.setVariation(0);
            }
        }
        s32 actorId3 = actor6->getActorId();
        if (actorId3 != cActorId_EnemyShadowLink) {
            ModelResource* playerBoomerangResource = getPlayerBoomerangResource();
            if (!playerBoomerangResource) goto LD2;
            ModelResource* modelResource = playerBoomerangResource->mModels.at(0);
            new (((ModelCreateArg*)modelArg)) sead::SafeString((const char*)data_006C57E0);
            ((ModelCreateArg*)modelArg)->mModelData = (ModelData*)modelResource;
            ((ModelCreateArg*)modelArg)->mSource = NULL;
            ((ModelCreateArg*)modelArg)->mFlags = 0;
            new (&((ModelCreateArg*)modelArg)->mName) sead::SafeString((const char*)data_006C57E0);
            ((ModelCreateArg*)modelArg)->mSharesMaterials = true;
            ((ModelCreateArg*)modelArg)->unk1D = 0;
            ((ModelCreateArg*)modelArg)->mCommandHeap = NULL;
            ((ModelCreateArg*)modelArg)->mSkeletonState = NULL;
            ((ModelCreateArg*)modelArg)->mMaterialStates = NULL;
            ((ModelCreateArg*)modelArg)->unk39 = 0xC4;
            ((ModelCreateArg*)modelArg)->mMaterialHeap = NULL;
            ((ModelCreateArg*)modelArg)->unk2C = 0;
            ((ModelCreateArg*)modelArg)->unk28 = 0;
            ((ModelCreateArg*)modelArg)->mModelKind = 1;
            s32 actorId4 = getActorId();
            if (actorId4 == cActorId_ObjBoomerangHypha) ((ModelCreateArg*)modelArg)->mFlags |= 1;
        } else {
            ModelData* itemModel = sPlayerObjectMgr->mModelResources->getItemModel(1, (u8)(u16)param->mArgs[1], 0);
            new (((ModelCreateArg*)modelArg)) sead::SafeString((const char*)data_006C57E0);
            ((ModelCreateArg*)modelArg)->mModelData = itemModel;
            ((ModelCreateArg*)modelArg)->mSource = NULL;
            ((ModelCreateArg*)modelArg)->mFlags = 0;
            new (&((ModelCreateArg*)modelArg)->mName) sead::SafeString((const char*)data_006C57E0);
            ((ModelCreateArg*)modelArg)->mSharesMaterials = true;
            ((ModelCreateArg*)modelArg)->unk1D = 0;
            ((ModelCreateArg*)modelArg)->mSkeletonState = NULL;
            ((ModelCreateArg*)modelArg)->mMaterialStates = NULL;
            ((ModelCreateArg*)modelArg)->mCommandHeap = NULL;
            ((ModelCreateArg*)modelArg)->mMaterialHeap = NULL;
            ((ModelCreateArg*)modelArg)->unk2C = 0;
            ((ModelCreateArg*)modelArg)->unk28 = 0;
            ((ModelCreateArg*)modelArg)->unk39 = 0xC4;
            ((ModelCreateArg*)modelArg)->mModelKind = 1;
        }
        mModel = createActorModel(((ModelCreateArg*)modelArg));
    LD2:;
        s32 v14 = data_006A0DC0;
        s32 v15 = data_006A0DC4;
        mMoveDelegate.mOwner = this;
        mMoveDelegate.mFunction[0] = v14;
        mMoveDelegate.mFunction[1] = v15;
        mContactDelegate = (ContactDelegate*)&mMoveDelegate;
        mShadow->setVisible(true);
        updateModel();
        s32 v20 = data_006A0DC8;
        s32 v21 = data_006A0DCC;
        mHitDelegate.mOwner = this;
        mHitDelegate.mFunction[0] = v20;
        mHitDelegate.mFunction[1] = v21;
        mCollider.mAttr.unk12 = 0x16;
        ownerId = mId;
        initCollider(&mCollider, mShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mHitDelegate, 0xFFFF);
        mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
        mEventPlayer.mStateNum = 2;
        mStateMachine.initialize(this, 2);
        mStateMachine.registerState(cState_Move, "cState_Move", &ObjBoomerangBase::enterMove, &ObjBoomerangBase::executeMove, NULL);
        mStateMachine.registerState(cState_Reverse, "cState_Reverse", &ObjBoomerangBase::enterReverse, &ObjBoomerangBase::executeReverse, NULL);
        mStateMachine.change(cState_Move);
    }
}

ModelResource* getPlayerBoomerangResource()
{
    return sPlayerObjectMgr->mModelResources->mItemResources[1];
}
