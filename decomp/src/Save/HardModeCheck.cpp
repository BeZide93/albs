#include "Save/HardModeCheck.hpp"

#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveMgrFile.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "System/Startup.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

bool PlayerMgr::isHardMode()
{
    return ::isHardMode();
}

bool isHardMode()
{
    s32 file = (s32)sSaveMgr->mFile;
    if (file != 0) {
        file = field<u8>(file, 0xD76);
        if (file != 0) file = 1;
    }
    return file;
}
