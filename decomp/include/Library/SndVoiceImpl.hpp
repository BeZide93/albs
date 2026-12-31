#pragma once

#include "Library/SndWaveBufferStatus.hpp"
#include "Types.hpp"

namespace nn { namespace fnd { class IntrusiveLinkedListNode; } }
namespace nn { namespace snd { class AdpcmContext; } }
namespace nn { namespace snd { class DspVoiceStatus; } }
namespace nn { namespace snd { class LowPassFilterCoefs; } }
namespace nn { namespace snd { class SoftwareDelay; } }
namespace nn { namespace snd { class SoftwareReverb; } }
namespace nn { namespace snd { class Voice; } }
namespace nn { namespace snd { class WaveBuffer; } }
namespace nn { namespace srv { class NotificationHandlerList; } }

// 0x18 bytes, as far as is known
class nn::snd::WaveBuffer
{
public:
    WaveBuffer(); // 003DBC34
    void initialize(); // 003DE244

    s32 mData; // 0
    s32 mSampleNum; // 4
    nn::snd::AdpcmContext* mAdpcmContext; // 8
    s32 mUserParam; // C
    bool mIsLoop; // 10
    SndWaveBufferStatus mStatus; // 11
    u16 mId; // 12
    nn::snd::WaveBuffer* mNext; // 14
};

// 0x4 bytes, as far as is known
class nn::snd::LowPassFilterCoefs
{
public:
    s16 mB0; // 0
    s16 mA1; // 2
};

// 0x4 bytes, as far as is known
class nn::srv::NotificationHandlerList
{
public:
    void clear(); // 003E180C

    nn::fnd::IntrusiveLinkedListNode* mFirst; // 0
};

// 0x8 bytes, as far as is known
class nn::fnd::IntrusiveLinkedListNode
{
public:
    nn::fnd::IntrusiveLinkedListNode* mPrev; // 0
    nn::fnd::IntrusiveLinkedListNode* mNext; // 4
};

// What the DSP says about a voice. The low byte of mFlags is whether it plays, the high byte whether it went on to another buffer.
// 0xc bytes, as far as is known
class nn::snd::DspVoiceStatus
{
public:
    u16 mFlags; // 0
    s16 mSyncCount; // 2
    s32 mPlayPosition; // 4
    u16 mCurrentBufferId; // 8
    u16 mLastBufferId; // A
};

namespace nn { namespace snd { void freeVoice(nn::snd::Voice* voice); } } // 003E0AF0
namespace nn { namespace snd { void setAuxDelay(s32 bus, nn::snd::SoftwareDelay* delay); } } // 003E0B00
namespace nn { namespace snd { void setAuxReverb(s32 bus, nn::snd::SoftwareReverb* reverb); } } // 003E0B14
void func_003E1808(); // 003E1808
