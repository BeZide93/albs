#include "Actor/Boss/GuardContact.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorCallbacks3.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/EnemyDeguRock.hpp"
#include "Actor/Boss/EnemyDeguRockJointCallback.hpp"
#include "Actor/Boss/EnemyDeguRockStates2.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/PrintOutput.hpp"
#include "Actor/Enemy/AttackCollider.hpp"
#include "Actor/Enemy/CastLine.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDamage.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/JointCallback.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPot.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/Collider.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCapsule.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitChecker.hpp"
#include "Collision/HitKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/ShadowVolume.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/FallbackFont.hpp"
#include "Library/ThreadStart.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays15.hpp"
#include "System/StaticArrays5.hpp"
#include "System/StaticInitializersTickSpan.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

extern s32 data_0069512C;
extern s32 data_00695130;
extern s32 data_00695134;
extern s32 data_00695138;
extern u8 data_0069516C[];
extern u8 data_006F4DB8[];
extern u8 data_006F4DC4[];
extern u8 data_006F8108[];
extern u8 data_006F8118[];
extern s32 data_0070A5A0;
extern s32 data_0070A790;
extern s32 data_0070A794;
extern s32 sEnemyDeguRockFrontSideAngles[2];
extern s32 sEnemyDeguRockNeckSideAngles[2];
extern sead::Vector3f* data_00736940;
extern sead::Vector3f* data_00736944;
extern sead::Vector3f* data_00736948;
extern u8 data_0073694C[];
extern u8 data_0073697C[];

void EnemyDeguRock::init()
{
    EnemyBase::init();
}

void EnemyDeguRock::executeToDive()
{
    sead::Vector3f cameraTarget;
    cameraTarget = mPosition;
    cameraTarget.y = mCameraAt.y;
    s32 isCameraThere = chaseRate(&mCameraAt, cameraTarget, 0.32f, 0.1f, 0.28f);
    mShakenCameraAt = mCameraAt;
    if ((s32)mStateMachine.mTimer > 0x46 && (isAnimEnd() & isCameraThere) != 0) mStateMachine.change(cState_DiveToCenter);
    mEvent.update();
}

void EnemyDeguRock::postCalc(s32 result)
{
    addCameraFocus();
    EnemyBase::postCalc(result);
}

void EnemyDeguRock::exitDie(s32 next)
{

}

void EnemyDeguRock::enterDie()
{
    f32 x;
    playAnim(0x1F, 0xA, 0);
    mEndAnimator->mTracks->mSpeed = 1.0f;
    mEnemyFlags &= ~0x84;
    mParts.enableAttacks(0);
    mEnemyFlags &= ~8;
    mParts.enableBodies(0);
    sead::Vector3f* at = sCameraMgr->getAt();
    f32 x5 = at->x;
    f32 y = at->y;
    mCameraStartAt.z = at->z;
    mCameraStartAt.x = x5;
    mCameraStartAt.y = y;
    mCameraAt = mCameraStartAt;
    mEvent.mCameraMode = cBossCameraMode_Fixed;
    mEvent.startDie();
}

void EnemyDeguRock::doNothing(s32 a1)
{

}

void EnemyDeguRock::createShadows()
{
    s32 modelArg[15];
    Shadow** shadows[8];
    f32 x;
    ModelData* modelData = sShadowMgr->getModel(7, mProfile->mModelResources[1]);
    s32 v = 1;
    new (((ModelCreateArg*)modelArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)modelArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelArg)->mModelData = modelData;
    ((ModelCreateArg*)modelArg)->mSharesMaterials = v;
    ((ModelCreateArg*)modelArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelArg)->mSource = NULL;
    ((ModelCreateArg*)modelArg)->mFlags = 0;
    ((ModelCreateArg*)modelArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelArg)->unk2C = 0;
    ((ModelCreateArg*)modelArg)->unk28 = 0;
    ((ModelCreateArg*)modelArg)->unk1D = v;
    ((ModelCreateArg*)modelArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelArg)->mModelKind = v;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)modelArg));
    mShadowModel = actorModel;
    actorModel->mTiltBackRate = 0.0f;
    mShadowModel->mTiltFrontRate = 0.0f;
    mShadow->mVolume->setModel(mShadowModel);
    mShadowHeap.create(false);
    sead::Heap* heap = mShadowHeap.mHeap;
    if (heap) v = (s32)sHeapMgr->setCurrentHeap(heap);
    shadows[5] = &mNeckShadows[5];
    shadows[6] = &mFaceShadow;
    shadows[0] = &mNeckShadows[0];
    shadows[1] = &mNeckShadows[1];
    shadows[2] = &mNeckShadows[2];
    shadows[3] = &mNeckShadows[3];
    shadows[4] = &mNeckShadows[4];
    for (s32 i = 0; (u32)i < 7; i++) {
        s32 shadow_ = (s32)shadows[i];
        Shadow* newShadow = new Shadow(this, 0);
        field<s32>(shadow_, 0x0) = (s32)newShadow;
        f32 y = sEnemyDeguRockNeckShadowScale.y;
        f32 z = sEnemyDeguRockNeckShadowScale.z;
        field<f32>(newShadow, 0x10) = sEnemyDeguRockNeckShadowScale.x;
        field<f32>(newShadow, 0x14) = y;
        field<f32>(newShadow, 0x18) = z;
        (newShadow)->updateScale2();
        s32 shadowOffset = field<s32>(shadow_, 0x0) + 4;
        field<f32>(shadowOffset, 0x0) = 0.0f;
        field<f32>(shadowOffset, 0x4) = 0.0f;
        field<f32>(shadowOffset, 0x8) = 0.0f;
        mParts.addShadow((Shadow*)field<s32>(shadow_, 0x0));
    }
    sead::Heap* prevHeap = (sead::Heap*)v;
    if (v != 1) sHeapMgr->setCurrentHeap(prevHeap);
    updateShadows();
}

