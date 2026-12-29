#include "System/StaticInitializersAreaPlayerStateCheck.hpp"

#include "Actor/ActorFactories6.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Npc/NpcBlacksmithWifeUra.hpp"
#include "Actor/Npc/NpcWoodGirl.hpp"
#include "Camera/CameraShakeWave.hpp"
#include "Camera/TagSageRoomCameraMgrFollow.hpp"
#include "Camera/TagSageRoomCameraMgrRise.hpp"
#include "Camera/TagSageRoomCameraMgrTriForce.hpp"
#include "Library/GxCommands.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Menu/GameOverButtonText.hpp"
#include "Menu/GameOverStates.hpp"
#include "Menu/SelectPowerUp.hpp"
#include "Minigame/StadiumBottom.hpp"
#include "Minigame/StadiumParts.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/Mutex.hpp"
#include "System/S_007A82A4.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays1.hpp"
#include "System/StaticArrays14.hpp"
#include "System/StaticArrays16.hpp"
#include "System/StaticArrays17.hpp"
#include "System/StaticArrays18.hpp"
#include "System/StaticArrays19.hpp"
#include "System/StaticArrays5.hpp"
#include "System/StaticArrays6.hpp"
#include "System/StaticArrays9.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern u8 data_006F5B44[];
extern TimeoutConstants sTimeouts_007086F8;
extern TimeoutConstants sTimeouts_00708708;
extern TimeoutConstants sAreaCameraAddDistanceTimeouts;
extern TimeoutConstants sAreaEventTalkEpilogueTimeouts;
extern TimeoutConstants sAreaPlayerStateCheckTimeouts;
extern TimeoutConstants sCameraShakeWaveTimeouts;
extern TimeoutConstants sTimeouts_00709A50;
extern TimeoutConstants sTimeouts_00709A60;
extern TimeoutConstants sTimeouts_0070AFC8;
extern TimeoutConstants sShadowLinkBowTimeouts;
extern TimeoutConstants sShadowLinkBottleTimeouts;
extern TimeoutConstants sShadowLinkFruitTimeouts;
extern TimeoutConstants sShadowLinkHammerTimeouts;
extern TimeoutConstants sShadowLinkIceRodTimeouts;
extern TimeoutConstants sShadowLinkInsectNetTimeouts;
extern u8 data_0070B0C0;
extern u8 data_0070B0C1;
extern u8 data_0070B0C2;
extern u8 data_0070B0C3;
extern TimeoutConstants sShadowLinkModelTimeouts;
extern TimeoutConstants sTimeouts_0070B128;
extern TimeoutConstants sShadowLinkShieldTimeouts;
extern TimeoutConstants sShadowLinkSwordTimeouts;
extern TimeoutConstants sNpcBlacksmithWifeUraTimeouts;
extern u8 data_0070DA1C[];
extern u8 data_0070DA28[];
extern TimeoutConstants sObjGtEvBottleMessageTimeouts;
extern TimeoutConstants sObjPictureSahasPupilTimeouts;
extern TimeoutConstants sTimeouts_00710D68;
extern TimeoutConstants sPlayerStateBoomerangTimeouts;
extern TimeoutConstants sTimeouts_00711158;
extern f32 data_00711D90;
extern TimeoutConstants sTimeouts_00711D98;
extern TimeoutConstants sTimeouts_00711DA8;
extern TimeoutConstants sTagCameraAddDistanceTimeouts;
extern TimeoutConstants sTagKyameronGeneratorTimeouts;
extern TimeoutConstants sTagMiniGameTowerGoalTimeouts;
extern TimeoutConstants sTagSageRoomCameraMgrTimeouts;
extern TimeoutConstants sTagSwitchSoundPlayerTimeouts;
extern TimeoutConstants sTimeouts_00713220;
extern TimeoutConstants sSRCResultGaugeTimeouts;
extern TimeoutConstants sSRCMainSystemBaseTimeouts;
extern TimeoutConstants sTimeouts_00713880;
extern TimeoutConstants sGameOverTimeouts;
extern TimeoutConstants sStadiumBottomTimeouts;
extern TimeoutConstants sStadiumTimeouts;
extern TimeoutConstants sSelectPowerUpTimeouts;
extern TimeoutConstants sTimeouts_007146D0;
extern TimeoutConstants sTimeouts_00714D48;
extern TimeoutConstants sTimeouts_00714E48;
extern TimeoutConstants sFlowchartHeapTimeouts;
extern s32 data_00716148;
extern TimeoutConstants sTimeouts_007165D8;
extern TimeoutConstants sTimeouts_00716718;
extern TimeoutConstants sTimeouts_00716750;
extern TimeoutConstants sTimeouts_00722AA8;
extern TimeoutConstants sTimeouts_00725720;
extern TimeoutConstants sTimeouts_007257B8;
extern TimeoutConstants sTimeouts_00725898;
extern ActionSlotNames sAreaCameraAddDistanceActionSlotNames;
extern u8 data_0072AF24[];
extern ActorProfile sAreaCameraAddDistanceProfile;
extern ActionSlotNames sAreaEventTalkEpilogueActionSlotNames;
extern u8 data_0072E218[];
extern ActorProfile sAreaEventTalkEpilogueProfile;
extern u8 data_0072E47C[];
extern u8 data_0072E484[];
extern u8 data_0072E48C[];
extern ActionSlotNames sAreaPlayerStateCheckActionSlotNames;
extern u8 data_0072F0D4[];
extern ActorProfile sAreaPlayerStateCheckProfile;
extern u8 data_00746ECC[];
extern u8 data_00746ED4[];
extern u8 data_00746EDC[];
extern u8 data_00746EE4[];
extern u8 data_00746EEC[];
extern u8 data_00746EF4[];
extern u8 data_00746EFC[];
extern u8 data_00746F04[];
extern u8 data_00746F0C[];
extern u8 data_00746F14[];
extern u8 data_00746F1C[];
extern u8 data_00746F24[];
extern u8 data_00746F2C[];
extern u8 data_00746F34[];
extern u8 data_00746F3C[];
extern u8 data_00746F44[];
extern u8 data_00746F4C[];
extern u8 data_00746F54[];
extern u8 data_00746F5C[];
extern u8 data_00746F64[];
extern u8 data_00746F6C[];
extern u8 data_00746F74[];
extern u8 data_00746F7C[];
extern u8 data_00746F84[];
extern u8 data_00746F8C[];
extern u8 data_00746F94[];
extern u8 data_00746F9C[];
extern u8 data_00746FA4[];
extern u8 data_00746FAC[];
extern u8 data_00746FB4[];
extern u8 data_00746FBC[];
extern u8 data_00746FCC[];
extern u8 data_00746FD4[];
extern u8 data_00746FDC[];
extern u8 data_00746FE4[];
extern u8 data_00746FEC[];
extern u8 data_00746FF4[];
extern u8 data_00746FFC[];
extern u8 data_00747004[];
extern u8 data_0074700C[];
extern u8 data_00747014[];
extern u8 data_0074701C[];
extern u8 data_00747024[];
extern u8 data_0074702C[];
extern u8 data_00747034[];
extern u8 data_0074703C[];
extern u8 data_00747044[];
extern u8 data_0074704C[];
extern u8 data_00747054[];
extern u8 data_0074705C[];
extern u8 data_00747064[];
extern u8 data_0074706C[];
extern u8 data_00747074[];
extern u8 data_0074707C[];
extern u8 data_00747084[];
extern u8 data_0074708C[];
extern u8 data_00747094[];
extern u8 data_0074709C[];
extern u8 data_007470A4[];
extern u8 data_007470AC[];
extern u8 data_007470B4[];
extern u8 data_007470BC[];
extern u8 data_007471FC[];
extern u8 data_00747204[];
extern u8 data_0074720C[];
extern u8 data_00747214[];
extern u8 data_0074721C[];
extern u8 data_00747224[];
extern u8 data_0074722C[];
extern u8 data_00747234[];
extern u8 data_0074723C[];
extern u8 data_00747244[];
extern u8 data_0074724C[];
extern u8 data_00747254[];
extern u8 data_0074725C[];
extern u8 data_00747264[];
extern u8 data_0074726C[];
extern u8 data_00747274[];
extern u8 data_0074727C[];
extern u8 data_00747284[];
extern u8 data_0074728C[];
extern u8 data_00747294[];
extern u8 data_0074729C[];
extern u8 data_007472A4[];
extern u8 data_007472AC[];
extern u8 data_007472B4[];
extern u8 data_007472BC[];
extern u8 data_007472C4[];
extern u8 data_007472CC[];
extern u8 data_007472D4[];
extern u8 data_007472DC[];
extern u8 data_007472E4[];
extern u8 data_007472EC[];
extern u8 data_00747414[];
extern u8 data_0074741C[];
extern u8 data_00747424[];
extern u8 data_0074742C[];
extern u8 data_00747434[];
extern u8 data_0074743C[];
extern u8 data_00747444[];
extern u8 data_0074744C[];
extern u8 data_00747454[];
extern u8 data_0074745C[];
extern u8 data_00747464[];
extern u8 data_0074746C[];
extern u8 data_00747474[];
extern u8 data_0074747C[];
extern u8 data_00747484[];
extern u8 data_0074748C[];
extern u8 data_00747494[];
extern u8 data_0074749C[];
extern u8 data_007474A4[];
extern u8 data_007474AC[];
extern u8 data_007474B4[];
extern u8 data_007474BC[];
extern u8 data_007474C4[];
extern u8 data_007474CC[];
extern u8 data_007474D4[];
extern u8 data_007474DC[];
extern u8 data_007474E4[];
extern u8 data_007474EC[];
extern u8 data_007474F4[];
extern u8 data_007474FC[];
extern u8 data_00747504[];
extern u8 data_00747514[];
extern u8 data_0074751C[];
extern u8 data_00747524[];
extern u8 data_0074752C[];
extern u8 data_00747534[];
extern u8 data_0074753C[];
extern u8 data_00747544[];
extern u8 data_0074754C[];
extern u8 data_00747554[];
extern u8 data_0074755C[];
extern u8 data_00747564[];
extern u8 data_0074756C[];
extern u8 data_00747574[];
extern u8 data_0074757C[];
extern u8 data_00747584[];
extern u8 data_0074758C[];
extern u8 data_00747594[];
extern u8 data_0074759C[];
extern u8 data_007475A4[];
extern u8 data_007475AC[];
extern u8 data_007475B4[];
extern u8 data_007475BC[];
extern u8 data_007475C4[];
extern u8 data_007475CC[];
extern u8 data_007475D4[];
extern u8 data_007475DC[];
extern u8 data_007475E4[];
extern u8 data_007475EC[];
extern u8 data_007475F4[];
extern u8 data_007475FC[];
extern u8 data_00747604[];
extern sead::Vector3f sShadowLinkHammerOffset;
extern sead::Vector3f sShadowLinkHammerShift;
extern u8 data_00747844[];
extern u8 data_0074784C[];
extern u8 data_00747854[];
extern u8 data_0074785C[];
extern u8 data_00747864[];
extern u8 data_0074786C[];
extern u8 data_00747874[];
extern u8 data_0074787C[];
extern u8 data_00747884[];
extern u8 data_0074788C[];
extern u8 data_00747894[];
extern u8 data_0074789C[];
extern u8 data_007478A4[];
extern u8 data_007478AC[];
extern u8 data_007478B4[];
extern u8 data_007478BC[];
extern u8 data_007478C4[];
extern u8 data_007478CC[];
extern u8 data_007478D4[];
extern u8 data_007478DC[];
extern u8 data_007478E4[];
extern u8 data_007478EC[];
extern u8 data_007478F4[];
extern u8 data_007478FC[];
extern u8 data_00747904[];
extern u8 data_0074790C[];
extern u8 data_00747914[];
extern u8 data_0074791C[];
extern u8 data_00747924[];
extern u8 data_0074792C[];
extern u8 data_00747934[];
extern sead::Vector3f sShadowLinkIceRodOffset;
extern sead::Vector3f sShadowLinkIceRodShift;
extern u8 data_0074795C[];
extern u8 data_00747964[];
extern u8 data_0074796C[];
extern u8 data_00747974[];
extern u8 data_0074797C[];
extern u8 data_00747984[];
extern u8 data_0074798C[];
extern u8 data_00747994[];
extern u8 data_0074799C[];
extern u8 data_007479A4[];
extern u8 data_007479AC[];
extern u8 data_007479B4[];
extern u8 data_007479BC[];
extern u8 data_007479C4[];
extern u8 data_007479CC[];
extern u8 data_007479D4[];
extern u8 data_007479DC[];
extern u8 data_007479E4[];
extern u8 data_007479EC[];
extern u8 data_007479F4[];
extern u8 data_007479FC[];
extern u8 data_00747A04[];
extern u8 data_00747A0C[];
extern u8 data_00747A14[];
extern u8 data_00747A1C[];
extern u8 data_00747A24[];
extern u8 data_00747A2C[];
extern u8 data_00747A34[];
extern u8 data_00747A3C[];
extern u8 data_00747A44[];
extern u8 data_00747A4C[];
extern sead::Vector3f sShadowLinkInsectNetOffset;
extern sead::Vector3f sShadowLinkInsectNetShift;
extern u8 data_00747D74[];
extern u8 data_00747D7C[];
extern u8 data_00747D84[];
extern u8 data_00747D8C[];
extern u8 data_00747D94[];
extern u8 data_00747D9C[];
extern u8 data_00747DA4[];
extern u8 data_00747DAC[];
extern u8 data_00747DB4[];
extern u8 data_00747DBC[];
extern u8 data_00747DC4[];
extern u8 data_00747DCC[];
extern u8 data_00747DD4[];
extern u8 data_00747DDC[];
extern u8 data_00747DE4[];
extern u8 data_00747DEC[];
extern u8 data_00747DF4[];
extern u8 data_00747DFC[];
extern u8 data_00747E04[];
extern u8 data_00747E0C[];
extern u8 data_00747E14[];
extern u8 data_00747E1C[];
extern u8 data_00747E24[];
extern u8 data_00747E2C[];
extern u8 data_00747E34[];
extern u8 data_00747E3C[];
extern u8 data_00747E44[];
extern u8 data_00747E4C[];
extern u8 data_00747E54[];
extern u8 data_00747E5C[];
extern u8 data_00747E64[];
extern u8 data_00747E74[];
extern u8 data_00747E84[];
extern u8 data_00747E8C[];
extern u8 data_00747E94[];
extern u8 data_00747E9C[];
extern u8 data_00747EA4[];
extern u8 data_00747EAC[];
extern u8 data_00747EB4[];
extern u8 data_00747EBC[];
extern u8 data_00747EC4[];
extern u8 data_00747ECC[];
extern u8 data_00747ED4[];
extern u8 data_00747EDC[];
extern u8 data_00747EE4[];
extern u8 data_00747EEC[];
extern u8 data_00747EF4[];
extern u8 data_00747EFC[];
extern u8 data_00747F04[];
extern u8 data_00747F0C[];
extern u8 data_00747F14[];
extern u8 data_00747F1C[];
extern u8 data_00747F24[];
extern u8 data_00747F2C[];
extern u8 data_00747F34[];
extern u8 data_00747F3C[];
extern u8 data_00747F44[];
extern u8 data_00747F4C[];
extern u8 data_00747F54[];
extern u8 data_00747F5C[];
extern u8 data_00747F64[];
extern u8 data_00747F6C[];
extern u8 data_00747F74[];
extern u8 data_0074809C[];
extern u8 data_007480A4[];
extern u8 data_007480AC[];
extern u8 data_007480B4[];
extern u8 data_007480BC[];
extern u8 data_007480C4[];
extern u8 data_007480CC[];
extern u8 data_007480D4[];
extern u8 data_007480DC[];
extern u8 data_007480E4[];
extern u8 data_007480EC[];
extern u8 data_007480F4[];
extern u8 data_007480FC[];
extern u8 data_00748104[];
extern u8 data_0074810C[];
extern u8 data_00748114[];
extern u8 data_0074811C[];
extern u8 data_00748124[];
extern u8 data_0074812C[];
extern u8 data_00748134[];
extern u8 data_0074813C[];
extern u8 data_00748144[];
extern u8 data_0074814C[];
extern u8 data_00748154[];
extern u8 data_0074815C[];
extern u8 data_00748164[];
extern u8 data_0074816C[];
extern u8 data_00748174[];
extern u8 data_0074817C[];
extern u8 data_00748184[];
extern u8 data_0074818C[];
extern u8 data_0074919C[];
extern u8 data_007491A4[];
extern u8 data_007491AC[];
extern u8 data_007491B4[];
extern u8 data_007491BC[];
extern u8 data_007491C4[];
extern u8 data_007491CC[];
extern u8 data_007491D4[];
extern u8 data_007491DC[];
extern u8 data_007491E4[];
extern u8 data_007491EC[];
extern u8 data_007491F4[];
extern u8 data_007491FC[];
extern u8 data_00749204[];
extern u8 data_0074920C[];
extern u8 data_00749214[];
extern u8 data_0074921C[];
extern u8 data_00749224[];
extern u8 data_0074922C[];
extern u8 data_00749234[];
extern u8 data_0074923C[];
extern u8 data_00749244[];
extern u8 data_0074924C[];
extern u8 data_00749254[];
extern u8 data_0074925C[];
extern u8 data_00749264[];
extern u8 data_0074926C[];
extern u8 data_00749274[];
extern u8 data_0074927C[];
extern u8 data_00749284[];
extern u8 data_0074928C[];
extern ActionSlotNames sNpcBlacksmithWifeUraActionSlotNames;
extern u8 data_00770F60[];
extern ActorProfile sNpcBlacksmithWifeUraProfile;
extern u8 data_007711C4[];
extern u8 data_007711CC[];
extern u8 data_007711D4[];
extern ActionSlotNames sObjGtEvBottleMessageActionSlotNames;
extern u8 data_00787450[];
extern ActorProfile sObjGtEvBottleMessageProfile;
extern ActionSlotNames sObjPictureSahasPupilActionSlotNames;
extern u8 data_0078EC48[];
extern ActorProfile sObjPictureSahasPupilProfile;
extern u8 data_0078EEAC[];
extern u8 data_0078EEB4[];
extern u8 data_0078EEBC[];
extern u8 data_0078EECC[];
extern u8 data_0078EED4[];
extern u8 data_00796534[];
extern u8 data_0079653C[];
extern u8 data_00796544[];
extern u8 data_00796618[];
extern u8 data_00796620[];
extern u8 data_00796628[];
extern ActionSlotNames sTagCameraAddDistanceActionSlotNames;
extern u8 data_00796D08[];
extern ActorProfile sTagCameraAddDistanceProfile;
extern ActionSlotNames sTagKyameronGeneratorActionSlotNames;
extern u8 data_00799898[];
extern ActorProfile sTagKyameronGeneratorProfile;
extern ActionSlotNames sTagMiniGameTowerGoalActionSlotNames;
extern u8 data_00799D74[];
extern ActorProfile sTagMiniGameTowerGoalProfile;
extern ActionSlotNames sTagSageRoomCameraMgrActionSlotNames;
extern u8 data_0079A9C4[];
extern ActorProfile sTagSageRoomCameraMgrProfile;
extern u8 data_0079AC28[];
extern u8 data_0079AC30[];
extern u8 data_0079AC38[];
extern ActionSlotNames sTagSwitchSoundPlayerActionSlotNames;
extern u8 data_0079B134[];
extern ActorProfile sTagSwitchSoundPlayerProfile;
extern u8 data_0079BE2C[];
extern u8 data_0079BE34[];
extern u8 data_0079BE3C[];
extern u8 data_0079BE4C[];
extern u8 data_0079BE54[];
extern u8 data_0079BE5C[];
extern u8 data_0079BE64[];
extern u8 data_0079BE74[];
extern u8 data_0079BE7C[];
extern u8 data_0079BE84[];
extern u8 data_0079BE94[];
extern u8 data_0079BE9C[];
extern u8 data_0079BEA4[];
extern u8 data_0079BEAC[];
extern u8 data_0079BEB4[];
extern u8 data_0079BEBC[];
extern u8 data_0079BECC[];
extern u8 data_0079BED4[];
extern u8 data_0079BEDC[];
extern u8 data_0079BEE4[];
extern u8 data_0079BEF4[];
extern u8 data_0079BEFC[];
extern u8 data_0079BF0C[];
extern u8 data_0079BF14[];
extern u8 data_0079C53C[];
extern u8 data_0079C544[];
extern u8 data_0079C54C[];
extern u8 data_0079C55C[];
extern u8 data_0079C564[];
extern u8 data_0079C56C[];
extern u8 data_0079C57C[];
extern u8 data_0079C584[];
extern u8 data_0079C58C[];
extern u8 data_0079C59C[];
extern u8 data_0079C5A4[];
extern u8 data_0079C5AC[];
extern u8 data_0079C5B4[];
extern u8 data_0079C5E4[];
extern u8 data_0079C5EC[];
extern u8 data_0079C5F4[];
extern u8 data_0079C604[];
extern u8 data_0079C60C[];
extern u8 data_0079C614[];
extern sead::FixedSafeString<1024> sTextBuffer_007A82A0;
extern S_007A82A4* data_007A82A4;
extern s32 data_007A82A8;
extern u8 data_007A82AC[];
extern sead::Mutex sTextBufferMutex_007A86AC;

