#pragma once

#include "Types.hpp"

enum ShopItemRequest : u8
{
    cShopItemRequest_None = 0,
    cShopItemRequest_Remove = 1,
    cShopItemRequest_RentOut = 2,
    cShopItemRequest_SellOut = 3,
};
