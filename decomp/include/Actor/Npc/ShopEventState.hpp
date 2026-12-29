#pragma once

#include "Types.hpp"

enum ShopEventState : u8
{
    cShopEventState_None = 0,
    cShopEventState_Start = 1,
    cShopEventState_Talk = 2,
    cShopEventState_GetDemo = 3,
};
