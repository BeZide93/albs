#pragma once

#include "Actor/ActorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// Makes the camera keep a point in view, always or only while Link is in the areas it is linked to.
// 0x328 bytes
class TagCameraAdjuster : public ActorBase
{
public:
    TagCameraAdjuster(ActorParam* param) : ActorBase(param), mAreaId(0), mHasArea(false), mIsLinkedToArea(false), mWasPlayerInside(false), mHasPlayerEntered(false) {}
    SEAD_RTTI_OVERRIDE(TagCameraAdjuster, ActorBase);
    ~TagCameraAdjuster(); // 0034B4EC
    virtual void calc(); // 0034B458 v1C
    virtual void postCalc(s32 result); // 0034B340 v20

    s32 mAreaId; // 320
    bool mHasArea; // 324
    bool mIsLinkedToArea; // 325
    bool mWasPlayerInside; // 326
    bool mHasPlayerEntered; // 327
};
