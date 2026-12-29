#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Raw.hpp"
#include "Sound/GameAudio3DMgr.hpp"
#include "Sound/GameSound3DEngineAmbient.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "Sound/SoundSource.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void SoundMgr::calculateAmbientParam(s32 soundId, SoundSource* source, nw::snd::SoundAmbientParam* param)
{
    m3DMgr->calculateAmbientParam(soundId, source, param);
}

s32 SoundMgr::playShadowLinkSE2(const sead::SafeString& name, SoundHandle* outHandle)
{
    s32 result;
    EnemyShadowLink* shadowLink = mShadowLink;
    SoundHandle* soundHandle = outHandle;
    if (shadowLink) {
        {
            SoundHandle ownHandle;
            if (!soundHandle) soundHandle = &ownHandle;
            soundHandle->setPlayerId(0x4000008);
            result = mShadowLink->playSE2(name, soundHandle);
        }
        shadowLink = (EnemyShadowLink*)result;
    }
    return (s32)shadowLink;
}
