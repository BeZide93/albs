#include "Menu/SRCSettingTopDestructor.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/TaskRender.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Scene/StageMgr.hpp"
#include "Types.hpp"

extern u8 data_006F2CB4[];
extern u8 data_006F2D08[];

void func_0058ECE4(s32* a0)
{
    a0[-14] = (s32)data_006F2CB4;
    *a0 = (s32)data_006F2D08;
    TaskRender* sTaskRender2 = sTaskRender;
    if (sTaskRender2) sTaskRender2->setWorldHidden(false, true);
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) sStageMgr2->mUpdatesActors = true;
    sLayoutMgr->mViewIndex = 0;
    (((LayoutWindow*)(LayoutWindow*)&a0[-14]))->LayoutWindow::~LayoutWindow();
}
