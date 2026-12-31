#include "Sound/EnvSoundMgrBgm.hpp"

#include "Actor/Actor.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Library/CompareText.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/MiniGameKind.hpp"
#include "Raw.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/BasicSound.hpp"
#include "Sound/EnvSoundMgrStates.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/StageSoundKind.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMosaicCapture.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern const char* sLocationBgmFieldLight;
extern const char* sLocationBgmFieldLightIntro;
extern const char* sLocationBgmFieldLightFirst;
extern const char* sLocationBgmFieldLightMaster;
extern const char* sLocationBgmFieldDark;
extern const char* sLocationBgmFieldDarkIntro;
extern const char* sLocationBgmFieldDarkFinal;
extern const char* sLocationBgmZoraSpring;
extern const char* sLocationBgmCrossBattle;
extern const char* sLocationBgmBossDark;
extern const char* sLocationBgmEnemyAttack;
extern const char* sLocationBgmEventDanger;
extern const char* sLocationBgmEventRento;
extern const char* sLocationBgmEventZora;
extern const char* sLocationBgmEventMediumPre2nd;
extern const char* sLocationBgmHyruleRace;

// True while the start delay runs.
bool Bgm::isStarting()
{
    s32 result;
    if ((mHandle.isAttachedSound() || mNextSoundId != -1) && !mIsStarted && mStartDelay > 0) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

bool Bgm::isPlaying(const sead::SafeString& name)
{
    Bgm* soundId = this;
    bool result = mHandle.isAttachedSound();
    if (result) {
        nw::snd::internal::BasicSound* sound = soundId->mHandle.mSound;
        if (sound) soundId = (Bgm*)sound->mSoundId;
        if (!sound) soundId = (Bgm*)-1;
        if ((u32)(s32)soundId == (u32)sSoundMgr->getSoundId(name)) {
            result = true;
        } else {
            result = false;
        }
    }
    return result;
}

bool Bgm::isPlaying(s32 soundId)
{
    s32 result = mHandle.isAttachedSound();
    if (result != 0) {
        nw::snd::internal::BasicSound* sound = mHandle.mSound;
        u32 playingId = sound ? (s32)sound->mSoundId : -1;
        result = (s32)playingId == soundId ? 1 : 0;
    }
    return result;
}

bool Bgm::isPlayingNameWith(const sead::SafeString& part)
{
    bool result = mHandle.isAttachedSound();
    if (result) {
        nw::snd::internal::BasicSound* sound = mHandle.mSound;
        sead::FixedSafeString<64> nameBuffer(sSoundMgr->getSoundName(sound ? sound->mSoundId : -1));
        result = containsText(nameBuffer, part);
    }
    return result;
}

bool EnvSoundMgr::keepsBgm(StageLocation* location)
{
    return keepsBgmAt(location);
}

// True when the music that plays is the location's own or may go on there.
bool EnvSoundMgr::keepsBgmAt(StageLocation* location)
{
    s32 result;
    SceneKind sceneKind = sSceneMgr->mSceneKind;
    if (sceneKind != cSceneKind_Staffroll && sceneKind != cSceneKind_FileSelect) {
        sead::FixedSafeString<64> bgmName;
        s32 hasBgm = getBgmName(&bgmName, location, true);
        Course course = location->mCourse;
        if ((sSoundMgr->isBgmPlayingAnyOf(1) && course == cCourse_IndoorLight) || (sSoundMgr->isBgmPlayingAnyOf(2) && course == cCourse_IndoorDark)) {
            if (hasBgm == 0) goto L47;
        } else if (hasBgm == 0) {
            goto L4A;
        }
        if (sSoundMgr->isBgmPlayingAnyOf(4)) {
            result = 0;
            return result;
        }
        if (sSoundMgr->isBgmPlayingAnyOf(16)) {
            result = sSoundMgr->isBgmPlayingAnyOf(32);
            if (result == 0) return result;
        }
        if (sSoundMgr->isBgmPlaying(bgmName)) goto L47;
    L4A:;
        if ((u32)course >= 64) {
            result = 0;
            return result;
        }
        if (course < 64) {
            if (course < cCourse_E3Field) {
                s32 isKept = mKeptCourses[0].mBits & lsl(1, course);
                if (isKept == 0) return isKept;
            } else {
                result = mKeptCourses[1].mBits & lsl(1, course - 32);
                if (result == 0) return result;
            }
        } else {
            result = mKeptCourses[2].mBits & lsl(1, course - 64);
            if (result == 0) return result;
        }
    }
L47:;
    result = 1;
    return result;
}

f32 EnvSoundMgr::getFilterValue()
{
    f32 value = 1.0f;
    Course course = sStageMgr->mLocation.mCourse;
    if (course != cCourse_DungeonBoss) {
        if ((u32)(course - 9) <= 0xC || (u32)(course - 0x18) <= 2 || (u32)(course - 4) <= 1 || (u32)(course - 0x16) <= 1) {
            value = -0.1f;
            goto L18;
        }
        if ((u32)(course - 2) > 3) goto L18;
    }
    value = -0.05f;
L18:;
    StageSoundKind kind = mKind;
    if (kind != cStageSoundKind_CastleHyrule) {
        if (kind > cStageSoundKind_CastleHyrule) {
            if (kind == cStageSoundKind_WalkwayHyrule) {
                value = -0.05f;
            } else if (kind == cStageSoundKind_WalkwayLowrule || kind == cStageSoundKind_UnderBridge) {
                return -0.1f;
            }
        } else if (kind == cStageSoundKind_Charch || kind == cStageSoundKind_Cave || kind == cStageSoundKind_Fairy || kind == cStageSoundKind_FairyBig) {
            return -0.1f;
        }
        return value;
    }
    return -0.1f;
}

bool EnvSoundMgr::wasInDemoStage()
{
    Course course = mPrevLocation.mCourse;
    return course == cCourse_Demo || course == cCourse_TestDemo ? 1 : 0;
}

f32 EnvSoundMgr::getFxSend()
{
    f32 value = 0.0f;
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_DungeonBoss) {
        value = 0.2f;
    } else if ((u32)(course - 9) > 0xC && (u32)(course - 0x18) > 2 && (u32)(course - 4) > 1 && (u32)(course - 0x16) > 1) {
        if ((u32)(course - 2) <= 3) value = 0.04f;
    } else {
        value = 0.4f;
    }
    StageSoundKind kind = mKind;
    if (kind != cStageSoundKind_CastleHyrule) {
        if (kind > cStageSoundKind_CastleHyrule) {
            if (kind == cStageSoundKind_WalkwayHyrule) {
                value = 0.04f;
            } else if (kind == cStageSoundKind_WalkwayLowrule || kind == cStageSoundKind_UnderBridge) {
                return 0.4f;
            }
        } else if (kind == cStageSoundKind_Charch || kind == cStageSoundKind_Cave || kind == cStageSoundKind_Fairy || kind == cStageSoundKind_FairyBig) {
            return 0.4f;
        }
        return value;
    }
    return 0.4f;
}

