#include "Sound/GameSound3DEngineAmbient.hpp"
#include "Raw.hpp"
#include "Sound/Sound3DActorFinalize.hpp"
#include "Sound/Sound3DEngine.hpp"
#include "Sound/Sound3DManager.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "Types.hpp"

extern u8 data_006F031C[];

nw::snd::Sound3DManager::Sound3DManager()
{
    unk4 = (s32)data_006F031C;
    mParamPool.mNext = NULL;
    mListenerList.mCount = 0;
    mListenerList.mNode.mNext = &mListenerList.mNode;
    mListenerList.mNode.mPrev = &mListenerList.mNode;
    mEngine = &sDefaultSound3DEngine;
    mMaxPriorityReduction = 32;
    mPanRange = 0.9f;
    mSonicVelocity = 0.0f;
    mBiquadFilterType = -1;
    mBuffer = NULL;
    mBufferSize = 0;
    unk34 = 0;
    mIsInitialized = false;
}

s32 nw::snd::Sound3DManager::getAmbientPriority(nw::snd::Sound3DParam* param, u32 soundId)
{
    nw::snd::Sound3DEngine* engine = mEngine;
    s32 v = 0;
    if (engine) v = engine->getAmbientPriority(this, param, soundId);
    return v;
}

void nw::snd::Sound3DManager::updateAmbientParam(nw::snd::Sound3DParam* param, u32 soundId, nw::snd::SoundAmbientParam* ambientParam)
{
    nw::snd::Sound3DEngine* engine = mEngine;
    if (engine) engine->updateAmbientParam(this, param, soundId, ambientParam);
}
