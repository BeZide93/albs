#include "Actor/Item/ItemId.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Input/ControllerBase.hpp"
#include "Types.hpp"

bool PlayerInput::isBoomerangPressed()
{
    s32 isPressed = getItemButtonMask(cItem_Boomerang);
    s32 mask = isPressed;
    if (mask != 0) {
        isPressed &= mPad->mPadTrig;
        if (isPressed != 0) isPressed = 1;
    }
    return isPressed;
}
