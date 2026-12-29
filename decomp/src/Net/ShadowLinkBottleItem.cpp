#include "Net/ShadowLinkBottleItem.hpp"

#include "Net/ShadowLinkItem.hpp"

bool isShadowLinkBottleItem(ShadowLinkItem item)
{
    switch (item - 0xE) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 9: case 10: case 11: case 13: case 14:
        return true;
    case 7: case 8: case 12: default:
        return false;
    }
}
