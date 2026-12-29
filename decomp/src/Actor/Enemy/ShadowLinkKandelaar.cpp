#include "Actor/Enemy/ShadowLinkKandelaar.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Enemy/ShadowLinkWeaponKind.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/HitKind.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/EffectLightKind.hpp"
#include "Gfx/H3dPose.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/AngleTables.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void ShadowLinkKandelaar::loadModel()
{
    s32 createArg[15];
    sead::Heap* prevHeap;
    sead::Heap* heap = unk8.mHeap;
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    if (!heap) {
        prevHeap = (sead::Heap*)1;
    } else {
        prevHeap = sHeapMgr->setCurrentHeap(heap);
    }
    ModelData* itemModel = modelResources->getItemModel(9, (u8)mLevel, 0);
    new (((ModelCreateArg*)createArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)createArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)createArg)->mModelData = itemModel;
    ((ModelCreateArg*)createArg)->mSource = NULL;
    ((ModelCreateArg*)createArg)->mSharesMaterials = true;
    ((ModelCreateArg*)createArg)->unk1D = 0;
    ((ModelCreateArg*)createArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)createArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)createArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)createArg)->unk2C = 0;
    ((ModelCreateArg*)createArg)->unk39 = 0xC4;
    ((ModelCreateArg*)createArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)createArg)->unk28 = 0;
    ((ModelCreateArg*)createArg)->mModelKind = 1;
    ((ModelCreateArg*)createArg)->mFlags = 1;
    mModel = createActorModel(((ModelCreateArg*)createArg));
    ActorProfile::get(cActorId_PlayerObject);
    mAnimator = new Animator(1, sEmptyString, 1);
    ModelResource* modelResource = modelResources->loadItemModel(9, (u8)mLevel);
    mAnimator->loadResource_00169688(0, "Kandelaar_Attack", modelResource);
    mAnimator->createBuffers(-1, -1, NULL);
    setModelLighting(mModel, 1);
    H3dSkeletonState* skeletonState = mModel->mSkeletonState;
    s32 rotationJoint = mModel->findJoint("Rot_jnt");
    H3dBoneTransform* transform = &skeletonState->mTransforms[rotationJoint];
    transform->mFlags |= 16;
    mModel->mJointCallback = &mJointCallback;
    s32 joint = mModel->findJoint("Rot_jnt");
    mJoint = joint;
    mJointCallback.mJoint = joint;
    mCollider.mAttr.mHitKind = cHitKind_Lantern;
    mCollider.mAttr.mDamageKind = 0;
    mCollider.mAttr.mElement = 1;
    if (mLevel > 1) {
        mCollider.mAttr.mDamage = 8;
    } else {
        mCollider.mAttr.mDamage = 1;
    }
    mModel->mTiltBackRate = 0.0f;
    updateSwing();
    mStateMachine.change(cState_Wait);
    if (mOwner->mWeapons.hasWeapon(cShadowLinkWeapon_Kandelaar)) {
        mIsUsed = true;
    } else {
        mIsUsed = false;
    }
    sead::Heap* heap3 = prevHeap;
    if ((u32)(s32)prevHeap == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap3);
}

void ShadowLinkKandelaar::onPutAway()
{
    mStateMachine.change(cState_Wait);
}

void ShadowLinkKandelaar::executeAttack()
{
    sead::Vector3f handPosition;
    s32 lightId;
    f32 x;
    EnemyShadowLink* owner = mOwner;
    s32 rightHandJoint = owner->mLinkModel.mRightHandJoint;
    sead::Matrix34f* handMatrix = &owner->mLinkModel.mModel->mSkeletonState->mMatrices[rightHandJoint];
    handPosition.x = handMatrix->m[0][3];
    handPosition.y = handMatrix->m[1][3];
    handPosition.z = handMatrix->m[2][3];
    EffectLight* effectLight = sLightMgr->mEffectLight;
    lightId = mOwner->mId;
    effectLight->setPosition(cEffectLightKind_Kandelaar, &lightId, &handPosition);
    AnimTrack* tracks = mOwner->mLinkModel.mUpperAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_Wait);
    }
}

