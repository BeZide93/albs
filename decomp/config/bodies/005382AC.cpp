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
