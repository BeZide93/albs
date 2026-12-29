#pragma once

#include "Actor/Object/AreaDropBase.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class AreaDropKinStaTree;
class ObjKinSta;
struct S_00512F80;

// 0x4b0 bytes, as far as is known
struct S_00512F80
{
    u8 unk0[0x3d0];
    f32 unk3D0; // 3D0
    u8 unk3D4[0x4];
    f32 unk3D8; // 3D8
    u8 unk3DC[0xb0];
    StateMachine<ObjKinSta> unk48C; // 48C
};

// A tree with Maiamais: a knock against it brings out all of them in its area.
// 0x448 bytes
class AreaDropKinStaTree : public AreaDropBase
{
public:
    AreaDropKinStaTree(ActorParam* param) : AreaDropBase(param) {}
    SEAD_RTTI_OVERRIDE(AreaDropKinStaTree, AreaDropBase);
    ~AreaDropKinStaTree(); // 0034CC3C
    virtual sead::SafeString* getEventPlayerName(); // 00553B98 v48
    virtual void drop(); // 0034CAF0 v4C

};