void initAreaPlayerStateCheckStatics()
{
    sAreaPlayerStateCheckTimeouts.mInfiniteLow = -1;
    sAreaPlayerStateCheckTimeouts.mInfiniteHigh = -1;
    sAreaPlayerStateCheckTimeouts.mZeroLow = 0;
    sAreaPlayerStateCheckTimeouts.mZeroHigh = 0;
    sAreaPlayerStateCheckActionSlotNames.mPtrNum = 0;
    sAreaPlayerStateCheckActionSlotNames.mPtrNumMax = 5;
    sAreaPlayerStateCheckActionSlotNames.mPtrs = (void**)data_0072F0D4;
    new ((void*)&sAreaPlayerStateCheckProfile) ActorProfile((s32)&createAreaPlayerStateCheck, cActorId_AreaPlayerStateCheck, "AreaPlayerStateCheck", (sead::PtrArrayImpl*)&sAreaPlayerStateCheckActionSlotNames, "\203\166\203\214\203\103\203\204\217\363\221\324\212\304\216\213\203\107\203\212\203\101" /* プレイヤ状態監視エリア */, NULL);
}

void initTimeouts_005F078C()
{
    sTimeouts_00709A50.mInfiniteLow = -1;
    sTimeouts_00709A50.mInfiniteHigh = -1;
    sTimeouts_00709A50.mZeroLow = 0;
    sTimeouts_00709A50.mZeroHigh = 0;
}

