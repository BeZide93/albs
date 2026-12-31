#include "Sound/EnvSoundMgrStates.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/StageInfo.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/StageSoundKind.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern const char* sLocationBgmEscape;
extern u8 sEnvSoundStates[37];

// The dungeons have states of their own; everywhere else the sound kind of the stage decides.
void EnvSoundMgr::updateLocation(bool isStageSwitch)
{
    StageMgr* sStageMgr2 = sStageMgr;
    Course course = sStageMgr2->mLocation.mCourse;
    if (isStageSwitch) {
        mPrevLocation = mLocation;
        mLocation = sStageMgr2->mLocation;
        mPrevKind = mKind;
        StageInfo* stageInfo = sMapMgr->getStageInfo(sStageMgr2->mLocation.mCourse, sStageMgr2->mLocation.mStage);
        mKind = stageInfo->mSoundKind;
    }
    if (course == cCourse_DungeonHera) {
        ((StateMachine<EnvSoundMgr>*)this)->change(5);
    } else {
        if (course > cCourse_DungeonHera) {
            if (course == cCourse_DungeonCastle) {
                ((StateMachine<EnvSoundMgr>*)this)->change(6);
                goto LAA;
            }
            if (course != cCourse_TestDemo) goto L28;
        } else if (course != cCourse_Demo) {
            if (course == cCourse_DungeonEast) {
                ((StateMachine<EnvSoundMgr>*)this)->change(3);
                goto LAA;
            }
            if (course != cCourse_DungeonWind) goto L28;
            ((StateMachine<EnvSoundMgr>*)this)->change(4);
            goto LAA;
        }
        ((StateMachine<EnvSoundMgr>*)this)->change(2);
        goto LAA;
    L28:;
        StageSoundKind kind = mKind;
        if (kind == cStageSoundKind_SagePlace) {
            sSoundMgr->endScreenBasedSound();
            SoundMgr* sSoundMgr2 = sSoundMgr;
            sSoundMgr2->mScreenBasedFlags |= 4;
        } else if (kind == cStageSoundKind_Stadium) {
            sSoundMgr->keepListenerBased();
            SoundMgr* sSoundMgr3 = sSoundMgr;
            sSoundMgr3->mScreenBasedFlags |= 4;
        }
        s8 state = mStateMachine.mState;
        u8 newState = sEnvSoundStates[mKind];
        if (state != newState) {
            if (state != -1) {
                StateMachine<EnvSoundMgr>::Exit* exit = mStateMachine.mExit;
                if (field<s32>(exit, state * 8) == 0) {
                    s32 exitAdjust = field<s32>(exit, state * 8 + 0x4);
                    if ((exitAdjust & 1) == 0 || exitAdjust == 0) goto L73;
                }
                (mStateMachine.mOwner->*exit[state])(newState);
            }
        L73:;
            EventPlayer* events = mStateMachine.mEvents;
            s32 state2 = (u8)mStateMachine.mState;
            mStateMachine.mState = newState;
            mStateMachine.mTimer = 0;
            mStateMachine.mPrevState = state2;
            if (events) {
                s8 state3 = mStateMachine.mState;
                const char* stateName = ((u32)field<s32>(this, 0x8) <= (u32)state3 ? (sead::SafeString*)field<s32>(this, 0xC) : (sead::SafeString*)(field<s32>(this, 0xC) + state3 * 0x24))->cstr();
                mStateMachine.mEvents->start(stateName);
            }
            s8 enteredState = mStateMachine.mState;
            StateMachine<EnvSoundMgr>::Enter* enter = mStateMachine.mEnter;
            if (field<s32>(enter, enteredState * 8) == 0) {
                s32 enterAdjust = field<s32>(enter, enteredState * 8 + 0x4);
                if ((enterAdjust & 1) == 0 || enterAdjust == 0) goto LAA;
            }
            (mStateMachine.mOwner->*enter[enteredState])();
        }
    }
LAA:;
    mIsForestSoundPlaying = 0;
}

