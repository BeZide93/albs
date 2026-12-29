#pragma once

#include "Resource/BackgroundLoadState.hpp"
#include "Resource/GameResourceMgrFind.hpp"
#include "System/BackgroundThread.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "Types.hpp"

class BackgroundLoadCallback;
class BackgroundLoadRequest;
namespace sead { class Heap; }

// Loads one thing at a time (the archive of the next stage, the pictures of the menu) while the game goes on.
// 0x110 bytes
class BackgroundLoadThread : public BackgroundThread
{
public:
    BackgroundLoadThread(sead::Heap* heap); // 003AE8B8
    BackgroundLoadThread(sead::Heap* heap, s32 priority, s32 core); // 003AE9AC
    ~BackgroundLoadThread(); // 003AEAD8
    virtual void execute(); // 003AE744 v48
    void waitForFrame(); // 0025D598
    void waitUntilIdle(); // 003AE7C4
    void request(BackgroundLoadRequest* request); // 003AE7F4

    sead::CriticalSection mCriticalSection; // B0
    u8 unkC4[0x8];
    GameLoadArg mLoadArg; // CC
    BackgroundLoadCallback* mCallback; // 108
    BackgroundLoadState mLoadState; // 10C
    u8 unk10D[0x3];
};
