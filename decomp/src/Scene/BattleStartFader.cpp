#include "Scene/BattleStartFaderParts.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/WorldCapture.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Heap/Heap.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Menu/SRCStart.hpp"
#include "Menu/ShadowLinkMenu.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/BattleStartFader.hpp"
#include "Scene/CapFaderUraOmote.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/PauseEventDelegate.hpp"
#include "System/SafeString.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

void BattleStartFader::loadResources(sead::Heap* heap)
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

void BattleStartFader::executeTopIn()
{
    SRCStart* start = sMenuMgr->mShadowLinkMenu->mStart;
    if ((s32)mStateMachine.mTimer <= 0xF0) return;
    if ((u8)start->mState != 3 || (u8)start->mNextState != 3) return;
    mStateMachine.change(cState_InfoIn);
}

void BattleStartFader::executeInfoIn()
{
    SRCStart* start = sMenuMgr->mShadowLinkMenu->mStart;
    if ((s32)mStateMachine.mTimer <= 0x19A) return;
    if ((u8)start->mStateMachine.mState != cState_TopIn) return;
    mStateMachine.change(cState_Out);
}

void BattleStartFader::updateCapture()
{
    if (mFadeState == 1 && (u8)mCapture->mStateMachine.mState == cState_TopIn) {
        u8* skipFlags = &sWorldRenderer->mListSkipFlags;
        *skipFlags |= 1;
    }
}

void BattleStartFader::enterOut()
{
    sMenuMgr->mShadowLinkMenu->mStart->requestOut();
}

void BattleStartFader::executeMatAnim()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mIsLoop) return;
    if (!(tracks->mSpeed >= 0.0f)) {
        if (!(tracks->mFrame <= 0.0f)) return;
    } else if (tracks->mFrame != tracks->mEndFrame) {
        return;
    }
    mStateMachine.change(cState_Wait);
}

void BattleStartFader::executeWipeOpen()
{

}

void BattleStartFader::enterTopIn()
{
    sMenuMgr->mShadowLinkMenu->mStart->mNextState = 1;
    sSoundMgr->playLocationBgmNow(true);
}

void BattleStartFader::enterInfoIn()
{
    sMenuMgr->mShadowLinkMenu->mStart->startInfo();
}

void BattleStartFader::startFade()
{
    setFadeFrames(0xA, 2, 0x1E);
    mStateMachine.change(cState_MatAnim);
}

void BattleStartFader::onCaptureFadeChange(s32* change)
{
    AnimRequest request;
    s32 kind = *change;
    if (kind == 0) {
        u8* skipFlags = &sWorldRenderer->mListSkipFlags;
        *skipFlags &= ~1;
        return;
    }
    if (kind == 2) {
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
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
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
        sSoundMgr->playSE(sead::SafeString("SE_S_WARP_CROSS_BATTLE_START"), NULL);
    }
}

void BattleStartFader::enterWipeOpen()
{
    mCalcNode.lock();
    sead::PauseEventDelegate* pauseEventDelegate = mCalcNode.mPauseEventDelegate;
    if (pauseEventDelegate) vcall<void>(pauseEventDelegate, 0x0, (s32)&mCalcNode, 0);
    mCalcNode.mPauseFlag = 0;
    mCalcNode.unlock();
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) field<u8>(sStageMgr2, 0x66) = 0;
}

void BattleStartFader::drawFade(FaderDrawInfo* info)
{
    s32 color[4];
    f32 x;
    u8 fadeState = mFadeState;
    RenderViewport* viewport = info->mViewport;
    s32 v = fadeState;
    if (v != 3) fadeState = info->mScreen;
    if (v == 3 || fadeState == 2) {
        mGraphicsContext.apply();
        f32 alpha = mRate * 2.0f;
        if (!(alpha < 1.0f)) alpha = 1.0f;
        ((sead::Color4f*)color)->r = 0.0f;
        ((sead::Color4f*)color)->g = 0.0f;
        ((sead::Color4f*)color)->b = 0.0f;
        ((sead::Color4f*)color)->a = alpha;
        drawFill(viewport, ((sead::Color4f*)color));
    } else if (mFrame > 0 && (u8)mCapture->mStateMachine.mState == cState_TopIn) {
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
    if ((u8)mStateMachine.mState != cState_WipeOpen) {
        if (mFadeState == 2) {
            mCalcNode.lock();
            sead::PauseEventDelegate* pauseEventDelegate = mCalcNode.mPauseEventDelegate;
            if (pauseEventDelegate) vcall<void>(pauseEventDelegate, 0x0, (s32)&mCalcNode, 1);
            mCalcNode.mPauseFlag = 1;
            mCalcNode.unlock();
            StageMgr* sStageMgr2 = sStageMgr;
            if (sStageMgr2) field<u8>(sStageMgr2, 0x66) = 1;
        }
        if (isCovering()) {
            mStateMachine.execute();
        }
    }
}

void BattleStartFader::executeOut()
{
    SRCStart* start = sMenuMgr->mShadowLinkMenu->mStart;
    if ((s32)mStateMachine.mTimer <= 0 || (u8)start->mState != 0 || (u8)start->mNextState != 0) return;
    mStateMachine.change(cState_WipeOpen);
    start->removeFromDrawList();
}

void BattleStartFader::executeWait()
{
    if ((s32)mStateMachine.mTimer <= 0x3C) return;
    if (!sMenuMgr->mShadowLinkMenu->mStart) return;
    mStateMachine.change(cState_TopIn);
}

BattleStartFader::BattleStartFader(sead::TaskConstructArg* arg)
    : CapFaderUraOmote(arg, "LoadingFader")
{
    mStateMachine.mOwner = NULL;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_MatAnim, "cState_MatAnim", NULL, &BattleStartFader::executeMatAnim, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", NULL, &BattleStartFader::executeWait, NULL);
    mStateMachine.registerState(cState_TopIn, "cState_TopIn", &BattleStartFader::enterTopIn, &BattleStartFader::executeTopIn, NULL);
    mStateMachine.registerState(cState_InfoIn, "cState_InfoIn", &BattleStartFader::enterInfoIn, &BattleStartFader::executeInfoIn, NULL);
    mStateMachine.registerState(cState_Out, "cState_Out", &BattleStartFader::enterOut, &BattleStartFader::executeOut, NULL);
    mStateMachine.registerState(cState_WipeOpen, "cState_WipeOpen", &BattleStartFader::enterWipeOpen, &BattleStartFader::executeWipeOpen, NULL);
}

BattleStartFader::~BattleStartFader()
{

}
