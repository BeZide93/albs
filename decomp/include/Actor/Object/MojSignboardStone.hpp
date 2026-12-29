#pragma once

#include "Actor/TalkActorTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class Event;

// A stone with writing on its front; in the dark or from behind there is another message.
// 0x798 bytes
class MojSignboardStone : public TalkActor
{
public:
    SEAD_RTTI_OVERRIDE(MojSignboardStone, TalkActor);
    MojSignboardStone(ActorParam* param); // 00337E5C
    ~MojSignboardStone(); // 00338048
    virtual void calc(); // 00337E28 v1C
    virtual void onEventCalc(Event* event); // 00337B18 v28
    virtual s32 getTalkPosition(sead::Vector3f* out); // 00551D70 v60
    virtual void onSpeakStart(); // 00337E2C v64
    void updateModel(); // 00337D34

    ActorModel* mModel; // 788
    CollisionBody* mCollisionBody; // 78C
    f32 mInteractHeight; // 790
    bool mIsReadFromFront; // 794
    u8 unk795[0x3];
};
