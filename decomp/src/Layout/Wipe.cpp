#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerObjectPlace.hpp"
#include "Camera/CameraWorldToCamera.hpp"
#include "Gfx/DirectProjection.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Layout/AnimLayoutLoad.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/GameDrawer.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/MaterialMemory.hpp"
#include "Layout/Wipe.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MenuMgr.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "Types.hpp"

extern s32 data_006F2500;

void Wipe::updateWait()
{
    f32 waitFrames = mWaitFrames;
    if (waitFrames >= 0.0f && (u32)mFrames >= (u32)toUInt(waitFrames)) requestOut();
    mFrames++;
}

bool Wipe::isInDone()
{
    AnimLayoutTrack* tracks;
    AnimLayoutTrack* tracks2;
    AnimLayoutTrack* tracks3;
    AnimLayoutTrack* tracks4;
    s32 isDone = InOutWidget::isInDone();
    if (mFollowsPlayer && mHasCenter) {
        AnimLayout* layout = mLayout;
        s16 inAnim = mInAnim;
        if ((u32)layout->mTrackNum > (u32)inAnim) {
            tracks = &layout->mTracks[inAnim];
            tracks2 = &layout->mTracks[inAnim];
        } else {
            tracks = layout->mTracks;
            tracks2 = layout->mTracks;
        }
        if (tracks->mFrame < tracks2->mEndFrame - 5.0f) updateCenter();
    }
    AnimLayout* layout2 = mLayout;
    s16 inAnim2 = mInAnim;
    if ((u32)layout2->mTrackNum > (u32)inAnim2) {
        tracks3 = &layout2->mTracks[inAnim2];
        tracks4 = &layout2->mTracks[inAnim2];
    } else {
        tracks3 = layout2->mTracks;
        tracks4 = layout2->mTracks;
    }
    if (tracks3->mFrame >= tracks4->mEndFrame - 1.0f) resetCenter();
    f32 inFrames = mInFrames;
    if (inFrames >= 0.0f && (u32)mFrames >= (u32)toUInt(inFrames)) {
        ((LayoutAnim*)&mInMode)->showLastFrame();
        resetCenter();
        isDone = 1;
    }
    mFrames++;
    return isDone;
}

void Wipe::startWait()
{
    LayoutWidget::startWait();
    ((LayoutAnim*)&mInMode)->showLastFrame();
    resetCenter();
    mFrames = 0;
}

void Wipe::startIn()
{
    AnimLayoutTrack* tracks;
    InOutWidget::startIn();
    f32 inFrames = mInFrames;
    if (inFrames > 0.0f) {
        AnimLayout* layout = mLayout;
        s32 inAnim = mInAnim;
        s32 trackNum = layout->mTrackNum;
        s32 index = inAnim;
        if ((u32)trackNum > (u32)index) {
            s32 offset = inAnim * 7;
            inAnim *= 7;
            tracks = (AnimLayoutTrack*)((u8*)layout->mTracks + offset * 8);
        } else {
            tracks = layout->mTracks;
        }
        field<f32>((u32)trackNum > (u32)index ? (u8*)layout->mTracks + inAnim * 8 : (u8*)(layout->mTracks), 0x1C) = tracks->mEndFrame / inFrames;
    }
    ((LayoutAnim*)&mOutMode)->stop();
    mHasCenter = true;
    mFrames = 0;
    updateCenter();
}

void Wipe::resetCenter()
{
    nw::lyt::Pane* picturePane = mPicturePane;
    if (picturePane) {
        nw::lyt::Material* material = picturePane->getMaterial(0);
        field<f32>(material->mMemory, (material->mContentFlags << 0x1E >> 0x19)) = 0.0f;
        material->mFlags &= 0xFB;
        nw::lyt::Pane* picturePane2 = mPicturePane;
        nw::lyt::Material* material7 = picturePane2->getMaterial(0);
        field<f32>(material7->mMemory, (material7->mContentFlags << 0x1E >> 0x19) + 0x4) = 0.0f;
        material7->mFlags &= 0xFB;
    }
    mCenter.x = 0.0f;
    mCenter.y = 0.0f;
    mCenter.z = 0.0f;
    mHasCenter = false;
}

bool Wipe::isOutDone()
{
    AnimLayout* layout;
    s16 outAnim;
    AnimLayoutTrack* tracks;
    s32 isDone = InOutWidget::isOutDone();
    bool hasCenter = mHasCenter;
    if (!mFollowsPlayer) {
        if (hasCenter) goto L19;
    } else if (hasCenter) {
        goto L17;
    }
    layout = mLayout;
    outAnim = mOutAnim;
    tracks = layout->mTracks;
    if ((u32)layout->mTrackNum > (u32)outAnim) tracks = &tracks[outAnim];
    if (tracks->mFrame < 1.0f) goto L19;
L17:;
    updateCenter();
L19:;
    f32 outFrames = mOutFrames;
    if (0.0f <= outFrames && (u32)toUInt(outFrames) <= (u32)mFrames) {
        ((LayoutAnim*)&mOutMode)->showLastFrame();
        isDone = 1;
    }
    mFrames++;
    return isDone;
}

