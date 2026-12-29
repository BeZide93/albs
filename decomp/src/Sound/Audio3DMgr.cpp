#include "Sound/Audio3DMgr.hpp"

#include "Heap/DeleteArray.hpp"
#include "Heap/Heap.hpp"
#include "Sound/AudioPlayer.hpp"
#include "Sound/AudioStopperCtr.hpp"
#include "Sound/Sound3DListener.hpp"
#include "Sound/Sound3DManager.hpp"
#include "Sound/SoundArchive.hpp"
#include "Sound/SoundDataManagerCtr.hpp"
#include "Sound/SoundPlayer.hpp"
#include "System/Heap.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "Types.hpp"

sead::Audio3DMgr::Audio3DMgr()
{
    unk4 = 0;
    unk8 = 0;
    mManager = NULL;
    mListener = NULL;
    mBuffer = NULL;
    mManager = new nw::snd::Sound3DManager();
    mListener = new nw::snd::Sound3DListener();
}

nw::snd::Sound3DListener::Sound3DListener()
{
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mInteriorSize = 1.0f;
    mMaxVolumeDistance = 1.0f;
    mUnitDistance = 1.0f;
    mUserParam = 0;
    mUnitBiquadFilterValue = 0.5f;
    mMaxBiquadFilterValue = 1.0f;
    mIsReset = true;
    mListNode.mNext = NULL;
    mListNode.mPrev = NULL;
    mMatrix.m[2][3] = 0.0f;
    mMatrix.m[2][2] = 0.0f;
    mMatrix.m[2][1] = 0.0f;
    mMatrix.m[2][0] = 0.0f;
    mMatrix.m[1][3] = 0.0f;
    mMatrix.m[1][2] = 0.0f;
    mMatrix.m[1][1] = 0.0f;
    mMatrix.m[1][0] = 0.0f;
    mMatrix.m[0][3] = 0.0f;
    mMatrix.m[0][2] = 0.0f;
    mMatrix.m[0][1] = 0.0f;
    mMatrix.m[0][0] = 0.0f;
}

bool nw::snd::Sound3DManager::initialize(nw::snd::SoundArchive* archive, void* buffer, u32 size)
{
    nw::snd::SoundArchivePlayerInfo soundArchivePlayerInfo;
    s32 v;
    if (mIsInitialized == 1) {
        v = 0;
    } else {
        s32 v2 = 0;
        if (archive->readSoundArchivePlayerInfo(&soundArchivePlayerInfo)) v2 = soundArchivePlayerInfo.mWaveSoundCount + (soundArchivePlayerInfo.mSequenceSoundCount + soundArchivePlayerInfo.mStreamSoundCount);
        mParamPool.createImpl(buffer, size, 0x2C);
        unk34 = size - v2 * 0x2C;
        mBufferSize = size;
        v = 1;
        mBuffer = buffer;
        mIsInitialized = v;
    }
    return v;
}

u32 nw::snd::Sound3DManager::getRequiredMemSize(nw::snd::SoundArchive* archive)
{
    nw::snd::SoundArchivePlayerInfo soundArchivePlayerInfo;
    s32 v = 0;
    if (archive->readSoundArchivePlayerInfo(&soundArchivePlayerInfo)) v = soundArchivePlayerInfo.mWaveSoundCount + (soundArchivePlayerInfo.mSequenceSoundCount + soundArchivePlayerInfo.mStreamSoundCount);
    return v * 0x2C;
}

bool nw::snd::Sound3DManager::finalize()
{
    bool isInitialized = mIsInitialized;
    if (isInitialized) {
        mMaxPriorityReduction = 32;
        mPanRange = 0.9f;
        mSonicVelocity = 0.0f;
        mBiquadFilterType = -1;
        mEngine = &sDefaultSound3DEngine;
        while ((s32)mListenerList.mCount != 0) {
            mListenerList.erase(mListenerList.mNode.mPrev);
        }
        mParamPool.destroyImpl(mBuffer, mBufferSize);
        mBuffer = NULL;
        mBufferSize = 0;
        unk34 = 0;
        mIsInitialized = false;
        isInitialized = true;
    }
    return isInitialized;
}

void sead::Audio3DMgr::initialize(sead::AudioSystem* system, sead::Heap* heap)
{
    sead::AudioPlayer* player = system->mPlayer;
    sead::AudioPlayer* audioPlayer = sead::DynamicCast<sead::AudioPlayer>(player);
    nw::snd::SoundArchive* archive = audioPlayer->mDataMgr->getArchive();
    if (archive->isAvailable()) {
        u32 requiredMemSize = mManager->getRequiredMemSize(archive);
        void* p = operator new[](requiredMemSize, heap, 32);
        mBuffer = p;
        if (mManager->initialize(archive, p, requiredMemSize)) {
            nw::snd::Sound3DManager* manager = mManager;
            manager->mListenerList.insert(&manager->mListenerList.mNode, &mListener->mListNode);
        }
    }
}

void sead::Audio3DMgr::finalize()
{
    mManager->finalize();
    void* buffer = mBuffer;
    if (buffer) {
        deleteArray(buffer);
        mBuffer = NULL;
    }
}

void sead::Audio3DMgr::calc()
{

}

s32 sead::Audio3DMgr::vf2C()
{
    return 0;
}