void initTimeouts_005F07B8()
{
    sTimeouts_00709A60.mInfiniteLow = -1;
    sTimeouts_00709A60.mInfiniteHigh = -1;
    sTimeouts_00709A60.mZeroLow = 0;
    sTimeouts_00709A60.mZeroHigh = 0;
}

void initShadowLinkBowStatics()
{
    sShadowLinkBowTimeouts.mInfiniteLow = -1;
    sShadowLinkBowTimeouts.mInfiniteHigh = -1;
    sShadowLinkBowTimeouts.mZeroLow = 0;
    sShadowLinkBowTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames21) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00746FCC) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00746FD4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00746FDC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00746FE4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00746FEC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00746FF4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00746FFC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00747004) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_0074700C) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00747014) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_0074701C) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00747024) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_0074702C) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00747034) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074703C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00747044) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0074704C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00747054) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0074705C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00747064) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0074706C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00747074) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0074707C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00747084) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0074708C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00747094) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0074709C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_007470A4) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_007470AC) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_007470B4) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_007470BC) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sShadowLinkBowArrowOffset.x = 0.0f;
    sShadowLinkBowArrowOffset.y = 0.8f;
    sShadowLinkBowArrowOffset.z = 0.5f;
    sShadowLinkBowArrowShift.x = 0.0f;
    sShadowLinkBowArrowShift.y = 0.0f;
    sShadowLinkBowArrowShift.z = -0.3f;
    sShadowLinkBowSpreadAngle = degToAngle(10.0f);
}

