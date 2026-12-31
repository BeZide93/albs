#pragma once

#include "Types.hpp"

class SceneMgr;
namespace sead { class TaskBase; }

// Tells the scene manager that the task of the next scene is there.
// 0x10 bytes, as far as is known
class SceneCreatedDelegate
{
public:
    SceneCreatedDelegate() {}
    SceneCreatedDelegate(SceneMgr* owner, void (SceneMgr::*function)(sead::TaskBase*)) : mOwner(owner) { (void (SceneMgr::*&)(sead::TaskBase*))mFunction = function; }
    virtual void invoke(sead::TaskBase* scene); // 0068B380 v00

    SceneMgr* mOwner; // 4
    s32 mFunction[2]; // 8
};
