#include "Scene/TaskRenderScene.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrepareSceneHooks.hpp"
#include "Gfx/TaskRender.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void TaskRender::prepareScene()
{
    sWorldRenderer->createModels();
    func_001B8DC8();
}

void TaskRender::setInstance()
{
    if (!sTaskRender) {
        sTaskRender = this;
        mIsInstance = true;
    }
}

void TaskRender::setWorldHidden(bool isHidden, bool hidesEffects)
{
    s32 v;
    s32 v2;
    u32 bits = mDrawSkipFlags[0].mBits;
    u32 bits2 = mDrawSkipFlags[2].mBits;
    u32 bits3 = mDrawSkipFlags[1].mBits;
    mDrawSkipFlags[0].mBits = isHidden ? (s32)(bits | 1) : (s32)(bits & ~1);
    if (isHidden) {
        v = bits3 | 1;
        v2 = bits2 | 1;
    } else {
        v = bits3 & ~1;
        v2 = bits2 & ~1;
    }
    mDrawSkipFlags[1].mBits = v;
    mDrawSkipFlags[2].mBits = v2;
    if (hidesEffects) {
        s32 calcSkipFlags = mCalcSkipFlags;
        mCalcSkipFlags = isHidden ? calcSkipFlags | 4 : calcSkipFlags & ~4;
        u32 bits4 = mDrawSkipFlags[0].mBits;
        mDrawSkipFlags[0].mBits = isHidden ? (s32)(bits4 | 4) : (s32)(bits4 & ~4);
        mDrawSkipFlags[1].mBits = isHidden ? v | 4 : v & ~4;
        mDrawSkipFlags[2].mBits = isHidden ? v2 | 4 : v2 & ~4;
    }
}
