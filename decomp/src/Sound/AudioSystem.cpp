#include "Sound/AudioSystem.hpp"

#include "Raw.hpp"
#include "Sound/AudioPlayer.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/AudioResourceLoader.hpp"
#include "Sound/AudioStopperCtr.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void sead::AudioSystem::finalize()
{
    if (mIsInitialized) {
        sead::AudioPlayer* player = mPlayer;
        if (player) player->finalize();
        sead::AudioResourceLoader* resourceLoader = mResourceLoader;
        if (resourceLoader) resourceLoader->vf18();
        if (mModules.mCount != 0) {
            sead::ListNode* next = mModules.mStartEnd.mNext;
            s32 modulesOffset = mModulesOffset;
            for (;;) {
                s32 v5 = (s32)((u8*)next + -modulesOffset);
                if (v5 == (s32)((u8*)this + -mModulesOffset + 0x24)) break;
                vcall<void>(v5, 0x18);
                next = (sead::ListNode*)field<s32>(v5, modulesOffset + 0x4);
            }
        }
        sead::AudioRenderer* renderer = mRenderer;
        if (renderer) renderer->finalize();
        mIsInitialized = false;
    }
}

C_006F762C::~C_006F762C()
{
    ((sead::AudioSystem*)this)->finalize();
    if (field<u8>(this, 0x39) != 0) {
        s32 v3 = field<s32>(this, 0x14);
        if (v3 != 0) {
            vcall<void>(v3, 0xC);
            field<s32>(this, 0x14) = 0;
        }
    }
    if (field<u8>(this, 0x3B) != 0) {
        s32 v6 = field<s32>(this, 0x1C);
        if (v6 != 0) {
            vcall<void>(v6, 0xC);
            field<s32>(this, 0x1C) = 0;
        }
    }
    if (field<u8>(this, 0x3A) != 0) {
        s32 v9 = field<s32>(this, 0x18);
        if (v9 != 0) {
            vcall<void>(v9, 0x4);
            field<s32>(this, 0x18) = 0;
        }
    }
}