void EnemyDeguRock::updateShadows()
{
    s32 bc0[37];
    f32 x;
    field<s32>(bc0, 0x2C) = (s32)&mFaceShadow;
    bool isUpper = mIsUpper;
    field<s32>(bc0, 0x70) = (s32)&mNeckShadows[1];
    ActorModel* shadowModel = mShadowModel;
    if (!isUpper) {
        if (shadowModel) shadowModel->setVisible(false);
        Shadow* neckShadows = mNeckShadows[0];
        if (neckShadows) neckShadows->setVisible(false);
        Shadow* neckShadows2 = mNeckShadows[1];
        if (neckShadows2) neckShadows2->setVisible(false);
        Shadow* neckShadows3 = mNeckShadows[2];
        if (neckShadows3) neckShadows3->setVisible(false);
        Shadow* neckShadows4 = mNeckShadows[3];
        if (neckShadows4) neckShadows4->setVisible(false);
        Shadow* neckShadows5 = mNeckShadows[4];
        if (neckShadows5) neckShadows5->setVisible(false);
        Shadow* neckShadows6 = mNeckShadows[5];
        if (neckShadows6) neckShadows6->setVisible(false);
        Shadow* faceShadow = mFaceShadow;
        if (faceShadow) faceShadow->setVisible(false);
    } else {
        shadowModel->setVisible(true);
        ShadowVolume* volume = mShadow->mVolume;
        copy<3>((void*)((s32)bc0 + 0x1C), &volume->mPosition);
        nn::math::MTX34Copy((sead::Matrix34f*)((s32)bc0 + 0x30), mModel->mSkeletonState->mMatrices);
        f32 modelY = field<f32>(bc0, 0x4C);
        field<f32>(bc0, 0x20) = modelY + -0.95f;
        ActorModel* shadowModel2 = mShadowModel;
        shadowModel2->mFlags |= 0x40000000;
        makeMatrix(&shadowModel2->mMatrix, &volume->mRotation, (sead::Vector3f*)((s32)bc0 + 0x1C));
        ActorModel* shadowModel3 = mShadowModel;
        f32 x10 = sEnemyDeguRockShadowScale.x;
        f32 y = sEnemyDeguRockShadowScale.y;
        f32 z = sEnemyDeguRockShadowScale.z;
        shadowModel3->mFlags |= 0x40000000;
        shadowModel3->mScale.x = x10;
        shadowModel3->mScale.y = y;
        shadowModel3->mScale.z = z;
        mShadowModel->updateMatrix();
        makeVector((sead::Vector3f*)bc0, mAngle, 0.7f);
        f32 shadowY = modelY + -1.0f;
        field<f32>(bc0, 0x4) = 0.0f;
        field<f32>(bc0, 0x20) = shadowY;
        if (mNeckShadows[0]) {
            s32 neckJoints = mJointCallback.mNeckJoints[0];
            sead::Matrix34f* matrix34f = &mModel->mSkeletonState->mMatrices[neckJoints];
            field<s32>(bc0, 0xC) = bits(matrix34f->m[0][3]);
            field<s32>(bc0, 0x10) = bits(matrix34f->m[1][3]);
            field<s32>(bc0, 0x14) = bits(matrix34f->m[2][3]);
            field<f32>(bc0, 0x10) = shadowY;
            Shadow* neckShadows7 = mNeckShadows[0];
            f32 y2 = sEnemyDeguRockNeckShadowScale.y;
            f32 z2 = sEnemyDeguRockNeckShadowScale.z;
            neckShadows7->mScale.x = sEnemyDeguRockNeckShadowScale.x;
            neckShadows7->mScale.y = y2;
            neckShadows7->mScale.z = z2;
            neckShadows7->updateScale2();
            ((sead::Vector3f*)((s32)bc0 + 0x84))->setAdd(*(sead::Vector3f*)((s32)bc0 + 0xC), *(sead::Vector3f*)bc0);
            copy<3>((void*)((s32)bc0 + 0x78), (void*)((s32)bc0 + 0x84));
            mNeckShadows[0]->setPosition((sead::Vector3f*)((s32)bc0 + 0x78));
            mNeckShadows[0]->setVisible(true);
        }
        if (mNeckShadows[1]) {
            s32 neckJoints2 = mJointCallback.mNeckJoints[1];
            sead::Matrix34f* matrix34f2 = &mModel->mSkeletonState->mMatrices[neckJoints2];
            field<s32>(bc0, 0xC) = bits(matrix34f2->m[0][3]);
            field<s32>(bc0, 0x10) = bits(matrix34f2->m[1][3]);
            field<s32>(bc0, 0x14) = bits(matrix34f2->m[2][3]);
            field<s32>(bc0, 0x10) = field<s32>(bc0, 0x20);
            Shadow* neckShadows8 = mNeckShadows[1];
            f32 y3 = sEnemyDeguRockNeckShadowScale.y;
            f32 z3 = sEnemyDeguRockNeckShadowScale.z;
            neckShadows8->mScale.x = sEnemyDeguRockNeckShadowScale.x;
            neckShadows8->mScale.y = y3;
            neckShadows8->mScale.z = z3;
            neckShadows8->updateScale2();
            ((sead::Vector3f*)((s32)bc0 + 128))->setAdd(*(sead::Vector3f*)((s32)bc0 + 0xC), *(sead::Vector3f*)bc0);
            copy<3>((void*)((s32)bc0 + 0x74), (void*)((s32)bc0 + 128));
            ((Shadow*)field<s32>(field<s32>(bc0, 0x70), 0x0))->setPosition((sead::Vector3f*)((s32)bc0 + 0x74));
            ((Shadow*)field<s32>(field<s32>(bc0, 0x70), 0x0))->setVisible(true);
        }
        if (mNeckShadows[2]) {
            s32 neckJoints3 = mJointCallback.mNeckJoints[2];
            sead::Matrix34f* matrix34f3 = &mModel->mSkeletonState->mMatrices[neckJoints3];
            field<s32>(bc0, 0xC) = bits(matrix34f3->m[0][3]);
            field<s32>(bc0, 0x10) = bits(matrix34f3->m[1][3]);
            field<s32>(bc0, 0x14) = bits(matrix34f3->m[2][3]);
            field<s32>(bc0, 0x10) = field<s32>(bc0, 0x20);
            Shadow* neckShadows9 = mNeckShadows[2];
            neckShadows9->mScale = *&sEnemyDeguRockNeckShadowScale;
            neckShadows9->updateScale2();
            ((sead::Vector3f*)((s32)bc0 + 0x7C))->setAdd(*(sead::Vector3f*)((s32)bc0 + 0xC), *(sead::Vector3f*)bc0);
            copy<3>((void*)((s32)bc0 + 0x70), (void*)((s32)bc0 + 0x7C));
            mNeckShadows[2]->setPosition((sead::Vector3f*)((s32)bc0 + 0x70));
            mNeckShadows[2]->setVisible(true);
        }
        if (mNeckShadows[3]) {
            s32 neckJoints4 = mJointCallback.mNeckJoints[3];
            sead::Matrix34f* matrix34f4 = &mModel->mSkeletonState->mMatrices[neckJoints4];
            field<s32>(bc0, 0xC) = bits(matrix34f4->m[0][3]);
            field<s32>(bc0, 0x10) = bits(matrix34f4->m[1][3]);
            field<s32>(bc0, 0x14) = bits(matrix34f4->m[2][3]);
            field<s32>(bc0, 0x10) = field<s32>(bc0, 0x20);
            Shadow* neckShadows10 = mNeckShadows[3];
            neckShadows10->mScale = *&sEnemyDeguRockNeckShadowScale;
            neckShadows10->updateScale2();
            ((sead::Vector3f*)((s32)bc0 + 0x78))->setAdd(*(sead::Vector3f*)((s32)bc0 + 0xC), *(sead::Vector3f*)bc0);
            copy<3>((void*)((s32)bc0 + 0x6C), (void*)((s32)bc0 + 0x78));
            mNeckShadows[3]->setPosition((sead::Vector3f*)((s32)bc0 + 0x6C));
            mNeckShadows[3]->setVisible(true);
        }
        if (mNeckShadows[4]) {
            s32 neckJoints5 = mJointCallback.mNeckJoints[4];
            sead::Matrix34f* matrix34f5 = &mModel->mSkeletonState->mMatrices[neckJoints5];
            field<s32>(bc0, 0xC) = bits(matrix34f5->m[0][3]);
            field<s32>(bc0, 0x10) = bits(matrix34f5->m[1][3]);
            field<s32>(bc0, 0x14) = bits(matrix34f5->m[2][3]);
            field<s32>(bc0, 0x10) = field<s32>(bc0, 0x20);
            Shadow* neckShadows11 = mNeckShadows[4];
            neckShadows11->mScale = *&sEnemyDeguRockNeckShadowScale;
            neckShadows11->updateScale2();
            ((sead::Vector3f*)((s32)bc0 + 0x74))->setAdd(*(sead::Vector3f*)((s32)bc0 + 0xC), *(sead::Vector3f*)bc0);
            copy<3>((void*)((s32)bc0 + 0x68), (void*)((s32)bc0 + 0x74));
            mNeckShadows[4]->setPosition((sead::Vector3f*)((s32)bc0 + 0x68));
            mNeckShadows[4]->setVisible(true);
        }
        if (mNeckShadows[5]) {
            s32 neckJoints6 = mJointCallback.mNeckJoints[5];
            sead::Matrix34f* matrix34f6 = &mModel->mSkeletonState->mMatrices[neckJoints6];
            field<s32>(bc0, 0xC) = bits(matrix34f6->m[0][3]);
            field<s32>(bc0, 0x10) = bits(matrix34f6->m[1][3]);
            field<s32>(bc0, 0x14) = bits(matrix34f6->m[2][3]);
            field<s32>(bc0, 0x10) = field<s32>(bc0, 0x20);
            Shadow* neckShadows12 = mNeckShadows[5];
            neckShadows12->mScale = *&sEnemyDeguRockNeckShadowScale;
            neckShadows12->updateScale2();
            ((sead::Vector3f*)((s32)bc0 + 0x70))->setAdd(*(sead::Vector3f*)((s32)bc0 + 0xC), *(sead::Vector3f*)bc0);
            copy<3>((void*)((s32)bc0 + 0x64), (void*)((s32)bc0 + 0x70));
            mNeckShadows[5]->setPosition((sead::Vector3f*)((s32)bc0 + 0x64));
            mNeckShadows[5]->setVisible(true);
        }
        if (mFaceShadow) {
            s32 faceJoint = mJointCallback.mFaceJoint;
            sead::Matrix34f* faceMatrix = &mModel->mSkeletonState->mMatrices[faceJoint];
            field<s32>(bc0, 0xC) = bits(faceMatrix->m[0][3]);
            field<s32>(bc0, 0x10) = bits(faceMatrix->m[1][3]);
            field<s32>(bc0, 0x14) = bits(faceMatrix->m[2][3]);
            field<s32>(bc0, 0x10) = field<s32>(bc0, 0x20);
            Shadow* faceShadow2 = mFaceShadow;
            faceShadow2->mScale = *&sEnemyDeguRockNeckShadowScale;
            faceShadow2->updateScale2();
            ((sead::Vector3f*)((s32)bc0 + 0x6C))->setAdd(*(sead::Vector3f*)((s32)bc0 + 0xC), *(sead::Vector3f*)bc0);
            copy<3>((void*)((s32)bc0 + 0x60), (void*)((s32)bc0 + 0x6C));
            ((Shadow*)field<s32>(field<s32>(bc0, 0x2C), 0x0))->setPosition((sead::Vector3f*)((s32)bc0 + 0x60));
            ((Shadow*)field<s32>(field<s32>(bc0, 0x2C), 0x0))->setVisible(true);
        }
    }
}

void EnemyDeguRock::exitFaint(s32 next)
{
    enableAttack();
    mJointCallback.mHeadYaw = 0;
    xlink::EventELink* event = mStunEffect.mEvent;
    if (event && event->mId == mStunEffect.mId) {
        s32 flags = event->mFlags;
        if ((flags & 4) == 0 && (flags & 64) == 0) {
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (!emitterSet || event->mEffect.mCreateId != emitterSet->mCreateId || emitterSet->mEmitterNum <= 0) return;
        }
        nw::eft::EmitterSet* emitterSet2 = event->mEffect.mEmitterSet;
        if (emitterSet2 && event->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) emitterSet2->mIsFading = 1;
        event->mFlags = event->mFlags & ~4 | 8;
    }
}

void EnemyDeguRock::enterFaint()
{
    s32 effect[3];
    mTargetWaveSize = 0;
    mTargetNeckStretch = 0.0f;
    mFaintTimer.mDuration = 0xB4;
    mFaintTimer.mRate = 0.0055555557f;
    mFaintTimer.mTime = 0;
    disableAttack();
    playSE(sead::SafeString("SE_EN_DAMAGE_FAINT"), NULL);
    if (!mEventPlayer.mEffects) {
        mStunEffect.mEvent = NULL;
        mStunEffect.mId = 0;
    } else {
        xlink::EventELink* event = mStunEffect.mEvent;
        if (event && event->mId == mStunEffect.mId) event->fade();
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)effect), mEventPlayer.mEffects, "ReactStun");
        mStunEffect = (*(xlink::HandleELink*)effect);
    }
    playAnim(0x1B, 6, 0);
}

void EnemyDeguRock::executeLowerWait()
{
    f32 width = mDefaultBodySize.x * 0.75f;
    f32 height = mDefaultBodySize.y;
    mBodySize.z = mDefaultBodySize.z * 0.75f;
    mBodySize.x = width;
    mBodySize.y = height;
    f32 offsetY = mModelOffset.y;
    mModelOffset.y = offsetY + (-2.5f - offsetY) * 0.03f;
    u32 time = mLowerWaitTimer.mTime;
    if (time >= mLowerWaitTimer.mDuration) {
        startMoveToTarget();
        return;
    }
    mLowerWaitTimer.mTime = (s32)time + 1;
    mPosition.y = 0.0f;
}

// In the lava it takes no hits while it spouts; every second hit makes it spout.
f32 EnemyDeguRock::getDamageRate(HitInfo* hit)
{
    if (!mIsUpper) {
        HitKind kind = hit->mKind;
        if (kind == cHitKind_Bomber || kind == (HitKind)18 || mFireTimer.mDuration > mFireTimer.mTime || (u8)mStateMachine.mState == cState_LowerMoveToTarget || mHitBody != 0 || mNoDamageTimer.mDuration > mNoDamageTimer.mTime) return 0.0f;
        s32 hitNum = mLowerHitNum + 1;
        mLowerHitNum = hitNum;
        if (hitNum != 0 && (hitNum & 1) == 0) {
            mFireTimer.mDuration = 0x258;
            mFireTimer.mRate = 0.0016666667f;
            mFireTimer.mTime = 0;
            return 1.0f;
        }
    } else if (mHitBody == 0) {
        if (hit->mKind == cHitKind_Ice) return 0.0f;
    } else {
        switch (mStateMachine.mState - 16) {
        case 0: case 1: case 4: case 7: case 8: case 9: case 10: case 13: case 16: case 17: case 18: case 19: case 23: case 24: case 25: case 26:
            if ((u8)mStateMachine.mState == cState_TurnStep && !mTurnsInPlace) return 0.0f;
            mHeadHitNum++;
            break;
        case 2: case 3: case 5: case 6: case 11: case 12: case 14: case 15: case 20: case 21: case 22: default:
            return 0.0f;
        }
    }
    return 1.0f;
}

void EnemyDeguRock::updateHeadSwing()
{
    s32 targetSwingAngle = mTargetSwingAngle;
    s32 swingAngle = mJointCallback.mSwingAngle;
    if (targetSwingAngle != 0 || swingAngle != 0) swingAngle = 1;
    mJointCallback.mIsSwinging = swingAngle;
    if (chaseRate(&mJointCallback.mSwingAngle, targetSwingAngle, sEnemyDeguRockSwingMinSpeed, sEnemyDeguRockSwingMaxSpeed, 0.4f)) {
        f32 nextSwing = (f32)mTargetSwingAngle * -0.5f;
        s32 nextSwingAngle = toInt(nextSwing);
        if ((f32)nextSwingAngle != nextSwing && !(0.0f <= nextSwing)) nextSwingAngle--;
        mTargetSwingAngle = nextSwingAngle;
        if (nextSwingAngle < sEnemyDeguRockSwingEndAngle) mTargetSwingAngle = 0;
    }
    if (mJointCallback.mIsIceKnockBack) return;
    approach(&mJointCallback.mWaveSize, mTargetWaveSize, 0.3f);
    approach(&mJointCallback.mWavePhase, mTargetWavePhase, 0.7f);
}

