#pragma once

#include "Raw.hpp"
#include "Sound/StartInfo.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class SndObj;
namespace nw { namespace snd { class SoundAmbientParam; } }

// 0x60 bytes, as far as is known
class SoundHandle : public sead::IDisposer
{
public:
    SoundHandle(); // 0010A464
    ~SoundHandle(); // 0025B84C
    bool isAttached(); // 00539200
    void set(SndObj* sndObj); // 0025B6A8
    void setVolume(s32 frames, f32 volume); // 0025B838
    void setPitch(f32 semitones); // 0025B760
    void setStartDelay(s32 frames); // 0025B7B0
    void setFrontBypass(bool isBypassed); // 0025B74C
    void setPitch_0025B824(f32 pitch); // 0025B824
    void setPlayerId(u32 playerId); // 0025B7D8
    void setPanBySpeed(f32 pan, f32 speed); // 0025B630
    void setSurroundPanBySpeed(f32 surroundPan, f32 speed); // 0025B7C4
    void setPan(s32 frames, f32 pan); // 0025B810
    void stopAfter(s32 delay, s32 fadeFrames); // 0025B79C
    void addPan(f32 pan); // 0025B66C
    void setTempoRatio(f32 ratio); // 0025B694
    void detach(); // 0025B70C
    nw::snd::SoundAmbientParam* getAmbientParam(); // 005391EC
    void setLowPassFilterFrequency(s32 frames, f32 frequency); // 0025B61C
    void extendHold(s32 frames); // 0025B788
    void setFxSendA(s32 frames, f32 send); // 0025B680
    void setFxSendB(s32 frames, f32 send); // 0025B658
    bool isSoundIdChanged(); // 005391D8
    void setBaseSound(const sead::SafeString& name); // 0025B738

    SndObj* mSndObj; // 10
    nw::snd::StartInfo mStartInfo; // 14
    u8 unk5C[0x4];
};
