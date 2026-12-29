#pragma once

#include "Sound/AudioPlayer.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

// Plays the game's sound archive; a fader for each of the archive's players sets its volume.
// 0x1a8 bytes
class GameAudioPlayer : public sead::AudioPlayer
{
public:
    GameAudioPlayer(); // 00107C90
    virtual void calc(); // 00320F20 v18
    void setPlayerVolume(s32 playerId, s32 frames, f32 volume); // 00320E80
    void resetPlayerVolumes(); // 00320EC4
    void createPlayerVolumes(); // 00320F90

    sead::PtrArrayImpl mVolumes; // 16C
    s32 unk178; // 178
    s32 unk17C; // 17C
    sead::PtrArrayImpl mVolumePlayers; // 180
    s32 unk18C; // 18C
    s32 unk190; // 190
    sead::PtrArrayImpl mVolumeCallbacks; // 194
    s32 unk1A0; // 1A0
    s32 unk1A4; // 1A4
};
