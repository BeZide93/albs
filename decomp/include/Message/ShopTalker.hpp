#pragma once

#include "Actor/ActorTalkerTypes.hpp"
#include "Actor/ShopKind.hpp"
#include "Types.hpp"

class Actor;

// Speaks for the goods in a shop: hands their name and price to the text.
// 0x30 bytes, as far as is known
class ShopTalker : public ActorTalker
{
public:
    ShopTalker(Actor* actor) : ActorTalker(actor), mRentalPrice(0), mPrice(0), mItem(0), mShopKind(cShopKind_Rental), mIsSale(false), mIsBuying(false) {}
    virtual s32 getNumber0(); // 0055AEEC v28
    virtual s32 getNumber1(); // 0055AF6C v2C
    virtual const char* getStringFile(); // 0055AEDC v34
    virtual const char* getStringLabel(); // 0055AF00 v38

    u16 mRentalPrice; // 28
    u16 mPrice; // 2A
    u8 mItem; // 2C
    ShopKind mShopKind; // 2D
    bool mIsSale; // 2E
    bool mIsBuying; // 2F
};

extern u8 sMagicShopTutorials[4];
extern u8 sRentalShopTutorials[10];
extern u8 sItemShopTutorials[10];
extern const char* sItemNameFileName;