void EnvSoundMgr::executeZoraSpring()
{
    sSoundMgr->holdEnvSound("SE_ENV_ZORA_SPRING", NULL);
}

void SoundMgr::addKeptCourse(Course course)
{
    mEnvSoundMgr->addKeptCourse(course);
}

void EnvSoundMgr::addKeptCourse(Course course)
{
    if (course == (Course)-1) {
        mKeptCourses[0].mBits = -1;
        mKeptCourses[1].mBits = -1;
        mKeptCourses[2].mBits = -1;
    } else {
        Course bit = course;
        if ((u32)bit < 64) {
            if (bit < 64) {
                if (course >= cCourse_E3Field) {
                    course = (Course)(course - 32);
                    mKeptCourses[0].mBits = mKeptCourses[1].mBits;
                }
            } else {
                course = (Course)(course - 64);
                mKeptCourses[0].mBits = mKeptCourses[2].mBits;
            }
            mKeptCourses[0].mBits |= lsl(1, course);
        }
    }
}

void EnvSoundMgr::executeDungeonEast()
{
    if (mIsOutdoors) sSoundMgr->holdEnvSound("SE_ENV_DUNGEON_EAST_WIND", &mSound);
    if (!mIsOutdoorsChanged) return;
    if (mIsOutdoors) {
        sSoundMgr->setLocationBgmVolume(0x3C, 0.6f);
        sSoundMgr->setFilter(0x3C, 0.0f);
        sSoundMgr->set3DFxSend(0x3C, 0.0f);
        return;
    }
    sSoundMgr->setLocationBgmVolume(0x3C, 1.0f);
    f32 filterValue3 = getFilterValue();
    sSoundMgr->setFilter(0x3C, filterValue3);
    f32 fxSend3 = getFxSend();
    sSoundMgr->set3DFxSend(0x3C, fxSend3);
}

void EnvSoundMgr::executeDungeonHera()
{
    s32 hasWind;
    f32 bgmVolume = 1.0f;
    if (mIsOutdoors && !sSoundMgr->isBgmPlaying(sead::SafeString(sLocationBgmBoss))) {
        hasWind = 1;
    } else {
        hasWind = 0;
    }
    if (hasWind != 0) {
        sSoundMgr->holdEnvSound("SE_ENV_DUNGEON_HERA_WIND", &mSound);
        if (mSound.isAttached()) {
            f32 windVolume = 0.5f + (f32)mFloor * 0.05f;
            if (0.5f > windVolume) {
                windVolume = 0.5f;
            } else if (windVolume > 1.0f) {
                windVolume = 1.0f;
            }
            mSound.setVolume(0, windVolume);
            bgmVolume = 1.0f - windVolume * 0.7f;
        }
    }
    if (mFloor != mPrevFloor || mIsOutdoorsChanged) {
        SoundMgr* sSoundMgr2 = sSoundMgr;
        if (!mIsOutdoors) {
            if (sSoundMgr2->isBgmPlayingOrStarting()) sSoundMgr->setLocationBgmVolume(0x3C, 1.0f);
        } else if (sSoundMgr2->isBgmPlayingOrStarting() && !sSoundMgr->isBgmPlayingAnyOf(16)) {
            sSoundMgr->setLocationBgmVolume(0x3C, bgmVolume);
        }
    }
    EventMgr* sEventMgr2 = sEventMgr;
    if (sEventMgr2 && !sEventMgr2->isFlagOn(0x172)) {
        if (!sMapMgr->isFlagOn(0x17, 1)) {
            s32 floor = mFloor;
            if (mPrevFloor < floor && floor >= 0xD) {
                sSoundMgr->stopBgm(0x1E);
                sead::FixedSafeString<64> bgmName;
                getBossBgmName(&bgmName);
                sSoundMgr->prepareBgm(bgmName);
                sSoundMgr->setLocationBgmVolume(0x3C, 1.0f);
            }
        } else {
            if (!mIsOutdoorsChanged) return;
            bool isOutdoors = mIsOutdoors;
            sead::FixedSafeString<64> bgmName;
            if (!isOutdoors) {
                getBgmName(&bgmName, &sStageMgr->mLocation, true);
                if (!sSoundMgr->isBgmPlaying(bgmName)) {
                    sSoundMgr->stopBgm(0x1E);
                    sSoundMgr->playBgm(bgmName, 0x3C);
                    sSoundMgr->setLocationBgmVolume(0x3C, bgmVolume);
                }
            } else {
                getBossBgmName(&bgmName);
                if (!sSoundMgr->isBgmPlaying(bgmName)) {
                    sSoundMgr->stopBgm(0x1E);
                    sSoundMgr->playBgm(bgmName, 0x3C);
                    sSoundMgr->setLocationBgmVolume(0x3C, 1.0f);
                }
            }
        }
    }
    if (mIsOutdoorsChanged) {
        if (!mIsOutdoors) {
            f32 filterValue3 = getFilterValue();
            sSoundMgr->setFilter(0x3C, filterValue3);
            f32 fxSend3 = getFxSend();
            sSoundMgr->set3DFxSend(0x3C, fxSend3);
            sSoundMgr->setSourceFader(0x3C, 0.0f);
            return;
        }
        sSoundMgr->setFilter(0x3C, -0.2f);
        sSoundMgr->set3DFxSend(0x3C, 0.4f);
        sSoundMgr->setSourceFader(0x3C, 0.3f);
    }
}

