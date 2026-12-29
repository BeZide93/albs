#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Raw.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/SafeString.hpp"

void SoundMgr::playPlayerSE(const sead::SafeString& name, SoundHandle* outHandle)
{
    ActorBase* playerActor = mPlayerActor;
    if (!playerActor) return;
    ((Actor*)playerActor)->playSE2(name, outHandle);
}
