#include "Actor/Player/PlayerObject.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void PlayerObject::save(PlayerSaveData* out)
{
    if (sSceneMgr->mSceneKind == cSceneKind_MainGame) {
        mItems.save(out);
        mLife.save(out);
        out->mButtonItems[0] = (u8)mItemSlots[0].mItem;
        out->mButtonItems[1] = (u8)mItemSlots[2].mItem;
        out->mButtonItems[2] = (u8)mItemSlots[1].mItem;
    }
}
