#pragma once

#include "Actor/InteractActorTypes.hpp"
#include "System/Container.hpp"
#include "System/Random.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class MassBase;
class MassBlock;
struct S_002C424C;
struct S_C_006D1FC8_478;
struct S_C_006D1FC8_480;
struct S_C_006D1FC8_604;
struct S_C_006D1FC8_60C;
struct S_C_006D1FC8_610;
struct S_C_006D1FC8_618;

// 0x4 bytes, as far as is known
struct S_C_006D1FC8_618
{
    S_002C424C* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006D1FC8_480
{
    MassBlock* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006D1FC8_478
{
    u8 unk0[0x4];
};

// 0x118 bytes, as far as is known
struct S_C_006D1FC8_60C
{
    ActorModel* unk0; // 0
    u8 unk4[0x110];
    f32 unk114; // 114
};

// 0x4 bytes, as far as is known
struct S_C_006D1FC8_604
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D1FC8_610
{
    u8 unk0[0x4];
};

// Base of the actors that stand for all blocks of one kind in a room at once; every block has its row in the room's data.
// 0x61c bytes
class MassBase : public InteractActor
{
public:
    SEAD_RTTI_OVERRIDE(MassBase, InteractActor);
    MassBase(ActorParam* param); // 001E56CC
    ~MassBase(); // 001E57E8
    virtual bool isInRange(); // 001E536C v34
    virtual void createEventPlayer(); // 001E4C74 v3C
    virtual void initModelMaterial(); // 001E548C v40
    virtual sead::SafeString* getEventPlayerName(); // 0052FA40 v48
    virtual ActorModel* createBlockModel(MassBlock* block, s32 type, s32 resourceKind, s32 index); // 001E5338 v54
    virtual s32 sf58(s32 a1); // v58
    virtual void playOnSw0() {} // never called: not in the game, v5C
    virtual void playOnSw1() {} // never called: not in the game, v60
    virtual void playOffSw0() {} // never called: not in the game, v64
    virtual void playOffSw1() {} // never called: not in the game, v68
    void createModels(ActorParam* param, s32 type, s32 resourceKind, s32 index); // 001E518C
    void onFlagChange(s32 num, s32 kind, bool isOn); // 001E5374
    void randomizeAngles(s32 range, sead::Random* random); // 001E5518

    sead::PtrArray<MassBlock> mBlocks; // 478
    void* mBlockBuffer[96]; // 484
    sead::PtrArray<ActorModel> mModels; // 604
    sead::PtrArrayImpl mBlockEvents; // 610
};

inline MassBase::~MassBase()
{

}