void initShadowLinkFruitStatics()
{
    sShadowLinkFruitTimeouts.mInfiniteLow = -1;
    sShadowLinkFruitTimeouts.mInfiniteHigh = -1;
    sShadowLinkFruitTimeouts.mZeroLow = 0;
    sShadowLinkFruitTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames18) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00747414) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_0074741C) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00747424) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_0074742C) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00747434) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_0074743C) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00747444) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_0074744C) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00747454) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_0074745C) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00747464) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_0074746C) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00747474) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_0074747C) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00747484) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_0074748C) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00747494) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_0074749C) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_007474A4) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_007474AC) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_007474B4) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_007474BC) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_007474C4) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_007474CC) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_007474D4) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_007474DC) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_007474E4) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_007474EC) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_007474F4) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_007474FC) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00747504) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initShadowLinkModelStatics()
{
    sShadowLinkModelTimeouts.mInfiniteLow = -1;
    sShadowLinkModelTimeouts.mInfiniteHigh = -1;
    sShadowLinkModelTimeouts.mZeroLow = 0;
    sShadowLinkModelTimeouts.mZeroHigh = 0;
    new ((void*)sShadowLinkModelItemNames) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00747D74) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00747D7C) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00747D84) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00747D8C) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00747D94) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00747D9C) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00747DA4) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00747DAC) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00747DB4) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00747DBC) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00747DC4) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00747DCC) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00747DD4) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00747DDC) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00747DE4) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00747DEC) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00747DF4) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00747DFC) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00747E04) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00747E0C) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00747E14) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00747E1C) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00747E24) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00747E2C) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00747E34) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00747E3C) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00747E44) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00747E4C) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00747E54) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00747E5C) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00747E64) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    new ((void*)&sShadowLinkModelRootJointName) sead::SafeString("skl_root");
    new ((void*)&sShadowLinkModelCenterJointName) sead::SafeString("center");
    new ((void*)&sShadowLinkModelLeftHandJointName) sead::SafeString("cl_LhandA");
    new ((void*)&sShadowLinkModelRightHandJointName) sead::SafeString("cl_RhandA");
    new ((void*)&sShadowLinkModelHeadJointName) sead::SafeString("head_jnt");
    new ((void*)&sShadowLinkModelLeftShoulderJointName) sead::SafeString("Lshoulder_jnt");
    new ((void*)&sShadowLinkModelStomachJointName) sead::SafeString("stomach_jnt");
    new ((void*)&sShadowLinkModelWaistJointName) sead::SafeString("waist_jnt");
    new ((void*)sShadowLinkModelRootJointNames) sead::SafeString("skl_root");
    new ((void*)data_00747E74) sead::SafeString("center");
    data_0070B0C0 = 0xFF;
    data_0070B0C1 = 0;
    data_0070B0C2 = 0;
    data_0070B0C3 = 0;
    sShadowLinkFlashColor[0] = 0xFF;
    sShadowLinkFlashColor[1] = 0;
    sShadowLinkFlashColor[2] = 0x1A;
    sShadowLinkFlashColor[3] = 0xFF;
    sShadowLinkAmbientColor[0] = 0xFF;
    sShadowLinkAmbientColor[1] = 0xC4;
    sShadowLinkAmbientColor[2] = 0x88;
    sShadowLinkAmbientColor[3] = 0xBF;
    sShadowLinkInvincibleColor[0] = 0xFF;
    sShadowLinkInvincibleColor[1] = 0;
    sShadowLinkInvincibleColor[2] = 0x8A;
    sShadowLinkInvincibleColor[3] = 0x6A;
    s32 flashSpeed = degToAngle(22.5f);
    sShadowLinkInvincibleFlashSpeed = flashSpeed;
    sShadowLinkFlashSpeed = flashSpeed;
}

void initShadowLinkSwordStatics()
{
    sShadowLinkSwordTimeouts.mInfiniteLow = -1;
    sShadowLinkSwordTimeouts.mInfiniteHigh = -1;
    sShadowLinkSwordTimeouts.mZeroLow = 0;
    sShadowLinkSwordTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames11) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0074919C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_007491A4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_007491AC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_007491B4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_007491BC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_007491C4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_007491CC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_007491D4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_007491DC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_007491E4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_007491EC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007491F4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007491FC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00749204) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074920C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00749214) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0074921C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00749224) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0074922C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00749234) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0074923C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00749244) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0074924C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00749254) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0074925C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00749264) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0074926C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00749274) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0074927C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00749284) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0074928C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initNpcBlacksmithWifeUraStatics()
{
    sNpcBlacksmithWifeUraTimeouts.mInfiniteLow = -1;
    sNpcBlacksmithWifeUraTimeouts.mInfiniteHigh = -1;
    sNpcBlacksmithWifeUraTimeouts.mZeroLow = 0;
    sNpcBlacksmithWifeUraTimeouts.mZeroHigh = 0;
    new ((void*)sNpcBlacksmithWifeUraArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_007711C4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_007711CC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_007711D4) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcBlacksmithWifeUraAnimTable) sead::SafeString("wait");
    new ((void*)data_0070DA1C) sead::SafeString("talk");
    new ((void*)data_0070DA28) sead::SafeString("step");
    sNpcBlacksmithWifeUraParam.mWalkSpeed = 0.04f;
    sNpcBlacksmithWifeUraParam.mScale = 1.0f;
    sNpcBlacksmithWifeUraParam.mLookTurnMin = 1.5f;
    sNpcBlacksmithWifeUraParam.mLookTurnMax = 5.0f;
    sNpcBlacksmithWifeUraParam.mLookDistance = 3.0f;
    sNpcBlacksmithWifeUraParam.mInteractRadius = 1.0f;
    sNpcBlacksmithWifeUraParam.mBlendFrames = 0xF;
    sNpcBlacksmithWifeUraParam.mLookAngle = 0x5F;
    sNpcBlacksmithWifeUraParam.mTalkAngle = 0xB4;
    sNpcBlacksmithWifeUraParam.mCameraPitch = -0x12;
    sNpcBlacksmithWifeUraParam.mMinHeadPitch = -0x14;
    sNpcBlacksmithWifeUraParam.mMaxHeadPitch = 0xF;
    sNpcBlacksmithWifeUraParam.mMaxHeadYaw = 0x1E;
    sNpcBlacksmithWifeUraParam.mMaxSpineYaw = 0xA;
    new ((void*)&sNpcBlacksmithWifeUraAfterGameOverTalk) sead::SafeString("FieldDark_22_BlackSmithWife_AfterGameOver");
    sNpcBlacksmithWifeUraActionSlotNames.mPtrNum = 0;
    sNpcBlacksmithWifeUraActionSlotNames.mPtrNumMax = 5;
    sNpcBlacksmithWifeUraActionSlotNames.mPtrs = (void**)data_00770F60;
    new ((void*)&sNpcBlacksmithWifeUraProfile) ActorProfile((s32)&createNpcBlacksmithWifeUra, cActorId_NpcBlacksmithWifeUra, "NpcBlacksmithWifeUra", (sead::PtrArrayImpl*)&sNpcBlacksmithWifeUraActionSlotNames, "\222\142\226\350\211\256\202\314\215\310\201\151\210\305\201\152" /* 鍛冶屋の妻（闇） */, NULL);
}

