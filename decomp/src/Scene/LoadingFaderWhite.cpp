#include "Scene/LoadingFaderWhite.hpp"

#include "Gfx/RenderViewport.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/LoadingWindow.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Scene/FaderBase.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

void LoadingFaderWhite::startFade()
{
    setFadeFrames(0x28, 2, 0x1E);
}

void LoadingFaderWhite::drawFade(FaderDrawInfo* info)
{
    s32 color[5];
    RenderViewport* viewport = info->mViewport;
    mGraphicsContext.apply();
    f32 alpha = mRate * 2.0f;
    if (!(alpha < 1.0f)) alpha = 1.0f;
    ((sead::Color4f*)color)->r = 0.9f;
    ((sead::Color4f*)color)->g = 0.91f;
    ((sead::Color4f*)color)->b = 0.9f;
    ((sead::Color4f*)color)->a = alpha;
    drawFill(viewport, ((sead::Color4f*)color));
    bool isCovered = isCovering();
    LayoutWindow* window = mWindow;
    s32 state = (u8)window->mState;
    if (!isCovered) {
        if (state == 3 && (u8)window->mNextState == 3) window->requestOut();
    } else if (state == 0 && (u8)window->mNextState == 0) {
        window->mNextState = 1;
    }
}

LoadingFaderWhite::LoadingFaderWhite(sead::TaskConstructArg* arg)
    : FaderBase(arg, ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("LoadingFader"))->cstr())
{
    mWindow = NULL;
    LoadingWindow* window = new LoadingWindow();
    mWindow = (LayoutWindow*)window;
    ((LayoutWindow*)window)->addToDrawList(8);
}

LoadingFaderWhite::~LoadingFaderWhite()
{

}