void EnemyDeguRock::addCameraFocus()
{
    sead::Vector3f sum4;
    sead::Vector3f sum3;
    sead::Vector3f sum2;
    sead::Vector3f offset;
    sead::Vector3f direction;
    sead::Vector3f bossPoint;
    sead::Vector3f focus;
    sead::Vector3f sum;
    f32 x;
    CameraMgr* sCameraMgr2 = sCameraMgr;
    if (sCameraMgr2) {
        MainCamera* camera = sCameraMgr2->mCamera;
        if (camera) {
            sum.setSub(*Actor::getPlayerPosition(), mPosition);
            f32 z = sum.z;
            direction.x = sum.x;
            direction.z = z;
            direction.y = 0.0f;
            direction.normalize();
            sum2.setMul(direction, 0.0f);
            offset = sum2;
            sum3.setAdd(mPosition, offset);
            bossPoint = sum3;
            sum4.setAdd(*Actor::getPlayerPosition(), bossPoint);
            f32 focusX = sum4.x * 0.5f;
            f32 focusZ = sum4.z * 0.5f;
            focus.y = sum4.y;
            focus.x = focusX;
            focus.z = focusZ;
            camera->addFocusInDistance(&focus, 0xC8, 15.0f);
        }
    }
}

void EnemyDeguRock::onReactionEnd(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (reaction == cRT_None) return;
    if (mIsUpper || reaction != cRT_Comeback) return;
    setMaterialAnimFrame(0.0f);
    setMaterialAnimSpeed(0.0f);
}

void EnemyDeguRock::onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage)
{
    if (reaction == cRT_None) return;
    if (!mIsUpper && reaction == cRT_IceKnockBack) {
        setMaterialAnimFrame(1.0f);
        setMaterialAnimSpeed(0.0f);
        if (getAnim() != 0xC) {
            AnimRequest request(0xC, 6, false);
            mAnim->play(&request);
        }
        EnemyReaction* reaction2 = mReaction;
        reaction2->mFlags &= ~1;
    }
}

// Swims after the player while it spouts lava, otherwise to another point of its rail that is at least 5 away and not behind it.
void EnemyDeguRock::startMoveToTarget()
{
    sead::Vector3f toPoint;
    s32 angleDiff;
    sead::Vector3f offset;
    f32 x;
    if (mFireTimer.mDuration > mFireTimer.mTime) {
        mTargetPoint = 0xFF;
        mStateMachine.change(cState_LowerMoveToTarget);
        return;
    }
    s32 targetPointNum = mTargetPointNum;
    s32 candidates = 0;
    s32 candidateNum = candidates;
    s32 index = candidates;
    if (targetPointNum != 0) {
        do {
            offset.setSub(mTargetPoints[index], mPosition);
            toPoint = offset;
            s32 pointAngle = angleOf(toPoint);
            if (mTargetPoint != index) {
                angleDiff = pointAngle - mAngle;
                if (0x78E38E38 > (u32)absAngle(&angleDiff)) {
                    f32 x8 = toPoint.x;
                    f32 z = toPoint.z;
                    if (__builtin_sqrtf(x8 * x8 + z * z) >= 5.0f) {
                        candidates |= lsl(1, index);
                        candidateNum++;
                    }
                }
            }
            index++;
        } while ((u32)targetPointNum > (u32)index);
        if (candidateNum != 0) {
            u32 choice = getRandom()->getU32(candidateNum);
            s32 candidate = 0;
            s32 pointIndex = candidate;
            if (targetPointNum == 0) goto L5A;
            for (;;) {
                if ((lsr(candidates, pointIndex) & 1) != 0) {
                    if ((s32)choice == candidate) break;
                    candidate++;
                }
                pointIndex++;
                if ((u32)pointIndex >= (u32)targetPointNum) goto L5A;
            }
            mTargetPoint = pointIndex;
            goto L5A;
        }
    }
    mTargetPoint = 0;
L5A:;
    mStateMachine.change(cState_LowerNoFireMoveToTarget);
}

void EnemyDeguRock::exitPrepareCarapaceAttack(s32 next)
{
    mModelOffset.x = 0.0f;
    mModelOffset.y = 0.0f;
    mModelOffset.z = 0.0f;
}

void EnemyDeguRock::enterPrepareCarapaceAttack()
{
    mSpinStartTimer.mDuration = 0x5A;
    mSpinStartTimer.mRate = 0.011111111f;
    mSpinStartTimer.mTime = 0;
    mTargetNeckStretch = 0.0f;
    mSpinRate = 0.8f;
    playAnim(16, 6, 0);
}

void EnemyDeguRock::updateLavaAnims()
{
    Animator* lavaFlowAnimator = mLavaFlowAnimator;
    if (lavaFlowAnimator) {
        lavaFlowAnimator->update();
        mLavaFlowAnimator->apply(mModel, 0);
    }
    Animator* lavaMaterialAnimator = mLavaMaterialAnimator;
    if (!lavaMaterialAnimator) return;
    lavaMaterialAnimator->update();
    mLavaMaterialAnimator->apply(mModel, 0);
}

void EnemyDeguRock::exitLowerNoFireMoveToTarget(s32 next)
{
    mEruptionAttack->disable();
    xlink::EventELink* event = mEruptionEffect.mEvent;
    if (event && event->mId == mEruptionEffect.mId) {
        nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
        if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
        event->mFlags = event->mFlags & ~4 | 8;
    }
    mIsFireOut = false;
}

// On the upper floor cRT_DalianFaint makes it faint; other hits on the head shake it or start an attack.
EnemyReactionKind EnemyDeguRock::selectReaction(EnemyReactionKind reaction, EnemyDamage* damage)
{
    sead::Vector3f vector2;
    sead::Vector3f toPlayer2;
    sead::Vector3f vector;
    sead::Vector3f toPlayer;
    s32 damage2;
    if (reaction != cRT_None) {
        if (reaction != cRT_AttackBack) {
            bool isUpper = mIsUpper;
            if (!isUpper) {
                if (reaction == cRT_DalianFaint || reaction == cRT_DrinkPurple) return cRT_None;
            } else {
                if (reaction == cRT_DalianFaint) {
                    mStateMachine.change(cState_PrepareFaint);
                    return cRT_None;
                }
                if (reaction == cRT_DrinkPurple) {
                    if (mNeckStretch == 0.0f && mTargetNeckStretch == 0.0f) {
                        toPlayer.setSub(*Actor::getPlayerPosition(), mJointCallback.mFacePosition);
                        vector = toPlayer;
                        s32 playerAngle = angleOf(vector);
                        mTargetSwingAngle = playerAngle - mAngle >= (s32)(s32)0xF8E38E39 ? -sEnemyDeguRockSwingAngle : sEnemyDeguRockSwingAngle;
                        mJointCallback.mIsSwinging = true;
                    }
                    damage2 = 0xF;
                    return (EnemyReactionKind)damage2;
                }
            }
            s8 kind = damage->mKind;
            if (kind != 2) {
                if ((u8)reaction != 0x1E && (u32)((u8)reaction - 0xE) > 3) {
                    if (damage->mDamage != 0) goto L5E;
                    setInvincible(kind, (s8)damage->mElement);
                    startInvalidEffect(mHit);
                    return cRT_None;
                }
                PlayerMgr* sPlayerMgr2 = sPlayerMgr;
                if (kind == 5) {
                    sPlayerMgr2->startSwordRecoil(&damage->mPosition, false, 0.4f);
                } else if (kind == 0xE) {
                    sPlayerMgr2->startNetRecoil(&damage->mPosition, 0.4f);
                } else if (kind == 8) {
                    mHammerInvincible.mDuration = 0x32;
                    mHammerInvincible.mRate = 0.02f;
                    mHammerInvincible.mTime = 0;
                    sPlayerMgr2->startHammerRecoil(&damage->mPosition, 0.4f);
                }
                if (damage->mDamage == 0) {
                    setInvincible(damage->mKind, (s8)damage->mElement);
                    return cRT_None;
                }
                s8 state = mStateMachine.mState;
                if (state == 16 || state == 0x11) {
                    if (!mIsHotBlastDue) {
                        if ((u32)mHeadHitNum < 3) {
                            bool attacks = checkChance(0x2A);
                            if (!attacks) goto LDF;
                            bool isSpin = checkChance(0x14);
                            if (isSpin) goto LD4;
                        } else {
                            bool isSpin2 = checkChance(0x1E);
                            if (isSpin2) goto LD4;
                        }
                        mAttacksAfterBackStep = true;
                        mStateMachine.change(cState_PrepareBackStep);
                        goto LDE;
                    LD4:;
                        mStateMachine.change(cState_PrepareCarapaceAttack);
                    LDE:;
                        mHeadHitNum = 0;
                    } else {
                        mStateMachine.change(cState_PrepareHotBlast);
                    }
                } else if (state == 0x28 || state == 0x29) {
                    mStateMachine.change(cState_FaintAfter);
                }
            LDF:;
                showHit(mHit, 0xC, 1, 1);
                setInvincible(damage->mKind, (s8)damage->mElement);
                if (mNeckStretch != 0.0f || mTargetNeckStretch != 0.0f) return cRT_None;
                toPlayer2.setSub(*Actor::getPlayerPosition(), mJointCallback.mFacePosition);
                vector2 = toPlayer2;
                s32 playerAngle2 = angleOf(vector2);
                mTargetSwingAngle = playerAngle2 - mAngle >= (s32)(s32)0xF8E38E39 ? -sEnemyDeguRockSwingAngle : sEnemyDeguRockSwingAngle;
                mJointCallback.mIsSwinging = true;
                return cRT_None;
            }
            if ((isUpper && mHitBody == 0) || mNoDamageTimer.mDuration > mNoDamageTimer.mTime) return cRT_None;
            damage2 = damage->mDamage;
            if (!isUpper) {
                if (damage2 == 0) {
                    mNoDamageTimer.mDuration = 0x1E;
                    mNoDamageTimer.mRate = 0.033333335f;
                    mNoDamageTimer.mTime = 0;
                    return cRT_None;
                }
                AnimRequest animRequest(0, 0xA, false);
                mLavaMaterialAnimator->play(&animRequest);
                mLavaMaterialAnimator->mTracks->mSpeed = 1.0f;
                mNoDamageTimer.mDuration = 0x1E;
                mNoDamageTimer.mRate = 0.033333335f;
                mNoDamageTimer.mTime = 0;
                goto L5F;
            }
            if (damage2 != 0) goto L5E;
            return (EnemyReactionKind)damage2;
        }
        return cRT_None;
    }
L5E:;
L5F:;
    mStatus |= 128;
    return reaction;
}

// Hot blast if the player is near, otherwise the spinning attack in its shell.
void EnemyDeguRock::startCounterattack()
{
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 dx = mPosition.x - playerPosition->x;
    f32 dz = mPosition.z - playerPosition->z;
    if (__builtin_sqrtf(dx * dx + dz * dz) < 5.5f) {
        mStateMachine.change(cState_PrepareHotBlast);
        return;
    }
    mStateMachine.change(cState_PrepareCarapaceAttack);
    unkBC8 = 0;
    playSE(sead::SafeString("SE_DeguRock_SPIN_START"), NULL);
}

void EnemyDeguRock::startDie()
{
    mStateMachine.change(cState_Die);
    sActorMgr->mTable.forEach((void*)&endLavaUp, NULL);
}

