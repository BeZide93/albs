#include "Message/KinStaShopTalker.hpp"

#include "Menu/SelectPowerUp.hpp"
#include "Message/ShopTalker.hpp"

const char* KinStaShopTalker::getStringLabel()
{
    return getItemNameLabel(mItemNameIndex);
}

const char* KinStaShopTalker::getStringFile()
{
    return sItemNameFileName;
}
