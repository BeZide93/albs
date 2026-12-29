#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class TowerCameraParam;

// While its flags allow, the player's camera turns around this place, the middle of a tower.
// 0x410 bytes
class TagTowerCamera : public Actor
{
public:
    TagTowerCamera(ActorParam* param) : Actor(param) {}
    SEAD_RTTI_OVERRIDE(TagTowerCamera, Actor);
    ~TagTowerCamera(); // 0029B694
    virtual void calc(); // 0029B624 v1C
    virtual bool isInRange(); // 0029B61C v34
    TowerCameraParam* getParam(); // 00541190

    s16 mParamIndex; // 40C
    u8 unk40E[0x2];
};
