#include "Scene/SceneCreatedDelegate.hpp"

#include "Raw.hpp"
#include "Scene/SceneMgr.hpp"
#include "System/TaskBase.hpp"
#include "Types.hpp"

void SceneCreatedDelegate::invoke(sead::TaskBase* scene)
{
    SceneMgr* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return;
        }
        pcall<void>(owner, (void*)mFunction, (s32)scene);
    }
}