void EnemyDeguRock::calc()
{
    s32 b88[26];
    f32 newNeckStretch;
    f32 x;
    u32 time = mNoDamageTimer.mTime;
    if (time < mNoDamageTimer.mDuration) mNoDamageTimer.mTime = (s32)time + 1;
    u32 time2 = mFireTimer.mTime;
    if (time2 < mFireTimer.mDuration) mFireTimer.mTime = (s32)time2 + 1;
    if (mIsUpper) {
        mIceReaction = 4;
        setFreezeFrames(-1, -1);
        s16 life = mLife;
        if (life > 32) {
            if (life <= 64) mPulseKind = 1;
        } else {
            mPulseKind = life <= 0 ? 0 : 2;
        }
    }
    mShadowOffset.y = -0.95f;
    bool isActive = updateDamage();
    if (isActive) {
        s16 prevLife = mPrevLife;
        if ((prevLife > 0x50 && mLife <= 0x50) || (prevLife > 0x18 && mLife <= 0x18)) mIsHotBlastDue = true;
        s8 state = mStateMachine.mState;
        if (state != 0x2B && state != 0x2C && checkReaction(0, NULL)) mStateMachine.change(cState_Reaction);
        mStateMachine.execute();
        s32 v12 = mIsUpper;
        s32 v13 = 0;
        if (v12 != v13) {
            v12 = bits(mTargetNeckStretch);
            v13 = (s32)(s32)0xBF000000;
        }
        if (v12 == v13) {
            mExtraSphereMask &= ~1;
            mHeadSphereOffset.x = 0.0f;
            mHeadSphereOffset.z = 0.0f;
            mHeadSphereOffset.y = 0.1f;
        } else {
            makeVector((sead::Vector3f*)((s32)b88 + 0xC), mAngle, 3.1f);
            field<f32>(b88, 0x10) = 0.1f;
            chaseRate(&mHeadSphereOffset, *(sead::Vector3f*)((s32)b88 + 0xC), 0.35f, 0.05f, 3.40282347e38f);
            setExtraSphere(&mHeadSphereOffset, 0, 1.4f);
        }
        s8 state2 = mStateMachine.mState;
        if (state2 != 0x19 && state2 != 0x2B) chaseRate(&mJointCallback.mHeadYaw, 0, 0xB60B60, 0x7FFFFFFF, 0.2f);
        move();
        setCollisionRadius(mIsUpper ? 2.9f : 2.49f);
        mTouchedNormal.x = 0.0f;
        mTouchedNormal.y = 0.0f;
        mTouchedNormal.z = 0.0f;
        mTouchesWall = false;
        if (mIsOnUpperFloor) mPosition.y = 5.0f;
        updateCollision();
        f32 targetNeckStretch = mTargetNeckStretch;
        f32 neckStretch = mNeckStretch;
        if (targetNeckStretch - neckStretch > 0.07f) {
            newNeckStretch = neckStretch + 0.07f;
        } else {
            if (!(targetNeckStretch - neckStretch < -0.07f)) {
                mNeckStretch = targetNeckStretch;
                goto LB9;
            }
            newNeckStretch = neckStretch - 0.07f;
        }
        mNeckStretch = newNeckStretch;
    LB9:;
        mJointCallback.mNeckStretch = mNeckStretch;
        mJointCallback.mIsIceKnockBack = (u8)mReaction->mStateMachine.mState == cState_PrepareSideStep ? 1 : 0;
        updateHeadSwing();
        updateModel(NULL, 0);
        updateShadows();
        s32 headJoint = mJointCallback.mHeadJoint;
        nn::math::MTX34Copy((sead::Matrix34f*)((s32)b88 + 0x30), &mModel->mSkeletonState->mMatrices[headJoint]);
        f32 headY = field<f32>(b88, 0x4C) + 0.2f;
        f32 headZ = field<f32>(b88, 0x5C);
        mJointCallback.mHeadPosition.x = field<f32>(b88, 0x3C);
        mJointCallback.mHeadPosition.y = headY;
        mJointCallback.mHeadPosition.z = headZ;
        s32 faceJoint = mJointCallback.mFaceJoint;
        nn::math::MTX34Copy((sead::Matrix34f*)b88, &mModel->mSkeletonState->mMatrices[faceJoint]);
        f32 faceZ = field<f32>(b88, 0x2C);
        mJointCallback.mFacePosition.x = field<f32>(b88, 0xC);
        mJointCallback.mFacePosition.y = headY;
        mJointCallback.mFacePosition.z = faceZ;
    }
}

void EnemyDeguRock::executeDie()
{
    sead::Vector3f forward;
    sead::Vector3f cameraTarget;
    f32 x;
    Animator* endAnimator = mEndAnimator;
    if (endAnimator) {
        endAnimator->update();
        mEndAnimator->apply(mModel, 0);
    }
    s32 anim = getAnim();
    if (anim == 0x1F && isAnimEnd()) playAnim(32, 0xA, 0);
    makeVector(&forward, mAngle, 2.5f);
    forward.y = 7.2f;
    f32 cameraY = mCameraStartAt.y + 7.2f;
    f32 cameraZ = mPosition.z + forward.z;
    cameraTarget.x = mPosition.x + forward.x;
    cameraTarget.y = cameraY;
    cameraTarget.z = cameraZ;
    chaseRate(&mCameraAt, cameraTarget, 0.32f, 0.1f, 0.28f);
    mShakenCameraAt = mCameraAt;
    mEvent.mCameraMode = cBossCameraMode_Target;
    mEvent.mCameraTarget = &mShakenCameraAt;
    mEvent.mIsEndDelayed = true;
    s32 v11 = mEvent.mDieEndTimer.mTime >= mEvent.mDieEndTimer.mDuration ? 1 : 0;
    mEvent.updateDie();
    u32 v14 = mEvent.mExplosionTimer.mTime;
    u32 v15 = mEvent.mExplosionTimer.mDuration;
    s32 enemyFlags = mEnemyFlags;
    s32 v16 = v14 < v15 ? enemyFlags | 1 : enemyFlags & ~1;
    mEnemyFlags = v16;
    mEnemyFlags = v14 < v15 ? v16 | 2 : v16 & ~2;
    mParts.showShadows(v14 < v15 ? 1 : 0);
    if (v11 != 0) mStateMachine.change(cState_DieAfter);
}

bool EnemyDeguRock::onCollide(ContactInfo* contact)
{
    sead::Vector3f normal;
    s32 isLavaUp;
    Actor* actor;
    f32 x;
    bool isUpper;
    if (!mIsUpper) {
        u16 attribute = contact->mAttribute;
        if ((attribute & 0x7E0) == 0x1C0 && ((attribute & 0x1F) == 1 || (attribute & 0x1F) == 4)) goto L37;
    }
    isLavaUp = 0;
    actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId == cActorId_MassPotSkull) goto L37;
        s32 actorId2 = actor->getActorId();
        if (actorId2 != cActorId_MojLavaUp) {
            s32 actorId3 = actor->getActorId();
            if (actorId3 == cActorId_ObjIceFloor) goto L37;
        } else {
            isLavaUp = 1;
            meltLavaUp(contact->mOtherId);
            isUpper = mIsUpper;
            if (!isUpper) return isUpper;
            if ((contact->mAttribute & 0x1F) != 3) goto L37;
        }
    }
    isUpper = EnemyBase::onCollide(contact);
    if (!isUpper) return isUpper;
    if (contact->mNormal.x != 0.0f || contact->mNormal.z != 0.0f) {
        normal = contact->mNormal;
        if ((u8)mStateMachine.mState == cState_CarapaceAttack) {
            mSpinHitNormal = normal;
            mSpinHitPosition = contact->mPosition;
            mHasSpinHitLava = isLavaUp;
        }
        normal.y = 0.0f;
        normal.normalize();
        mTouchedNormal.setAdd(mTouchedNormal, normal);
        mTouchesWall = true;
    }
    return true;
L37:;
    isUpper = false;
    return isUpper;
}

bool EnemyDeguRock::filterPush(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (actor) {
        s32 actorId = actor->getActorId();
        if (actorId != cActorId_MojLavaUp) {
            s32 actorId2 = actor->getActorId();
            if (actorId2 != cActorId_ObjIceFloor) return EnemyBase::filterPush(contact);
        }
        return false;
    }
    return EnemyBase::filterPush(contact);
}

void EnemyDeguRock::executeVibe()
{
    sead::Vector3f cameraTarget;
    f32 x;
    cameraTarget = mPosition;
    cameraTarget.y = mCameraAt.y;
    chaseRate(&mCameraAt, cameraTarget, 0.32f, 0.1f, 0.28f);
    s32 cameraShakePhase = mCameraShakePhase;
    f32* sinCos = &sSinCosTable[((u32)cameraShakePhase >> 0x18) * 4];
    mShakenCameraAt.x = mCameraAt.x + (*sinCos + sinCos[1] * ((f32)(u32)(cameraShakePhase & 0xFFFFFF) * 5.9604645e-8f)) * mCameraShakeSize;
    mShakenCameraAt.y = mCameraAt.y;
    mShakenCameraAt.z = mCameraAt.z;
    mCameraShakePhase = cameraShakePhase + 0x2AAAAA80;
    if ((s32)mStateMachine.mTimer > 0x64) mStateMachine.change(cState_JumpToUpper);
    mEvent.update();
}

void EnemyDeguRock::executeWait()
{
    mTargetNeckStretch = 0.0f;
    u32 duration = mWaitTimer.mDuration;
    u32 time = mWaitTimer.mTime;
    if (time < duration) {
        time = (s32)time + 1;
        mWaitTimer.mTime = time;
    }
    if (time < duration) return;
    mStateMachine.change(cState_WalkToPlayer);
}

static RailPoint* pointOf(const Rail* rail, s32 index)
{
    return rail->mPoints.mPtrs != NULL ? rail->mPoints.at(index) : NULL;
}

static Rail* railOf(s32 index)
{
    if (index < 0 || !sMapMgr->hasRails()) return NULL;
    const sead::PtrArrayImpl* rails = sMapMgr->getRails();
    return (u32)rails->mPtrNum > (u32)index ? (Rail*)rails->mPtrs[index] : NULL;
}