void EnvSoundMgr::executeDungeonWind()
{
    if (mIsOutdoors) sSoundMgr->holdEnvSound("SE_ENV_DUNGEON_WIND_WIND", &mSound);
    if (!mIsOutdoorsChanged) return;
    if (mIsOutdoors) {
        sSoundMgr->setLocationBgmVolume(0x3C, 0.6f);
        sSoundMgr->setFilter(0x3C, 0.0f);
        sSoundMgr->set3DFxSend(0x3C, 0.0f);
        return;
    }
    sSoundMgr->setLocationBgmVolume(0x3C, 1.0f);
    f32 filterValue3 = getFilterValue();
    sSoundMgr->setFilter(0x3C, filterValue3);
    f32 fxSend3 = getFxSend();
    sSoundMgr->set3DFxSend(0x3C, fxSend3);
}

void EnvSoundMgr::executeForestSword()
{
    EventMgr* sEventMgr2 = sEventMgr;
    if (sEventMgr2) {
        Event* current = sEventMgr2->mCurrent;
        SoundMgr* sSoundMgr2 = sSoundMgr;
        if (mIsForestSoundPlaying == 0) {
            if (!current && !sSoundMgr2->isBgmPlaying()) {
                sSoundMgr->playEnvSound("SE_ENV_FOREST_SWORD", &mSound);
                mIsForestSoundPlaying = 1;
            }
        } else if (current || sSoundMgr2->isBgmPlaying()) {
            sSoundMgr->stopSound(sead::SafeString("SE_ENV_FOREST_SWORD"), 0x78);
            mIsForestSoundPlaying = 0;
        }
    }
}

void EnvSoundMgr::executeUnderBridge()
{
    sSoundMgr->holdEnvSound("SE_ENV_UNDER_BRIDGE", NULL);
}

void EnvSoundMgr::executeCastleHyrule()
{
    s32 keepsBgm;
    s32 roomKind = mRoomKind;
    if (roomKind != mPrevRoomKind) {
        if (roomKind == 3) {
            if (sSoundMgr->isBgmPlayingOrPrepared(sLocationBgmDungeonCastle) && sPlayerMgr->mPlayerPosition->y > 4.0f) {
                keepsBgm = 1;
            } else {
                keepsBgm = 0;
            }
            if (keepsBgm != 0) addKeptCourse(cCourse_FieldLight);
        } else {
            mKeptCourses[0].mBits = 0;
            mKeptCourses[1].mBits = 0;
            mKeptCourses[2].mBits = 0;
        }
    }
}