void ShadowLinkKandelaar::updateModel()
{
    mModel->setVisible(mIsUsed);
    if (!mIsUsed) {
        mSwing.mAngle = 0;
        mSwing.mVelocity = 0;
        return;
    }
    if (mModel->mIsVisible) {
        mAnimator->update();
        mAnimator->apply(mModel, 0);
    }
    copyVisibility(mModel);
    copyColors(mModel);
    updateSwing();
}

void ShadowLinkKandelaar::enterWait()
{

}

void ShadowLinkKandelaar::exitAttack(s32 next)
{
    AnimRequest request;
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mTrackBuffer[0].mAnim = -1;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mBlendFrames = 0;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->setRequest(&request);
    ActorModel* model = mModel;
    resetPose(model->mModelData->mModel, model->mSkeletonState);
    sCollisionMgr->removeCollider(&mCollider);
}

void ShadowLinkKandelaar::enterAttack()
{
    AnimRequest request;
    s32 lightId[2];
    sead::Vector3f handPosition;
    f32 x;
    request.mTrackNumMax = 3;
    request.mBlendFrames = 0xA;
    request.mTracks = &request.mTrackBuffer[0];
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    Animator* animator = mAnimator;
    s32 i = 0;
    if (animator->mTrackNum > 0) {
        do {
            AnimTrack* tracks = animator->mTracks;
            if ((u32)animator->mTrackNum > (u32)i) tracks = &tracks[i];
            f32* track = &tracks->mFrame;
            if (!(1.0f >= 0.0f) && 0.0f == 0.0f) {
                f32 p2 = track[3];
                track[1] = p2;
                *track = p2;
            } else {
                track[1] = 0.0f;
                *track = 0.0f;
            }
            i++;
            track[2] = 1.0f;
            track[4] = 0.0f;
            tracks->mIsFrameSet = true;
            tracks->mIsNew = true;
        } while (animator->mTrackNum > i);
    }
    EnemyShadowLink* owner = mOwner;
    s32 rightHandJoint = owner->mLinkModel.mRightHandJoint;
    sead::Matrix34f* handMatrix = &owner->mLinkModel.mModel->mSkeletonState->mMatrices[rightHandJoint];
    handPosition.x = handMatrix->m[0][3];
    handPosition.y = handMatrix->m[1][3];
    handPosition.z = handMatrix->m[2][3];
    EffectLight* effectLight = sLightMgr->mEffectLight;
    field<s32>(lightId, 0x0) = mOwner->mId;
    effectLight->start(cEffectLightKind_Kandelaar, (s32*)lightId, &handPosition);
    sCollisionMgr->addCollider(&mCollider, 3);
    if (mLevel < 2) {
        sSoundMgr->playShadowLinkSE("SE_PL_Kandelaar_SWING", NULL);
        return;
    }
    sSoundMgr->playShadowLinkSE("SE_PL_Kandelaar_SWING_Lv2", NULL);
}

