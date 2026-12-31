#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/ItemSelectBalloon.hpp"
#include "Types.hpp"

bool ItemSelectBalloon::isTouched()
{
    nw::lyt::Pane* decidePane = mDecidePane;
    if (!decidePane) return (s32)decidePane;
    return decidePane->isHit((sead::Vector2f*)((u8*)sWindowFocusMgr + 0x10));
}
