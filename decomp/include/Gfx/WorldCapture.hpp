#pragma once

#include "Library/NngxRequests.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class CaptureTexture;
namespace sead { class ExpHeap; }
namespace sead { class Heap; }

// Takes the picture of the world for both eyes that stands still behind a menu.
// 0x84 bytes
class WorldCapture
{
public:
    enum State {
        cState_Sleep = 0,
        cState_Capture = 1,
        cState_Ready = 2,
    };

    WorldCapture(); // 00231EE4
    virtual sead::ExpHeap* start(s32 timing, u8 kind, bool allocates); // 00231A04 v00
    virtual void enterSleep(); // 00231BFC v04
    virtual void executeSleep(); // 002319CC v08
    virtual void enterReady(); // 00231BF8 v0C
    virtual void executeReady(); // 002319C8 v10
    void request(s32 timing, u8 kind); // 00231CE4
    void executeCapture(); // 002319D0
    void draw(bool isLeftEye, f32 alpha); // 00532CC0
    void convertTextures(CaptureTexture** textures); // 00231C00
    void adjustHeap(); // 002319B8
    void convertAll(); // 00231CBC
    void sleep(); // 00231ED0
    void update(); // 00231E58

    sead::Heap* mHeap; // 4
    nngx::Cmdlist mCmdlist; // 8
    StateMachine<WorldCapture> mStateMachine; // 4C
    CaptureTexture* mTextures[4]; // 70
    u8 mKind; // 80
    bool mIsCaptured; // 81
    bool mFreesCaptureHeap; // 82
    u8 unk83[0x1];
};
