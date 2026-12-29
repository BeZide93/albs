#pragma once

#include "Actor/EventPlayer.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class AnimBindingSlot;
class AnimData;
class AnimTrack;
class Animator;
class LightTransition;
class ModelResource;
struct S_005229E8_14;
struct S_005229E8_8;
struct S_005229E8_8_0;
struct S_005229E8_8_0_0;
struct S_00522D28;

// A new animation starts at the next update; the tracks before it are kept for blending.
// 0xa8 bytes, as far as is known
class Animator
{
public:
    Animator(s32 resourceNum, const sead::SafeString& name, s32 trackNum); // 0016A2FC
    void update(); // 00169A80
    void apply(ActorModel* model, s32 a2); // 00168E9C
    void play(AnimRequest* request); // 0016898C
    s32 createBuffers(s32 jointNum, s32 materialNum, ActorModel* model); // 0016A02C
    void setResource(s32 index, AnimData* resource); // 0016A2A4
    s32 findAnim(const sead::SafeString& name, s32 start); // 00522A28
    void loadResource(s32 index, const sead::SafeString& name, ModelResource* archive); // 00169608
    void bind(s32 index, ActorModel* model); // 00133870
    void loadResource_00169688(s32 index, const sead::SafeString& name, ModelResource* resource); // 00169688
    void startTracks(AnimRequest* request); // 00169344
    void setRequest(AnimRequest* request); // 001692F8
    void setFrame(f32 frame, f32 speed); // 00168D60
    bool playIfChanged(AnimRequest* request); // 001696F8
    const char* getAnimName(s32 index); // 005229E8
    void markAnimatedMaterials(ActorModel* model); // 00522B68

    s32 mType; // 0
    s32 mResourceNum; // 4
    AnimData** mResources; // 8
    s32 mTrackNum; // C
    s32 mTrackNumMax; // 10
    AnimTrack* mTracks; // 14
    s32 mPrevTrackNum; // 18
    s32 mPrevTrackNumMax; // 1C
    AnimTrack* mPrevTracks; // 20
    AnimRequest mRequest; // 24
    u8 unk80[0x8];
    f32 mPrevWeight; // 88
    f32 mWeightStep; // 8C
    s32 mSlotNum; // 90
    AnimBindingSlot* mSlots; // 94
    s32 mExcludedBoneNum; // 98
    s32 mExcludedBoneNumMax; // 9C
    u16* mExcludedBones; // A0
    EventPlayer* mEventPlayer; // A4
};

// 0x28 bytes, as far as is known
struct S_005229E8_14
{
    s32 unk0; // 0
    u8 unk4[0x4];
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    u8 unk14[0x12];
    u8 unk26; // 26
    u8 unk27[0x1];
};

// 0x4 bytes, as far as is known
struct S_005229E8_8
{
    S_005229E8_8_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_005229E8_8_0
{
    S_005229E8_8_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_005229E8_8_0_0
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_00522D28
{
    u8 unk0[0x4];
    LightTransition* unk4; // 4
    LightTransition* unk8; // 8
};
