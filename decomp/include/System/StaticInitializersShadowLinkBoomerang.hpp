#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

void initTimeouts_005F8E9C(); // 005F8E9C
void initTimeouts_005F8EC8(); // 005F8EC8
void initTypeInfos_005F8EF4(); // 005F8EF4
void initTimeouts_005F8F18(); // 005F8F18
void initTimeouts_005F8F44(); // 005F8F44
void initTimeouts_005F8F70(); // 005F8F70
void initShadowLinkBoomerangStatics(); // 005F8F9C
void initShadowLinkKandelaarStatics(); // 005F9320
void initShadowLinkStateStatics(); // 005F967C
void initShadowLinkStateBombStatics(); // 005F99C0
void initShadowLinkStateDashStatics(); // 005F9D04
void initShadowLinkStateItemStatics(); // 005FA048
void initTimeouts_005FA38C(); // 005FA38C
void initItemSlotStatics(); // 005FA3B8
void initSRCRecordListWindowStatics(); // 005FA48C
void initAnalogTimerStatics(); // 005FA5F0
void initAppletStartStatics(); // 005FA744
void initTimeouts_005FA770(); // 005FA770
void initGraphicsMemoryMgrStatics(); // 005FA79C
void initTimeouts_005FA7C8(); // 005FA7C8
void initShadowLinkPracticeStatics(); // 005FA7F4
void initShadowLinkRoomsStatics(); // 005FA8CC
void initShadowLinkStateArrowStatics(); // 005FADD8
void initShadowLinkStateSwordStatics(); // 005FB11C
void initShadowLinkTornadeRodStatics(); // 005FB460
void initTimeouts_005FB7E4(); // 005FB7E4
void initTimeouts_005FB810(); // 005FB810
void initSRCMedalWindowStatics(); // 005FB83C
void initAreaMapArrowStatics(); // 005FB9A0
void initDigitalTimerStatics(); // 005FBB54
void initTimeouts_005FBC18(); // 005FBC18
void initTimeouts_005FBC44(); // 005FBC44
void initTimeouts_005FBC70(); // 005FBC70
void initTimeouts_005FBC9C(); // 005FBC9C
void initTimeouts_005FBCC8(); // 005FBCC8
void initShadowLinkHintGlassesStatics(); // 005FBCF4
void initShadowLinkStateHammerStatics(); // 005FC038
void initShadowLinkStateIceRodStatics(); // 005FC37C
void initShadowLinkStateInsectStatics(); // 005FC6C0
void initShadowLinkStateShieldStatics(); // 005FCA04
void initTimeouts_005FCD48(); // 005FCD48
void initTimeouts_005FCD74(); // 005FCD74
void initTimeouts_005FCDA0(); // 005FCDA0
void initTimeouts_005FCDCC(); // 005FCDCC
void initMadeUpEntryStatics(); // 005FCDF8
void initShadowLinkStateFireRodStatics(); // 005FCEC4

extern sead::SafeString sMadeUpMessageFile;
extern sead::SafeString sMadeUpPlayerNamePrefix;
extern sead::SafeString sMadeUpUserNameLabel;
extern sead::SafeString sPracticeMessageFile;
extern sead::SafeString sPracticePlayerNameLabel;
extern sead::SafeString sPracticeUserNameLabel;
extern sead::SafeString sCrossBoardMessageName;
extern sead::SafeString sSRCRecordListLayoutName;
extern sead::SafeString sSRCRecordListIndexLayoutName;
extern sead::SafeString sSRCRecordListWindowName;
extern sead::SafeString sSRCRecordListIndexWindowName;
extern sead::SafeString sAreaMapArrowLayoutName;
extern sead::SafeString sAnalogTimerTLayoutName;
extern s32 sTypeInfo_00714C98;
extern sead::SafeString sItemNames24[32];
extern sead::SafeString sItemNames16[32];
extern sead::SafeString sItemNames4[32];
extern sead::SafeString sItemNames35[32];
extern sead::SafeString sItemNames1[32];
extern sead::SafeString sItemNames9[32];
extern sead::SafeString sItemNames7[32];
extern sead::SafeString sItemNames37[32];
extern sead::SafeString sItemNames36[32];
extern sead::SafeString sItemNames33[32];
extern sead::SafeString sItemNames30[32];
extern sead::SafeString sItemNames8[32];
extern sead::SafeString sItemNames15[32];
extern sead::SafeString sItemSlotAnimNames[7];
extern sead::SafeString sSRCRecordListTArrowPaneNames[4];
extern sead::SafeString sSRCRecordListTAnimNames[2];
extern sead::SafeString sSRCRecordListScrollTArrowPaneNames[4];
extern sead::SafeString sSRCRecordListScrollTAnimNames[2];
extern sead::SafeString sAreaMapArrowArrowPaneNames[4];
extern sead::SafeString sAreaMapArrowInAnimNames[4];
extern sead::SafeString sAreaMapArrowOutAnimNames[4];
extern sead::SafeString sAnalogTimerTArrowPaneNames[4];
extern sead::SafeString sAnalogTimerTAnimNames[4];