void Wipe::startOut()
{
    AnimLayoutTrack* tracks;
    InOutWidget::startOut();
    f32 outFrames = mOutFrames;
    if (outFrames > 0.0f) {
        AnimLayout* layout = mLayout;
        s32 outAnim = mOutAnim;
        s32 trackNum = layout->mTrackNum;
        s32 index = outAnim;
        if ((u32)trackNum > (u32)index) {
            s32 offset = outAnim * 7;
            outAnim *= 7;
            tracks = (AnimLayoutTrack*)((u8*)layout->mTracks + offset * 8);
        } else {
            tracks = layout->mTracks;
        }
        field<f32>((u32)trackNum > (u32)index ? (u8*)layout->mTracks + outAnim * 8 : (u8*)(layout->mTracks), 0x1C) = tracks->mEndFrame / outFrames;
    }
    ((LayoutAnim*)&mInMode)->stop();
    mFrames = 0;
}

void Wipe::updateCenter()
{
    sead::Vector3f position;
    sead::Vector3f cameraPosition;
    f32 x;
    f32 y;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) {
        if (!mUsesPlayerPosition) {
            sPlayerMgr2->getCenterPosition(&position);
        } else {
            sead::Vector3f* playerPosition = sPlayerMgr2->mPlayerPosition;
            x = playerPosition->x;
            y = playerPosition->y;
            position.z = playerPosition->z;
            position.x = x;
            position.y = y;
        }
        WorldRenderer* sWorldRenderer2 = sWorldRenderer;
        sead::Camera* camera = sWorldRenderer2->getViewCamera();
        sead::DirectProjection* directProjection = sWorldRenderer2->getMainProjection();
        camera->worldPosToCameraPos(&cameraPosition, &position);
        directProjection->project(&mCenter, &cameraPosition);
        f32 centerX = mCenter.x;
        if (centerX < -1.0f) {
            centerX = -1.0f;
        } else if (centerX > 1.0f) {
            centerX = 1.0f;
        }
        mCenter.x = centerX;
        f32 centerY = mCenter.y;
        if (centerY < -1.0f) {
            centerY = -1.0f;
        } else if (centerY > 1.0f) {
            centerY = 1.0f;
        }
        mCenter.y = centerY;
        mHasCenter = true;
    }
}

void Wipe::draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo)
{
    if (mHasCenter) {
        nw::lyt::Pane* picturePane = mPicturePane;
        if (picturePane) {
            nw::lyt::Material* material = picturePane->getMaterial(0);
            f32 x = field<f32>(material->mMemory, (material->mContentFlags << 0x1E >> 0x19) + 0xC);
            nw::lyt::Pane* picturePane2 = mPicturePane;
            nw::lyt::Material* material7 = picturePane2->getMaterial(0);
            field<f32>(material7->mMemory, (material7->mContentFlags << 0x1E >> 0x19)) = mCenter.x * (x * -0.25f);
            material7->mFlags &= 0xFB;
            nw::lyt::Pane* picturePane3 = mPicturePane;
            nw::lyt::Material* material13 = picturePane3->getMaterial(0);
            field<f32>(material13->mMemory, (material13->mContentFlags << 0x1E >> 0x19) + 0x4) = mCenter.y * (x * 0.15f);
            material13->mFlags &= 0xFB;
        }
    }
    LayoutWidget::draw(drawer, drawInfo);
    sead::ListNode* next = mWidgets.mStartEnd.mNext;
    s32 widgetsOffset = mWidgetsOffset;
    for (;;) {
        s32 widget = (s32)((u8*)next + -widgetsOffset);
        if (widget == (s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
        if ((field<s32>(widget, 0x18) & 2) != 0) vcall<void>(widget, 0x10, (s32)drawer, (s32)drawInfo);
        next = (sead::ListNode*)field<s32>(widget, widgetsOffset + 0x4);
    }
}

Wipe* MenuMgr::startWipeOut(bool followsPlayer, bool usesPlayerPosition, f32 inFrames, f32 waitFrames, f32 outFrames)
{
    Wipe* wipe = mWipe;
    wipe->start(followsPlayer, usesPlayerPosition, inFrames, waitFrames, outFrames);
    return wipe;
}

void Wipe::start(bool followsPlayer, bool usesPlayerPosition, f32 inFrames, f32 waitFrames, f32 outFrames)
{
    s8 state = mState;
    s8 nextState = mNextState;
    if (state == 1) {
        if (nextState == 1) return;
    } else if (state == 3 && nextState == 3) {
        return;
    }
    if (nextState != 1) {
        mInFrames = inFrames;
        mWaitFrames = waitFrames;
        mOutFrames = outFrames;
        mFollowsPlayer = followsPlayer;
        mState = 0;
        mNextState = 1;
        mUsesPlayerPosition = usesPlayerPosition;
    }
}

Wipe::Wipe()
    : LayoutWindow(3)
{
    f32 x;
    mCenter.x = 0.0f;
    mCenter.y = 0.0f;
    mCenter.z = 0.0f;
    mHasCenter = false;
    mFollowsPlayer = false;
    mUsesPlayerPosition = true;
    ((void (*)(s32, s32, s32))data_006F2500)((s32)this, (s32)&sWipeLayoutName, 0);
    AnimLayout* layout = mLayout;
    layout->createTracks(2);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Out", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mPriority = 1;
    nw::lyt::Pane* pane = mLayout->findPane("P_Wipe_00");
    if (pane) {
        s32 runtimeTypeInfo = pane->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sPictureTypeInfo) goto L47;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane = NULL;
L47:;
    mPicturePane = pane;
}

void PlayerMgr::getCenterPosition(sead::Vector3f* out)
{
    sead::Matrix34f* centerMatrix = mPlayer->mModel->getCenterMatrix();
    out->x = centerMatrix->m[0][3];
    out->y = centerMatrix->m[1][3];
    out->z = centerMatrix->m[2][3];
}
