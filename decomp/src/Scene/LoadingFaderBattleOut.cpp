#include "Scene/LoadingFaderBattleOut.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/TaskRender.hpp"
#include "Gfx/WorldCapture.hpp"
#include "Heap/Heap.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/CapFaderUraOmote.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

void LoadingFaderBattleOut::loadResources(sead::Heap* heap)
{
    loadModel("BattleChange.bch", heap);
    ModelResource* resource = mModel->mModelData->mResource;
    mAnimator = new Animator(1, "BattleChange", 1);
    mAnimator->loadResource_00169688(0, "BattleChange", resource);
    mAnimator->createBuffers(-1, -1, mModel);
    mMaterialAnimator = new Animator(1, "MatBattleChange", 1);
    mMaterialAnimator->loadResource(0, "BattleChange", resource);
    mMaterialAnimator->createBuffers(-1, -1, mModel);
}

void LoadingFaderBattleOut::updateCapture()
{
    if (mFadeState != 1) return;
    if ((u8)mCapture->mStateMachine.mState == 2) {
        sTaskRender->setWorldHidden(true, true);
        sStageMgr->mUpdatesActors = false;
    }
}

void LoadingFaderBattleOut::startFade()
{
    setFadeFrames(0x50, 5, 0x50);
}

void LoadingFaderBattleOut::onCaptureFadeChange(s32* change)
{
    AnimRequest request;
    s32 state = *change;
    if (state != 2) {
        if (state == 0) {
            sTaskRender->setWorldHidden(false, true);
            sStageMgr->mUpdatesActors = true;
        }
        return;
    }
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
    request.mTracks = &request.mTrackBuffer[0];
    request.mTrackNumMax = 3;
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mMaterialAnimator->play(&request);
    sSoundMgr->playSE(sead::SafeString("SE_S_WARP_CROSS_BATTLE_END"), NULL);
}

void LoadingFaderBattleOut::drawFade(FaderDrawInfo* info)
{
    s32 color[4];
    f32 x;
    u8 fadeState = mFadeState;
    RenderViewport* viewport = info->mViewport;
    s32 state = fadeState;
    if (state != 3) fadeState = info->mScreen;
    if (state == 3 || fadeState == 2) {
        mGraphicsContext.apply();
        f32 alpha = mRate * 2.0f;
        if (!(alpha < 1.0f)) alpha = 1.0f;
        ((sead::Color4f*)color)->r = 0.0f;
        ((sead::Color4f*)color)->g = 0.0f;
        ((sead::Color4f*)color)->b = 0.0f;
        ((sead::Color4f*)color)->a = alpha;
        drawFill(viewport, ((sead::Color4f*)color));
    } else if (mFrame > 0 && (u8)mCapture->mStateMachine.mState == 2) {
        if (fadeState == 0) {
            mAnimator->update();
            mAnimator->apply(mModel, 0);
            mMaterialAnimator->update();
            mMaterialAnimator->apply(mModel, 0);
            ActorModel* model = mModel;
            model->mFlags |= 0x40000000;
            model->mScale.x = 4000.0f;
            model->mScale.y = 4000.0f;
            model->mScale.z = 4000.0f;
            mModel->updateMatrix();
        }
        drawModel(info->mScreen);
    }
}

LoadingFaderBattleOut::LoadingFaderBattleOut(sead::TaskConstructArg* arg)
    : CapFaderUraOmote(arg, "LoadingFaderBattleOut")
{
    mMaterialAnimator = NULL;
}

LoadingFaderBattleOut::~LoadingFaderBattleOut()
{

}