EnemyDeguRock::EnemyDeguRock(ActorParam* param)
    : EnemyBase(param, &sEnemyDeguRockParam),
      mLavaFlowAnimator(NULL),
      mLavaMaterialAnimator(NULL),
      mEruptionAttack(NULL),
      mEruptionHitChecker(NULL),
      mHotBlastAttack(NULL),
      mEruptionScale(sead::Vector3f::ones),
      mTargetPointNum(0),
      mCollideDelegate(this, &EnemyDeguRock::onCollide),
      mFilterPushDelegate(this, &EnemyDeguRock::filterPush),
      mTouchedNormal(sead::Vector3f::zero),
      mTouchesWall(false),
      mLavaContactDelegate(this, &EnemyDeguRock::onLavaContact),
      mBody2ShapeDelegate(this, &EnemyDeguRock::updateBody2Shape),
      mNoShapeDelegate(this, &EnemyDeguRock::updateNoShape),
      mStep(0),
      unkA6D(0),
      mEvent(this, true, &EnemyDeguRock::startDie),
      mCameraAt(mPosition),
      mHeadHitNum(0),
      mTargetPoint(-1),
      mTargetPosition(sead::Vector3f::zero),
      mIsUpper(false),
      mIsOnUpperFloor(false),
      unkBA6(0),
      mSwimSpeed(0.0f),
      mLowerHitNum(0),
      unkBC8(0),
      mSpinMoveAngle(0),
      mTargetSpinMoveRate(1.0f),
      mSpinMoveRate(1.0f),
      mSpinRate(1.0f),
      unkBF4(0),
      mSpinTargetPosition(sead::Vector3f::zero),
      mWalkSpeed(0.0f),
      mPlayerFrontFrames(0),
      mPlayerBehindFrames(0),
      mPlayerNearFrames(0),
      mPlayerBesideFrames(0),
      mPlayerFrontSideFrames(0),
      unkC1E(0),
      mIsHeadWallChecked(false),
      mHeadAttackTarget(sead::Vector3f::zero),
      mHeadAttackTurnSpeed(0),
      unkC34(0.0f),
      mHeadAttackNum(0),
      mHeadAttackAngle(0),
      mHeadAttackTargetAngle(0),
      mHeadAttacksLeft(0),
      mWavesNeck(false),
      mHeadAttackReach(1.0f),
      unkC5C(0),
      unkC78(0),
      mSideStepTarget(sead::Vector3f::zero),
      mStepLookPosition(mSideStepTarget),
      mNeckStretch(0.0f),
      mTargetNeckStretch(0.0f),
      mTargetSwingAngle(0),
      mTargetWaveSize(0),
      mTargetWavePhase(0),
      mEmptyDelegate(this, &EnemyDeguRock::doNothing),
      mHeadSphereOffset(sead::Vector3f::zero),
      mAfterAnimDelegate(this, &EnemyDeguRock::updateLavaAnims),
      mSpinHitNormal(sead::Vector3f::zero),
      mSpinHitPosition(sead::Vector3f::zero),
      mHasSpinHitLava(false),
      mStepTiltPhase(0),
      mDefaultBodySize(sead::Vector3f::ones),
      mTurnsInPlace(false),
      mIsHotBlastDue(false),
      mAttacksAfterBackStep(true),
      mCameraShakePhase(0),
      mCameraShakeSize(0.0f),
      mShakenCameraAt(sead::Vector3f::zero),
      mCameraStartAt(sead::Vector3f::zero),
      mEndAnimator(NULL),
      mShadowModel(NULL),
      mCameraDelegate(this, &EnemyDeguRock::updateEventCamera),
      mCameraStartAngle(0),
      mCameraAngleOffset(0),
      mFaceShadow(NULL),
      mEruptAnimFrames(0),
      mIsFireOut(false)
{
    mJointCallback.mOwner = this;
    mJointCallback.mHeadPosition = sead::Vector3f::zero;
    mJointCallback.mFacePosition = sead::Vector3f::zero;
    mJointCallback.mFaceJoint = -1;
    mJointCallback.unk24 = 0;
    mJointCallback.mFaceYaw = 0;
    mJointCallback.mLooksAtPlayer = false;
    mJointCallback.mHeadJoint = -1;
    mJointCallback.mHeadYaw = 0;
    mJointCallback.mSwingAngle = 0;
    mJointCallback.mWaveSize = 0;
    mJointCallback.mWavePhase = 0;
    mJointCallback.mIsSwinging = false;
    mJointCallback.mIsIceKnockBack = false;
    mJointCallback.mModel = NULL;
    mJointCallback.mForeheadJoint = -1;
    mJointCallback.mNeckStretch = 0.0f;
    mJointCallback.mTilt = 0;
    mJointCallback.mStartTilt = 0;
    mJointCallback.mTargetTilt = 0;
    mJointCallback.mTiltDirection = 0;
    mJointCallback.mTiltCurve = 0;
    mJointCallback.mRootJoint = -1;
    for (s32 i = 0; i < 6; i++) mJointCallback.mNeckJoints[i] = -1;
    for (s32 i = 0; i < 6; i++) mNeckShadows[i] = NULL;

    createAnim(33);
    for (s32 i = 0; i < 33; i++) addAnim(i, sEnemyDeguRockAnimNames[i]);
    startAnim();
    playAnim(0, 1, 0);
    sead::Heap* const cUnchanged = (sead::Heap*)1;
    mAnimHeap.create(false);
    sead::Heap* animHeap = mAnimHeap.mHeap;
    sead::Heap* previousHeap = animHeap != NULL ? sHeapMgr->setCurrentHeap(animHeap) : cUnchanged;
    createMaterialAnim(1);
    addMaterialAnim(0, sEnemyDeguRockMaterialAnimNames[0]);
    startMaterialAnim();
    playMaterialAnim(0, 0);
    setMaterialAnimSpeed(0.0f);

    mEndAnimator = new Animator(1, sEmptyString, 1);
    mEndAnimator->loadResource(0, "end_st", mProfile->mModelResources[0]);
    mEndAnimator->bind(0, mModel);
    mEndAnimator->createBuffers(-1, -1, NULL);
    AnimRequest endRequest(0, 10, false);
    mEndAnimator->play(&endRequest);
    mEndAnimator->mTracks->mSpeed = 0.0f;

    mLavaFlowAnimator = new Animator(1, sEmptyString, 1);
    mLavaFlowAnimator->loadResource(0, "lava_flow", mProfile->mModelResources[0]);
    mLavaFlowAnimator->bind(0, mModel);
    mLavaFlowAnimator->createBuffers(-1, -1, NULL);
    AnimRequest lavaFlowRequest(0, 10, false);
    mLavaFlowAnimator->play(&lavaFlowRequest);

    mLavaMaterialAnimator = new Animator(2, sEmptyString, 1);
    for (s32 i = 0; i < 2; i++) {
        mLavaMaterialAnimator->loadResource(i, sEnemyDeguRockLavaMaterialAnimNames[i], mProfile->mModelResources[0]);
        mLavaMaterialAnimator->bind(i, mModel);
    }
    mLavaMaterialAnimator->createBuffers(-1, -1, NULL);
    AnimRequest lavaMaterialRequest(0, 10, false);
    mLavaMaterialAnimator->play(&lavaMaterialRequest);
    mLavaMaterialAnimator->mTracks->mSpeed = 0.0f;
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);

    f32 startY = mPosition.y;
    const Rail* rail = railOf(param->mRails[0]);
    if (rail != NULL) {
        mTargetPointNum = rail->mPoints.mPtrNum;
        for (s32 i = 0; (u32)i < (u32)mTargetPointNum; i++) {
            mTargetPoints[i] = pointOf(rail, i)->mPosition;
            mTargetPoints[i].y = startY;
        }
    }

    mEruptionAttack = createAttackCollider(this, 1, getHitAttr(1), &mPosition, false);
    mEruptionAttack->disable();
    mEruptionHitChecker = createHitChecker(this, 1, getHitAttr(1));
    if (mEruptionHitChecker != NULL) mEruptionHitChecker->mLayerMask |= 0x1000;
    mEruptionHitChecker->setPosition(&mPosition, &sead::Vector3f::ones);
    mHotBlastAttack = createAttackCollider(this, 2, getHitAttr(3), &mPosition, false);
    mHotBlastAttack->mShape->mFlags |= 0x40000;
    mHotBlastAttack->mShape->mFlags |= 0x20000;
    mHotBlastAttack->disable();

    sead::Vector3f headPosition = mPosition;
    sead::Vector3f forward;
    makeVector(&forward, mAngle, 3.0f);
    forward.y = 0.0f;
    headPosition.setAdd(headPosition, forward);
    headPosition.y += 0.2f;
    mJointCallback.mHeadJoint = mModel->findJoint("head");
    mModel->mSkeletonState->mTransforms[mJointCallback.mHeadJoint].mFlags |= 0x10;
    mJointCallback.mHeadPosition = headPosition;
    mJointCallback.mFaceJoint = mModel->findJoint("head_face");
    mModel->mSkeletonState->mTransforms[mJointCallback.mFaceJoint].mFlags |= 0x10;
    mJointCallback.mFacePosition = headPosition;
    mJointCallback.mModel = mModel;
    mJointCallback.findJoints();
    mModel->mJointCallback = (JointCallback*)&mJointCallback;
    mOwnBody2Shape = &mBody2ShapeDelegate;
    mOwnAttack2Shape = &mBody2ShapeDelegate;
    mBody2HitAttr = getHitAttr(2);
    updateModel(NULL, 0);
    createShadows();

    mStateMachine.initialize(this, 46);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 46;
    mStateMachine.registerState(cState_OpeningStart, "cState_OpeningStart", &EnemyDeguRock::enterOpeningStart, &EnemyDeguRock::executeOpeningStart, &EnemyDeguRock::exitOpeningStart);
    mStateMachine.registerState(cState_OpeningLookMaguma, "cState_OpeningLookMaguma", &EnemyDeguRock::enterOpeningLookMaguma, &EnemyDeguRock::executeOpeningLookMaguma, &EnemyDeguRock::exitOpeningLookMaguma);
    mStateMachine.registerState(cState_OpeningFloat, "cState_OpeningFloat", &EnemyDeguRock::enterOpeningFloat, &EnemyDeguRock::executeOpeningFloat, &EnemyDeguRock::exitOpeningFloat);
    mStateMachine.registerState(cState_OpeningFloating, "cState_OpeningFloating", &EnemyDeguRock::enterOpeningFloating, &EnemyDeguRock::executeOpeningFloating, &EnemyDeguRock::exitOpeningFloating);
    mStateMachine.registerState(cState_OpeningVibe, "cState_OpeningVibe", &EnemyDeguRock::enterOpeningVibe, &EnemyDeguRock::executeOpeningVibe, &EnemyDeguRock::exitOpeningVibe);
    mStateMachine.registerState(cState_OpeningErupt, "cState_OpeningErupt", &EnemyDeguRock::enterOpeningErupt, &EnemyDeguRock::executeOpeningErupt, &EnemyDeguRock::exitOpeningErupt);
    mStateMachine.registerState(cState_OpeningEruptFinish, "cState_OpeningEruptFinish", &EnemyDeguRock::enterOpeningEruptFinish, &EnemyDeguRock::executeOpeningEruptFinish, &EnemyDeguRock::exitOpeningEruptFinish);
    mStateMachine.registerState(cState_OpeningEndWait, "cState_OpeningEndWait", &EnemyDeguRock::enterOpeningEndWait, &EnemyDeguRock::executeOpeningEndWait, &EnemyDeguRock::exitOpeningEndWait);
    mStateMachine.registerState(cState_LowerWait, "cState_LowerWait", &EnemyDeguRock::enterLowerWait, &EnemyDeguRock::executeLowerWait, &EnemyDeguRock::exitLowerWait);
    mStateMachine.registerState(cState_LowerNoFireMoveToTarget, "cState_LowerNoFireMoveToTarget", &EnemyDeguRock::enterLowerNoFireMoveToTarget, &EnemyDeguRock::executeLowerNoFireMoveToTarget, &EnemyDeguRock::exitLowerNoFireMoveToTarget);
    mStateMachine.registerState(cState_LowerMoveToTarget, "cState_LowerMoveToTarget", &EnemyDeguRock::enterLowerMoveToTarget, &EnemyDeguRock::executeLowerMoveToTarget, &EnemyDeguRock::exitLowerMoveToTarget);
    mStateMachine.registerState(cState_ToDive, "cState_ToDive", &EnemyDeguRock::enterToDive, &EnemyDeguRock::executeToDive, &EnemyDeguRock::exitToDive);
    mStateMachine.registerState(cState_DiveToCenter, "cState_DiveToCenter", &EnemyDeguRock::enterDiveToCenter, &EnemyDeguRock::executeDiveToCenter, &EnemyDeguRock::exitDiveToCenter);
    mStateMachine.registerState(cState_Vibe, "cState_Vibe", &EnemyDeguRock::enterVibe, &EnemyDeguRock::executeVibe, &EnemyDeguRock::exitVibe);
    mStateMachine.registerState(cState_JumpToUpper, "cState_JumpToUpper", &EnemyDeguRock::enterJumpToUpper, &EnemyDeguRock::executeJumpToUpper, &EnemyDeguRock::exitJumpToUpper);
    mStateMachine.registerState(cState_JumpToUpperEndWait, "cState_JumpToUpperEndWait", &EnemyDeguRock::enterJumpToUpperEndWait, &EnemyDeguRock::executeJumpToUpperEndWait, &EnemyDeguRock::exitJumpToUpperEndWait);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyDeguRock::enterWait, &EnemyDeguRock::executeWait, &EnemyDeguRock::exitWait);
    mStateMachine.registerState(cState_WalkToPlayer, "cState_WalkToPlayer", &EnemyDeguRock::enterWalkToPlayer, &EnemyDeguRock::executeWalkToPlayer, &EnemyDeguRock::exitWalkToPlayer);
    mStateMachine.registerState(cState_PrepareSideStep, "cState_PrepareSideStep", &EnemyDeguRock::enterPrepareSideStep, &EnemyDeguRock::executePrepareSideStep, &EnemyDeguRock::exitPrepareSideStep);
    mStateMachine.registerState(cState_SideStep, "cState_SideStep", &EnemyDeguRock::enterSideStep, &EnemyDeguRock::executeSideStep, &EnemyDeguRock::exitSideStep);
    mStateMachine.registerState(cState_SideStepAfter, "cState_SideStepAfter", &EnemyDeguRock::enterSideStepAfter, &EnemyDeguRock::executeSideStepAfter, &EnemyDeguRock::exitSideStepAfter);
    mStateMachine.registerState(cState_PrepareCarapaceAttack, "cState_PrepareCarapaceAttack", &EnemyDeguRock::enterPrepareCarapaceAttack, &EnemyDeguRock::executePrepareCarapaceAttack, &EnemyDeguRock::exitPrepareCarapaceAttack);
    mStateMachine.registerState(cState_CarapaceAttack, "cState_CarapaceAttack", &EnemyDeguRock::enterCarapaceAttack, &EnemyDeguRock::executeCarapaceAttack, &EnemyDeguRock::exitCarapaceAttack);
    mStateMachine.registerState(cState_CarapaceAttackAfter, "cState_CarapaceAttackAfter", &EnemyDeguRock::enterCarapaceAttackAfter, &EnemyDeguRock::executeCarapaceAttackAfter, &EnemyDeguRock::exitCarapaceAttackAfter);
    mStateMachine.registerState(cState_PrepareHeadAttack, "cState_PrepareHeadAttack", &EnemyDeguRock::enterPrepareHeadAttack, &EnemyDeguRock::executePrepareHeadAttack, &EnemyDeguRock::exitPrepareHeadAttack);
    mStateMachine.registerState(cState_HeadAttack, "cState_HeadAttack", &EnemyDeguRock::enterHeadAttack, &EnemyDeguRock::executeHeadAttack, &EnemyDeguRock::exitHeadAttack);
    mStateMachine.registerState(cState_HeadAttackAfter, "cState_HeadAttackAfter", &EnemyDeguRock::enterHeadAttackAfter, &EnemyDeguRock::executeHeadAttackAfter, &EnemyDeguRock::exitHeadAttackAfter);
    mStateMachine.registerState(cState_PrepareBackStep, "cState_PrepareBackStep", &EnemyDeguRock::enterPrepareBackStep, &EnemyDeguRock::executePrepareBackStep, &EnemyDeguRock::exitPrepareBackStep);
    mStateMachine.registerState(cState_BackStep, "cState_BackStep", &EnemyDeguRock::enterBackStep, &EnemyDeguRock::executeBackStep, &EnemyDeguRock::exitBackStep);
    mStateMachine.registerState(cState_BackStepAfter, "cState_BackStepAfter", &EnemyDeguRock::enterBackStepAfter, &EnemyDeguRock::executeBackStepAfter, &EnemyDeguRock::exitBackStepAfter);
    mStateMachine.registerState(cState_PrepareStraightStep, "cState_PrepareStraightStep", &EnemyDeguRock::enterPrepareStraightStep, &EnemyDeguRock::executePrepareStraightStep, &EnemyDeguRock::exitPrepareStraightStep);
    mStateMachine.registerState(cState_StraightStep, "cState_StraightStep", &EnemyDeguRock::enterStraightStep, &EnemyDeguRock::executeStraightStep, &EnemyDeguRock::exitStraightStep);
    mStateMachine.registerState(cState_StraightStepAfter, "cState_StraightStepAfter", &EnemyDeguRock::enterStraightStepAfter, &EnemyDeguRock::executeStraightStepAfter, &EnemyDeguRock::exitStraightStepAfter);
    mStateMachine.registerState(cState_PrepareTurnStep, "cState_PrepareTurnStep", &EnemyDeguRock::enterPrepareTurnStep, &EnemyDeguRock::executePrepareTurnStep, &EnemyDeguRock::exitPrepareTurnStep);
    mStateMachine.registerState(cState_TurnStep, "cState_TurnStep", &EnemyDeguRock::enterTurnStep, &EnemyDeguRock::executeTurnStep, &EnemyDeguRock::exitTurnStep);
    mStateMachine.registerState(cState_TurnStepAfter, "cState_TurnStepAfter", &EnemyDeguRock::enterTurnStepAfter, &EnemyDeguRock::executeTurnStepAfter, &EnemyDeguRock::exitTurnStepAfter);
    mStateMachine.registerState(cState_PrepareHotBlast, "cState_PrepareHotBlast", &EnemyDeguRock::enterPrepareHotBlast, &EnemyDeguRock::executePrepareHotBlast, &EnemyDeguRock::exitPrepareHotBlast);
    mStateMachine.registerState(cState_HotBlast, "cState_HotBlast", &EnemyDeguRock::enterHotBlast, &EnemyDeguRock::executeHotBlast, &EnemyDeguRock::exitHotBlast);
    mStateMachine.registerState(cState_HotBlastAttack, "cState_HotBlastAttack", &EnemyDeguRock::enterHotBlastAttack, &EnemyDeguRock::executeHotBlastAttack, &EnemyDeguRock::exitHotBlastAttack);
    mStateMachine.registerState(cState_HotBlastAttackAfter, "cState_HotBlastAttackAfter", &EnemyDeguRock::enterHotBlastAttackAfter, &EnemyDeguRock::executeHotBlastAttackAfter, &EnemyDeguRock::exitHotBlastAttackAfter);
    mStateMachine.registerState(cState_PrepareFaint, "cState_PrepareFaint", &EnemyDeguRock::enterPrepareFaint, &EnemyDeguRock::executePrepareFaint, &EnemyDeguRock::exitPrepareFaint);
    mStateMachine.registerState(cState_Faint, "cState_Faint", &EnemyDeguRock::enterFaint, &EnemyDeguRock::executeFaint, &EnemyDeguRock::exitFaint);
    mStateMachine.registerState(cState_FaintAfter, "cState_FaintAfter", &EnemyDeguRock::enterFaintAfter, &EnemyDeguRock::executeFaintAfter, &EnemyDeguRock::exitFaintAfter);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyDeguRock::enterReaction, &EnemyDeguRock::executeReaction, &EnemyDeguRock::exitReaction);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyDeguRock::enterDie, &EnemyDeguRock::executeDie, &EnemyDeguRock::exitDie);
    mStateMachine.registerState(cState_DieAfter, "cState_DieAfter", &EnemyDeguRock::enterDieAfter, &EnemyDeguRock::executeDieAfter, &EnemyDeguRock::exitDieAfter);
    mModelOffset.y = -2.5f;
    mStateMachine.change(cState_OpeningStart);

    mAfterAnim = &mAfterAnimDelegate;
    setShapeAttribute(mBodyShape, 5, 0, 1);
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    disablePush();
    setMoveKind(3);
    mEnemyFlags &= ~0x80000;
    mEnemyFlags |= 0x100000;
    mStatus |= 8;
    setFreezeFrames(30, -1);
    setKnockBackTurn(0, 0x7FFF);
    setDieTurn(0, 0x7FFF, false);
    mIsBoss = true;
    mEnemyFlags &= ~0x80000;
    mDefaultBodySize = mBodySize;
    mBodySize.x = mDefaultBodySize.x * 0.75f;
    mBodySize.y = mDefaultBodySize.y;
    mBodySize.z = mDefaultBodySize.z * 0.75f;
    mAttackShape->mFlags |= 0x100000;
    unk89F = true;
}