void initObjGtEvBottleMessageStatics()
{
    sObjGtEvBottleMessageTimeouts.mInfiniteLow = -1;
    sObjGtEvBottleMessageTimeouts.mInfiniteHigh = -1;
    sObjGtEvBottleMessageTimeouts.mZeroLow = 0;
    sObjGtEvBottleMessageTimeouts.mZeroHigh = 0;
    sObjGtEvBottleMessageActionSlotNames.mPtrNum = 0;
    sObjGtEvBottleMessageActionSlotNames.mPtrNumMax = 5;
    sObjGtEvBottleMessageActionSlotNames.mPtrs = (void**)data_00787450;
    new ((void*)&sObjGtEvBottleMessageProfile) ActorProfile((s32)&createObjGtEvBottleMessage, cActorId_ObjGtEvBottleMessage, "ObjGtEvBottleMessage", (sead::PtrArrayImpl*)&sObjGtEvBottleMessageActionSlotNames, "\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */, NULL);
}

void initObjPictureSahasPupilStatics()
{
    sObjPictureSahasPupilTimeouts.mInfiniteLow = -1;
    sObjPictureSahasPupilTimeouts.mInfiniteHigh = -1;
    sObjPictureSahasPupilTimeouts.mZeroLow = 0;
    sObjPictureSahasPupilTimeouts.mZeroHigh = 0;
    new ((void*)sObjPictureSahasPupilArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0078EEAC) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0078EEB4) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0078EEBC) sead::SafeString("N_ArrowR_00");
    new ((void*)sObjPictureSahasPupilAnimNames) sead::SafeString("appear");
    new ((void*)data_0078EECC) sead::SafeString("wait");
    new ((void*)data_0078EED4) sead::SafeString("put_picture");
    new ((void*)sObjPictureSahasPupilMaterialAnimNames) sead::SafeString("paint");
    sObjPictureSahasPupilActionSlotNames.mPtrNum = 0;
    sObjPictureSahasPupilActionSlotNames.mPtrNumMax = 5;
    sObjPictureSahasPupilActionSlotNames.mPtrs = (void**)data_0078EC48;
    new ((void*)&sObjPictureSahasPupilProfile) ActorProfile((s32)&createObjPictureSahasPupil, cActorId_ObjPictureSahasPupil, "ObjPictureSahasPupil", (sead::PtrArrayImpl*)&sObjPictureSahasPupilActionSlotNames, "\203\211\203\116\203\140\203\203\202\314\212\107" /* ラクチャの絵 */, NULL);
}

void initTimeouts_005F1CF0()
{
    sTimeouts_00710D68.mInfiniteLow = -1;
    sTimeouts_00710D68.mInfiniteHigh = -1;
    sTimeouts_00710D68.mZeroLow = 0;
    sTimeouts_00710D68.mZeroHigh = 0;
}

void initPlayerStateBoomerangStatics()
{
    sPlayerStateBoomerangTimeouts.mInfiniteLow = -1;
    sPlayerStateBoomerangTimeouts.mInfiniteHigh = -1;
    sPlayerStateBoomerangTimeouts.mZeroLow = 0;
    sPlayerStateBoomerangTimeouts.mZeroHigh = 0;
}

void initArrowPaneNames13()
{
    sTimeouts_00711158.mInfiniteLow = -1;
    sTimeouts_00711158.mInfiniteHigh = -1;
    sTimeouts_00711158.mZeroLow = 0;
    sTimeouts_00711158.mZeroHigh = 0;
    new ((void*)sArrowPaneNames13) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00796534) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079653C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00796544) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initTimeouts_005F1DF8()
{
    sTimeouts_00711D98.mInfiniteLow = -1;
    sTimeouts_00711D98.mInfiniteHigh = -1;
    sTimeouts_00711D98.mZeroLow = 0;
    sTimeouts_00711D98.mZeroHigh = 0;
    data_00711D90 = 0.8660254f;
}

void initArrowPaneNames31()
{
    sTimeouts_00711DA8.mInfiniteLow = -1;
    sTimeouts_00711DA8.mInfiniteHigh = -1;
    sTimeouts_00711DA8.mZeroLow = 0;
    sTimeouts_00711DA8.mZeroHigh = 0;
    new ((void*)sArrowPaneNames31) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00796618) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00796620) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00796628) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initTagCameraAddDistanceStatics()
{
    sTagCameraAddDistanceTimeouts.mInfiniteLow = -1;
    sTagCameraAddDistanceTimeouts.mInfiniteHigh = -1;
    sTagCameraAddDistanceTimeouts.mZeroLow = 0;
    sTagCameraAddDistanceTimeouts.mZeroHigh = 0;
    sTagCameraAddDistanceActionSlotNames.mPtrNum = 0;
    sTagCameraAddDistanceActionSlotNames.mPtrNumMax = 5;
    sTagCameraAddDistanceActionSlotNames.mPtrs = (void**)data_00796D08;
    new ((void*)&sTagCameraAddDistanceProfile) ActorProfile((s32)&createTagCameraAddDistance, cActorId_TagCameraAddDistance, "TagCameraAddDistance", (sead::PtrArrayImpl*)&sTagCameraAddDistanceActionSlotNames, "\203\112\203\201\203\211\203\160\203\211\203\201\201\133\203\136\225\317\215\130\203\136\203\117" /* カメラパラメータ変更タグ */, NULL);
}

void initTagKyameronGeneratorStatics()
{
    sTagKyameronGeneratorTimeouts.mInfiniteLow = -1;
    sTagKyameronGeneratorTimeouts.mInfiniteHigh = -1;
    sTagKyameronGeneratorTimeouts.mZeroLow = 0;
    sTagKyameronGeneratorTimeouts.mZeroHigh = 0;
    sTagKyameronGeneratorActionSlotNames.mPtrNum = 0;
    sTagKyameronGeneratorActionSlotNames.mPtrNumMax = 5;
    sTagKyameronGeneratorActionSlotNames.mPtrs = (void**)data_00799898;
    new ((void*)&sTagKyameronGeneratorProfile) ActorProfile((s32)&createTagKyameronGenerator, cActorId_TagKyameronGenerator, "TagKyameronGenerator", (sead::PtrArrayImpl*)&sTagKyameronGeneratorActionSlotNames, "\203\114\203\203\203\201\203\215\203\223\224\255\220\266\203\136\203\117" /* キャメロン発生タグ */, NULL);
}

void initTagMiniGameTowerGoalStatics()
{
    sTagMiniGameTowerGoalTimeouts.mInfiniteLow = -1;
    sTagMiniGameTowerGoalTimeouts.mInfiniteHigh = -1;
    sTagMiniGameTowerGoalTimeouts.mZeroLow = 0;
    sTagMiniGameTowerGoalTimeouts.mZeroHigh = 0;
    sTagMiniGameTowerGoalActionSlotNames.mPtrNum = 0;
    sTagMiniGameTowerGoalActionSlotNames.mPtrNumMax = 5;
    sTagMiniGameTowerGoalActionSlotNames.mPtrs = (void**)data_00799D74;
    new ((void*)&sTagMiniGameTowerGoalProfile) ActorProfile((s32)&createTagMiniGameTowerGoal, cActorId_TagMiniGameTowerGoal, "TagMiniGameTowerGoal", (sead::PtrArrayImpl*)&sTagMiniGameTowerGoalActionSlotNames, "\203\215\203\105\203\211\203\213\203\122\203\215\203\126\203\101\203\200\203\123\201\133\203\213" /* ロウラルコロシアムゴール */, NULL);
}