bool EnvSoundMgr::wasIndoors()
{
    Course course = mPrevLocation.mCourse;
    return ((u32)(course - 2) <= 3 || (u32)(course - 0x16) <= 1) && (u32)(course - 4) > 1 && (u32)(course - 0x16) > 1 ? 1 : 0;
}

// Which music a stage has now: depends on what has happened in the story, on the sword the player has, and on what already plays; the string stays empty if there is none.
static bool isRaceRunning(bool isRaceIncluded)
{
    return isRaceIncluded && sMiniGameMgr != NULL && sMiniGameMgr->mKind == cMiniGameKind_Race && sMiniGameMgr->getSecondsLeft() > 0.0f;
}

// It stays silent until the voice has been heard.
static bool awaitsTelepathy()
{
    return sEventMgr != NULL && sEventMgr->isFlagOn(0x174) && sEventMgr->isFlagOn(0x156) && !sEventMgr->isFlagOn(0x175) && !sEventMgr->isFlagOn(0x176) &&
           !sSoundMgr->isPlayingAnyWith("SE_S_TELEPATHY");
}

static bool isLightCourse(Course course)
{
    switch (course) {
    case cCourse_FieldLight:
    case cCourse_IndoorLight:
    case cCourse_CaveLight:
    case cCourse_DungeonEast:
    case cCourse_DungeonWind:
    case cCourse_DungeonHera:
    case cCourse_DungeonCastle:
    case cCourse_DungeonSand:
    case cCourse_AttractionLight:
        return true;
    default:
        return false;
    }
}

