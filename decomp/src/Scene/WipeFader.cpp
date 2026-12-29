#include "Scene/WipeFader.hpp"

#include "Gfx/RenderViewport.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/Wipe.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Scene/FaderBase.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

void WipeFader::startFade()
{
    setFadeFrames(0x55, 2, 0xF);
}

void WipeFader::drawFade(FaderDrawInfo* info)
{
    s32 color[4];
    if (info->mScreen == 2) {
        RenderViewport* viewport = info->mViewport;
        f32 alpha = mRate * 2.0f;
        if (alpha < 0.0f) {
            alpha = 0.0f;
        } else if (alpha > 1.0f) {
            alpha = 1.0f;
        }
        ((sead::Color4f*)color)->r = 0.0f;
        ((sead::Color4f*)color)->g = 0.0f;
        ((sead::Color4f*)color)->b = 0.0f;
        ((sead::Color4f*)color)->a = alpha;
        drawFill(viewport, ((sead::Color4f*)color));
    } else {
        if (mFadeState == 1) {
            Wipe* wipe = mWipe;
            if (!wipe) return;
            wipe->close();
        }
        if (mFadeState == 3) {
            Wipe* wipe2 = mWipe;
            if (wipe2) wipe2->open();
        }
    }
}

WipeFader::WipeFader(sead::TaskConstructArg* arg)
    : FaderBase(arg, ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("TaskCircleWipe"))->cstr())
{
    mWipe = NULL;
    Wipe* wipe_ = new Wipe();
    mWipe = wipe_;
    ((LayoutWindow*)wipe_)->addToDrawList(8);
}

WipeFader::~WipeFader()
{

}

void Wipe::open()
{
    s8 state = mState;
    Wipe* nextState = (Wipe*)mNextState;
    if (state == 4) {
        if ((u32)(s32)nextState == (u32)4) return;
    } else if (state == 0 && !nextState) {
        return;
    }
    if ((u32)(s32)nextState != (u32)4) {
        mState = 3;
        mNextState = 3;
        nextState = this;
        nextState->requestOut();
        mInFrames = -1.0f;
        mWaitFrames = -1.0f;
        mOutFrames = -1.0f;
    }
}

void Wipe::close()
{
    s8 state = mState;
    s8 nextState = mNextState;
    if (state == 1) {
        if (nextState == 1) return;
    } else if (state == 3 && nextState == 3) {
        return;
    }
    if (nextState != 1) {
        mState = 0;
        mNextState = 1;
        mInFrames = -1.0f;
        mWaitFrames = -1.0f;
        mOutFrames = -1.0f;
    }
}
