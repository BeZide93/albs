#include "Scene/BootLoadFader.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LoadIcon.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Scene/BootLoadFaderTypes.hpp"
#include "Scene/FaderBase.hpp"
#include "System/SafeString.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

void LayoutMgr::removeLoadIcon()
{
    if (!mLoadIcon) return;
    mLoadIcon = NULL;
    sLayoutArchiveMgr->unload(0);
}

void LayoutMgr::closeLoadIcon()
{
    LoadIcon* loadIcon = mLoadIcon;
    if (!loadIcon) return;
    loadIcon->requestClose();
}

void BootLoadFader::onFadeChange(s32* change)
{
    if (*change != 0) return;
    sLayoutMgr->removeLoadIcon();
}

void BootLoadFader::startFade()
{
    setFadeFrames(0x1E, 0x50, 0x1E);
}

void BootLoadFader::drawFade(FaderDrawInfo* info)
{
    s32 color[5];
    RenderViewport* viewport = info->mViewport;
    mGraphicsContext.apply();
    f32 rate = mRate * 2.0f;
    f32 alpha = 1.0f;
    if (rate < alpha) alpha = rate;
    ((sead::Color4f*)color)->r = 0.0f;
    ((sead::Color4f*)color)->g = 0.0f;
    ((sead::Color4f*)color)->b = 0.0f;
    ((sead::Color4f*)color)->a = alpha;
    drawFill(viewport, ((sead::Color4f*)color));
}

void BootLoadFader::updateFade()
{
    if (mFadeState == 2 && mIsNextReady && mWaitEnd <= mFrame) {
        if (sLayoutMgr->isLoadIconShown()) {
            sLayoutMgr->closeLoadIcon();
            mFrame = mWaitEnd - 1;
        }
        if (!sLayoutMgr->isLoadIconHidden()) mFrame = mWaitEnd - 1;
    }
}

BootLoadFader::BootLoadFader(sead::TaskConstructArg* a1)
    : FaderBase(a1, ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("BootLoadFader"))->cstr())
{

}

BootLoadFader::~BootLoadFader()
{

}

bool LayoutMgr::isLoadIconHidden()
{
    LoadIcon* loadIcon = mLoadIcon;
    return loadIcon && ((u8)loadIcon->mState != 0 || (u8)loadIcon->mNextState != 0) ? 0 : 1;
}

bool LayoutMgr::isLoadIconShown()
{
    LoadIcon* loadIcon = mLoadIcon;
    if (loadIcon) loadIcon = (u8)loadIcon->mState != 3 || (u8)loadIcon->mNextState != 3 ? NULL : (LoadIcon*)1;
    return (s32)loadIcon;
}