static void getLightFieldBgmName(sead::BufferedSafeString* out)
{
    out->format(sLocationBgmFieldLight);
    if (sPlayerMgr != NULL && sPlayerMgr->getSwordLevel() != 0 && sPlayerMgr->getSwordLevel() != 4) {
        out->format(sSoundMgr->isBgmPlaying(sLocationBgmFieldLightMasterIntro) ? sLocationBgmFieldLightMasterIntro : sLocationBgmFieldLightMaster);
    } else if (sSoundMgr->isBgmPlaying(sLocationBgmFieldLightIntro)) {
        out->format(sLocationBgmFieldLightIntro);
    } else if (sEventMgr != NULL) {
        if (sEventMgr->isFlagOn(1) && !sEventMgr->isFlagOn(0xE1)) {
            out->format(sLocationBgmFieldLightFirst);
        } else if (!sEventMgr->isFlagOn(0xA6)) {
            out->format(sLocationBgmFieldLightIntro);
        }
    }
}

static void getDarkFieldBgmName(sead::BufferedSafeString* out, StageLocation* location)
{
    if (sSoundMgr->isBgmPlaying(sLocationBgmFieldDark)) {
        out->format(sLocationBgmFieldDark);
    } else if (sSoundMgr->isBgmPlaying(sLocationBgmFieldDarkFinal) || (sEventMgr != NULL && sEventMgr->isFlagOn(0x29E))) {
        out->format(sLocationBgmFieldDarkFinal);
    } else if (sSoundMgr->isBgmPlaying(sLocationBgmFieldDarkIntro) || sSoundMgr->playsDarkWorldIntro(location) ||
               (sEventMgr != NULL && !sEventMgr->isFlagOn(0x20A))) {
        out->format(sLocationBgmFieldDarkIntro);
    } else {
        out->format(sLocationBgmFieldDark);
    }
}

// The castle's music has a version for each number of trials passed; the way to it has only the last one.
static void getGanonCastleBgmName(sead::BufferedSafeString* out, bool isWalkway)
{
    if (sEventMgr == NULL) return;
    s32 passed = 0;
    if (sEventMgr->isFlagOn(0x2C6)) passed++;
    if (sEventMgr->isFlagOn(0x2C8)) passed++;
    if (sEventMgr->isFlagOn(0x2CA)) passed++;
    if (sEventMgr->isFlagOn(0x2CC)) passed++;
    if (isWalkway && passed != 4) {
        out->buffer()[0] = '\0';
        return;
    }
    out->format(sLocationBgmDungeonGanon);
    if (passed > 0) out->appendWithFormat("_Lv%d", passed + 1);
}

