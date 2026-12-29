#pragma once

#include "Types.hpp"

class DungeonMapIcon;
class PinSticked;
class WarpButton;

s32 compareWarpButtons(WarpButton* button, WarpButton* otherButton); // 006826A8
s32 comparePins(PinSticked* pin, PinSticked* otherPin); // 006826CC
s32 compareDungeonMapIcons(DungeonMapIcon* a, DungeonMapIcon* b); // 00682718
