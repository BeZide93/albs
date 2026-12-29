#include "Scene/LoadingFaderParts.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/LoadingWindow.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Scene/FaderBase.hpp"
#include "Scene/LoadingFader.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

void LoadingFader::onFadeChange(s32* change)
{
    s32 change2 = *change;
    if (change2 == 0) {
        LayoutWindow* window = mWindow;
        if ((u8)window->mState == 3 && (u8)window->mNextState == 3) window->requestOut();
    } else if (change2 == 3) {
        LayoutWindow* window2 = mWindow;
        if ((u8)window2->mState == 0 && (u8)window2->mNextState == 0) window2->mNextState = 1;
    }
}

void LoadingFader::startFade()
{
    setFadeFrames(mFadeOutFrames, mWaitFrames, mFadeInFrames);
}

void LoadingFader::drawFade(FaderDrawInfo* info)
{
    s32 color[4];
    RenderViewport* viewport = info->mViewport;
    mGraphicsContext.apply();
    f32 alpha = mRate * 2.0f;
    if (!(alpha < 1.0f)) alpha = 1.0f;
    ((sead::Color4f*)color)->r = 0.0f;
    ((sead::Color4f*)color)->g = 0.0f;
    ((sead::Color4f*)color)->b = 0.0f;
    ((sead::Color4f*)color)->a = alpha;
    drawFill(viewport, ((sead::Color4f*)color));
    if (info->mScreen == 2) return;
    sLayoutMgr->drawTopWindow(mWindow);
}

LoadingFader::LoadingFader(sead::TaskConstructArg* a1)
    : FaderBase(a1, ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("LoadingFader"))->cstr())
{
    mWindow = NULL;
    mFadeOutFrames = 0x28;
    mWaitFrames = 0x78;
    mFadeInFrames = 0x1E;
    LoadingWindow* p2 = new LoadingWindow();
    mWindow = (LayoutWindow*)p2;
    ((LayoutWindow*)p2)->addToDrawList(8);
}

LoadingFader::~LoadingFader()
{

}
