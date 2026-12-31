#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Scene/StageMgr.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void BgmMgr::endPlayerDown()
{
    if ((u8)mStateMachine.mState != 1) return;
    StageMgr* stageMgr = sStageMgr;
    if (stageMgr) {
        Course course = stageMgr->mLocation.mCourse;
        if (course != cCourse_CrossBattle && course != cCourse_TestCrossBattle) {
            mIsPlayerDownEnding = true;
            return;
        }
    }
    ((StateMachine<EnvSoundMgr>*)&mStateMachine)->change(0);
}
