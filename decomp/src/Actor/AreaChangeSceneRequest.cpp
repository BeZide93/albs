#include "Actor/ActorBase.hpp"
#include "Actor/AreaChangeScene.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Returns 2 if the next place is only loaded ahead, 1 if the change was requested.
s32 AreaChangeScene::requestChange()
{
    s32 destination[3];
    s32 result = 0;
    ((StageLocation*)destination)->mEntrance = result;
    ((StageLocation*)destination)->mCourse = (Course)result;
    ((StageLocation*)destination)->mStage = result;
    ((StageLocation*)destination)->mHasEntrance = result;
    if (!getDestination(((StageLocation*)destination))) {
        if (!sSceneMgr->requestFileSelect()) return result;
    } else {
        s16 areaLoadId = mLinks[0];
        if (areaLoadId > 0) {
            ActorBase* actor = sActorMgr->mTable.findByPlacementId(areaLoadId, 0);
            if (actor) {
                AreaLoad* areaLoad = sead::DynamicCast<AreaLoad>(actor);
                if (areaLoad && areaLoad->mLocation.mCourse == ((StageLocation*)destination)->mCourse && areaLoad->mLocation.mStage == ((StageLocation*)destination)->mStage) {
                    s32 preloadResult = sStageMgr->preload(((StageLocation*)destination));
                    if (preloadResult != 0) preloadResult = 2;
                    return preloadResult;
                }
            }
        }
        s32 faderKind = 0;
        s32 changeKind = (u8)(u16)mArgs[1];
        if (changeKind == 5) {
            faderKind = 0xB;
        } else if (changeKind == 7) {
            sSoundMgr->playSE(sead::SafeString("SE_S_STAIR_UP"), NULL);
            faderKind = 5;
        } else if (changeKind == 8) {
            sSoundMgr->playSE(sead::SafeString("SE_S_STAIR_UP"), NULL);
        } else if (changeKind == 9) {
            sSoundMgr->playSE(sead::SafeString("SE_S_STAIR_DOWN"), NULL);
        } else {
            Course course = ((StageLocation*)destination)->mCourse;
            if ((sStageMgr->mLocation.mCourse != course || (u32)(course - 9) > 0xC) && course != cCourse_CaveDark) {
                if (course > cCourse_CaveDark) {
                    if (course != cCourse_AttractionLight && course != cCourse_AttractionDark) goto L79;
                } else if (course != cCourse_IndoorLight && course != cCourse_IndoorDark && course != cCourse_CaveLight) {
                    goto L79;
                }
            }
            faderKind = 5;
        }
    L79:;
        if (!sStageMgr->requestChange(((StageLocation*)destination), (FaderKind)faderKind, false)) return result;
        if ((u8)(u16)mArgs[1] == 5) {
            if (mFlagNums[0] != 0 && mFlagKinds[0] == 4) setFlag(0, true);
            if (mFlagNums[1] != 0 && mFlagKinds[1] == 4) setFlag(1, true);
        }
    }
    result = 1;
    return result;
}
