#include "Library/FaderTaskBaseTypes.hpp"
#include "Raw.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "System/AppFramework.hpp"
#include "System/FramebufferState.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

// Nothing comes back while another fade is running.
sead::FaderTaskBase* FaderMgr::startFader(FaderKind kind)
{
    sead::FaderTaskBase* faders2;
    s32 i = 0;
    for (;;) {
        if (mFaders[i]->mFadeState == 0) {
            i++;
            if ((u32)i < 0xF) continue;
            break;
        }
    L1E:;
        faders2 = NULL;
        return faders2;
    }
    if (mColorFades.mCount > 0) goto L1E;
    sead::FaderTaskBase* faders = mFaders[kind];
    vcall<void>(faders, 0x68);
    AppFramework* framework = sSceneMgr->mFramework;
    framework->mClearMask |= 7;
    if (kind == cFaderKind_None) goto L1E;
    faders2 = mFaders[kind];
    return faders2;
}
