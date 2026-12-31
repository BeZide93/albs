#pragma once

#include "Sound/SoundCommandDelegate.hpp"
#include "Types.hpp"

// Calls one of its 17 functions that play or stop a sound by its number in a list.
// 0x110 bytes, as far as is known
class EventSoundCommands
{
public:
    EventSoundCommands(); // 00107D38
    void run(s32 kind, s32 param); // 00321794
    void playSE(s32 index); // 003217B0
    void stopSE(s32 index); // 00321738
    void playBgm(s32 index); // 0032181C
    void stopBgm(s32 fadeFrames); // 00321800
    void prepareBgm(s32 index); // 0032140C
    void setTalkStartSound(s32 isPlayed); // 00321610
    void setTalkEndSound(s32 isPlayed); // 0032153C
    void playBgmAfterEvent(s32 index); // 00321690
    void playLocationBgm(s32 fadeFrames); // 00321634
    void stopStageBgm(s32 param); // 00321560
    void addBgmFlag100(s32 index); // 00321570
    void keepBgmVolumeInTalk(s32 param); // 00321650
    void runBgmEvent(s32 event); // 003213FC
    void interruptBgm(s32 index); // 003214AC
    void prepareInterruptingBgm(s32 index); // 003214F4
    void disableSwordPutInSound(s32 param); // 00321678
    void enableSwordPutInSound(s32 param); // 00321660

    SoundCommandDelegate mCommands[17]; // 0
};
