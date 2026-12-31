#include "Actor/AreaLoad.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/BgmMgrTalkRestore.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "System/SafeString.hpp"
#include "System/TaskRoot.hpp"

void SoundMgr::onCourseChange(StageLocation* location)
{
    if (!mEnvSoundMgr->keepsBgm(location)) {
        if (!mIsDemoSkipped) {
            if (!mBgmMgr->isPlaying(sead::SafeString(sBgmStaffCreditName))) mBgmMgr->stopForStage(0x3C);
        } else {
            mBgmMgr->stopAll(0x3C);
        }
        mBgmMgr->freeWaiting();
    } else if (sSceneMgr->mSceneKind != cSceneKind_Staffroll && mEnvSoundMgr->isIndoors(location)) {
        mBgmMgr->startIndoorVolume(0x3C);
    }
    mSndObjPool->stopForStage(0x1E);
    mSEPlayer->mIsEnabled = false;
    mSourceMgr->disableAll();
    mIsGoingToFileSelect = false;
}

void SoundMgr::setEnvFrontBypass(bool isBypassed)
{
    EnvSoundMgr* envSoundMgr = mEnvSoundMgr;
    envSoundMgr->mSound.setFrontBypass(isBypassed);
    envSoundMgr->mIsFrontBypassed = isBypassed;
}
