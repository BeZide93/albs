#include "Actor/Object/MojBlockBound.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern u8 data_0069C998[];
extern u8 data_0069C9A0[];
extern u8 data_0069C9A8[];
extern s32 data_0069C9B0;
extern s32 data_0069C9B4;

// Without restarts, only once the last swing is over.
void MojBlockBound::playBound(bool restarts)
{
    Animator* animator = mAnimator;
    if (animator) {
        if (!restarts) {
            AnimTrack* tracks = animator->mTracks;
            if (tracks->mIsLoop) return;
            f32 frame = tracks->mFrame;
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(frame <= 0.0f)) return;
            } else if (frame != tracks->mEndFrame) {
                return;
            }
        }
        AnimTrack* newTracks = animator->mTracks;
        if (newTracks->mFrame != 0.0f) {
            newTracks->mFrame = 0.0f;
            newTracks->mIsFrameSet = true;
        }
        mAnimator->mTracks->mSpeed = 1.0f;
        playSE(sead::SafeString("SE_BlockBound_BOYOYON"), NULL);
    }
}

void MojBlockBound::updateModel()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) goto L1A;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            goto L1A;
        }
        tracks->mSpeed = 0.0f;
    }
L1A:;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}

// The player dashed into it.
void MojBlockBound::onTouch(s32* actorId, bool isTouching)
{
    PlayerMgr* playerMgr = sPlayerMgr;
    if (playerMgr) {
        s32 playerId = playerMgr->getPlayerId();
        if (*actorId == playerId && sPlayerMgr->startBoyoyon(getAngleToPlayer() + (s32)(s32)0x80000000, 0.25f)) {
            sSoundMgr->playSystemSE("SE_PL_Sword_HIT_BOYOYON", NULL);
            playBound(true);
        }
    }
}

void MojBlockBound::calc()
{
    mHitInfo->reset();
    checkHitInRoom(mShape, (ContactDelegate*)&mHitDelegate, 0x170C, NULL, NULL);
    HitInfo* hitInfo_ = mHitInfo;
    if (hitInfo_->mKindMask != 0) {
        PlayerMgr* playerMgr = sPlayerMgr;
        if (playerMgr) {
            switch (hitInfo_->mKind - 5) {
            case 0:
                if (hitInfo_->mLayer != 9 || !playerMgr->startSwordRecoil(&mPosition, true, 0.6f)) goto L52;
                sSoundMgr->playSystemSE("SE_PL_Sword_HIT_BOYOYON", NULL);
                break;
            case 2: case 4: case 5:
                break;
            case 3:
                if (hitInfo_->mLayer != 0xA || !playerMgr->startHammerRecoil(&mPosition, 0.6f)) goto L52;
                sSoundMgr->playSystemSE("SE_PL_Hammer_HIT_BOYOYON", NULL);
                break;
            case 1: default:
                playBound(false);
                goto L52;
            }
            playBound(true);
        }
    }
L52:;
    updateModel();
}

bool MojBlockBound::onPlayerHit(ContactInfo* contact)
{
    s32 isPlayer = 0;
    if (isPlayerId(&contact->mOtherId)) {
        playBound(true);
        isPlayer = 1;
    }
    return isPlayer;
}

// An enemy that touches it is stunned.
bool MojBlockBound::onHit(ContactInfo* contact)
{
    mHitInfo->add(mHitAttr, contact);
    Actor* actor = sActorMgr->mTable.findById(mHitInfo->mAttackerId);
    if (actor) {
        EnemyBase* enemyBase = sead::DynamicCast<EnemyBase>(actor);
        if (enemyBase) {
            playBound(true);
            enemyBase->requestStun(&mPosition);
        }
    }
    return false;
}

MojBlockBound::MojBlockBound(ActorParam* param)
    : Actor(param), mBody(new CollisionBody())
{
    s32 b1088;
    s32 b107c;
    AnimRequest animRequest;
    f32 x;
    f32 z;
    Animator* p4;
    mModel = NULL;
    mAnimator = NULL;
    mShape = createShape(0);
    mHitInfo = new HitInfo();
    copy<2>((void*)mHitDelegate.mFunction, (void*)data_0069C998);
    mHitDelegate.mOwner = this;
    copy<2>((void*)mPlayerHitDelegate.mFunction, (void*)data_0069C9A0);
    mPlayerHitDelegate.mOwner = this;
    copy<2>((void*)mTouchDelegate.mFunction, (void*)data_0069C9A8);
    mTouchDelegate.mOwner = this;
    mShapeOffsetY = getShapeHalfSize(0, 1);
    ActorModel* actorModel = createModel(1, 0, 0, true, 0, 0);
    mModel = actorModel;
    actorModel->mFlags |= 0x40000000;
    makeRotationZXY(&actorModel->mMatrix, 0, mAngle, 0);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mMatrix.m[0][3] = mPosition.x;
    model->mMatrix.m[1][3] = mPosition.y;
    model->mMatrix.m[2][3] = mPosition.z;
    p4 = new Animator(1, sEmptyString, 1);
    mAnimator = p4;
    (p4)->loadResource_00169688(0, sMojBlockBoundAnimNames[0], mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTrackNum = 0;
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    AnimTrack* tracks = mAnimator->mTracks;
    f32 endFrame = tracks->mEndFrame;
    if (tracks->mFrame != endFrame) {
        tracks->mFrame = endFrame;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 1.0f;
    mAnimator->apply(mModel, 0);
    CollisionShape* shape = mShape;
    f32 x41 = mPosition.y + mShapeOffsetY;
    z = mPosition.z;
    shape->mPosition.x = mPosition.x;
    shape->mPosition.y = x41;
    shape->mPosition.z = z;
    mShape->update();
    CollisionShape* shape2 = mShape;
    field<u16>(&animRequest, 0x4) = 0xE4;
    shape2->mAttribute = 0xE4;
    mBody->mShape = mShape;
    mBody->update();
    b1088 = mId;
    mBody->setOwner(&b1088);
    mBody->mRoom = (u16)mRoom;
    sCollisionMgr->addBody(mBody, 2);
    mBody->mTouchDelegate = (TouchDelegate*)&mTouchDelegate;
    if (mHitAttr) {
        s32 v24 = data_0069C9B0;
        s32 v25 = data_0069C9B4;
        mPlayerHitDelegate.mOwner = this;
        mPlayerHitDelegate.mFunction[0] = v24;
        mPlayerHitDelegate.mFunction[1] = v25;
        b107c = mId;
        initCollider(&mCollider, mShape, mHitAttr, &b107c, mRoom, (ContactDelegate*)&mPlayerHitDelegate, 0xFFFF);
    }
    updateModel();
}

MojBlockBound::~MojBlockBound()
{

}

// Only during a dash: the player bounces off.
bool PlayerMgr::startBoyoyon(s32 angle, f32 speed)
{
    return mStateMgr->startBoyoyon(angle, speed);
}

// Reacts to it with its next update, as if hit from there.
bool EnemyBase::requestStun(sead::Vector3f* position)
{
    mStatus |= 2;
    mStunPosition.x = position->x;
    mStunPosition.y = position->y;
    mStunPosition.z = position->z;
    return true;
}
