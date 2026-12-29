#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class ModelResource;
class MojCaveZoraSpring;
struct S_005646CC;
struct S_MojCaveZoraSpring_424;
namespace sead { class Color4f; }
namespace sead { class Color4u8; }

// 0x4 bytes, as far as is known
struct S_MojCaveZoraSpring_424
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_005646CC
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// The spring of the Zora queen. Its water has three pairs of colors and fades from each to the next as the story goes on.
// 0x42c bytes
class MojCaveZoraSpring : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(MojCaveZoraSpring, Actor);
    MojCaveZoraSpring(ActorParam* param); // 003319E4
    ~MojCaveZoraSpring(); // 003320C4
    virtual void calc(); // 00331688 v1C
    static void startFirstFade(); // 003314F8
    static void startSecondFade(); // 003315C0

    ModelResource* mModelResource; // 40C
    ActorModel* mModel; // 410
    Animator* mAnimator; // 414
    CollisionBody* mCollisionBody; // 418
    s32 mWaterMaterial; // 41C
    s32 mColorIndex; // 420
    s32 mFadeTimer; // 424
    s32 mFadeDuration; // 428
};

void convertColor(sead::Color4u8* out, sead::Color4f* color); // 005646CC

extern sead::Color4f sMojCaveZoraSpringFirstColor0;
extern sead::Color4f sMojCaveZoraSpringFirstColor1;
extern sead::Color4f sMojCaveZoraSpringLastColor0;
extern sead::Color4f sMojCaveZoraSpringLastColor1;
