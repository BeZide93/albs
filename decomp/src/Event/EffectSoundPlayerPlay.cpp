#include "Actor/Boss/ObjMediumThunder.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerFunctions.hpp"
#include "Effect/EventArgELink.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// The sound is called like the effect, with el_ before it.
void EventPlayer::playEffectSound(xlink::EventArgELink* arg)
{
    xlink::HandleSLink sound;
    if (mSounds) {
        sead::FixedSafeString<64> soundName("el_");
        const char* name = arg->mAsset->mSet->mName;
        const char* stringTop = soundName.mStringTop;
        s32 v = soundName.calcLength();
        s32 v2 = v;
        if (v2 < 0) v2 = 0;
        s32 v3 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(name))->calcLength();
        s32 v4 = soundName.mBufferSize - v2;
        if (v4 <= v3) v3 = v4 - 1;
        if (v3 > 0) {
            memcpy((void*)&stringTop[v2], (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(name))->cstr(), v3);
            s32 v7 = v2 + v3;
            if (v7 > v) ((char*)stringTop)[v7] = 0;
        }
        const char* fullName = soundName.cstr();
        xlink::UserInstanceSLink::searchAndEmit(&sound, mSounds, fullName);
    }
}
