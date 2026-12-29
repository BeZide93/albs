#pragma once

#include "Input/ControlDevice.hpp"
#include "Input/PadStatus.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nn { namespace hid { class PadReader; } }
namespace sead { class ControllerMgr; }
namespace sead { class CtrDevice; }

// The console's own buttons, touch screen and accelerometer, read once a frame. The gyroscope could be read, too, but nothing makes its reader.
// 0x1638 bytes
class sead::CtrDevice : public sead::ControlDevice
{
public:
    SEAD_RTTI_OVERRIDE(sead::CtrDevice, sead::ControlDevice);
    CtrDevice(sead::ControllerMgr* mgr); // 0048BEE8
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void calc(); // 0048BDDC v10
    static bool isDerivedFrom(sead::CtrDevice* object, sead::RuntimeTypeInfo::Interface* typeInfo); // 0057D948

    sead::ListNode mListNode; // 4
    u8 mId; // C
    u8 unkD[0x3];
    sead::ControllerMgr* mMgr; // 10
    u8 mPadReaderBuffer[64]; // 14
    u8 mTouchPanelReaderBuffer[16]; // 54
    u8 mAccelerometerReaderBuffer[88]; // 64
    u8 mGyroscopeReaderBuffer[5376]; // BC
    nn::hid::PadReader* mPadReader; // 15BC
    nn::hid::PadStatus mPadStatus; // 15C0
    nn::hid::TouchPanelReader* mTouchPanelReader; // 15D0
    nn::hid::TouchPanelStatus mTouchPanelStatus; // 15D4
    nn::hid::AccelerometerReader* mAccelerometerReader; // 15DC
    nn::hid::AccelerometerStatus mAccelerometerStatus; // 15E0
    u8 unk15E6[0x2];
    sead::Vector3f mAcceleration; // 15E8
    nn::hid::GyroscopeReader* mGyroscopeReader; // 15F4
    nn::hid::GyroscopeStatus mGyroscopeStatus; // 15F8
    u32 mReadFlags; // 1634
};