EnemyDeguRock::~EnemyDeguRock()
{

}

// Prints a number where the text has the next mark, by the format that stands there.
static sead::PrintFormatter* print(sead::PrintFormatter* formatter, s32 value)
{
    char mark[32];
    if (formatter->proceedToFormatMark(mark)) printInt(&value, mark[0] == '\0' ? NULL : mark, formatter->mOutput);
    return formatter;
}

void EnemyDeguRockJointCallback::findJoints()
{
    for (u32 i = 0; i < 6; i++) {
        sead::FixedSafeString<32> name;
        sead::PrintFormatter formatter(&name);
        print(formatter.print("head%d"), i + 1)->flush();
        mNeckJoints[i] = mModel->findJoint(name.cstr());
        mModel->mSkeletonState->mTransforms[mNeckJoints[i]].mFlags |= 0x10;
    }

    mRootJoint = mModel->findJoint("skl_root");
    mModel->mSkeletonState->mTransforms[mRootJoint].mFlags |= 0x10;
    mForeheadJoint = mModel->findJoint("forehead");
}

bool sead::PrintFormatter::proceedToFormatMark(const char* format)
{
    s32 nextPosition;
    s32 character;
    *((char*)format) = 0;
    s32 format2 = (s32)mFormat;
    if (format2 != 0) {
        if (mRepeatsMark) {
            format2 = 1;
        } else {
            s32 position = mPosition;
            if (position < mLength) {
                const char* text = (const char*)(format2 + position);
                s32 length = 0;
                if (*text != 0) {
                    for (;;) {
                        if (text[length] != 0x25) {
                            length++;
                        } else {
                            if (text[length + 1] != 0x25) break;
                            sead::PrintOutput* output = mOutput;
                            output->print(text, length + 1);
                            const char* p2 = &text[length + 1];
                            s32 v3 = mPosition + length + 2;
                            length = 0;
                            text = &p2[1];
                            mPosition = v3;
                        }
                        if (text[length] == 0) {
                            if (length <= 0) goto L27;
                            sead::PrintOutput* output2 = mOutput;
                            output2->print(text, length);
                            mPosition += length;
                            goto L27;
                        }
                    }
                    if (length > 0) {
                        sead::PrintOutput* output3 = mOutput;
                        output3->print(text, length);
                        text = &text[length];
                        s32 v8 = mPosition + length;
                        length = 0;
                        mPosition = v8;
                    }
                    s32 index = length + 1;
                    s32 mark = (s8)text[index];
                    if (mark == 64) {
                        nextPosition = index + 1;
                    } else if (mark == 0x3C) {
                        mRepeatsMark = true;
                        nextPosition = index + 1;
                    } else {
                        *((char*)format) = 0x25;
                        for (;;) {
                            character = (s8)text[index];
                            if (character != 0x2B && character != 0x2D && character != 32 && character != 0x23 && character != 0x68 && character != 0x6C && character != 0x4C && character != 0x2E && (u32)(character - 0x30) > 9) break;
                            if (index < 0x1F) {
                                ((char*)format)[index] = character;
                                index++;
                                continue;
                            }
                        L73:;
                            *((char*)format) = 0;
                            mPosition = mLength;
                            return true;
                        }
                        if (text[index] == 0) goto L73;
                        ((char*)format)[index] = character;
                        nextPosition = index + 1;
                        ((char*)format)[nextPosition] = 0;
                    }
                    mPosition = nextPosition + mPosition;
                    return true;
                }
            }
        L27:;
            format2 = 0;
        }
    }
    return format2;
}

