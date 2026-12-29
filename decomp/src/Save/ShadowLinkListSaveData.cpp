#include "Library/Crc32.hpp"
#include "Math/Crc.hpp"
#include "Menu/CtpkFile.hpp"
#include "Net/ShadowLinkListSaveData.hpp"
#include "Net/ShadowLinkSaveData.hpp"
#include "Raw.hpp"
#include "Sound/GameAudio3DMgr.hpp"
#include "Sound/GameSound3DEngine.hpp"
#include "Types.hpp"

void ShadowLinkListSaveData::reset()
{
    __aeabi_memclr(this, 0x600);
    s32 i = 0;
    s32 count = i;
    do {
        count += 2;
        ShadowLinkSaveData* nextEntry = &mEntries[i + 1];
        mEntries[i].mRoom = -1;
        i += 2;
        nextEntry->mRoom = -1;
    } while (count < 0x14);
    mChecksum = calcCrc32(this, 0x5FC);
}

void GameAudio3DMgr::setFxSend_00256870(s32 frames, f32 value)
{
    mEngine->setDefaultFxSend(frames, value);
}

void GameSound3DEngine::setDefaultFxSend(s32 frames, f32 send)
{
    mFxSend.set(frames, send);
    mDefaultFxSend = send;
    if (frames == 0) mBaseFxSend = send;
}
