#pragma once

#include "Resource/RomFileDeviceBase.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace sead { class RomFileDevice; }

// Nintendo's sead::RomFileDevice: the files of the game's own card (romfs).
// 0x58 bytes, as far as is known
class sead::RomFileDevice : public sead::RomFileDeviceBase
{
public:
    RomFileDevice(const sead::SafeString& driveName) : sead::RomFileDeviceBase(driveName) {}
    RomFileDevice() : sead::RomFileDeviceBase("ctr") {}
    ~RomFileDevice(); // 0048A130
    virtual s32 vf50() { return 0; } // never called: not in the game, v50
    virtual s32 vf54() { return 0; } // never called: not in the game, v54
    virtual s32 vf58() { return 0; } // never called: not in the game, v58
    virtual s32 vf5C() { return 0; } // never called: not in the game, v5C
    virtual s32 vf60() { return 0; } // never called: not in the game, v60
    virtual s32 vf64() { return 0; } // never called: not in the game, v64
    virtual s32 vf68() { return 0; } // never called: not in the game, v68
    virtual s32 vf6C() { return 0; } // never called: not in the game, v6C
    virtual const char* getArchiveName(); // 0057E1C0 v70

};
