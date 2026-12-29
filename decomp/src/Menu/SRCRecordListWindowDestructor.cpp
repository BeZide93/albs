#include "Menu/SRCRecordListWindowDestructor.hpp"

#include "Layout/LayoutWindow.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_006F3738[];
extern u8 data_006F378C[];

void func_0058EE10(S_0058EE10* a0)
{
    field<s32>(a0, -0x38) = (s32)data_006F3738;
    a0->unk0 = (s32)data_006F378C;
    a0->unk60.~LayoutWindow();
    (((LayoutWindow*)(LayoutWindow*)((u8*)a0 + -0x38)))->LayoutWindow::~LayoutWindow();
}
