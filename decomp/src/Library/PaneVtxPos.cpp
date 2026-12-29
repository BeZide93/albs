#include "Library/LayoutPane.hpp"
#include "Raw.hpp"
#include "Types.hpp"

F2 nw::lyt::Pane::getVtxPos()
{
    f32 offsetX = 0.0f;
    u8 basePosition = mBasePosition;
    f32 offsetY = offsetX;
    if ((basePosition & 3) == 0) {
        offsetX = mSize.x * -0.5f;
    } else if ((basePosition & 3) == 2) {
        offsetX = -mSize.x;
    }
    s32 vertical = (u32)(basePosition << 0x1C) >> 0x1E;
    if (vertical == 0) return pack(offsetX, mSize.y * 0.5f);
    if (vertical == 2) offsetY = mSize.y;
    return pack(offsetX, offsetY);
}
