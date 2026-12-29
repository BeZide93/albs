#include "Actor/Actor.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundSource.hpp"
#include "Sound/SoundSourceFactory.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

extern u8 data_006DA4D4[];

void Actor::addSoundSource(SoundSource* source)
{
    if (!source) return;
    mSoundSources.mStartEnd.insertFront((sead::ListNode*)((u8*)source + mSoundSourcesOffset));
    mSoundSources.mCount++;
}

SoundSource* SoundSourceFactory::create()
{
    SoundSource* soundSource;
    Actor* actor = mActor;
    SoundMgr* sSoundMgr2 = sSoundMgr;
    if (!actor) {
        soundSource = sSoundMgr2->getFreeSource(NULL);
        if (!soundSource) return soundSource;
    } else {
        soundSource = sSoundMgr2->getFreeSource(actor);
        if (!soundSource) return soundSource;
        mActor->addSoundSource(soundSource);
    }
    soundSource->mIsUsed = true;
    return soundSource;
}

void SoundSourceFactory::release(SoundSource* source)
{
    if (source) source->mIsUsed = false;
}

SoundSourceFactory::SoundSourceFactory(EventPlayerHost* host, Actor* actor)
    : mDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    field<s32>(this, 0x4) = (s32)data_006DA4D4;
    mHost = host;
    mActor = actor;
}

SoundSourceFactory::~SoundSourceFactory()
{

}

sead::Matrix34f* SoundSourceFactory::getMatrix(const char* boneName)
{
    EventPlayerHost* host = mHost;
    return (sead::Matrix34f*)host->getJointMatrix(boneName);
}
