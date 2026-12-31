#include "Raw.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/Sound3DManager.hpp"
#include "Types.hpp"

void nw::snd::Sound3DManager::freeAmbientArg(void* arg, nw::snd::internal::BasicSound* sound)
{
    if (!arg) return;
    mParamPool.freeImpl(arg);
}

void* nw::snd::Sound3DManager::allocAmbientArg(u32 size)
{
    nw::snd::Sound3DManager* sound3DManager = (s32)size == 0x2C ? this : NULL;
    if ((s32)size == 0x2C) {
        sound3DManager = (nw::snd::Sound3DManager*)sound3DManager->mParamPool.allocImpl();
        if (!sound3DManager) {
            sound3DManager = NULL;
        } else {
            sound3DManager->mEngine = NULL;
            sound3DManager->mMaxPriorityReduction = 0;
            sound3DManager->mPanRange = 0.0f;
            sound3DManager->mSonicVelocity = 0.5f;
            field<u8>(sound3DManager, 0x28) = 1;
            field<u8>(sound3DManager, 0x29) = 0;
        }
    }
    return sound3DManager;
}