void EnvSoundMgr::executeWaterFallPre()
{
    sSoundMgr->holdEnvSound("SE_ENV_WATER_FALL", &mSound);
    bool isAttached = mSound.isAttached();
    if (isAttached) {
        mSound.extendHold(5);
        f32 volume = 0.35f;
        f32 z = sPlayerMgr->mPlayerPosition->z;
        if (z >= -55.0f) volume = (u32)(s32)(s32)0xC2200000 >= (u32)bits(z) ? 0.0f : volume - (z - -55.0f) * volume * 0.06666667f;
        mSound.setVolume(0, volume);
    }
}

void SoundMgr::clearKeptCourses()
{
    mEnvSoundMgr->clearKeptCourses();
}

void EnvSoundMgr::clearKeptCourses()
{
    mKeptCourses[0].mBits = 0;
    mKeptCourses[1].mBits = 0;
    mKeptCourses[2].mBits = 0;
}

void EnvSoundMgr::executeDungeonCastle()
{
    f32 bgmVolume = 1.0f;
    if (mIsOutdoors) {
        sSoundMgr->holdEnvSound("SE_ENV_DUNGEON_CHASTLE_WIND", &mSound);
        if (mSound.isAttached()) {
            f32 windVolume = 0.5f + (f32)mFloor * 0.08f;
            if (0.5f > windVolume) {
                windVolume = 0.5f;
            } else if (windVolume > 1.0f) {
                windVolume = 1.0f;
            }
            mSound.setVolume(0, windVolume);
            bgmVolume = 1.0f - windVolume * 0.7f;
        }
    }
    if (mFloor != mPrevFloor || mIsOutdoorsChanged) {
        SoundMgr* sSoundMgr2 = sSoundMgr;
        if (!mIsOutdoors) {
            if (sSoundMgr2->isBgmPlayingOrStarting()) sSoundMgr->setLocationBgmVolume(0x3C, 1.0f);
        } else if (sSoundMgr2->isBgmPlayingOrStarting()) {
            sSoundMgr->setLocationBgmVolume(0x3C, bgmVolume);
        }
        if (mIsOutdoorsChanged) {
            if (mIsOutdoors) {
                sSoundMgr->setFilter(0x3C, -0.05f);
                sSoundMgr->set3DFxSend(0x3C, 0.2f);
                sSoundMgr->setSourceFader(0x3C, 0.1f);
                return;
            }
            f32 filterValue3 = getFilterValue();
            sSoundMgr->setFilter(0x3C, filterValue3);
            f32 fxSend3 = getFxSend();
            sSoundMgr->set3DFxSend(0x3C, fxSend3);
            sSoundMgr->setSourceFader(0x3C, 0.0f);
        }
    }
}

void EnvSoundMgr::executeWalkwayHyrule()
{
    if (sEventMgr) {
        sSoundMgr->holdEnvSound("SE_ENV_WALKWAY_HYRULE_WIND", &mSound);
        if (mRoomKind == 2) {
            if (mSound.isSoundIdChanged()) {
                mSound.setVolume(0, 1.0f);
                mSound.setPan(0, 0.0f);
                mSound.setLowPassFilterFrequency(0, 0.0f);
                mSound.setFxSendA(0, 0.0f);
                return;
            }
            if (mRoomKind != mPrevRoomKind) {
                mSound.setVolume(0x3C, 1.0f);
                mSound.setPan(0x3C, 0.0f);
                mSound.setLowPassFilterFrequency(0x3C, 0.0f);
                mSound.setFxSendA(0x3C, 0.0f);
            }
        } else if (!mSound.isSoundIdChanged()) {
            if (mRoomKind != mPrevRoomKind) {
                mSound.setVolume(0x3C, 0.5f);
                mSound.setLowPassFilterFrequency(0x3C, -0.5f);
                mSound.setFxSendA(0x3C, 0.8f);
            }
        } else {
            mSound.setVolume(0, 0.5f);
            mSound.setLowPassFilterFrequency(0, -0.5f);
            mSound.setFxSendA(0, 0.8f);
        }
    }
}