void printInt(s32* value, const char* format, sead::PrintOutput* output)
{
    s32 buffer[11];
    s32 length;
    func_00688F10((sead::BufferedSafeString*)((sead::SafeString*)buffer));
    s32 value2 = *value;
    if (!format) {
        length = ((sead::BufferedSafeString*)((sead::SafeString*)buffer))->format("%u", value2);
    } else {
        length = ((sead::BufferedSafeString*)((sead::SafeString*)buffer))->format(format, value2);
    }
    const char* text = ((sead::SafeString*)buffer)->cstr();
    output->print(text, length);
}

void sead::PrintFormatter::flush()
{
    s32 b28[8];
    if (mFormat) {
        s32 position = mPosition;
        s32 length = mLength;
        mRepeatsMark = false;
        if (length > position) {
            do {
                proceedToFormatMark((const char*)b28);
            } while (mLength > mPosition);
        }
    }
}

sead::PrintFormatter* sead::PrintFormatter::print(const char* string)
{
    s32 buffer[11];
    s32 mark[9];
    const char* text;
    s32 textLength;
    s32 printFunction;
    sead::PrintOutput* printOutput;
    if (!mFormat) {
        mFormat = string;
        mLength = getStringLength(string);
    } else if (proceedToFormatMark((const char*)mark)) {
        if (field<u8>(mark, 0x0) == 0 || field<u8>(mark, 0x1) == 0x73) {
            sead::PrintOutput* output2 = mOutput;
            textLength = getStringLength(string);
            printOutput = output2;
            printFunction = field<s32>(field<s32>(output2, 0x0), 0x8);
            text = string;
        } else {
            sead::PrintOutput* output = mOutput;
            func_00688F10((sead::BufferedSafeString*)((sead::SafeString*)buffer));
            s32 writtenLength = ((sead::BufferedSafeString*)((sead::SafeString*)buffer))->format((const char*)mark, string);
            text = ((sead::SafeString*)buffer)->cstr();
            textLength = writtenLength;
            printFunction = field<s32>(field<s32>(output, 0x0), 0x8);
            printOutput = output;
        }
        ((void (*)(s32, s32, s32))printFunction)((s32)printOutput, (s32)text, textLength);
    }
    return this;
}

sead::PrintFormatter::PrintFormatter(sead::BufferedSafeString* string)
{
    mPosition = 0;
    mLength = 0;
    mRepeatsMark = false;
    mFormat = NULL;
    mOutput = &mStringOutput;
    mStringOutput.mString = string;
    mStringOutput.mLength = 0;
    *((char*)string->mStringTop) = 0;
}

void AttackCollider::disable()
{
    Collider* collider = mCollider;
    if (collider) collider->mIsEnabled = false;
}

bool AttackCollider::onContact(ContactInfo* contact)
{
    GuardContact* guardContact = mGuardContact;
    if (!guardContact || !guardContact->add(contact)) return false;
    mIsGuarded = true;
    return true;
}

void AttackCollider::enableCapsule(sead::Vector3f* start, sead::Vector3f* end, f32 radius)
{
    sead::Vector3f center;
    sead::Vector3f sum;
    f32 x;
    Collider* collider = mCollider;
    if (collider) {
        collider->mIsEnabled = true;
        CollisionShape* shape = mShape;
        if (shape) {
            CollisionShapeCapsule* collisionShapeCapsule = sead::DynamicCast<CollisionShapeCapsule>(shape);
            if (collisionShapeCapsule) {
                sum.setAdd(*start, *end);
                center = sum;
                center.setMul(center, 0.5f);
                collisionShapeCapsule->mLastPosition = collisionShapeCapsule->mPosition;
                collisionShapeCapsule->mPrevPosition = collisionShapeCapsule->mPosition;
                collisionShapeCapsule->mPosition = center;
                f32 endY = end->y;
                f32 endZ = end->z;
                f32 startX = start->x;
                f32 startY = start->y;
                f32 startZ = start->z;
                collisionShapeCapsule->mEnd.x = end->x;
                collisionShapeCapsule->mEnd.y = endY;
                collisionShapeCapsule->mStart.x = startX;
                collisionShapeCapsule->mStart.y = startY;
                collisionShapeCapsule->mStart.z = startZ;
                collisionShapeCapsule->mEnd.z = endZ;
                collisionShapeCapsule->mRadius = radius;
                collisionShapeCapsule->update();
            }
        }
    }
}

void AttackCollider::setTransform(sead::Vector3f* position, sead::Vector3f* scale, s32 angleY, s32 angleX)
{
    sead::Matrix34f rotation;
    sead::Vector3f center;
    sead::Vector3f size;
    sead::Vector3f sum;
    f32 x;
    if (mShape) {
        GuardContact* guardContact = mGuardContact;
        mIsGuarded = false;
        if (guardContact) {
            guardContact->mActorId = 0;
            guardContact->mDepth = -3.40282347e38f;
        }
        if ((data_0070A5A0 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070A5A0) != 0) {
            s32 x5 = bits(sead::Vector3f::ones.x);
            sead::Vector3f* vector3f = data_007A9258;
            data_00736948 = data_007A925C;
            data_00736940 = (sead::Vector3f*)x5;
            data_00736944 = vector3f;
            nn::math::MTX34Copy((sead::Matrix34f*)data_0073694C, &sIdentityMatrix);
            nn::math::MTX34Copy((sead::Matrix34f*)data_0073697C, &sIdentityMatrix);
        }
        f32 halfHeight = mSize.y * scale->y * 0.5f;
        mOffset.x = 0.0f;
        mOffset.y = halfHeight;
        mOffset.z = 0.0f;
        sum.setAdd(*position, mOffset);
        center = sum;
        f32 height = mSize.y * scale->y;
        f32 depth = mSize.z * scale->z;
        size.x = mSize.x * scale->x;
        size.y = height;
        size.z = depth;
        makeRotation(&rotation, angleY, angleX, 0);
        mShape->setTransform(&size, &rotation, &center);
    }
}

AttackCollider* EnemyBase::createAttackCollider(EnemyBase* owner, s32 shapeIndex, HitAttr* hitAttr, sead::Vector3f* position, bool isAdded)
{
    s32 ownerId[2];
    void* result;
    Collider* collider_;
    f32 x;
    if (shapeIndex >= 0) {
        void* attackCollider = operator new(0x54);
        if (attackCollider) {
            new (attackCollider) sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap);
            copy<3>((u8*)attackCollider + 0x10, (void*)&sead::Vector3f::zero);
            s32 x9 = bits(sead::Vector3f::zero.x);
            s32 y = bits(sead::Vector3f::zero.y);
            field<s32>(attackCollider, 0x24) = bits(sead::Vector3f::zero.z);
            field<s32>(attackCollider, 0x1C) = x9;
            field<s32>(attackCollider, 0x20) = y;
            field<s32>(attackCollider, 0x2C) = 0;
            field<s32>(attackCollider, 0x0) = (s32)data_006F8108;
            field<s32>(attackCollider, 0x28) = (s32)owner;
            field<s32>(attackCollider, 0x30) = 0;
            field<s32>(attackCollider, 0x48) = (s32)((u8*)attackCollider + 0x38);
            field<s32>(attackCollider, 0x34) = 0;
            field<s32>(attackCollider, 0x38) = (s32)data_006F4DB8;
            field<u8>(attackCollider, 0x4C) = 0;
            field<s32>(attackCollider, 0x50) = 0;
            s32 v3 = data_00695134;
            s32 v4 = data_00695138;
            field<s32>(attackCollider, 0x3C) = (s32)attackCollider;
            field<s32>(attackCollider, 0x40) = v3;
            field<s32>(attackCollider, 0x44) = v4;
            collider_ = new Collider();
            field<s32>(attackCollider, 0x2C) = (s32)collider_;
            f32 halfHeight = getShapeHalfSize(shapeIndex, 1);
            field<f32>(attackCollider, 0x10) = 0.0f;
            field<f32>(attackCollider, 0x14) = halfHeight;
            field<f32>(attackCollider, 0x18) = 0.0f;
            ActorShapeParam* shape = mProfile->mShapeTable.getShape(shapeIndex);
            field<s32>(attackCollider, 0x1C) = bits(shape->mSize.x);
            field<s32>(attackCollider, 0x20) = bits(shape->mSize.y);
            field<s32>(attackCollider, 0x24) = bits(shape->mSize.z);
            field<s32>(attackCollider, 0x34) = (s32)new GuardContact();
            CollisionShape* collisionShape = createShape(shapeIndex);
            field<s32>(attackCollider, 0x30) = (s32)collisionShape;
            field<s32>(ownerId, 0x0) = mId;
            initCollider(collider_, collisionShape, hitAttr, (s32*)ownerId, mRoom, (ContactDelegate*)field<s32>(attackCollider, 0x48), 0xFFFF);
            collisionShape->mFlags |= 8;
            ((AttackCollider*)attackCollider)->setTransform(position, &sead::Vector3f::ones, 0, 0);
            if (isAdded && collider_) {
                u8 bodyNum = owner->mParts.mBodyNum;
                if (bodyNum < 7) {
                    if (bodyNum != 0) {
                        s32 v12 = bodyNum & 1;
                        for (s32 i = 0; (u32)v12 > (u32)i; i++) {
                            if ((s32)owner->mParts.mBodies[i] == (s32)collider_) goto L91;
                        }
                        while (bodyNum > (u32)v12) {
                            if ((s32)owner->mParts.mBodies[v12] == (s32)collider_ || (s32)owner->mParts.mBodies[v12 + 1] == (s32)collider_) goto L91;
                            v12 += 2;
                        }
                    }
                    owner->mParts.mBodies[bodyNum] = collider_;
                    owner->mParts.mBodyNum++;
                }
            }
        L91:;
            result = attackCollider;
            return (AttackCollider*)result;
        }
    }
    result = NULL;
    return (AttackCollider*)result;
}

