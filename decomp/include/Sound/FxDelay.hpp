#pragma once

#include "Library/Sound/FxDelayParam.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Types.hpp"

namespace nn { namespace snd { class AuxBusData; } }
namespace nw { namespace snd { class FxDelay; } }

// The sound library's own echo, worked out by the CPU, a frame of 160 samples at a time.
// 0x60 bytes
class nw::snd::FxDelay
{
public:
    FxDelay(); // 0040CA14
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool initialize(); // 0040C694 v08
    virtual void finalize(); // 0040C894 v0C
    virtual void updateBuffer(s32 channelNum, nn::snd::AuxBusData* data, s32 sampleNum); // 0040C73C v10
    bool assignWorkBuffer(void* buffer, u32 size); // 0040C844
    void releaseWorkBuffer(); // 0040C864
    u32 getWorkBufferSize(); // 0040C878
    bool setParam(nw::snd::FxDelayParam* param); // 0040C8EC

    nw::ut::internal::LinkListNode mLink; // 4
    nw::snd::FxDelayParam mParam; // C
    void* mWorkBuffer; // 1C
    u32 mWorkBufferSize; // 20
    s32* mLines[4]; // 24
    s32 mFilterStates[4]; // 34
    u32 mDelayFrames; // 44
    u32 mCurrentFrame; // 48
    s32 mFeedbackCoef; // 4C
    s32 mInputCoef; // 50
    s32 mDampingCoef; // 54
    u32 mMaxDelayTime; // 58
    bool mIsMaxSurround; // 5C
    u8 mChannelNum; // 5D
    bool mIsInitialized; // 5E
    u8 unk5F[0x1];
};
