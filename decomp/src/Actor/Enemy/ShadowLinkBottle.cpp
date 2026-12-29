#include "Actor/Enemy/ShadowLinkBottle.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyMgr.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkBottleContent.hpp"
#include "Actor/Enemy/ShadowLinkSword.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/Enemy/ShadowLinkWeaponsFar.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/SinCos.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Net/ShadowLinkEntryConstruct.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyShadowLink::startInvincible()
{
    mMagic.fillUp();
    mMagic.mIsInUse = true;
    mIsInvincible = true;
}

void ShadowLinkBottle::loadModel()
{
    s32 modelCreateArg[15];
    sead::Heap* heap2;
    sead::Heap* heap = unk8.mHeap;
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    if (!heap) {
        heap2 = (sead::Heap*)1;
    } else {
        heap2 = sHeapMgr->setCurrentHeap(heap);
    }
    H3dModel* models = modelResources->mModels[20];
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelData = (ModelData*)models;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 0;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 1;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 1;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)modelCreateArg));
    mBottleModel = actorModel;
    setModelLighting(actorModel, 1);
    H3dModel* models2 = modelResources->mModels[28];
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelData = (ModelData*)models2;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 0;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 1;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 1;
    ActorModel* actorModel2 = createActorModel(((ModelCreateArg*)modelCreateArg));
    mAppleRedModel = actorModel2;
    setModelLighting(actorModel2, 1);
    H3dModel* models3 = modelResources->mModels[29];
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelData = (ModelData*)models3;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 0;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 1;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 1;
    ActorModel* actorModel3 = createActorModel(((ModelCreateArg*)modelCreateArg));
    mAppleGreenModel = actorModel3;
    setModelLighting(actorModel3, 1);
    ActorProfile* actorProfile = ActorProfile::get(cActorId_PlayerObject);
    mContentAnimator = new Animator(1, sEmptyString, 1);
    mContentAnimator->loadResource(0, "Bottle", actorProfile->mModelResources[9]);
    mContentAnimator->createBuffers(-1, -1, NULL);
    useContent(cShadowLinkBottleContent_Empty);
    mBottleModel->mTiltBackRate = 0.0f;
    mAppleRedModel->mTiltBackRate = 0.0f;
    mAppleGreenModel->mTiltBackRate = 0.0f;
    updateMatrices();
    mStateMachine.change(cState_Wait);
    sead::Heap* heap3 = heap2;
    if ((u32)(s32)heap2 == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap3);
}

void ShadowLinkBottle::onPutAway()
{
    mAppleRedModel->setVisible(false);
    mAppleGreenModel->setVisible(false);
    mStateMachine.change(cState_Wait);
}

void ShadowLinkBottle::executeAttack()
{

}

void ShadowLinkBottle::updateAppleScale(ActorModel* model)
{
    f32 scale = 0.8f;
    if (!model->mIsVisible) {
        mAppleScale.mValue = scale;
        mAppleScale.mVelocity = 0.0f;
    } else {
        u32 timer = mStateMachine.mTimer;
        f32 targetScale = scale;
        if ((s32)timer >= 0x32) {
            targetScale = 0.0f;
        } else if ((s32)timer >= 0x14) {
            targetScale = 0.56f;
        }
        mAppleScale.update(targetScale, 0.1f, scale);
        scale = mAppleScale.mValue;
        if (scale < 0.01f) scale = 0.01f;
    }
    model->mFlags |= 0x40000000;
    model->mScale.x = scale;
    model->mScale.y = scale;
    model->mScale.z = scale;
}

