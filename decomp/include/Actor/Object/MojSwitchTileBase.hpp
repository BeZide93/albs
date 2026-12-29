#pragma once

#include "Actor/Map/MojSwitchTileType.hpp"

class ActorParam;

// 0x5bc bytes
class MojSwitchTileBase : public MojSwitchTileType
{
public:
    MojSwitchTileBase(ActorParam* param); // 00338B24
    ~MojSwitchTileBase(); // 00338B74
    virtual void calc(); // 00338B20 v1C

};

inline MojSwitchTileBase::~MojSwitchTileBase()
{

}
