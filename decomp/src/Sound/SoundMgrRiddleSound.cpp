#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Raw.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void SoundMgr::playRiddleSound(s32 isShort)
{
    if (isShort == 0) {
        mSEPlayer->play(sead::SafeString("SE_S_READ_RIDDLE"));
    } else {
        mSEPlayer->play(sead::SafeString("SE_S_READ_RIDDLE_S"));
    }
    mBgmMgr->lowerForRiddle();
}

s32 SoundMgr::playShadowLinkSE(const sead::SafeString& name, SoundHandle* outHandle)
{
    s32 result;
    EnemyShadowLink* shadowLink = mShadowLink;
    SoundHandle* soundHandle = outHandle;
    if (shadowLink) {
        {
            SoundHandle ownHandle;
            if (!soundHandle) soundHandle = &ownHandle;
            soundHandle->setPlayerId(0x4000008);
            result = mShadowLink->playSE(name, soundHandle);
        }
        shadowLink = (EnemyShadowLink*)result;
    }
    return (s32)shadowLink;
}
