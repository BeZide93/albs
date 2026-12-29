#include "Menu/SRCMedalWindowDestructor.hpp"

#include "Layout/LayoutWindow.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_006F3938[];
extern u8 data_006F398C[];

void func_0058EE48(S_0058EE48* a0)
{
    field<s32>(a0, -0x38) = (s32)data_006F3938;
    a0->unk0 = (s32)data_006F398C;
    a0->unk60.~LayoutWindow();
    (((LayoutWindow*)(LayoutWindow*)((u8*)a0 + -0x38)))->LayoutWindow::~LayoutWindow();
}
