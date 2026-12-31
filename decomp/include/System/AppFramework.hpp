#pragma once

#include "Library/ThreadStart.hpp"
#include "Math/Vector.hpp"
#include "System/GameFrameworkCtrStereo.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class CmdlistDoneCallback;
namespace sead { class Heap; }

// The game's main loop, with what the console asks of it between two frames: sleep, the HOME menu, the power button and the software keyboard.
// 0x198 bytes
class AppFramework : public sead::GameFrameworkCtrStereo
{
public:
    SEAD_RTTI_OVERRIDE(AppFramework, sead::GameFrameworkCtrStereo);
    AppFramework(s32 createArg); // 00102070
    virtual void vf44(); // 00322940 v44
    virtual void procFrame(); // 00322460 v64
    virtual void procDraw(); // 00323180 v68
    virtual void procCalc(); // 00323164 v6C
    virtual void swapDisplayBuffers(); // 0032259C v78
    virtual void waitForVSync(); // 00322880 v7C
    virtual void clearFrameBuffer(s32 methodType); // 00496358 v80
    virtual void onCmdlistDone(s32 a0); // 00322BBC v8C
    virtual void initializeGraphics(sead::Heap* heap, const sead::Vector2f& topSize, const sead::Vector2f& bottomSize); // 00322CF4 v98
    void showKeyboard(); // 0032274C
    void processHomeButton(); // 00322944
    void finishDrawing(); // 00322BF0
    void setStereoDisplay(bool isStereo); // 00103198

    s32 mClearMask; // 168
    CommandBuffer mFrameBufferCommands[2]; // 16C
    s32 mResumeCmdlist; // 184
    bool mIsOnTime; // 188
    bool mIsBottomSkipped; // 189
    bool mWasBottomSkipped; // 18A
    bool mCanSkipBottom; // 18B
    CmdlistDoneCallback* mCmdlistDoneCallback; // 18C
    bool mIsInHomeMenu; // 190
    u8 unk191[0x7];
};