void initTagSageRoomCameraMgrStatics()
{
    sTagSageRoomCameraMgrTimeouts.mInfiniteLow = -1;
    sTagSageRoomCameraMgrTimeouts.mInfiniteHigh = -1;
    sTagSageRoomCameraMgrTimeouts.mZeroLow = 0;
    sTagSageRoomCameraMgrTimeouts.mZeroHigh = 0;
    new ((void*)sTagSageRoomCameraMgrArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079AC28) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079AC30) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079AC38) sead::SafeString("N_ArrowR_00");
    sSageRoomExitCameraAt.x = 0.0f;
    sSageRoomExitCameraAt.y = 1.0f;
    sSageRoomExitCameraAt.z = 0.0f;
    sSageRoomTriForceTurnSpeed = degToAngle(0.45f);
    sSageRoomFollowTurnSpeed = degToAngle(0.9f);
    sSageRoomEndAngle = degToAngle(154.86f);
    s32 turnSpeed = degToAngle(-1.0f);
    sSageRoomRiseTurnSpeed = turnSpeed;
    sSageRoomGetEndCameraAt.x = 0.0f;
    sSageRoomGetEndCameraAt.y = -3.0f;
    sSageRoomGetEndCameraAt.z = 0.0f;
    sSageRoomGetEndTurnSpeed = turnSpeed;
    sTagSageRoomCameraMgrActionSlotNames.mPtrNum = 0;
    sTagSageRoomCameraMgrActionSlotNames.mPtrNumMax = 5;
    sTagSageRoomCameraMgrActionSlotNames.mPtrs = (void**)data_0079A9C4;
    new ((void*)&sTagSageRoomCameraMgrProfile) ActorProfile((s32)&createTagSageRoomCameraMgr, cActorId_TagSageRoomCameraMgr, "TagSageRoomCameraMgr", (sead::PtrArrayImpl*)&sTagSageRoomCameraMgrActionSlotNames, "\214\253\216\322\202\314\212\324\203\112\203\201\203\211\203\175\203\154\201\133\203\127\203\203\201\133\203\136\203\117" /* 賢者の間カメラマネージャータグ */, NULL);
}

void initTagSwitchSoundPlayerStatics()
{
    sTagSwitchSoundPlayerTimeouts.mInfiniteLow = -1;
    sTagSwitchSoundPlayerTimeouts.mInfiniteHigh = -1;
    sTagSwitchSoundPlayerTimeouts.mZeroLow = 0;
    sTagSwitchSoundPlayerTimeouts.mZeroHigh = 0;
    sTagSwitchSoundPlayerActionSlotNames.mPtrNum = 0;
    sTagSwitchSoundPlayerActionSlotNames.mPtrNumMax = 5;
    sTagSwitchSoundPlayerActionSlotNames.mPtrs = (void**)data_0079B134;
    new ((void*)&sTagSwitchSoundPlayerProfile) ActorProfile((s32)&createTagSwitchSoundPlayer, cActorId_TagSwitchSoundPlayer, "TagSwitchSoundPlayer", (sead::PtrArrayImpl*)&sTagSwitchSoundPlayerActionSlotNames, "\203\124\203\105\203\223\203\150\215\304\220\266\203\136\203\117(\203\130\203\103\203\142\203\140)" /* サウンド再生タグ(スイッチ) */, NULL);
}

void initTimeouts_005F2498()
{
    sTimeouts_00713220.mInfiniteLow = -1;
    sTimeouts_00713220.mInfiniteHigh = -1;
    sTimeouts_00713220.mZeroLow = 0;
    sTimeouts_00713220.mZeroHigh = 0;
}

void initSRCResultGaugeStatics()
{
    sSRCResultGaugeTimeouts.mInfiniteLow = -1;
    sSRCResultGaugeTimeouts.mInfiniteHigh = -1;
    sSRCResultGaugeTimeouts.mZeroLow = 0;
    sSRCResultGaugeTimeouts.mZeroHigh = 0;
}

void initSRCMainSystemBaseStatics()
{
    sSRCMainSystemBaseTimeouts.mInfiniteLow = -1;
    sSRCMainSystemBaseTimeouts.mInfiniteHigh = -1;
    sSRCMainSystemBaseTimeouts.mZeroLow = 0;
    sSRCMainSystemBaseTimeouts.mZeroHigh = 0;
    new ((void*)sSRCMainSystemBaseBArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079BE2C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079BE34) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079BE3C) sead::SafeString("N_ArrowR_00");
    new ((void*)&sSRCMainSystemBaseBLayoutName) sead::SafeString("Gm_SRCMainSystemBaseB");
    new ((void*)sSRCMainSystemBaseBAnimNames) sead::SafeString("InIcon");
    new ((void*)data_0079BE4C) sead::SafeString("Heart2Line");
    new ((void*)data_0079BE54) sead::SafeString("Heart1Line");
    new ((void*)data_0079BE5C) sead::SafeString("OutIcon");
    new ((void*)data_0079BE64) sead::SafeString("Loop");
    new ((void*)sSRCMainSystemBaseBLevelAnimNames) sead::SafeString("Lv1");
    new ((void*)data_0079BE74) sead::SafeString("Lv2");
    new ((void*)data_0079BE7C) sead::SafeString("Lv3");
    new ((void*)data_0079BE84) sead::SafeString("Lv4");
    new ((void*)sSRCMainSystemBaseBPartsNames) sead::SafeString("L_Sword_00");
    new ((void*)data_0079BE94) sead::SafeString("L_Shield_00");
    new ((void*)data_0079BE9C) sead::SafeString("L_Clothes_00");
    new ((void*)data_0079BEA4) sead::SafeString("L_ItemY_00");
    new ((void*)data_0079BEAC) sead::SafeString("L_ItemX_00");
    new ((void*)data_0079BEB4) sead::SafeString("L_YbtnItem_00");
    new ((void*)data_0079BEBC) sead::SafeString("L_XbtnItem_00");
    new ((void*)sSRCMainSystemBaseBPicturePaneNames) sead::SafeString("P_Sword_00");
    new ((void*)data_0079BECC) sead::SafeString("P_MSword_00");
    new ((void*)data_0079BED4) sead::SafeString("P_MSword_01");
    new ((void*)data_0079BEDC) sead::SafeString("P_MSword_02");
    new ((void*)data_0079BEE4) sead::SafeString("P_Swim_00");
    new ((void*)sSRCMainSystemBaseBItemPicturePaneNames) sead::SafeString("P_Bee_00");
    new ((void*)data_0079BEF4) sead::SafeString("P_Boots_00");
    new ((void*)data_0079BEFC) sead::SafeString("P_Torisetsu_00");
    new ((void*)sSRCMainSystemBaseBPaneNames) sead::SafeString("N_Item_00");
    new ((void*)data_0079BF0C) sead::SafeString("N_Item_01");
    new ((void*)data_0079BF14) sead::SafeString("N_Item_02");
    __aeabi_atexit();
}

void initTimeouts_005F2900()
{
    sTimeouts_00713880.mInfiniteLow = -1;
    sTimeouts_00713880.mInfiniteHigh = -1;
    sTimeouts_00713880.mZeroLow = 0;
    sTimeouts_00713880.mZeroHigh = 0;
}

void initGameOverStatics()
{
    sGameOverTimeouts.mInfiniteLow = -1;
    sGameOverTimeouts.mInfiniteHigh = -1;
    sGameOverTimeouts.mZeroLow = 0;
    sGameOverTimeouts.mZeroHigh = 0;
    new ((void*)sGameOverTArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C53C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C544) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C54C) sead::SafeString("N_ArrowR_00");
    new ((void*)&sGameOverLayoutName) sead::SafeString("Gm_GameOverT");
    new ((void*)&sGameOverMessagePaneName) sead::SafeString("T_Message_00");
    __aeabi_atexit();
}

void initStadiumBottomStatics()
{
    sStadiumBottomTimeouts.mInfiniteLow = -1;
    sStadiumBottomTimeouts.mInfiniteHigh = -1;
    sStadiumBottomTimeouts.mZeroLow = 0;
    sStadiumBottomTimeouts.mZeroHigh = 0;
    new ((void*)sStadiumBArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C55C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C564) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C56C) sead::SafeString("N_ArrowR_00");
    new ((void*)&sStadiumBLayoutName) sead::SafeString("Gm_StadiumB");
    __aeabi_atexit();
}

