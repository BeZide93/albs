#pragma once

#include "Actor/AreaChangeBase.hpp"
#include "Field/Course.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorParam;
class AreaLoad;
class StageLocation;

// Course, stage and entrance.
// 0xc bytes, as far as is known
class StageLocation
{
public:
    StageLocation(); // 001FE81C

    Course mCourse; // 0
    u8 unk1[0x3];
    s32 mStage; // 4
    s16 mEntrance; // 8
    bool mHasEntrance; // A
    u8 unkB[0x1];
};

// Where the player comes into it, the next stage's archive is loaded in the background.
// 0x430 bytes
class AreaLoad : public AreaChangeBase
{
public:
    AreaLoad(ActorParam* param) : AreaChangeBase(param) {}
    SEAD_RTTI_OVERRIDE(AreaLoad, AreaChangeBase);
    ~AreaLoad(); // 004C5D7C
    virtual sead::SafeString* getEventPlayerName(); // 00584208 v48
    virtual void onPlayerTouch(); // 004C5D28 v4C

    StageLocation mLocation; // 424
};
