#include "Actor/AreaLoad.hpp"
#include "Library/AudioDataHeap.hpp"
#include "Raw.hpp"
#include "Save/SaveFilePlayer.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/AudioPlayerParts.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/BgmMgrTalkRestore.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/GameAudio3DMgr.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void SoundMgr::unloadGroupsFrom(s32 level)
{
    s32* saved;
    if ((u32)level >= 4) return;
    s32 savedLevel = level;
    if (savedLevel != 0) {
        if (mHeapLevels[savedLevel] <= 0) {
            do {
                savedLevel--;
                if (savedLevel == 0) break;
                saved = &mHeapLevels[safeIndex(savedLevel, 4)];
            } while (*saved <= 0);
        }
    } else {
        mPlayer->mDataHeap->loadState(mHeapLevels[0]);
        mHeapLevels[1] = -1;
        mHeapLevels[2] = -1;
        mHeapLevels[3] = -1;
    }
    mPlayer->mDataHeap->loadState(mHeapLevels[safeIndex(savedLevel, 4)]);
    if (4 - (level + 1) > 0) {
        s32 i = 0;
        s32 levelsLeft = 4 - (level + 1);
        do {
            s32 nextLevel = level + i + 1;
            levelsLeft--;
            i++;
            mHeapLevels[safeIndex(nextLevel, 4)] = -1;
        } while (levelsLeft != 0);
    }
}

void SoundMgr::onStageChange(StageLocation* location)
{
    if (!mEnvSoundMgr->keepsBgm(location)) {
        mBgmMgr->stopAll(0x3C);
        mBgmMgr->freeWaiting();
    } else if (sSceneMgr->mSceneKind != cSceneKind_Staffroll && mEnvSoundMgr->isIndoors(location)) {
        mBgmMgr->startIndoorVolume(0x3C);
    }
    mSndObjPool->stopForStage(0x1E);
    mSEPlayer->mIsEnabled = false;
    mSourceMgr->disableAll();
    mIsGoingToFileSelect = false;
}

void SoundMgr::saveHeapLevel(s32 level)
{
    if ((u32)level >= 4) return;
    s32* heapState = &mHeapLevels[level];
    if (*heapState <= 0) {
        *heapState = mPlayer->mDataHeap->getCurrentLevel();
        if (4 - (level + 1) > 0) {
            s32 i = 0;
            s32 levelsLeft = 4 - (level + 1);
            do {
                s32 nextLevel = level + i + 1;
                levelsLeft--;
                i++;
                mHeapLevels[safeIndex(nextLevel, 4)] = -1;
            } while (levelsLeft != 0);
        }
    }
}

void SoundMgr::keepListenerBased()
{
    m3DMgr->stopScreenBasedInStage();
    mScreenBasedFlags = mScreenBasedFlags & ~1 | 4;
}