void EnvSoundMgr::onStageStart(bool isStageSwitch)
{
    SoundMgr* sSoundMgr2 = sSoundMgr;
    Course course = sStageMgr->mLocation.mCourse;
    const char* sLocationBgmDungeonCastle2 = sLocationBgmDungeonCastle;
    if (course == cCourse_FieldLight) {
        if (sSoundMgr2->isBgmPlaying(sead::SafeString(sLocationBgmDungeonCastle2))) {
            addKeptCourse(cCourse_IndoorLight);
            addKeptCourse(cCourse_DungeonCastle);
        }
    } else if (course == cCourse_DungeonCastle) {
        if (isBgmOfLocation(sLocationBgmDungeonCastle2)) addKeptCourse(cCourse_FieldLight);
    } else if (course == cCourse_DungeonHagure && sSoundMgr2->isBgmPlaying(sead::SafeString(sLocationBgmEscape))) {
        addKeptCourse(cCourse_DungeonHagure);
    }
    StageSoundKind kind = mKind;
    if (kind != cStageSoundKind_Forest) {
        if (kind == cStageSoundKind_ForestTrick) {
            if (!sSoundMgr->isBgmPlaying(sead::SafeString(sLocationBgmFieldLightMasterIntro))) goto L63;
            addKeptCourse(cCourse_FieldLight);
            goto L63;
        }
        if (kind != cStageSoundKind_ForestSword) goto L63;
    }
    if (sSoundMgr->isBgmPlaying(sead::SafeString(sLocationBgmFieldLightMasterIntro))) {
        addKeptCourse(cCourse_FieldLight);
        addKeptCourse(cCourse_IndoorLight);
    }
L63:;
    updateLocation(isStageSwitch);
}

void EnvSoundMgr::executeWalkwayLowrule()
{
    f32 x;
    if (sEventMgr) {
        sSoundMgr->holdEnvSound("SE_ENV_WALKWAY_LOWRULE", &mSound);
        if (mRoomKind == 2) {
            if (!mSound.isSoundIdChanged()) {
                if (mRoomKind != mPrevRoomKind) {
                    mSound.setVolume(0x3C, 1.0f);
                    mSound.setPan(0x3C, 0.0f);
                    mSound.setLowPassFilterFrequency(0x3C, 0.0f);
                    mSound.setFxSendA(0x3C, 0.0f);
                }
            } else {
                mSound.setVolume(0, 1.0f);
                mSound.setPan(0, 0.0f);
                mSound.setLowPassFilterFrequency(0, 0.0f);
                mSound.setFxSendA(0, 0.0f);
            }
            if (sSoundMgr->isBgmPlaying()) {
                f32 playerX = sPlayerMgr->mPlayerPosition->x;
                if (playerX > 60.0f) {
                    sSoundMgr->setLocationBgmVolume(0, 0.0f);
                    return;
                }
                if (playerX <= 15.0f) {
                    sSoundMgr->setLocationBgmVolume(0, 1.0f);
                    return;
                }
                sSoundMgr->setLocationBgmVolume(0, (60.0f - playerX) * 0.022222223f);
            }
        } else if (!mSound.isSoundIdChanged()) {
            if (mRoomKind != mPrevRoomKind) {
                mSound.setVolume(0x3C, 0.5f);
                mSound.setLowPassFilterFrequency(0x3C, -0.5f);
                mSound.setFxSendA(0x3C, 0.8f);
            }
        } else {
            mSound.setVolume(0, 0.5f);
            mSound.setLowPassFilterFrequency(0, -0.5f);
            mSound.setFxSendA(0, 0.8f);
        }
    }
}

void EnvSoundMgr::executeForestSwordEpilogue()
{

}

void EnvSoundMgr::exitForestSwordEpilogue(s32 next)
{
    sSoundMgr->stopSound(sead::SafeString("SE_ENV_FOREST_SWORD_EPILOGUE"), 0x12C);
}

void EnvSoundMgr::enterForestSwordEpilogue()
{
    sSoundMgr->playEnvSound("SE_ENV_FOREST_SWORD_EPILOGUE", &mSound);
}
