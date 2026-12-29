#include "Menu/RentalShopTutorialDestructor.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Types.hpp"

extern u8 data_006F4208[];
extern u8 data_006F425C[];

void func_0058EF18(s32* a0)
{
    a0[-14] = (s32)data_006F4208;
    *a0 = (s32)data_006F425C;
    sLayoutArchiveMgr->unload(0xE);
    (((LayoutWindow*)(LayoutWindow*)&a0[-14]))->LayoutWindow::~LayoutWindow();
}
