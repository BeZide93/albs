#pragma once

#include "Types.hpp"

class SceneMgr;

// What a failed assertion calls: a function of SceneMgr, which does nothing.
// 0x10 bytes, as far as is known
class SceneAssertDelegate
{
public:
    virtual void vf00();
    SceneMgr* mOwner; // 4
    s32 mFunction[2]; // 8
};