void initStadiumStatics()
{
    sStadiumTimeouts.mInfiniteLow = -1;
    sStadiumTimeouts.mInfiniteHigh = -1;
    sStadiumTimeouts.mZeroLow = 0;
    sStadiumTimeouts.mZeroHigh = 0;
    new ((void*)sStadiumTArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C57C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C584) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C58C) sead::SafeString("N_ArrowR_00");
    new ((void*)&sStadiumTLayoutName) sead::SafeString("Gm_StadiumT");
    new ((void*)sStadiumTAnimNames) sead::SafeString("In");
    new ((void*)data_0079C59C) sead::SafeString("OutCount");
    new ((void*)data_0079C5A4) sead::SafeString("InCount");
    new ((void*)data_0079C5AC) sead::SafeString("CountEnd");
    new ((void*)data_0079C5B4) sead::SafeString("LinkColor");
    __aeabi_atexit();
}

void initSelectPowerUpStatics()
{
    sSelectPowerUpTimeouts.mInfiniteLow = -1;
    sSelectPowerUpTimeouts.mInfiniteHigh = -1;
    sSelectPowerUpTimeouts.mZeroLow = 0;
    sSelectPowerUpTimeouts.mZeroHigh = 0;
    new ((void*)sSelectPowerUpTArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C5E4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C5EC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C5F4) sead::SafeString("N_ArrowR_00");
    new ((void*)&sSelectPowerUpLayoutName) sead::SafeString("Gm_SelectPowerUpT");
    new ((void*)&sSelectPowerUpItemNamePaneName) sead::SafeString("N_ItemName_00");
    new ((void*)&sSelectPowerUpAreaPaneName) sead::SafeString("N_Area_00");
    new ((void*)&sSelectPowerUpClippedOutPaneName) sead::SafeString("N_Area_00");
    new ((void*)&sSelectPowerUpMessageFileName) sead::SafeString("ItemNameUpper");
    new ((void*)&sSelectPowerUpCancelLabel) sead::SafeString("T_ItemNameCancel_00");
    new ((void*)sSelectPowerUpTAnimNames) sead::SafeString("In");
    new ((void*)data_0079C604) sead::SafeString("Decide");
    new ((void*)data_0079C60C) sead::SafeString("ScrollL");
    new ((void*)data_0079C614) sead::SafeString("ScrollR");
    __aeabi_atexit();
}

void initTimeouts_005F2ED8()
{
    sTimeouts_007146D0.mInfiniteLow = -1;
    sTimeouts_007146D0.mInfiniteHigh = -1;
    sTimeouts_007146D0.mZeroLow = 0;
    sTimeouts_007146D0.mZeroHigh = 0;
}

void initTimeouts_005F2F04()
{
    sTimeouts_00725720.mInfiniteLow = -1;
    sTimeouts_00725720.mInfiniteHigh = -1;
    sTimeouts_00725720.mZeroLow = 0;
    sTimeouts_00725720.mZeroHigh = 0;
}

void initTimeouts_005F2F30()
{
    sTimeouts_00722AA8.mInfiniteLow = -1;
    sTimeouts_00722AA8.mInfiniteHigh = -1;
    sTimeouts_00722AA8.mZeroLow = 0;
    sTimeouts_00722AA8.mZeroHigh = 0;
}

void initTypeInfo_005F2F5C()
{
    sTypeInfo_00714C98 = 0;
}

void initTimeouts_005F2F70()
{
    sTimeouts_00725898.mInfiniteLow = -1;
    sTimeouts_00725898.mInfiniteHigh = -1;
    sTimeouts_00725898.mZeroLow = 0;
    sTimeouts_00725898.mZeroHigh = 0;
}

void func_005F2F9C()
{
    data_00716148 = 0;
}

void initTimeouts_005F2FB0()
{
    sTimeouts_00714D48.mInfiniteLow = -1;
    sTimeouts_00714D48.mInfiniteHigh = -1;
    sTimeouts_00714D48.mZeroLow = 0;
    sTimeouts_00714D48.mZeroHigh = 0;
}

void initTimeouts_005F2FDC()
{
    sTimeouts_007257B8.mInfiniteLow = -1;
    sTimeouts_007257B8.mInfiniteHigh = -1;
    sTimeouts_007257B8.mZeroLow = 0;
    sTimeouts_007257B8.mZeroHigh = 0;
}

void initTimeouts_005F3008()
{
    sTimeouts_00714E48.mInfiniteLow = -1;
    sTimeouts_00714E48.mInfiniteHigh = -1;
    sTimeouts_00714E48.mZeroLow = 0;
    sTimeouts_00714E48.mZeroHigh = 0;
}

void initTimeouts_005F3034()
{
    sTimeouts_007165D8.mInfiniteLow = -1;
    sTimeouts_007165D8.mInfiniteHigh = -1;
    sTimeouts_007165D8.mZeroLow = 0;
    sTimeouts_007165D8.mZeroHigh = 0;
}

void initTimeouts_005F3060()
{
    sTimeouts_00716718.mInfiniteLow = -1;
    sTimeouts_00716718.mInfiniteHigh = -1;
    sTimeouts_00716718.mZeroLow = 0;
    sTimeouts_00716718.mZeroHigh = 0;
}

void initFlowchartHeapStatics()
{
    sFlowchartHeapTimeouts.mInfiniteLow = -1;
    sFlowchartHeapTimeouts.mInfiniteHigh = -1;
    sFlowchartHeapTimeouts.mZeroLow = 0;
    sFlowchartHeapTimeouts.mZeroHigh = 0;
}

void initTextBuffer_005F30B8()
{
    sTimeouts_00716750.mInfiniteLow = -1;
    sTimeouts_00716750.mInfiniteHigh = -1;
    sTimeouts_00716750.mZeroLow = 0;
    sTimeouts_00716750.mZeroHigh = 0;
    data_007A82A4 = (S_007A82A4*)data_007A82AC;
    data_007A82A8 = 0x400;
    data_007A82A4->unk3FF = 0;
    data_007A82A4->unk0 = 0;
    (s32&)sTextBuffer_007A82A0 = (s32)data_006F5B44;
    new ((void*)&sTextBufferMutex_007A86AC) sead::Mutex();
    __aeabi_atexit();
}

void initTimeouts_005F3164()
{
    sTimeouts_007086F8.mInfiniteLow = -1;
    sTimeouts_007086F8.mInfiniteHigh = -1;
    sTimeouts_007086F8.mZeroLow = 0;
    sTimeouts_007086F8.mZeroHigh = 0;
}

void initTimeouts_005F3190()
{
    sTimeouts_00708708.mInfiniteLow = -1;
    sTimeouts_00708708.mInfiniteHigh = -1;
    sTimeouts_00708708.mZeroLow = 0;
    sTimeouts_00708708.mZeroHigh = 0;
}

void initAreaCameraAddDistanceStatics()
{
    sAreaCameraAddDistanceTimeouts.mInfiniteLow = -1;
    sAreaCameraAddDistanceTimeouts.mInfiniteHigh = -1;
    sAreaCameraAddDistanceTimeouts.mZeroLow = 0;
    sAreaCameraAddDistanceTimeouts.mZeroHigh = 0;
    sAreaCameraAddDistanceActionSlotNames.mPtrNum = 0;
    sAreaCameraAddDistanceActionSlotNames.mPtrNumMax = 5;
    sAreaCameraAddDistanceActionSlotNames.mPtrs = (void**)data_0072AF24;
    new ((void*)&sAreaCameraAddDistanceProfile) ActorProfile((s32)&createAreaCameraAddDistance, cActorId_AreaCameraAddDistance, "AreaCameraAddDistance", (sead::PtrArrayImpl*)&sAreaCameraAddDistanceActionSlotNames, "\203\112\203\201\203\211\203\160\203\211\203\201\201\133\203\136\225\317\215\130\203\107\203\212\203\101" /* カメラパラメータ変更エリア */, NULL);
}