HitChecker* EnemyBase::createHitChecker(Actor* owner, s32 shapeIndex, HitAttr* hitAttr)
{
    f32 x;
    if (shapeIndex >= 0 && hitAttr) {
        void* p = operator new(0x5C);
        if (p) {
            new (p) sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap);
            copy<3>((u8*)p + 0x10, (void*)&sead::Vector3f::zero);
            s32 x9 = bits(sead::Vector3f::zero.x);
            s32 y = bits(sead::Vector3f::zero.y);
            field<s32>(p, 0x24) = bits(sead::Vector3f::zero.z);
            field<s32>(p, 0x0) = (s32)data_006F8118;
            field<s32>(p, 0x28) = (s32)owner;
            field<s32>(p, 0x2C) = 0;
            field<s32>(p, 0x30) = 0;
            field<s32>(p, 0x34) = 0;
            field<s32>(p, 0x1C) = x9;
            field<s32>(p, 0x20) = y;
            field<s32>(p, 0x3C) = 0;
            copy<2>((u8*)p + 0x40, (void*)data_0069516C);
            field<s32>(p, 0x38) = (s32)data_006F4DC4;
            field<s32>(p, 0x48) = (s32)((u8*)p + 0x38);
            field<s32>(p, 0x4C) = 0;
            field<s32>(p, 0x54) = 0xFFFF;
            field<f32>(p, 0x58) = 0.000015259022f;
            field<s32>(p, 0x50) = 0;
            s32 v3 = data_0069512C;
            field<s32>(p, 0x44) = data_00695130;
            field<s32>(p, 0x3C) = (s32)p;
            field<s32>(p, 0x40) = v3;
            f32 shapeHalfSize3 = getShapeHalfSize(shapeIndex, 1);
            field<f32>(p, 0x10) = 0.0f;
            field<f32>(p, 0x14) = shapeHalfSize3;
            field<f32>(p, 0x18) = 0.0f;
            ActorShapeParam* shape = mProfile->mShapeTable.getShape(shapeIndex);
            field<s32>(p, 0x1C) = bits(shape->mSize.x);
            field<s32>(p, 0x20) = bits(shape->mSize.y);
            field<s32>(p, 0x24) = bits(shape->mSize.z);
            field<s32>(p, 0x34) = (s32)new HitInfo();
            CollisionShape* collisionShape = createShape(shapeIndex);
            field<s32>(p, 0x2C) = (s32)collisionShape;
            if (collisionShape) {
                collisionShape->mAttribute = 0;
                collisionShape->mFlags &= ~0x1F00;
            }
            field<s32>(p, 0x4C) = (s32)hitAttr;
            return (HitChecker*)p;
        }
    }
    return NULL;
}

void EnemyBase::setCollisionRadius(f32 radius)
{
    mCurrentCollisionRadius = radius;
    mCollisionOffset.x = 0.0f;
    mCollisionOffset.y = radius;
    mCollisionOffset.z = 0.0f;
    mCollisionRadius = radius;
}

f32 EnemyDeguRock::getAttackRate(bool isFirst)
{
    s8 state = mStateMachine.mState;
    f32 x = 1.0f;
    if (!isFirst) {
        if (state == 0x19 && mStep == 0) return x;
    } else if (state == 0x16) {
        return x;
    }
    x = 0.0f;
    return x;
}

bool EnemyDeguRock::isAtFrontSide(sead::Vector3f* position)
{
    s32 b50[12];
    f32 x;
    if ((data_0070A790 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070A790) != 0) {
        sEnemyDeguRockFrontSideAngles[0] = 0x40000000;
        sEnemyDeguRockFrontSideAngles[1] = (s32)(s32)0xC0000000;
    }
    makeVector((sead::Vector3f*)((s32)b50 + 0x14), mAngle, 6.0f);
    field<f32>(b50, 0x18) = 0.0f;
    ((sead::Vector3f*)b50)->setAdd(mPosition, *(sead::Vector3f*)((s32)b50 + 0x14));
    copy<3>((void*)((s32)b50 + 32), b50);
    for (s32 i = 0; (u32)i < 2; i++) {
        makeVector((sead::Vector3f*)((s32)b50 + 8), sEnemyDeguRockFrontSideAngles[i] + mAngle, 4.3f);
        field<f32>(b50, 0xC) = 0.0f;
        ((sead::Vector3f*)((s32)b50 + 8))->setAdd(*(sead::Vector3f*)((s32)b50 + 8), *(sead::Vector3f*)((s32)b50 + 32));
        f32 dx = field<f32>(b50, 0x8) - position->x;
        f32 dz = field<f32>(b50, 0x10) - position->z;
        if (__builtin_sqrtf(dx * dx + dz * dz) < 1.8f) return true;
    }
    return false;
}

// Whether the player stands at one of the corners (the rail's points but the first).
bool EnemyDeguRock::isPlayerInCorner()
{
    sead::Vector3f fromCenter;
    sead::Vector3f direction;
    sead::Vector3f corner;
    sead::Vector3f cornerPoint;
    f32 x;
    s32 i = 1;
    s32 targetPointNum = mTargetPointNum;
    if ((u32)targetPointNum > 1) {
        for (;;) {
            corner = mTargetPoints[i];
            sead::Vector3f* playerPosition = Actor::getPlayerPosition();
            corner.y = playerPosition->y;
            fromCenter.setSub(corner, mTargetPoints[0]);
            direction = fromCenter;
            direction.y = 0.0f;
            direction.normalize();
            direction.setMul(direction, 2.5f);
            cornerPoint.setAdd(corner, direction);
            f32 x16 = cornerPoint.x;
            f32 cornerZ = cornerPoint.z;
            sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
            f32 x17 = x16 - playerPosition2->x;
            f32 dz = cornerZ - playerPosition2->z;
            if (__builtin_sqrtf(x17 * x17 + dz * dz) < 2.9f) break;
            i++;
            if ((u32)i >= (u32)targetPointNum) return false;
        }
        return true;
    }
    return false;
}

f32 func_00530F44(s32 a0, s32 a1, s32 a2)
{
    sead::Vector3f b40;
    sead::Vector3f b34;
    sead::Vector3f b24;
    sead::Vector3f b18;
    f32 z;
    f32 x = field<f32>(a0, 0x908);
    f32 x2 = field<f32>(a0, 0x900);
    s32 v = field<u8>(a0, 0xBA4);
    s32 v2 = 0;
    if (v == v2) {
        v = a1;
        v2 = 0x12;
    }
    if (v == v2) {
        f32 x3 = field<f32>(a0, 0x3D0) - x2;
        f32 x4 = field<f32>(a0, 0x3D8) - x;
        s32 v3 = __builtin_sqrtf(x3 * x3 + x4 * x4) <= 6.0f ? 1 : 0;
        if ((v3 ^ 1) != 0) {
            f32 x5 = sead::Vector3f::zero.x;
            f32 y = sead::Vector3f::zero.y;
            b34.z = sead::Vector3f::zero.z;
            b34.x = x5;
            b34.y = y;
            if (!(x4 > x3)) {
                if (x3 < -x4) {
                    b34.z = -1.0f;
                } else {
                    b34.x = 1.0f;
                }
            } else if (x3 < -x4) {
                b34.x = -1.0f;
            } else {
                b34.z = 1.0f;
            }
            b18.setMul(b34, 2.0f);
            b40 = b18;
            b18.setAdd(*(sead::Vector3f*)(a2 + 0xC), b40);
            z = b18.z;
            b24.x = b18.x;
            b24.z = z;
            b24.y = 0.0f;
            b24.normalize();
            return b24.x;
        }
    }
    return field<f32>(a2, 0xC);
}

// 0 to 1 until topFrame, back to 0 at endFrame.
f32 EnemyDeguRock::calcNeckStretch(s32 frame, s32 topFrame, s32 endFrame, bool* outIsStretching)
{
    if ((u32)topFrame <= (u32)frame) {
        if (outIsStretching) *outIsStretching = false;
        f32 backFrames = (f32)(u32)(endFrame - topFrame);
        f32 backFrame = (f32)(u32)(frame - topFrame);
        return 1.0f - 1.0f / (backFrames * backFrames) * (backFrame * backFrame);
    }
    if (outIsStretching) *outIsStretching = true;
    s32 phase = toInt((f32)frame / (f32)(u32)topFrame * -2147483648.0f) + (s32)(s32)0xC0000000;
    f32* sinCos = &sSinCosTable[((u32)phase >> 0x18) * 4];
    return (*sinCos + sinCos[1] * ((f32)(u32)(phase & 0xFFFFFF) * 5.9604645e-8f) + 1.0f) * 0.5f;
}

// Two lines, 0.7 to the left and right of the neck.
bool EnemyDeguRock::checkWall(s32 angle, LineHit* hit, f32* distance)
{
    s32 b94[25];
    f32 length;
    if ((data_0070A794 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070A794) != 0) {
        sEnemyDeguRockNeckSideAngles[0] = 0x40000000;
        sEnemyDeguRockNeckSideAngles[1] = (s32)(s32)0xC0000000;
    }
    copy<3>(b94, &mJointCallback.mHeadPosition);
    field<f32>(b94, 0x4) = mPosition.y + 1.0f;
    if (distance) {
        length = *distance;
    } else {
        s32 faceJoint = mJointCallback.mFaceJoint;
        nn::math::MTX34Copy((sead::Matrix34f*)((s32)b94 + 0x2C), &mModel->mSkeletonState->mMatrices[faceJoint]);
        f32 dx = field<f32>(b94, 0x0) - field<f32>(b94, 0x38);
        f32 dz = field<f32>(b94, 0x8) - field<f32>(b94, 0x58);
        length = __builtin_sqrtf(dx * dx + dz * dz) + 2.0f;
    }
    if (length > 0.0f) {
        s32 i = 0;
        s32 v3 = i;
        for (;;) {
            makeVector((sead::Vector3f*)((s32)b94 + 0x48), angle + sEnemyDeguRockNeckSideAngles[i], 0.7f);
            field<f32>(b94, 0x4C) = 0.0f;
            ((sead::Vector3f*)((s32)b94 + 0x14))->setAdd(*(sead::Vector3f*)b94, *(sead::Vector3f*)((s32)b94 + 0x48));
            f32 x19 = field<f32>(b94, 0x18);
            f32 x20 = field<f32>(b94, 0x1C);
            field<f32>(b94, 0x30) = field<f32>(b94, 0x14);
            field<f32>(b94, 0x34) = x19;
            field<f32>(b94, 0x38) = x20;
            makeVector((sead::Vector3f*)((s32)b94 + 0x54), angle, length);
            field<f32>(b94, 0x58) = 0.0f;
            ((sead::Vector3f*)((s32)b94 + 32))->setAdd(*(sead::Vector3f*)((s32)b94 + 0x30), *(sead::Vector3f*)((s32)b94 + 0x54));
            copy<3>((void*)((s32)b94 + 0x3C), (void*)((s32)b94 + 32));
            if (castLine(this, (sead::Vector3f*)((s32)b94 + 0x30), (sead::Vector3f*)((s32)b94 + 0x3C), hit, v3, v3, 0xF)) break;
            i++;
            if ((u32)i >= 2) return false;
        }
        return true;
    }
    return false;
}

f32 EnemyDeguRock::getKnockBackRate(EnemyReactionKind reaction, EnemyDamage* damage, s32* frames)
{
    return mIsUpper || reaction != cRT_IceKnockBack ? 1.0f : 2.0f;
}
