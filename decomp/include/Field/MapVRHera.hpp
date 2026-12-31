#pragma once

#include "Field/MapVRBase.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class MapRoom;
class MapVRHera;
struct S_MapVRHera_420;

// 0x5e bytes, as far as is known
struct S_MapVRHera_420
{
    u8 unk0[0x5c];
    u16 unk5C; // 5C
};

// The clouds, the mountain and the tower that show around the Tower of Hera.
// 0x430 bytes
class MapVRHera : public MapVRBase
{
public:
    SEAD_RTTI_OVERRIDE(MapVRHera, MapVRBase);
    MapVRHera(ActorParam* param); // 00505B6C
    ~MapVRHera(); // 00505DFC
    virtual void postCalc(s32 result); // 005059A4 v20
    ActorModel* createModel(ActorParam* param, const sead::SafeString& name, s32 flags); // 00505604

    ActorModel* mCloudModel; // 410
    ActorModel* mTowerModel; // 414
    ActorModel* mMountainModel; // 418
    Animator* mCloudAnimator; // 41C
    MapRoom* mCurrentRoom; // 420
    s32 mCloudAngle; // 424
    s32 mTowerAngle; // 428
    bool mIsShownInRoom; // 42C
    bool mIsShown; // 42D
    u16 unk42E; // 42E
};
