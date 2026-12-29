#pragma once

#include "Actor/Npc/NpcShopManRentalStateBase.hpp"
#include "Actor/Npc/ShopEventState.hpp"
#include "Actor/ShopKind.hpp"
#include "Math/Vector.hpp"
#include "Message/ShopTalker.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;

// The template that the keepers of the shops share: which goods the player looks at, what they cost, and the talk about them.
// 0x9d8 bytes, as far as is known
class NpcShopManRentalBase : public NpcShopManRentalStateBase
{
public:
    SEAD_RTTI_OVERRIDE(NpcShopManRentalBase, NpcShopManRentalStateBase);
    NpcShopManRentalBase(ActorParam* param, ShopKind shopKind); // 0065310C
    ~NpcShopManRentalBase(); // 0028577C
    virtual s32 getTalkPosition(sead::Vector3f* out); // 0068EDD4 v60
    virtual void onSpeakStart(); // 006530CC v64
    virtual void onTalkEnd(); // 00652D94 v74
    virtual void updateNpc(); // 00652D04 v90
    virtual bool isRentalHalfPrice(); // 00652F20 vB0
    void setGoods(s32* actorId, sead::Vector3f* position, u8 item, s32 rentalPrice, u16 price); // 00653004

    ShopTalker mGoodsTalker; // 98C
    s32 mGoodsId; // 9BC
    sead::Vector3f mGoodsPosition; // 9C0
    u16 mRentalPrice; // 9CC
    u16 mPrice; // 9CE
    u8 mGoods; // 9D0
    bool mTalksAboutGoods; // 9D1
    ShopKind mShopKind; // 9D2
    ShopEventState mShopEventState; // 9D3
    bool mIsTutorialClosed; // 9D4
    u8 unk9D5[0x3];
};

inline NpcShopManRentalBase::~NpcShopManRentalBase()
{

}
