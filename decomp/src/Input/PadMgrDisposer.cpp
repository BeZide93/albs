#include "Input/PadMgrDisposer.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void func_0049828C();

PadMgrDisposer::~PadMgrDisposer()
{
    if (this == sPadMgrDisposer) {
        sPadMgrDisposer = NULL;
        __aeabi_vec_dtor((void*)sPadMgr->mPads, (void*)&func_0049828C, 0x190, 4);
        sPadMgr = NULL;
    }
}
