#include "Actor/Enemy/ShadowLinkTornadeRod.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/Enemy/ShadowLinkWeaponTypes.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjTornade.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/SinCos.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// For Shadow Link: moves the collider to the layer of the enemies' attacks.
void ObjTornade::becomeEnemyAttack()
{
    sCollisionMgr->removeCollider(&mCollider);
    sCollisionMgr->addCollider(&mCollider, 3);
    mCollider.mAttr.unk12 = 0x1F00;
}

void ShadowLinkTornadeRod::loadModel()
{
    s32 modelArg[15];
    sead::Heap* prevHeap;
    sead::Heap* heap = unk8.mHeap;
    if (!heap) {
        prevHeap = (sead::Heap*)1;
    } else {
        prevHeap = sHeapMgr->setCurrentHeap(heap);
    }
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    ModelData* modelData = modelResources->getItemModel(8, (u8)mLevel, 0);
    new (((ModelCreateArg*)modelArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)modelArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelArg)->mModelData = modelData;
    ((ModelCreateArg*)modelArg)->mSource = NULL;
    ((ModelCreateArg*)modelArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelArg)->unk1D = 0;
    ((ModelCreateArg*)modelArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelArg)->unk2C = 0;
    ((ModelCreateArg*)modelArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelArg)->unk28 = 0;
    ((ModelCreateArg*)modelArg)->mModelKind = 1;
    ((ModelCreateArg*)modelArg)->mFlags = 1;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)modelArg));
    mModel = actorModel;
    setModelLighting(actorModel, 1);
    void* p = operator new(0xA8);
    void* p2 = p;
    if (p2) {
        ActorProfile::get(cActorId_EnemyShadowLink);
        new (p2) Animator(1, sEmptyString, 1);
        p = p2;
    }
    mAnimator = (Animator*)p;
    ModelResource* modelResource = modelResources->loadItemModel(8, (u8)mLevel);
    mAnimator->loadResource_00169688(0, "Tornado_Attack", modelResource);
    mAnimator->createBuffers(-1, -1, mModel);
    mModel->mTiltBackRate = 0.0f;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    EnemyShadowLink* owner = mOwner;
    s32 joint = owner->mLinkModel.mLeftHandJoint;
    copyMatrix(&model->mMatrix, &owner->mLinkModel.mModel->mSkeletonState->mMatrices[joint]);
    mModel->updateMatrix();
    mStateMachine.change(cState_Wait);
    sead::Heap* heap3 = prevHeap;
    mHasAttacked = false;
    if ((u32)(s32)prevHeap == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap3);
}

void ShadowLinkTornadeRod::onPutAway()
{
    mStateMachine.change(cState_Wait);
    mHasAttacked = false;
}

// At frame 10 of the swing the whirlwind appears.
void ShadowLinkTornadeRod::executeAttack()
{
    if (mHasAttacked) return;
    EnemyShadowLink* owner = mOwner;
    f32* frameNow = &owner->mLinkModel.mUpperAnimator->mTracks->mFrame;
    f32 frame = *frameNow;
    f32 prevFrame = frameNow[1];
    f32 endFrame = frameNow[3];
    if (!(prevFrame <= frame)) {
        if (!(endFrame <= prevFrame)) {
            if ((!(10.0f > prevFrame) || !(10.0f <= endFrame)) && !(10.0f <= frame)) return;
        } else if (!(10.0f <= frame)) {
            return;
        }
    } else {
        if (!(prevFrame < 10.0f)) return;
        if (!(frame >= 10.0f)) return;
    }
    mHasAttacked = true;
    ObjTornade* objTornade = ObjTornade::create(owner->mId, &owner->mPosition, owner->mAngle, mLevel >= 2 ? 1 : 0);
    if (!objTornade) return;
    objTornade->becomeEnemyAttack();
}

void ShadowLinkTornadeRod::updateModel()
{
    copyVisibility(mModel);
    copyColors(mModel);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    EnemyShadowLink* owner = mOwner;
    s32 leftHandJoint = owner->mLinkModel.mLeftHandJoint;
    copyMatrix(&model->mMatrix, &owner->mLinkModel.mModel->mSkeletonState->mMatrices[leftHandJoint]);
    mModel->updateMatrix();
}

void ShadowLinkTornadeRod::enterWait()
{

}

void ShadowLinkTornadeRod::exitAttack(s32 next)
{

}

void ShadowLinkTornadeRod::enterAttack()
{
    AnimRequest request;
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    if (mOwner->mWeapons.mTornadeRod.mLevel < 2) {
        sSoundMgr->playShadowLinkSE("SE_PL_TornadeRod_BLOWUP", NULL);
        return;
    }
    sSoundMgr->playShadowLinkSE("SE_PL_TornadeRod_BLOWUP_Lv2", NULL);
}

void ShadowLinkTornadeRod::setModelVisible(bool isVisible)
{
    mModel->setVisible(isVisible);
}

void ShadowLinkTornadeRod::update()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
}

void ShadowLinkTornadeRod::onTakeOut()
{
    mStateMachine.change(cState_Wait);
}

void ShadowLinkTornadeRod::use(s16 action)
{
    mStateMachine.change(cState_Attack);
}

void ShadowLinkTornadeRod::executeWait()
{

}

ShadowLinkTornadeRod::ShadowLinkTornadeRod(EnemyShadowLink* owner)
    : ShadowLinkWeapon(owner)
{
    mModel = NULL;
    mAnimator = NULL;
    mHasAttacked = false;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ShadowLinkTornadeRod::enterWait, &ShadowLinkTornadeRod::executeWait, NULL);
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ShadowLinkTornadeRod::enterAttack, &ShadowLinkTornadeRod::executeAttack, &ShadowLinkTornadeRod::exitAttack);
}
