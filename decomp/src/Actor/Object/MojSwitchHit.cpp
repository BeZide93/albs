#include "Actor/Object/MojSwitchHit.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/SwitchHitKind.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersEnemyStalfos.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 data_0069DA0C;
extern s32 data_0069DA10;

void MojSwitchHit::setOn(u8 isOn)
{
    s32 color[1];
    s32 brightness;
    mIsOn = isOn;
    u32* constantColor = mModel->getConstantColor(mColorMaterial, 3);
    field<s32>(color, 0x0) = *constantColor;
    u8 isOn2 = mIsOn;
    if (isOn2 == 0) {
        setFlag(0, false);
        brightness = 0;
    } else {
        if (isOn2 != 1) goto L1C;
        setFlag(0, true);
        brightness = 0xFF;
    }
    field<u8>(color, 0x3) = brightness;
L1C:;
    mModel->setConstantColor(mColorMaterial, 3, (u32*)color);
}

void MojSwitchHit::postCalc(s32 result)
{
    if (!mModel->mIsVisible) return;
    Actor::postCalc(result);
}

bool MojSwitchHit::onHit(ContactInfo* contact)
{
    Actor* actor;
    ColliderAttr* otherAttr = contact->mOtherAttr;
    if (otherAttr) {
        switch (otherAttr->mHitKind) {
        case cHitKind_Object:
            if (otherAttr->mLayer != 0xC) return false;
            break;
        case cHitKind_Ice: case cHitKind_Sword: case cHitKind_SwordBeam: case cHitKind_HookShot: case cHitKind_Boomerang:
            break;
        case cHitKind_Arrow:
            actor = sActorMgr->mTable.findById(contact->mOtherId);
            if (actor) actor->mIsDead = true;
            break;
        case cHitKind_Hammer: case cHitKind_Bomb:
            toggle(true);
            mHitCooldown.mDuration = 0xF;
            mHitCooldown.mRate = 0.06666667f;
            mHitCooldown.mTime = 0;
            return false;
        case cHitKind_Fire: case cHitKind_Rod: case cHitKind_Shield: case cHitKind_Tornado: case cHitKind_ShockWave: case cHitKind_Lantern: case cHitKind_Net: default:
            return false;
        }
        toggle(true);
    }
    return false;
}

// The third kind counts down before it goes off by itself.
void MojSwitchHit::toggle(bool playsSound)
{
    s32 string[2];
    xlink::UserInstanceELink* effectUser;
    const char* effectName;
    if (mHitCooldown.mDuration <= mHitCooldown.mTime) {
        mHitCooldown.mDuration = 0xF;
        mHitCooldown.mRate = 0.06666667f;
        mHitCooldown.mTime = 0;
        u8 isOn = mIsOn;
        if (isOn == 0) {
            SwitchHitKind kind = mKind;
            if (kind == cSwitchHitKind_On) {
                setOn(1);
                if (playsSound) {
                    new (((sead::SafeString*)string)) sead::SafeString("SE_SwitchHit_ON");
                    playSE(sead::SafeString("SE_SwitchHit_ON"), NULL);
                }
                effectUser = mEventPlayer.mEffects;
                effectName = "SwitchOn";
                if (!effectUser) return;
            } else if (kind == cSwitchHitKind_OnOff) {
                setOn(1);
                if (playsSound) {
                    new (((sead::SafeString*)string)) sead::SafeString("SE_SwitchHit_ON");
                    playSE(sead::SafeString("SE_SwitchHit_ON"), NULL);
                }
                effectUser = mEventPlayer.mEffects;
                effectName = "SwitchOnOff";
                if (!effectUser) return;
            } else {
                if (kind != cSwitchHitKind_Timer) return;
                s32 onFrames = mOnFrames;
                mOnTimer.mDuration = onFrames;
                if (onFrames == 0) {
                    mOnTimer.mRate = 0.0f;
                } else {
                    mOnTimer.mRate = 1.0f / (f32)(u32)onFrames;
                }
                mOnTimer.mTime = 0;
                setOn(1);
                if (playsSound) {
                    new (((sead::SafeString*)string)) sead::SafeString("SE_SwitchHit_ON");
                    playSE(sead::SafeString("SE_SwitchHit_ON"), NULL);
                }
                effectUser = mEventPlayer.mEffects;
                effectName = "SwitchTimer";
                if (!effectUser) return;
            }
            xlink::UserInstanceELink::searchAndEmit((xlink::HandleELink*)((sead::SafeString*)string), effectUser, effectName);
            return;
        }
        if (isOn == 1) {
            if (mKind == cSwitchHitKind_OnOff) {
                setOn(0);
                if (playsSound) playSE(sead::SafeString("SE_SwitchHit_OFF"), NULL);
            } else if (playsSound) {
                playSE(sead::SafeString("SE_Switch_REFLECT_SWORD"), NULL);
            }
        }
    }
}

bool MojSwitchHit::isInRange()
{
    s32 inRange = Actor::isInRange();
    mModel->setVisible(inRange);
    mCollisionBody->mIsEnabled = inRange;
    return inRange;
}

