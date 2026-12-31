#include "Message/ShopTalker.hpp"

#include "Actor/ShopKind.hpp"
#include "Menu/SelectPowerUp.hpp"
#include "Types.hpp"

extern u8 data_006A0034[];

const char* ShopTalker::getStringFile()
{
    return sItemNameFileName;
}

s32 ShopTalker::getNumber0()
{
    return mIsSale ? mPrice : mRentalPrice;
}

const char* ShopTalker::getStringLabel()
{
    ShopKind shopKind = mShopKind;
    u8 item = mItem;
    if (shopKind != cShopKind_Rental) {
        if (shopKind == cShopKind_Magic) {
            if (!mIsBuying) return getItemNameLabel(sMagicShopTutorials[item]);
            return getItemNameLabel(data_006A0034[item]);
        }
        if (shopKind == cShopKind_Item) return getItemNameLabel(sItemShopTutorials[item]);
    }
    return getItemNameLabel(sRentalShopTutorials[item]);
}

s32 ShopTalker::getNumber1()
{
    return mPrice;
}
