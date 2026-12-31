EventSoundCommands::EventSoundCommands()
{
    static void (EventSoundCommands::*const cFunctions[])(s32) = {
        &EventSoundCommands::playSE,
        &EventSoundCommands::stopSE,
        &EventSoundCommands::playBgm,
        &EventSoundCommands::stopBgm,
        &EventSoundCommands::prepareBgm,
        &EventSoundCommands::setTalkStartSound,
        &EventSoundCommands::setTalkEndSound,
        &EventSoundCommands::playBgmAfterEvent,
        &EventSoundCommands::playLocationBgm,
        &EventSoundCommands::stopStageBgm,
        &EventSoundCommands::addBgmFlag100,
        &EventSoundCommands::keepBgmVolumeInTalk,
        &EventSoundCommands::runBgmEvent,
        &EventSoundCommands::interruptBgm,
        &EventSoundCommands::prepareInterruptingBgm,
        &EventSoundCommands::disableSwordPutInSound,
        &EventSoundCommands::enableSwordPutInSound,
    };
    for (s32 i = 0; i < 17; ++i) {
        mCommands[i].mObject = (s32)this;
        (void (EventSoundCommands::*&)(s32))mCommands[i].mFunction = cFunctions[i];
    }
}