void ShadowLinkKandelaar::updateSwing()
{
    sead::Vector3f localMove;
    sead::Vector3f move;
    s32 targetAngle[2];
    s32 angle;
    sead::Matrix34f* parentMatrix;
    f32 x;
    H3dBoneTransform* transform = &mModel->mSkeletonState->mTransforms[mJoint];
    transform->mFlags |= 16;
    mModel->mJointCallback = &mJointCallback;
    mPrevJointPosition = mJointPosition;
    EnemyShadowLink* owner = mOwner;
    ActorModel* model = owner->mLinkModel.mModel;
    if ((u8)mStateMachine.mState == cState_Attack) {
        s32 rightHandJoint = owner->mLinkModel.mRightHandJoint;
        parentMatrix = &model->mSkeletonState->mMatrices[rightHandJoint];
    } else {
        s32 centerJoint = owner->mLinkModel.mCenterJoint;
        parentMatrix = &model->mSkeletonState->mMatrices[centerJoint];
    }
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    copyMatrix(&model2->mMatrix, parentMatrix);
    mModel->updateMatrix();
    if (mModel->mIsVisible) {
        move.setSub(mJointPosition, mPrevJointPosition);
        localMove = move;
        rotateY(&localMove, -mOwner->mAngle);
        ShadowLinkModel* shadowLinkModel = &mOwner->mLinkModel;
        if (shadowLinkModel->isAnim(0xA) || shadowLinkModel->isAnim(0xB) || shadowLinkModel->isAnim(0xC)) {
            f32 prevVelocityX = mPrevVelocity.x;
            f32 prevVelocityY = mPrevVelocity.y;
            f32 prevVelocityZ = mPrevVelocity.z;
            EnemyShadowLink* owner2 = mOwner;
            f32 velocityX = owner2->mVelocity.x;
            f32 velocityZ = owner2->mVelocity.z;
            f32 speedDiff = __builtin_sqrtf(prevVelocityX * prevVelocityX + prevVelocityY * prevVelocityY + prevVelocityZ * prevVelocityZ) - __builtin_sqrtf(velocityX * velocityX + velocityZ * velocityZ);
            if (-0.01f <= speedDiff && 0.01f >= speedDiff) localMove.y *= 5.0f;
        }
        f32 downMove = localMove.y + 0.2f;
        f32 sideMove = localMove.z;
        if (downMove == 0.0f && sideMove == 0.0f) {
            angle = 0;
        } else if (!(downMove >= 0.0f)) {
            if (!(sideMove >= 0.0f)) {
                if (!(downMove <= sideMove)) {
                    angle = (s32)(s32)0xC0000000 - atanTable(downMove / sideMove);
                } else {
                    angle = atanTable(sideMove / downMove) + (s32)(s32)0x80000000;
                }
            } else if (!(-downMove >= sideMove)) {
                angle = atanTable(-downMove / sideMove) + 0x40000000;
            } else {
                angle = (s32)(s32)0x80000000 - atanTable(sideMove / -downMove);
            }
        } else if (!(sideMove >= 0.0f)) {
            if (!(downMove >= -sideMove)) {
                angle = atanTable(downMove / -sideMove) + (s32)(s32)0xC0000000;
            } else {
                angle = -atanTable(-sideMove / downMove);
            }
        } else if (!(downMove >= sideMove)) {
            angle = 0x40000000 - atanTable(downMove / sideMove);
        } else {
            angle = atanTable(sideMove / downMove);
        }
        field<s32>(targetAngle, 0x0) = angle;
        mSwing.update((s32*)targetAngle, 0.1f, 0.85f);
    }
    EnemyShadowLink* owner3 = mOwner;
    mPrevVelocity = owner3->mVelocity;
    f32 m = parentMatrix->m[2][3];
    f32 y2 = mOwner->mPosition.y;
    mShape.mPosition.x = parentMatrix->m[0][3];
    mShape.mPosition.y = y2;
    mShape.mPosition.z = m;
    mShape.mRadius = 0.5f;
    mShape.update();
}

void ShadowLinkKandelaar::setModelVisible(bool isVisible)
{
    mModel->setVisible(isVisible);
}

void ShadowLinkKandelaar::update()
{
    if (mIsUsed) {
        mStateMachine.execute();
    }
}

void ShadowLinkKandelaar::onTakeOut()
{
    mStateMachine.change(cState_Attack);
}

void ShadowLinkKandelaar::use(s16 action)
{
    mStateMachine.change(cState_Attack);
    mIsUsed = true;
}

void ShadowLinkKandelaar::executeWait()
{

}

ShadowLinkKandelaar::ShadowLinkKandelaar(EnemyShadowLink* owner)
    : ShadowLinkWeapon(owner)
{
    s32 ownerId;
    f32 x;
    mJointCallback.mOwner = this;
    mJointCallback.mJoint = -1;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mAnimator = NULL;
    mIsUsed = false;
    mJoint = 0;
    mSwing.mAngle = 0;
    mSwing.mVelocity = 0;
    mJointPosition.x = 0.0f;
    mJointPosition.y = 0.0f;
    mJointPosition.z = 0.0f;
    mPrevJointPosition.x = 0.0f;
    mPrevJointPosition.y = 0.0f;
    mPrevJointPosition.z = 0.0f;
    mPrevVelocity.x = 0.0f;
    mPrevVelocity.y = 0.0f;
    mPrevVelocity.z = 0.0f;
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
    mShape.mType = cCollisionShapeType_Sphere;
    mShape.mRadius = 0.0f;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkKandelaar::enterWait, &ShadowLinkKandelaar::executeWait, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkKandelaar::enterAttack, &ShadowLinkKandelaar::executeAttack, &ShadowLinkKandelaar::exitAttack);
    mStateMachine.change(cState_Wait);
    mShape.mFlags |= 0x40000;
    mCollider.mShape = &mShape;
    ownerId = mOwner->mId;
    mCollider.setOwner(&ownerId);
}
