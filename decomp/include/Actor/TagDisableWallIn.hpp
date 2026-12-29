#pragma once

#include "Actor/ActorBase.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"

class ActorParam;
class PlayerMgr;

// While it is there, Link can't go into the walls; its flag removes it.
// 0x320 bytes
class TagDisableWallIn : public ActorBase
{
public:
    TagDisableWallIn(ActorParam* param) : ActorBase(param) {}
    ~TagDisableWallIn(); // 00323344
    virtual void calc(); // 0032330C v1C

};

extern PlayerMgr* sPlayerMgr;
inline TagDisableWallIn::~TagDisableWallIn()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) sPlayerMgr2->setWallInDisabled(false);
}