void MojSwitchHit::calc()
{
    checkHitInRoom(mHitShape, (ContactDelegate*)&mHitDelegate, 0x1608, NULL, NULL);
    if (mIsOn == 1 && !isFlagOn(0)) setOn(0);
    u32 time = mHitCooldown.mTime;
    if (time < mHitCooldown.mDuration) mHitCooldown.mTime = (s32)time + 1;
    if (mIsOn == 1 && mKind == cSwitchHitKind_Timer && !isFlagOn(1)) {
        u32 time2 = mOnTimer.mTime;
        u32 duration = mOnTimer.mDuration;
        if (time2 < duration) {
            mOnTimer.mTime = (s32)time2 + 1;
            sSoundMgr->updateSwitchTimer(duration - ((s32)time2 + 1));
            return;
        }
        setOn(0);
        playSE(sead::SafeString("SE_SwitchHit_OFF"), NULL);
    }
}

MojSwitchHit::MojSwitchHit(ActorParam* param)
    : Actor(param)
{
    AnimRequest animRequest;
    s32 b40;
    f32 x;
    Animator* p3;
    AnimTrack* tracks;
    mIsOn = 0;
    mKind = cSwitchHitKind_On;
    mHitCooldown.mTime = 0;
    mHitCooldown.mDuration = 0;
    mHitCooldown.mRate = 1.0f;
    mOnTimer.mTime = 0;
    mOnTimer.mDuration = 0;
    mOnTimer.mRate = 1.0f;
    mOnFrames = 0;
    mModel = NULL;
    mBodyShape = createShape(0);
    mHitShape = createShape(0);
    mCollisionBody = new CollisionBody();
    mColorMaterial = -1;
    mAnimator = NULL;
    s32 v4 = data_0069DA0C;
    s32 v5 = data_0069DA10;
    mHitDelegate.mOwner = this;
    mHitDelegate.mFunction[1] = v5;
    mHitDelegate.mFunction[0] = v4;
    f32 x13 = mPosition.x;
    f32 y = mPosition.y;
    f32 z = mPosition.z;
    f32 centerY = getShapeHalfSize(0, 1) + y;
    sead::Vector3f* vector3f = &mBodyShape->mPosition;
    vector3f->x = x13;
    vector3f->y = centerY;
    vector3f->z = z;
    field<f32>(mBodyShape, 0x58) = 0.9f;
    field<f32>(mBodyShape, 0x60) = 0.9f;
    mBodyShape->update();
    CollisionShape* bodyShape = mBodyShape;
    bodyShape->mFlags = bodyShape->mFlags & ~0x700 | 0x300;
    sead::Vector3f* vector3f2 = &mHitShape->mPosition;
    vector3f2->x = x13;
    vector3f2->y = centerY;
    vector3f2->z = z;
    field<f32>(mHitShape, 0x58) = 0.9f;
    field<f32>(mHitShape, 0x60) = 0.9f;
    mHitShape->update();
    mCollisionBody->mShape = mBodyShape;
    b40 = mId;
    mCollisionBody->setOwner(&b40);
    mCollisionBody->mRoom = (u16)mRoom;
    sCollisionMgr->addStaticBody(mCollisionBody, 2);
    ActorModel* actorModel = createModel(1, 0, 0, true, 0, 0);
    mModel = actorModel;
    actorModel->mFlags |= 0x40000000;
    makeMatrixY(&actorModel->mMatrix, mAngle, &mPosition);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mScale = param->mScale;
    p3 = new Animator(1, sEmptyString, 1);
    mAnimator = p3;
    (p3)->loadResource(0, sMojSwitchHitMaterialAnimNames[0], mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    mAnimator->mTracks->mSpeed = 0.0f;
    s32 v24 = mModel->findMaterial("mtSwitchHit_Color");
    mColorMaterial = v24;
    s32 v26 = v24 * 0x11;
    s32 v27 = (s32)((u8*)mModel->mMaterialStates->mStates + v26 * 20);
    field<u16>(v27, 0x0) |= 0x400;
    s16 args = param->mArgs[0];
    if (args == 1) {
        mKind = cSwitchHitKind_OnOff;
        tracks = mAnimator->mTracks;
        if (tracks->mFrame == 1.0f) goto LD8;
        tracks->mFrame = 1.0f;
    } else {
        if (args == 2) {
            mKind = cSwitchHitKind_Timer;
            AnimTrack* tracks2 = mAnimator->mTracks;
            if (tracks2->mFrame != 2.0f) {
                tracks2->mFrame = 2.0f;
                tracks2->mIsFrameSet = true;
            }
            mOnFrames = param->mArgs[1] * 0xF << 2;
            goto LD8;
        }
        tracks = mAnimator->mTracks;
        if (tracks->mFrame == 0.0f) goto LD8;
        tracks->mFrame = 0.0f;
    }
    tracks->mIsFrameSet = true;
LD8:;
    if (isFlagOn(0) && mKind != cSwitchHitKind_Timer) mIsOn = 1;
    setOn(mIsOn);
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}

MojSwitchHit::~MojSwitchHit()
{

}

void SoundMgr::updateSwitchTimer(s32 framesLeft)
{
    mSEPlayer->updateSwitchTimer(framesLeft);
}