void ShadowLinkBottle::useContent(ShadowLinkBottleContent content)
{
    AnimRequest request;
    AnimTrack* tracks3;
    AnimTrack* tracks4;
    AnimTrack* tracks5;
    EnemyShadowLink* owner;
    AnimTrack* tracks6;
    AnimTrack* tracks7;
    AnimTrack* tracks8;
    AnimTrack* tracks2;
    mBottleModel->setVisible(true);
    mAppleRedModel->setVisible(false);
    mAppleGreenModel->setVisible(false);
    mContent = content;
    mBottleModel->setMeshVisible(true, 1);
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mKeepsPrevMoving = false;
    request.mBlendFrames = 0xA;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mContentAnimator->play(&request);
    mContentAnimator->mTracks->mSpeed = 0.0f;
    AnimTrack* tracks = mContentAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mContentAnimator->update();
    switch (content) {
    case cShadowLinkBottleContent_PotionRed:
        tracks2 = mContentAnimator->mTracks;
        if (tracks2->mFrame != 1.0f) {
            tracks2->mFrame = 1.0f;
            tracks2->mIsFrameSet = true;
        }
        mOwner->addLife(32);
        mOwner->mWeapons.emptyBottle(cShadowLinkItem_PotionRed);
        sShadowLinkMgr->useItem(cShadowLinkItem_PotionRed);
        sSoundMgr->playShadowLinkSE("SE_PL_DRINK", NULL);
        break;
    case cShadowLinkBottleContent_PotionBlue:
        tracks3 = mContentAnimator->mTracks;
        if (tracks3->mFrame != 2.0f) {
            tracks3->mFrame = 2.0f;
            tracks3->mIsFrameSet = true;
        }
        mOwner->addLife(0x50);
        mOwner->mWeapons.emptyBottle(cShadowLinkItem_PotionBlue);
        sShadowLinkMgr->useItem(cShadowLinkItem_PotionBlue);
        sSoundMgr->playShadowLinkSE("SE_PL_DRINK", NULL);
        return;
    case cShadowLinkBottleContent_PotionYellow:
        tracks4 = mContentAnimator->mTracks;
        if (tracks4->mFrame != 3.0f) {
            tracks4->mFrame = 3.0f;
            tracks4->mIsFrameSet = true;
        }
        mOwner->mWeapons.emptyBottle(cShadowLinkItem_PotionYellow);
        sShadowLinkMgr->useItem(cShadowLinkItem_PotionYellow);
        sSoundMgr->playShadowLinkSE("SE_PL_DRINK", NULL);
        return;
    case cShadowLinkBottleContent_PotionPurple:
        tracks5 = mContentAnimator->mTracks;
        if (tracks5->mFrame != 4.0f) {
            tracks5->mFrame = 4.0f;
            tracks5->mIsFrameSet = true;
        }
        mOwner->mWeapons.emptyBottle(cShadowLinkItem_PotionPurple);
        sShadowLinkMgr->useItem(cShadowLinkItem_PotionPurple);
        sSoundMgr->playShadowLinkSE("SE_PL_DRINK", NULL);
        return;
    case cShadowLinkBottleContent_Bee:
        owner = mOwner;
        EnemyBee::spawn(&owner->mPosition, 4, 0, owner->mEntry->mHasBadgeBee);
        mOwner->mWeapons.emptyBottle(cShadowLinkItem_Bee);
        sShadowLinkMgr->useItem(cShadowLinkItem_Bee);
        return;
    case cShadowLinkBottleContent_GoldenBee:
        EnemyBee::spawn(&mOwner->mPosition, 4, 1, 0);
        mOwner->mWeapons.emptyBottle(cShadowLinkItem_GoldenBee);
        sShadowLinkMgr->useItem(cShadowLinkItem_GoldenBee);
        return;
    case cShadowLinkBottleContent_Heart:
        tracks6 = mContentAnimator->mTracks;
        if (tracks6->mFrame != 1.0f) {
            tracks6->mFrame = 1.0f;
            tracks6->mIsFrameSet = true;
        }
        mOwner->addLife(4);
        mOwner->mWeapons.emptyBottle(cShadowLinkItem_Heart);
        sShadowLinkMgr->useItem(cShadowLinkItem_Heart);
        return;
    case cShadowLinkBottleContent_AppleRed:
        mOwner->addLife(4);
        mOwner->mWeapons.emptyBottle(cShadowLinkItem_AppleRed);
        sShadowLinkMgr->useItem(cShadowLinkItem_AppleRed);
        mBottleModel->setVisible(false);
        mAppleRedModel->setVisible(true);
        return;
    case cShadowLinkBottleContent_AppleGreen:
        mOwner->addLife(0xC);
        mOwner->mWeapons.emptyBottle(cShadowLinkItem_AppleGreen);
        sShadowLinkMgr->useItem(cShadowLinkItem_AppleGreen);
        mBottleModel->setVisible(false);
        mAppleGreenModel->setVisible(true);
        sSoundMgr->playShadowLinkSE("SE_PL_EAT_APPLE", NULL);
        return;
    case cShadowLinkBottleContent_Milk:
        tracks7 = mContentAnimator->mTracks;
        if (tracks7->mFrame != 0.0f) {
            tracks7->mFrame = 0.0f;
            tracks7->mIsFrameSet = true;
        }
        mOwner->addLife(0x14);
        mOwner->mWeapons.emptyBottle(cShadowLinkItem_Milk);
        sShadowLinkMgr->useItem(cShadowLinkItem_Milk);
        sSoundMgr->playShadowLinkSE("SE_PL_DRINK", NULL);
        return;
    case cShadowLinkBottleContent_MilkMatured:
        tracks8 = mContentAnimator->mTracks;
        if (tracks8->mFrame != 0.0f) {
            tracks8->mFrame = 0.0f;
            tracks8->mIsFrameSet = true;
        }
        mOwner->addLife(0x14);
        mOwner->mWeapons.emptyBottle(cShadowLinkItem_MilkMatured);
        sShadowLinkMgr->useItem(cShadowLinkItem_MilkMatured);
        sSoundMgr->playShadowLinkSE("SE_PL_DRINK", NULL);
        return;
    case cShadowLinkBottleContent_Empty: case cShadowLinkBottleContent_Fairy: case cShadowLinkBottleContent_Message: default:
        break;
    }
}

void ShadowLinkBottle::enterWait()
{

}