bool EnvSoundMgr::getBgmName(sead::BufferedSafeString* out, StageLocation* location, bool isRaceIncluded)
{
    if (out == NULL) return false;
    Course course = location->mCourse;
    StageSoundKind soundKind = sMapMgr->getStageInfo(course, location->mStage)->mSoundKind;
    if (course == -1) return false;

    out->buffer()[0] = '\0';
    bool isLightField = false;
    bool isDarkField = false;
    bool isGanonCastle = false;
    bool hasRace = false; // the race's music, or else the light field's
    if (soundKind == cStageSoundKind_None) {
        switch (course) {
        case cCourse_CaveLight:
        case cCourse_CaveDark:
        case cCourse_AttractionLight:
        case cCourse_AttractionDark:
            out->format(sLocationBgmCave);
            break;
        case cCourse_FieldLight:
            if (sEventMgr != NULL && sEventMgr->isFlagOn(0xFB) && !sEventMgr->isFlagOn(0x136)) break;
            isLightField = !awaitsTelepathy();
            break;
        case cCourse_FieldDark:
            isDarkField = true;
            break;
        case cCourse_IndoorLight:
            hasRace = true;
            break;
        case cCourse_CrossBattle:
            out->format(sLocationBgmCrossBattle);
            break;
        case cCourse_Demo:
            if ((u32)location->mStage < 10) out->format("BGM_Demo%d", location->mStage + 1);
            break;
        case cCourse_DungeonEast:
            if (location->mStage == 2 && sEventMgr != NULL && !sEventMgr->isFlagOn(0xFA)) {
                out->format("BGM_EVENT_MEDIUM");
            } else {
                out->format(sDungeonBgmNames[0]);
            }
            break;
        case cCourse_DungeonCastle:
            if (location->mStage != 5) {
                out->format(sDungeonBgmNames[course - cCourse_DungeonEast]);
            } else if (sEventMgr != NULL && !sEventMgr->isFlagOn(0x1A4)) {
                out->format(sLocationBgmEventMediumPre2nd);
            }
            break;
        case cCourse_DungeonWind:
        case cCourse_DungeonHera:
        case cCourse_DungeonDark:
        case cCourse_DungeonWater:
        case cCourse_DungeonDokuro:
        case cCourse_DungeonHagure:
        case cCourse_DungeonIce:
        case cCourse_DungeonSand:
        case cCourse_DungeonKame:
            out->format(sDungeonBgmNames[course - cCourse_DungeonEast]);
            break;
        case cCourse_DungeonGanon:
            isGanonCastle = true;
            break;
        case cCourse_EnemyAttackS:
        case cCourse_EnemyAttackM:
        case cCourse_EnemyAttackL:
            out->format(sLocationBgmEnemyAttack);
            break;
        }
    } else if ((course == cCourse_IndoorLight || soundKind == cStageSoundKind_Kakariko || soundKind == cStageSoundKind_Forest) && isRaceRunning(isRaceIncluded)) {
        out->format(sLocationBgmHyruleRace);
    } else {
        switch (soundKind) {
        case cStageSoundKind_LinkHouse:
            if (sEventMgr == NULL) break;
            if (sEventMgr->isFlagOn(0x104)) {
                out->format("BGM_RENTAL_SHOP");
            } else if (sEventMgr->isFlagOn(0x6E) && !sEventMgr->isFlagOn(0xD2)) {
                // the stage's own
            } else if (sEventMgr->isFlagOn(0xD2)) {
                out->format(sLocationBgmEventRento);
            } else if (sEventMgr->isFlagOn(7)) {
                out->format(sLocationBgmFieldLightFirst);
            }
            break;
        case cStageSoundKind_CastleHyrule:
            if (sEventMgr != NULL && sEventMgr->isFlagOn(0x136)) out->format(sLocationBgmDungeonCastle);
            break;
        case cStageSoundKind_ZoraSpring:
            out->format(sEventMgr != NULL && !sEventMgr->isFlagOn(0x144) ? sLocationBgmEventZora : sLocationBgmZoraSpring);
            break;
        case cStageSoundKind_WalkwayLowrule:
            isGanonCastle = true;
            break;
        case cStageSoundKind_WaterFallPre:
        case cStageSoundKind_WaterFall:
            if (isLightCourse(course)) {
                isLightField = true;
            } else {
                isDarkField = true;
            }
            break;
        case cStageSoundKind_Volcano:
            isLightField = !awaitsTelepathy();
            break;
        case cStageSoundKind_CharchFront:
        case cStageSoundKind_Boneyard:
            if (sEventMgr != NULL && sEventMgr->isFlagOn(0x69) && !sEventMgr->isFlagOn(0x6E)) {
                out->format(sLocationBgmEventDanger);
            } else {
                isLightField = true;
            }
            break;
        case cStageSoundKind_FieldCastleHyrule:
            if (sEventMgr != NULL && sEventMgr->isFlagOn(0xFB) && !sEventMgr->isFlagOn(0x134)) {
                out->format("BGM_EVENT_HYRULE_BARRIER");
            } else if (sEventMgr == NULL || !sEventMgr->isFlagOn(0x136) || sEventMgr->isFlagOn(0x19A)) {
                isLightField = true;
            }
            break;
        case cStageSoundKind_BlacksmithDark:
            isDarkField = sEventMgr != NULL && sEventMgr->isFlagOn(0x20A);
            break;
        case cStageSoundKind_BlacksmithLight:
            hasRace = true;
            break;
        }
        if (out->mStringTop[0] == '\0') out->format(sStageBgmNames[soundKind]);
    }

    if (hasRace) {
        if (isRaceRunning(isRaceIncluded)) {
            out->format(sLocationBgmHyruleRace);
        } else {
            isLightField = true;
        }
    }
    if (isLightField) {
        if (isRaceRunning(isRaceIncluded)) {
            out->format(sLocationBgmHyruleRace);
        } else {
            getLightFieldBgmName(out);
        }
    } else if (isDarkField) {
        getDarkFieldBgmName(out, location);
    } else if (isGanonCastle) {
        getGanonCastleBgmName(out, soundKind == cStageSoundKind_WalkwayLowrule);
    }

    if (out->mStringTop[0] == '\0') return false;
    if (sSoundMgr->getSoundId(*out) == -1) {
        out->buffer()[0] = '\0';
        return false;
    }
    return true;
}