void initAreaEventTalkEpilogueStatics()
{
    sAreaEventTalkEpilogueTimeouts.mInfiniteLow = -1;
    sAreaEventTalkEpilogueTimeouts.mInfiniteHigh = -1;
    sAreaEventTalkEpilogueTimeouts.mZeroLow = 0;
    sAreaEventTalkEpilogueTimeouts.mZeroHigh = 0;
    new ((void*)sAreaEventTalkEpilogueArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0072E47C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0072E484) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0072E48C) sead::SafeString("N_ArrowR_00");
    sAreaEventTalkEpilogueActionSlotNames.mPtrNum = 0;
    sAreaEventTalkEpilogueActionSlotNames.mPtrNumMax = 5;
    sAreaEventTalkEpilogueActionSlotNames.mPtrs = (void**)data_0072E218;
    new ((void*)&sAreaEventTalkEpilogueProfile) ActorProfile((s32)&createAreaEventTalkEpilogue, cActorId_AreaEventTalkEpilogue, "AreaEventTalkEpilogue", (sead::PtrArrayImpl*)&sAreaEventTalkEpilogueActionSlotNames, "\203\107\203\163\203\215\201\133\203\117\211\357\230\142\203\107\203\212\203\101" /* エピローグ会話エリア */, NULL);
}

void initCameraShakeWaveStatics()
{
    sCameraShakeWaveTimeouts.mInfiniteLow = -1;
    sCameraShakeWaveTimeouts.mInfiniteHigh = -1;
    sCameraShakeWaveTimeouts.mZeroLow = 0;
    sCameraShakeWaveTimeouts.mZeroHigh = 0;
    sShakePhasePerFrame = 0x27100000;
}

void initItemNames13()
{
    sTimeouts_0070AFC8.mInfiniteLow = -1;
    sTimeouts_0070AFC8.mInfiniteHigh = -1;
    sTimeouts_0070AFC8.mZeroLow = 0;
    sTimeouts_0070AFC8.mZeroHigh = 0;
    new ((void*)sItemNames13) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00746ECC) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00746ED4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00746EDC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00746EE4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00746EEC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00746EF4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00746EFC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00746F04) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00746F0C) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00746F14) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00746F1C) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00746F24) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00746F2C) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00746F34) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00746F3C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00746F44) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00746F4C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00746F54) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00746F5C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00746F64) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00746F6C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00746F74) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00746F7C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00746F84) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00746F8C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00746F94) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00746F9C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00746FA4) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00746FAC) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00746FB4) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00746FBC) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initShadowLinkBottleStatics()
{
    sShadowLinkBottleTimeouts.mInfiniteLow = -1;
    sShadowLinkBottleTimeouts.mInfiniteHigh = -1;
    sShadowLinkBottleTimeouts.mZeroLow = 0;
    sShadowLinkBottleTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames3) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_007471FC) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00747204) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_0074720C) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00747214) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_0074721C) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00747224) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_0074722C) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00747234) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_0074723C) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00747244) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_0074724C) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00747254) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_0074725C) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00747264) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074726C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00747274) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0074727C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00747284) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0074728C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00747294) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0074729C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_007472A4) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_007472AC) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_007472B4) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_007472BC) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_007472C4) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_007472CC) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_007472D4) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_007472DC) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_007472E4) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_007472EC) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initShadowLinkHammerStatics()
{
    sShadowLinkHammerTimeouts.mInfiniteLow = -1;
    sShadowLinkHammerTimeouts.mInfiniteHigh = -1;
    sShadowLinkHammerTimeouts.mZeroLow = 0;
    sShadowLinkHammerTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames29) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00747514) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_0074751C) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00747524) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_0074752C) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00747534) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_0074753C) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00747544) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_0074754C) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00747554) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_0074755C) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00747564) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_0074756C) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00747574) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_0074757C) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00747584) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_0074758C) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00747594) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_0074759C) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_007475A4) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_007475AC) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_007475B4) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_007475BC) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_007475C4) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_007475CC) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_007475D4) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_007475DC) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_007475E4) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_007475EC) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_007475F4) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_007475FC) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00747604) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sShadowLinkHammerOffset.x = 0.0f;
    sShadowLinkHammerOffset.y = 0.6f;
    sShadowLinkHammerOffset.z = 0.5f;
    sShadowLinkHammerShift.x = 0.0f;
    sShadowLinkHammerShift.y = 0.0f;
    sShadowLinkHammerShift.z = -0.3f;
}

void initShadowLinkIceRodStatics()
{
    sShadowLinkIceRodTimeouts.mInfiniteLow = -1;
    sShadowLinkIceRodTimeouts.mInfiniteHigh = -1;
    sShadowLinkIceRodTimeouts.mZeroLow = 0;
    sShadowLinkIceRodTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames22) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00747844) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_0074784C) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00747854) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_0074785C) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00747864) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_0074786C) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00747874) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_0074787C) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00747884) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_0074788C) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00747894) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_0074789C) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007478A4) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_007478AC) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_007478B4) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_007478BC) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_007478C4) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_007478CC) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_007478D4) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_007478DC) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_007478E4) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_007478EC) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_007478F4) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_007478FC) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00747904) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_0074790C) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00747914) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_0074791C) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00747924) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_0074792C) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00747934) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sShadowLinkIceRodOffset.x = 0.0f;
    sShadowLinkIceRodOffset.y = 0.6f;
    sShadowLinkIceRodOffset.z = 0.5f;
    sShadowLinkIceRodShift.x = 0.0f;
    sShadowLinkIceRodShift.y = 0.0f;
    sShadowLinkIceRodShift.z = -0.3f;
}

void initShadowLinkInsectNetStatics()
{
    sShadowLinkInsectNetTimeouts.mInfiniteLow = -1;
    sShadowLinkInsectNetTimeouts.mInfiniteHigh = -1;
    sShadowLinkInsectNetTimeouts.mZeroLow = 0;
    sShadowLinkInsectNetTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames26) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0074795C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00747964) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_0074796C) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00747974) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_0074797C) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00747984) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_0074798C) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00747994) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_0074799C) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_007479A4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_007479AC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007479B4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007479BC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_007479C4) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_007479CC) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_007479D4) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_007479DC) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_007479E4) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_007479EC) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_007479F4) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_007479FC) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00747A04) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00747A0C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00747A14) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00747A1C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00747A24) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00747A2C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00747A34) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00747A3C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00747A44) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00747A4C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sShadowLinkInsectNetOffset.x = 0.0f;
    sShadowLinkInsectNetOffset.y = 0.6f;
    sShadowLinkInsectNetOffset.z = 0.5f;
    sShadowLinkInsectNetShift.x = 0.0f;
    sShadowLinkInsectNetShift.y = 0.0f;
    sShadowLinkInsectNetShift.z = -0.3f;
}

void initItemNames10()
{
    sTimeouts_0070B128.mInfiniteLow = -1;
    sTimeouts_0070B128.mInfiniteHigh = -1;
    sTimeouts_0070B128.mZeroLow = 0;
    sTimeouts_0070B128.mZeroHigh = 0;
    new ((void*)sItemNames10) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00747E84) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00747E8C) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00747E94) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00747E9C) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00747EA4) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00747EAC) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00747EB4) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00747EBC) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00747EC4) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00747ECC) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00747ED4) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00747EDC) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00747EE4) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00747EEC) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00747EF4) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00747EFC) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00747F04) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00747F0C) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00747F14) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00747F1C) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00747F24) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00747F2C) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00747F34) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00747F3C) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00747F44) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00747F4C) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00747F54) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00747F5C) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00747F64) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00747F6C) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00747F74) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initShadowLinkShieldStatics()
{
    sShadowLinkShieldTimeouts.mInfiniteLow = -1;
    sShadowLinkShieldTimeouts.mInfiniteHigh = -1;
    sShadowLinkShieldTimeouts.mZeroLow = 0;
    sShadowLinkShieldTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames31) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0074809C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_007480A4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_007480AC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_007480B4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_007480BC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_007480C4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_007480CC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_007480D4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_007480DC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_007480E4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_007480EC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007480F4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007480FC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00748104) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074810C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00748114) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0074811C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00748124) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0074812C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00748134) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0074813C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00748144) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0074814C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00748154) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0074815C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00748164) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0074816C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00748174) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0074817C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00748184) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0074818C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}