void ShadowLinkBottle::exitAttack(s32 next)
{

}

void ShadowLinkBottle::enterAttack()
{

}

void ShadowLinkBottle::updateModel()
{
    if (!mAppleRedModel->mIsVisible && !mAppleGreenModel->mIsVisible) copyVisibility(mBottleModel);
    copyColors(mBottleModel);
    ActorModel* appleRedModel = mAppleRedModel;
    if (!appleRedModel->mIsVisible) {
        appleRedModel = mAppleGreenModel;
        if (!appleRedModel->mIsVisible) goto L1A;
    }
    updateAppleScale(appleRedModel);
L1A:;
    mContentAnimator->update();
    mContentAnimator->apply(mBottleModel, 0);
    updateMatrices();
}

void ShadowLinkBottle::updateMatrices()
{
    ActorModel* bottleModel = mBottleModel;
    bottleModel->mFlags |= 0x40000000;
    EnemyShadowLink* owner = mOwner;
    s32 leftHandJoint = owner->mLinkModel.mLeftHandJoint;
    copyMatrix(&bottleModel->mMatrix, &owner->mLinkModel.mModel->mSkeletonState->mMatrices[leftHandJoint]);
    mBottleModel->updateMatrix();
    ActorModel* appleRedModel = mAppleRedModel;
    if (appleRedModel->mIsVisible) {
        appleRedModel->mFlags |= 0x40000000;
        EnemyShadowLink* owner2 = mOwner;
        s32 leftHandJoint2 = owner2->mLinkModel.mLeftHandJoint;
        copyMatrix(&appleRedModel->mMatrix, &owner2->mLinkModel.mModel->mSkeletonState->mMatrices[leftHandJoint2]);
        mAppleRedModel->updateMatrix();
    }
    ActorModel* appleGreenModel = mAppleGreenModel;
    if (!appleGreenModel->mIsVisible) return;
    appleGreenModel->mFlags |= 0x40000000;
    EnemyShadowLink* owner3 = mOwner;
    s32 leftHandJoint3 = owner3->mLinkModel.mLeftHandJoint;
    copyMatrix(&appleGreenModel->mMatrix, &owner3->mLinkModel.mModel->mSkeletonState->mMatrices[leftHandJoint3]);
    mAppleGreenModel->updateMatrix();
}

void ShadowLinkBottle::setModelVisible(bool isVisible)
{
    mBottleModel->setVisible(isVisible);
}

void ShadowLinkBottle::update()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void ShadowLinkBottle::onTakeOut()
{
    mStateMachine.change(cState_Wait);
}

void ShadowLinkBottle::use(s16 action)
{
    ShadowLinkBottle* self = this;
    s32 content;
    ShadowLinkBottle* shadowLinkBottle = self;
    if (action == 0x12) {
        shadowLinkBottle->mOwner->startInvincible();
        content = 0;
        self = shadowLinkBottle;
    } else {
        if (action == 0x13) {
            EnemyShadowLink* owner = shadowLinkBottle->mOwner;
            s32 power = owner->mWeapons.mSword.getPower();
            sEnemyMgr->usePotion(owner, power);
            sSoundMgr->playShadowLinkSE("SE_PL_MEDICINE_PURPRE_EXPLOSION", NULL);
            if (!shadowLinkBottle->mOwner->mEntry->mIsPractice) goto L2D;
            shadowLinkBottle->mOwner->playSE(sead::SafeString("SE_CrossOldMan_V_MEDICINE_PURPRE"), NULL);
            goto L2D;
        }
        content = 0;
    }
    self->useContent((ShadowLinkBottleContent)content);
L2D:;
    shadowLinkBottle->mBottleModel->setMeshVisible(false, 1);
}

void ShadowLinkBottle::executeWait()
{

}

ShadowLinkBottle::ShadowLinkBottle(EnemyShadowLink* owner)
    : ShadowLinkWeapon(owner)
{
    mStateMachine.mOwner = NULL;
    mBottleModel = NULL;
    mAppleRedModel = NULL;
    mAppleGreenModel = NULL;
    mContentAnimator = NULL;
    mContent = cShadowLinkBottleContent_PotionRed;
    mAppleScale.reset(1.0f);
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkBottle::enterWait, &ShadowLinkBottle::executeWait, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkBottle::enterAttack, &ShadowLinkBottle::executeAttack, &ShadowLinkBottle::exitAttack);
    mStateMachine.change(cState_Wait);
}

void ShadowLinkWeapons::emptyBottle(ShadowLinkItem item)
{
    if (mItemX == item) {
        mItemX = cShadowLinkItem_EmptyBottle;
    } else if (mItemY == item) {
        mItemY = cShadowLinkItem_EmptyBottle;
    }
}

s32 ShadowLinkSword::getPower()
{
    u8 swordIndex = mSwordIndex;
    return swordIndex == 3 ? 2 : (swordIndex == 4 ? 4 : (swordIndex == 5 ? 6 : (swordIndex != 6 ? mCollider.mAttr.mDamage : 8)));
}
