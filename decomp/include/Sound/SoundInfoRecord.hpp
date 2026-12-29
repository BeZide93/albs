#pragma once

#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class Sound3DInfoRecord; } } }
namespace nw { namespace snd { namespace internal { class SoundInfoRecord; } } }

// 0x18 bytes, as far as is known
class nw::snd::internal::SoundInfoRecord
{
public:
    nw::snd::internal::WaveSoundInfoRecord* getWaveSoundInfo(); // 0056B9C4
    nw::snd::internal::StreamSoundInfoRecord* getStreamSoundInfo(); // 0056B9F8
    nw::snd::internal::SequenceSoundInfoRecord* getSequenceSoundInfo(); // 0056BA04
    nw::snd::internal::OldStreamSoundInfoRecord* getOldStreamSoundInfo(); // 0056BA10
    s32 getSoundType(); // 0056B8D4
    u8 getPanMode(); // 0056B884
    u8 getPanCurve(); // 0056B8A8
    u32 getUserParam(); // 0056B904
    bool isFrontBypass(); // 0056B928
    bool readUserParam(s32 index, u32* out); // 0056B94C
    nw::snd::internal::Sound3DInfoRecord* getSound3DInfo(); // 0056B970
    s32 getActorPlayerId(); // 0056B998
    s32 getPlayerPriority(); // 0056B9D0

    u32 mFileId; // 0
    u32 mPlayerId; // 4
    u8 mVolume; // 8
    u8 unk9[0x3];
    s32 mInfoType; // C
    s32 mInfoOffset; // 10
    nw::snd::internal::BitFlag mOptions; // 14
};
