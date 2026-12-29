#include "Menu/MenuMgrSave.hpp"

#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void MenuMgr::storeSaveData(void* data)
{
    if (sSceneMgr->mSceneKind != cSceneKind_MainGame) return;
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (mainSystemBase) mainSystemBase->storePins();
    memcpy(data, &mSaveData, 0x200);
}

s32 absAngle(s32* angle)
{
    s32 angle2 = *angle;
    if (angle2 < 0 && angle2 != (s32)(s32)0x80000000) angle2 = -angle2;
    return angle2;
}
