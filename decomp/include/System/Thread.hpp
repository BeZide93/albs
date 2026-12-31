#pragma once

#include "Math/Vector.hpp"
#include "Sound/AudioRenderer.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorProfile;
struct S_0010F228;
struct S_0010F8B8_14;
struct S_0010F8B8_1D0;
struct S_0010F8B8_1D0_D0;
struct S_0010F8B8_1D8_D0;
struct S_0010F8B8_1DC_D0;
struct S_0010F8B8_1E0_D0;
struct S_0010F8B8_1E4_D0;
struct S_0010F8B8_1E8_D0;
struct S_0010F8B8_1EC_D0;
struct S_0010F8B8_1F0_D0;
struct S_0010F8B8_1F4_D0;
struct S_0010F8B8_1F8_D0;
struct S_0010F8B8_1FC_D0;
struct S_0010F8B8_204_D0;
struct S_0010F8B8_208_D0;
struct S_0010F8B8_20C_D0;
struct S_0010F8B8_210_D0;
struct S_0010F8B8_218_D0;
struct S_0049BEAC;
struct S_00676328;
struct S_C_006F751C_64;
namespace nn { namespace os { class Thread; } }
namespace sead { class Heap; }
namespace sead { class MessageQueue; }
namespace sead { class Thread; }

// 0x4 bytes, as far as is known
struct S_0010F228
{
    s32 unk0; // 0
};

// Nintendo's sead::MessageQueue. Block type 0 waits until there is room, any other gives up.
// 0x38 bytes, as far as is known
class sead::MessageQueue
{
public:
    void allocate(s32 capacity, sead::Heap* heap); // 0010F8E8
    void init(); // 0010F924
    bool jam(s32 message, s32 blockType); // 0048C098
    void free(); // 0048C0C0
    bool push(s32 message, s32 blockType); // 0048C11C
    sead::MessageQueue* destroy(); // 0048C144
    s32 pop(s32 blockType); // 00676500

    s32 unk0; // 0
    sead::BlockingQueue unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_0010F8B8_14
{
    sead::Vector3f* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010F8B8_1E8_D0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010F8B8_1D0_D0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010F8B8_1D8_D0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010F8B8_1DC_D0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010F8B8_1E0_D0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010F8B8_1E4_D0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010F8B8_1EC_D0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010F8B8_1F0_D0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010F8B8_1F4_D0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010F8B8_1F8_D0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010F8B8_1FC_D0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010F8B8_204_D0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010F8B8_208_D0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010F8B8_20C_D0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010F8B8_210_D0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010F8B8_218_D0
{
    s32 unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_00676328
{
    S_00676328* unk0; // 0
    u8 unk4; // 4
    u8 unk5[0x3];
    nw::snd::internal::DriverCommandManager* unk8; // 8
    s32 unkC; // C
};

// 0x8 bytes, as far as is known
struct S_0049BEAC
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xd4 bytes, as far as is known
struct S_0010F8B8_1D0
{
    u8 unk0[0xc8];
    s32 unkC8; // C8
    u8 unkCC[0x4];
    S_0010F8B8_1D0_D0* unkD0; // D0
};

// Nintendo's sead::Thread.
// 0x8c bytes
class sead::Thread : public sead::IDisposer
{
public:
    Thread(sead::Heap* a1, nn::os::Thread* a2, sead::IDisposer* a3); // 0010EFDC
    Thread(const sead::SafeString& a1, sead::Heap* a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7); // 0049BEAC
    ~Thread(); // 0049C008
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual bool sendMessage(s32 message, s32 blockType); // 0048C0EC v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual bool start(); // 0049BD4C v14
    virtual void quit(bool isJam); // 0049BC70 v18
    virtual void waitDone(); // 0049BE50 v1C
    virtual void quitAndDestroySingleThread(bool isJam); // 0049BC38 v20
    virtual void quitAndWaitDoneSingleThread(bool isJam); // 0049BC44 v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    virtual s32 vf34() { return 0; } // never called: not in the game, v34
    virtual s32 vf38() { return 0; } // never called: not in the game, v38
    virtual void calc(s32 message) = 0; // v3C
    virtual s32 vf40() { return 0; } // never called: not in the game, v40
    void setCore(s32 core); // 0049BE9C
    static void sleep(u32 spanLow, s32 spanHigh); // 0049BCF4
    void run(); // 0049BCB8
    s32 threadFunc(s32 a1, s32 a2, s32 a3); // 0049BBCC

    sead::SafeString mName; // 10
    s32 unk18; // 18
    u8 unk1C[0x38];
    s32 mStackSize; // 54
    sead::ListNode mListNode; // 58
    sead::Thread* mSelf; // 60
    S_C_006F751C_64* unk64; // 64
    sead::Heap* mCurrentHeap; // 68
    u8 mBlockType; // 6C
    u8 unk6D[0x3];
    s32 mQuitMessage; // 70
    s32 mId; // 74
    s32 mState; // 78
    nn::os::Thread* unk7C; // 7C
    void* mStack; // 80
    s32 mPriority; // 84
    s32 mCore; // 88
};

s32 func_0010F228(S_0010F228* a0, s32 a1); // 0010F228
s32 func_0010F88C(s32 a0); // 0010F88C
void func_0010F8B8(ActorProfile* a0, s32 a1, s32 a2); // 0010F8B8