bool EnvSoundMgr::isBgmOfLocation(const sead::SafeString& name)
{
    s32 locationName[3];
    s32 buffer[17];
    field<s32>(locationName, 0x4) = (s32)buffer;
    field<s32>(locationName, 0x8) = 64;
    field<u8>(buffer, 0x3F) = 0;
    field<u8>(buffer, 0x0) = 0;
    field<s32>(locationName, 0x0) = (s32)data_006F5C98;
    bool hasBgm = getBgmName((sead::BufferedSafeString*)locationName, &sStageMgr->mLocation, true);
    if (hasBgm) {
        if (!((sead::SafeString*)locationName)->isEqual(name)) return false;
        hasBgm = true;
    }
    return hasBgm;
}

bool EnvSoundMgr::keepsBgm()
{
    return keepsBgmAt(&sStageMgr->mLocation);
}

bool SoundMgr::getLocationBgmName(sead::BufferedSafeString* outName)
{
    return mEnvSoundMgr->getLocationBgmName(outName, true);
}

bool EnvSoundMgr::getLocationBgmName(sead::BufferedSafeString* outName, bool isRaceIncluded)
{
    return getBgmName(outName, &sStageMgr->mLocation, isRaceIncluded);
}

bool EnvSoundMgr::getBossBgmName(sead::BufferedSafeString* outName)
{
    if (outName) {
        Course course = sStageMgr->mLocation.mCourse;
        if (course != (Course)-1) {
            EventMgr* sEventMgr2 = sEventMgr;
            switch (course) {
            case cCourse_FieldDark: case cCourse_DungeonDark: case cCourse_DungeonWater: case cCourse_DungeonDokuro: case cCourse_DungeonHagure: case cCourse_DungeonIce: case cCourse_DungeonKame: case cCourse_DungeonGanon:
                outName->format(sLocationBgmBossDark);
                break;
            case cCourse_DungeonEast:
                outName->format("BGM_BOSS_MEDIUM");
                break;
            case cCourse_DungeonCastle:
                outName->format("BGM_BOSS_MEDIUM_SECOND");
                break;
            case cCourse_DungeonBoss:
                if (!sEventMgr2 || !sEventMgr2->isFlagOn(0x2D2)) {
                    outName->format(sLocationBgmBossMediumGanon);
                } else {
                    outName->format(sLocationBgmBossMediumGanon2nd);
                }
                break;
            case cCourse_FieldLight: case cCourse_IndoorLight: case cCourse_IndoorDark: case cCourse_CaveLight: case cCourse_CaveDark: case cCourse_Dummy7: case cCourse_CrossBattle: case cCourse_Demo: case cCourse_DungeonWind: case cCourse_DungeonHera: case cCourse_DungeonSand: default:
                outName->format(sLocationBgmBoss);
                break;
            }
            return true;
        }
    }
    return false;
}

bool EnvSoundMgr::isIndoors(StageLocation* location)
{
    Course course = location->mCourse;
    return ((u32)(course - 2) <= 3 || (u32)(course - 0x16) <= 1) && (u32)(course - 4) > 1 && (u32)(course - 0x16) > 1 ? 1 : 0;
}
