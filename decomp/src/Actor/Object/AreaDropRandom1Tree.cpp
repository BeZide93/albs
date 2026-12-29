#include "Actor/Object/AreaDropRandom1Tree.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void AreaDropRandom1Tree::drop()
{
    u32 choice = sPadMgr->mRandom.getU32(3);
    if ((s32)choice == 0) {
        dropItem(0);
        return;
    }
    if ((s32)choice == 1) {
        dropItem(1);
        return;
    }
    if ((s32)choice != 2) return;
    dropItem(2);
}

AreaDropRandom1Tree::~AreaDropRandom1Tree()
{

}

sead::SafeString* AreaDropRandom1Tree::getEventPlayerName()
{
    return &sEmptyString;
}
