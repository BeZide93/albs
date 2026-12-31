#pragma once

#include "System/CalculateTaskTypes.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

namespace sead { class ControllerMgr; }
namespace sead { class CtrDevice; }
namespace sead { class TaskConstructArg; }

// Nintendo's sead::ControllerMgr: reads the devices and brings the controllers up to date in every frame.
// 0xdc bytes
class sead::ControllerMgr : public sead::CalculateTask
{
public:
    ControllerMgr(sead::TaskConstructArg* arg); // 0048D41C
    ~ControllerMgr(); // 0048D484
    virtual void prepare(); // 0048D288 v28
    virtual void calc(); // 0048D210 v58
    sead::CtrDevice* getControlDevice(s32 id); // 0057E178
    void setInstance(); // 0048D1EC

    bool mIsInstance; // BC
    u8 unkBD[0x3];
    sead::ListImpl mDevices; // C0
    s32 mDevicesOffset; // CC
    sead::PtrArrayImpl mControllers; // D0
};
