#include "Menu/MainSystemItemTutorialDestructor.hpp"

#include "Layout/ItemIconTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_006F3E24[];
extern u8 data_006F3E78[];

void func_0058EEA8(S_0058EEA8* a0)
{
    field<s32>(a0, -0x38) = (s32)data_006F3E24;
    a0->unk0 = (s32)data_006F3E78;
    a0->unk3C.~ItemIcon();
    (((LayoutWindow*)(LayoutWindow*)((u8*)a0 + -0x38)))->LayoutWindow::~LayoutWindow();
}
