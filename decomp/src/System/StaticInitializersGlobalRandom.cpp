#include "System/StaticInitializersGlobalRandom.hpp"

#include "Actor/ActorFactories1.hpp"
#include "Actor/ActorFactories1B.hpp"
#include "Actor/ActorFactories1C.hpp"
#include "Actor/ActorFactories2.hpp"
#include "Actor/ActorFactories3.hpp"
#include "Actor/ActorFactories4.hpp"
#include "Actor/ActorFactories5.hpp"
#include "Actor/ActorFactories6.hpp"
#include "Actor/ActorFactories7.hpp"
#include "Actor/ActorFactories8.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/BlackShueyesFormationStateInfo.hpp"
#include "Actor/Boss/EnemyBlackShueyesBodyAttack.hpp"
#include "Actor/Boss/EnemyBlackShueyesBoxHit.hpp"
#include "Actor/Boss/EnemyBlackShueyesParts.hpp"
#include "Actor/Boss/EnemyBlackShueyesRecover.hpp"
#include "Actor/Boss/EnemyBlackShueyesStates.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcWoodGirl.hpp"
#include "Actor/Object/MassPot.hpp"
#include "Actor/Object/MojCaveZoraSpring.hpp"
#include "Actor/Object/MojHeart.hpp"
#include "Actor/Object/MojPushPull.hpp"
#include "Actor/Object/MojSagesPlaceStep.hpp"
#include "Actor/Object/MojTreasureBoxBase.hpp"
#include "Actor/Object/ObjLittleBird.hpp"
#include "Library/GxCommands.hpp"
#include "Library/SndDspInterface.hpp"
#include "Library/SndVoicePlayPosition.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/AudioRenderer.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays11.hpp"
#include "System/StaticArrays2.hpp"
#include "System/StaticArrays7.hpp"
#include "System/StaticArrays8.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern f32 sEnemyBlackShueyesDefaultBaseScale;
extern s32 data_00695710;
extern s32 data_00695714;
extern u8 data_00695718[];
extern u8 data_00695720[];
extern u8 data_00695730[];
extern f32 data_00695740;
extern f32 data_00695744;
extern f32 data_00695748;
extern f32 data_0069574C;
extern u8 data_00695750[];
extern u8 data_00695760[];
extern f32 data_00695770;
extern f32 data_00695774;
extern f32 data_00695778;
extern f32 data_0069577C;
extern f32 data_00695780;
extern f32 data_00695784;
extern u8 data_00695788[];
extern u8 data_00695798[];
extern u8 data_006957A8[];
extern u8 data_006957B8[];
extern u8 data_006957C8[];
extern u8 data_006957D8[];
extern s32 data_006957DC;
extern f32 sEnemyHagureShieldDefaultBaseScale;
extern TimeoutConstants sTimeouts_00706D10;
extern TimeoutConstants sTimeouts_00706D20;
extern TimeoutConstants sActorShapeTableTimeouts;
extern TimeoutConstants sPushPullActorTimeouts;
extern TimeoutConstants sMojTreasureBoxBaseTimeouts;
extern TimeoutConstants sAreaDisableWallInTimeouts;
extern TimeoutConstants sSceneCameraParamMgrTimeouts;
extern TimeoutConstants sDynamicMeshTimeouts;
extern f32 data_00709D20;
extern f32 data_00709D24;
extern TimeoutConstants sCheckRayBoxTimeouts;
extern TimeoutConstants sTimeouts_00709ED8;
extern TimeoutConstants sArrowPaneNames36Timeouts;
extern TimeoutConstants sTimeouts_00709F90;
extern f32* sEnemyBlackShueyesBaseScale;
extern s32 data_0070A670;
extern s32 data_0070A674;
extern EnemyShapeIndices sEnemyBlackShueyesShapeIndices;
extern TimeoutConstants sEnemyBlackShueyesTimeouts;
extern TimeoutConstants sWallRingTimeouts;
extern f32* sEnemyHagureShieldBaseScale;
extern TimeoutConstants sEnemyHagureShieldTimeouts;
extern TimeoutConstants sShadowLinkResultEventTimeouts;
extern TimeoutConstants sPauseMenuTimeouts;
extern TimeoutConstants sMojCandleBaseTimeouts;
extern TimeoutConstants sMojCaveZoraPillarTimeouts;
extern TimeoutConstants sMojCaveZoraSpringTimeouts;
extern TimeoutConstants sMojDoorHyruleGateTimeouts;
extern TimeoutConstants sMojHeartTimeouts;
extern TimeoutConstants sMojPushPullTimeouts;
extern TimeoutConstants sMojSagesPlaceStepTimeouts;
extern TimeoutConstants sMojSignboardStoneTimeouts;
extern TimeoutConstants sMojSwitchSunlightTimeouts;
extern TimeoutConstants sMojWindowSunlightTimeouts;
extern TimeoutConstants sNpcStandardActorsTimeouts;
extern u8 data_0070E6AC[];
extern u8 data_0070E6B8[];
extern u8 data_0070E6D0[];
extern u8 data_0070E6E8[];
extern u8 data_0070E6F4[];
extern u8 data_0070E700[];
extern u8 data_0070E718[];
extern u8 data_0070E724[];
extern u8 data_0070E730[];
extern u8 data_0070E73C[];
extern u8 data_0070E754[];
extern u8 data_0070E760[];
extern u8 data_0070E76C[];
extern u8 data_0070E784[];
extern u8 data_0070E790[];
extern u8 data_0070E79C[];
extern u8 data_0070E7A8[];
extern u8 data_0070E7C0[];
extern u8 data_0070E7CC[];
extern u8 data_0070E7D8[];
extern u8 data_0070E7E4[];
extern u8 data_0070E7F0[];
extern u8 data_0070E808[];
extern u8 data_0070E814[];
extern u8 data_0070E820[];
extern u8 data_0070E838[];
extern u8 data_0070E844[];
extern u8 data_0070E85C[];
extern u8 data_0070E868[];
extern u8 data_0070E874[];
extern u8 data_0070E880[];
extern u8 data_0070E898[];
extern u8 data_0070E8A4[];
extern u8 data_0070E8B0[];
extern u8 data_0070E8BC[];
extern u8 data_0070E8D4[];
extern u8 data_0070E8E0[];
extern u8 data_0070E8EC[];
extern u8 data_0070E904[];
extern u8 data_0070E910[];
extern u8 data_0070E91C[];
extern u8 data_0070E934[];
extern u8 data_0070E940[];
extern u8 data_0070E94C[];
extern u8 data_0070E964[];
extern u8 data_0070E970[];
extern u8 data_0070E97C[];
extern u8 data_0070E994[];
extern u8 data_0070E9A0[];
extern u8 data_0070E9AC[];
extern u8 data_0070E9B8[];
extern u8 data_0070E9D0[];
extern u8 data_0070E9DC[];
extern u8 data_0070E9E8[];
extern TimeoutConstants sTimeouts_007150F0;
extern TimeoutConstants sGlobalRandomTimeouts;
extern TimeoutConstants sTimeouts_00716590;
extern TimeoutConstants sTimeouts_00716640;
extern TimeoutConstants sTimeouts_00716708;
extern sead::Vector3f* data_0072AA5C;
extern sead::Vector3f* data_0072AA60;
extern sead::Vector3f* data_0072AA64;
extern u8 data_0072AC8C[];
extern u8 data_0072AC94[];
extern u8 data_0072AC9C[];
extern ActionSlotNames sAreaDisableWallInActionSlotNames;
extern u8 data_0072BB2C[];
extern ActorProfile sAreaDisableWallInProfile;
extern ActionSlotNames sAreaNoCalcWallNrmActionSlotNames;
extern u8 data_0072BD94[];
extern ActorProfile sAreaNoCalcWallNrmProfile;
extern f32 data_0072BFF0;
extern f32 data_0072BFF4;
extern f32 data_0072BFF8;
extern u8 data_0073538C[];
extern u8 data_00735394[];
extern u8 data_0073539C[];
extern u8 data_007353A4[];
extern u8 data_007353AC[];
extern u8 data_007353B4[];
extern u8 data_007353BC[];
extern u8 data_007353C4[];
extern u8 data_007353CC[];
extern u8 data_007353D4[];
extern u8 data_007353DC[];
extern u8 data_007353E4[];
extern u8 data_007353EC[];
extern u8 data_007353F4[];
extern u8 data_007353FC[];
extern u8 data_00735404[];
extern u8 data_0073540C[];
extern u8 data_00735414[];
extern u8 data_0073541C[];
extern u8 data_00735424[];
extern u8 data_0073542C[];
extern u8 data_00735434[];
extern u8 data_0073543C[];
extern u8 data_00735444[];
extern u8 data_0073544C[];
extern u8 data_00735454[];
extern u8 data_0073545C[];
extern u8 data_00735464[];
extern u8 data_0073546C[];
extern u8 data_00735474[];
extern u8 data_0073547C[];
extern u8 data_0073548C[];
extern u8 data_00735494[];
extern u8 data_0073549C[];
extern ActionSlotNames sEnemyBlackShueyesActionSlotNames;
extern u8 data_00737D54[];
extern ActorProfile sEnemyBlackShueyesProfile;
extern u8 data_00737FB8[];
extern u8 data_00737FC0[];
extern u8 data_00737FC8[];
extern u8 data_00737FD8[];
extern u8 data_00737FE0[];
extern u8 data_00737FF0[];
extern u8 data_00738008[];
extern u8 data_00738010[];
extern u8 data_00738020[];
extern u8 data_00738028[];
extern u8 data_00738038[];
extern u8 data_00738058[];
extern u8 data_00738068[];
extern u8 data_00738070[];
extern u8 data_00738080[];
extern u8 data_00738088[];
extern u8 data_00738098[];
extern u8 data_007380A0[];
extern u8 data_007380B0[];
extern u8 data_007380B8[];
extern u8 data_007380D8[];
extern u8 data_007380E0[];
extern u8 data_007380E8[];
extern u8 data_007380F0[];
extern u8 data_007380F8[];
extern u8 data_00738100[];
extern u8 data_00738108[];
extern u8 data_00738110[];
extern u8 data_00738118[];
extern u8 data_00738120[];
extern u8 data_00738128[];
extern u8 data_00738130[];
extern u8 data_00738138[];
extern u8 data_00738140[];
extern u8 data_00738148[];
extern u8 data_00738150[];
extern u8 data_00738158[];
extern u8 data_00738160[];
extern u8 data_00738168[];
extern u8 data_00738178[];
extern u8 data_00738180[];
extern u8 data_00738188[];
extern ActionSlotNames sEnemyHagureShieldActionSlotNames;
extern u8 data_0073D3A0[];
extern ActorProfile sEnemyHagureShieldProfile;
extern u8 data_0074F06C[];
extern u8 data_0074F074[];
extern u8 data_0074F07C[];
extern u8 data_0074F084[];
extern u8 data_0074F08C[];
extern u8 data_0074F094[];
extern u8 data_0074F09C[];
extern u8 data_0074F0A4[];
extern u8 data_0074F0AC[];
extern u8 data_0074F0B4[];
extern u8 data_0074F0BC[];
extern u8 data_0074F0C4[];
extern u8 data_0074F0CC[];
extern u8 data_0074F0D4[];
extern u8 data_0074F0DC[];
extern u8 data_0074F0E4[];
extern u8 data_0074F0EC[];
extern u8 data_0074F0F4[];
extern u8 data_0074F0FC[];
extern u8 data_0074F104[];
extern u8 data_0074F10C[];
extern u8 data_0074F114[];
extern u8 data_0074F11C[];
extern u8 data_0074F124[];
extern u8 data_0074F12C[];
extern u8 data_0074F134[];
extern u8 data_0074F13C[];
extern u8 data_0074F144[];
extern u8 data_0074F14C[];
extern u8 data_0074F154[];
extern u8 data_0074F15C[];
extern u8 data_0074F16C[];
extern u8 data_0074F174[];
extern u8 data_0074F17C[];
extern u8 data_0074FAB8[];
extern u8 data_0074FAC0[];
extern u8 data_0074FAC8[];
extern u8 data_0074FAD8[];
extern ActionSlotNames sMojCandleFloorActionSlotNames;
extern u8 data_00751334[];
extern ActorProfile sMojCandleFloorProfile;
extern ActionSlotNames sMojCandleWallActionSlotNames;
extern u8 data_0075159C[];
extern ActorProfile sMojCandleWallProfile;
extern ActionSlotNames sMojCandleFloorHyruleActionSlotNames;
extern u8 data_00751804[];
extern ActorProfile sMojCandleFloorHyruleProfile;
extern ActionSlotNames sMojCandleWallDokuroActionSlotNames;
extern u8 data_00751A6C[];
extern ActorProfile sMojCandleWallDokuroProfile;
extern ActionSlotNames sMojCandleWallWindActionSlotNames;
extern u8 data_00751CD4[];
extern ActorProfile sMojCandleWallWindProfile;
extern ActionSlotNames sMojCandleWallWindOutSideActionSlotNames;
extern u8 data_00751F3C[];
extern ActorProfile sMojCandleWallWindOutSideProfile;
extern ActionSlotNames sMojCaveZoraPillarActionSlotNames;
extern u8 data_007521A4[];
extern ActorProfile sMojCaveZoraPillarProfile;
extern ActionSlotNames sMojCaveZoraSpringActionSlotNames;
extern u8 data_0075240C[];
extern ActorProfile sMojCaveZoraSpringProfile;
extern ActionSlotNames sMojDoorHyruleGateActionSlotNames;
extern u8 data_00755364[];
extern ActorProfile sMojDoorHyruleGateProfile;
extern ActionSlotNames sMojHeartContainerActionSlotNames;
extern u8 data_00757ED4[];
extern ActorProfile sMojHeartContainerProfile;
extern ActionSlotNames sMojHeartPieceActionSlotNames;
extern u8 data_0075813C[];
extern ActorProfile sMojHeartPieceProfile;
extern u8 data_007583A0[];
extern u8 data_007583A8[];
extern u8 data_007583B0[];
extern ActionSlotNames sMojPushPullStatueActionSlotNames;
extern u8 data_0075B29C[];
extern ActorProfile sMojPushPullStatueProfile;
extern ActionSlotNames sMojPushPullLowralStatueActionSlotNames;
extern u8 data_0075B504[];
extern ActorProfile sMojPushPullLowralStatueProfile;
extern ActionSlotNames sMojSagesPlaceStepActionSlotNames;
extern u8 data_0075CFB0[];
extern ActorProfile sMojSagesPlaceStepProfile;
extern u8 data_0075D214[];
extern u8 data_0075D21C[];
extern u8 data_0075D224[];
extern u8 data_0075D234[];
extern u8 data_0075D23C[];
extern u8 data_0075D244[];
extern u8 data_0075D24C[];
extern u8 data_0075D254[];
extern u8 data_0075D25C[];
extern u8 data_0075D26C[];
extern u8 data_0075D274[];
extern u8 data_0075D27C[];
extern u8 data_0075D284[];
extern u8 data_0075D28C[];
extern u8 data_0075D294[];
extern ActionSlotNames sMojSignboardStoneActionSlotNames;
extern u8 data_0075DA50[];
extern ActorProfile sMojSignboardStoneProfile;
extern u8 data_0075DCB4[];
extern u8 data_0075DCBC[];
extern u8 data_0075DCC4[];
extern ActionSlotNames sMojSwitchSunlightActionSlotNames;
extern u8 data_0075F018[];
extern ActorProfile sMojSwitchSunlightProfile;
extern ActionSlotNames sMojWindowSunlightActionSlotNames;
extern u8 data_0076627C[];
extern ActorProfile sMojWindowSunlightProfile;
extern ActionSlotNames sNpcDanpeiUraActionSlotNames;
extern u8 data_00777064[];
extern ActorProfile sNpcDanpeiUraProfile;
extern ActionSlotNames sNpcPriestActionSlotNames;
extern u8 data_007772CC[];
extern ActorProfile sNpcPriestProfile;
extern ActionSlotNames sNpcPriestUraActionSlotNames;
extern u8 data_00777534[];
extern ActorProfile sNpcPriestUraProfile;
extern ActionSlotNames sNpcOldLadyActionSlotNames;
extern u8 data_0077779C[];
extern ActorProfile sNpcOldLadyProfile;
extern ActionSlotNames sNpcOldLadyUraActionSlotNames;
extern u8 data_00777A04[];
extern ActorProfile sNpcOldLadyUraProfile;
extern ActionSlotNames sNpcBugBoyActionSlotNames;
extern u8 data_00777C6C[];
extern ActorProfile sNpcBugBoyProfile;
extern ActionSlotNames sNpcMiddleManActionSlotNames;
extern u8 data_00777ED4[];
extern ActorProfile sNpcMiddleManProfile;
extern ActionSlotNames sNpcMiddleLadyActionSlotNames;
extern u8 data_0077813C[];
extern ActorProfile sNpcMiddleLadyProfile;
extern ActionSlotNames sNpcWoodcutterActionSlotNames;
extern u8 data_007783A4[];
extern ActorProfile sNpcWoodcutterProfile;
extern ActionSlotNames sNpcBlacksmithActionSlotNames;
extern u8 data_0077860C[];
extern ActorProfile sNpcBlacksmithProfile;
extern ActionSlotNames sNpcBlacksmithUraActionSlotNames;
extern u8 data_00778874[];
extern ActorProfile sNpcBlacksmithUraProfile;
extern ActionSlotNames sNpcBlacksmithWifeActionSlotNames;
extern u8 data_00778ADC[];
extern ActorProfile sNpcBlacksmithWifeProfile;
extern ActionSlotNames sNpcLakeManActionSlotNames;
extern u8 data_00778D44[];
extern ActorProfile sNpcLakeManProfile;
extern ActionSlotNames sNpcKakarikoGirlActionSlotNames;
extern u8 data_00778FAC[];
extern ActorProfile sNpcKakarikoGirlProfile;
extern ActionSlotNames sNpcKakarikoBoyActionSlotNames;
extern u8 data_00779214[];
extern ActorProfile sNpcKakarikoBoyProfile;
extern ActionSlotNames sNpcMiddleLadyUraActionSlotNames;
extern u8 data_0077947C[];
extern ActorProfile sNpcMiddleLadyUraProfile;
extern ActionSlotNames sNpcMiddleManUraActionSlotNames;
extern u8 data_007796E4[];
extern ActorProfile sNpcMiddleManUraProfile;
extern ActionSlotNames sNpcMobManUraActionSlotNames;
extern u8 data_0077994C[];
extern ActorProfile sNpcMobManUraProfile;
extern ActionSlotNames sNpcMobWomanUraActionSlotNames;
extern u8 data_00779BB4[];
extern ActorProfile sNpcMobWomanUraProfile;
extern ActionSlotNames sNpcDwarfActionSlotNames;
extern u8 data_00779E1C[];
extern ActorProfile sNpcDwarfProfile;
extern ActionSlotNames sNpcDwarfUraActionSlotNames;
extern u8 data_0077A084[];
extern ActorProfile sNpcDwarfUraProfile;
extern ActionSlotNames sNpcMediumGanonActionSlotNames;
extern u8 data_0077A2EC[];
extern ActorProfile sNpcMediumGanonProfile;
extern ActionSlotNames sNpcBridgeManActionSlotNames;
extern u8 data_0077A554[];
extern ActorProfile sNpcBridgeManProfile;
extern ActionSlotNames sNpcBridgeManUraActionSlotNames;
extern u8 data_0077A7BC[];
extern ActorProfile sNpcBridgeManUraProfile;
extern ActionSlotNames sNpcCustomerActionSlotNames;
extern u8 data_0077AA24[];
extern ActorProfile sNpcCustomerProfile;
extern ActionSlotNames sNpcCustomerUraActionSlotNames;
extern u8 data_0077AC8C[];
extern ActorProfile sNpcCustomerUraProfile;
extern ActionSlotNames sNpcDressWomanActionSlotNames;
extern u8 data_0077AEF4[];
extern ActorProfile sNpcDressWomanProfile;
extern ActionSlotNames sNpcItemHusbandActionSlotNames;
extern u8 data_0077B15C[];
extern ActorProfile sNpcItemHusbandProfile;
extern ActionSlotNames sNpcMaskPriestActionSlotNames;
extern u8 data_0077B3C4[];
extern ActorProfile sNpcMaskPriestProfile;
extern ActionSlotNames sNpcMaskWomanActionSlotNames;
extern u8 data_0077B62C[];
extern ActorProfile sNpcMaskWomanProfile;
extern ActionSlotNames sNpcMaskManActionSlotNames;
extern u8 data_0077B894[];
extern ActorProfile sNpcMaskManProfile;
extern ActionSlotNames sNpcShopManGoldenBeeActionSlotNames;
extern u8 data_0077BAFC[];
extern ActorProfile sNpcShopManGoldenBeeProfile;
extern ActionSlotNames sNpcScholarActionSlotNames;
extern u8 data_0077BD64[];
extern ActorProfile sNpcScholarProfile;
extern ActionSlotNames sNpcGossipManActionSlotNames;
extern u8 data_0077BFCC[];
extern ActorProfile sNpcGossipManProfile;
extern ActionSlotNames sNpcDungeonStartActionSlotNames;
extern u8 data_0077C234[];
extern ActorProfile sNpcDungeonStartProfile;
extern ActionSlotNames sNpcDungeonGoalActionSlotNames;
extern u8 data_0077C49C[];
extern ActorProfile sNpcDungeonGoalProfile;
extern ActionSlotNames sNpcBardUraActionSlotNames;
extern u8 data_0077C704[];
extern ActorProfile sNpcBardUraProfile;
extern ActionSlotNames sNpcBardFluteUraActionSlotNames;
extern u8 data_0077C96C[];
extern ActorProfile sNpcBardFluteUraProfile;
extern ActionSlotNames sNpcCommanderUraActionSlotNames;
extern u8 data_0077CBD4[];
extern ActorProfile sNpcCommanderUraProfile;
extern ActionSlotNames sNpcThiefGirlMaskActionSlotNames;
extern u8 data_0077CE3C[];
extern ActorProfile sNpcThiefGirlMaskProfile;
extern u8 data_0077D0A0[];
extern u8 data_0077D0A8[];
extern u8 data_0077D0B0[];

void initTimeouts_005E4B18()
{
    sTimeouts_00716590.mInfiniteLow = -1;
    sTimeouts_00716590.mInfiniteHigh = -1;
    sTimeouts_00716590.mZeroLow = 0;
    sTimeouts_00716590.mZeroHigh = 0;
}

void initTimeouts_005E4B44()
{
    sTimeouts_00716708.mInfiniteLow = -1;
    sTimeouts_00716708.mInfiniteHigh = -1;
    sTimeouts_00716708.mZeroLow = 0;
    sTimeouts_00716708.mZeroHigh = 0;
}

void initGlobalRandomStatics()
{
    sGlobalRandomTimeouts.mInfiniteLow = -1;
    sGlobalRandomTimeouts.mInfiniteHigh = -1;
    sGlobalRandomTimeouts.mZeroLow = 0;
    sGlobalRandomTimeouts.mZeroHigh = 0;
}

void initTimeouts_005E4B9C()
{
    sTimeouts_00716640.mInfiniteLow = -1;
    sTimeouts_00716640.mInfiniteHigh = -1;
    sTimeouts_00716640.mZeroLow = 0;
    sTimeouts_00716640.mZeroHigh = 0;
}

void initTimeouts_005E4BC8()
{
    sTimeouts_007150F0.mInfiniteLow = -1;
    sTimeouts_007150F0.mInfiniteHigh = -1;
    sTimeouts_007150F0.mZeroLow = 0;
    sTimeouts_007150F0.mZeroHigh = 0;
}

void initVoiceManagerStatics()
{
    s32 t;
    s32 t_2;
    nn::snd::VoiceImpl* newImpl;
    sVoiceManager.mLock.mLock = 0;
    sVoiceManager.mLock.mOwner = 0;
    sVoiceManager.mLock.mLockCount = -1;
    nn::snd::Voice* voice = &sVoiceManager.mVoiceObjects[0];
    nn::snd::VoiceImpl* voiceImpl = &sVoiceManager.mVoiceImpls[0];
    s32 index = 0;
    do {
        nn::snd::Voice* newVoice = voice;
        if (newVoice) new (newVoice) nn::snd::Voice(index);
        nn::snd::Voice** slot = &sVoiceManager.mVoices[index];
        *slot = newVoice;
        voice = (nn::snd::Voice*)((u8*)voice + 0x6C);
        if (!voiceImpl) {
            newImpl = NULL;
        } else {
            new (voiceImpl) nn::snd::VoiceImpl(index);
            newImpl = voiceImpl;
        }
        index++;
        t = index;
        t_2 = 0x18;
        voiceImpl = (nn::snd::VoiceImpl*)((u8*)voiceImpl + 0x7C);
        (*slot)->mImpl = newImpl;
    } while (t < t_2);
    __aeabi_atexit();
}

void initTimeouts_005E4C90()
{
    sTimeouts_00706D10.mInfiniteLow = -1;
    sTimeouts_00706D10.mInfiniteHigh = -1;
    sTimeouts_00706D10.mZeroLow = 0;
    sTimeouts_00706D10.mZeroHigh = 0;
}

void initTimeouts_005E4CBC()
{
    sTimeouts_00706D20.mInfiniteLow = -1;
    sTimeouts_00706D20.mInfiniteHigh = -1;
    sTimeouts_00706D20.mZeroLow = 0;
    sTimeouts_00706D20.mZeroHigh = 0;
}

void initActorShapeTableStatics()
{
    sActorShapeTableTimeouts.mInfiniteLow = -1;
    sActorShapeTableTimeouts.mInfiniteHigh = -1;
    sActorShapeTableTimeouts.mZeroLow = 0;
    sActorShapeTableTimeouts.mZeroHigh = 0;
    sDefaultShapeParam.mType = 6;
    sDefaultShapeParam.unk2 = 0;
    s32 sizeX = bits(sead::Vector3f::ones.x);
    sead::Vector3f* sizeY = data_007A9258;
    data_0072AA64 = data_007A925C;
    data_0072AA5C = (sead::Vector3f*)sizeX;
    data_0072AA60 = sizeY;
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initPushPullActorStatics()
{
    sPushPullActorTimeouts.mInfiniteLow = -1;
    sPushPullActorTimeouts.mInfiniteHigh = -1;
    sPushPullActorTimeouts.mZeroLow = 0;
    sPushPullActorTimeouts.mZeroHigh = 0;
}

void initMojTreasureBoxBaseStatics()
{
    sMojTreasureBoxBaseTimeouts.mInfiniteLow = -1;
    sMojTreasureBoxBaseTimeouts.mInfiniteHigh = -1;
    sMojTreasureBoxBaseTimeouts.mZeroLow = 0;
    sMojTreasureBoxBaseTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames49) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0072AC8C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0072AC94) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0072AC9C) sead::SafeString("N_ArrowR_00");
    sMojTreasureBoxLightOffset.x = 0.0f;
    sMojTreasureBoxLightOffset.y = 1.5f;
    sMojTreasureBoxLightOffset.z = 0.6f;
}

void initAreaDisableWallInStatics()
{
    sAreaDisableWallInTimeouts.mInfiniteLow = -1;
    sAreaDisableWallInTimeouts.mInfiniteHigh = -1;
    sAreaDisableWallInTimeouts.mZeroLow = 0;
    sAreaDisableWallInTimeouts.mZeroHigh = 0;
    sAreaDisableWallInActionSlotNames.mPtrNumMax = 5;
    sAreaDisableWallInActionSlotNames.mPtrs = (void**)data_0072BB2C;
    sAreaDisableWallInActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaDisableWallInProfile) ActorProfile((s32)&createAreaDisableWallIn, cActorId_AreaDisableWallIn, "AreaDisableWallIn", (sead::PtrArrayImpl*)&sAreaDisableWallInActionSlotNames, "\225\307\202\311\223\374\202\352\202\310\202\242\203\107\203\212\203\101" /* 壁に入れないエリア */, NULL);
    sAreaNoCalcWallNrmActionSlotNames.mPtrNumMax = 5;
    sAreaNoCalcWallNrmActionSlotNames.mPtrs = (void**)data_0072BD94;
    sAreaNoCalcWallNrmActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaNoCalcWallNrmProfile) ActorProfile((s32)&createAreaNoCalcWallNrm, cActorId_AreaNoCalcWallNrm, "AreaNoCalcWallNrm", (sead::PtrArrayImpl*)&sAreaNoCalcWallNrmActionSlotNames, "\220\346\223\307\202\335\225\307\203\112\203\201\203\211\214\166\216\132\202\265\202\310\202\242\203\107\203\212\203\101" /* 先読み壁カメラ計算しないエリア */, NULL);
    data_0072BFF0 = 1.0f;
    data_0072BFF4 = 1.0f;
    data_0072BFF8 = 1.0f;
}

void initSceneCameraParamMgrStatics()
{
    sSceneCameraParamMgrTimeouts.mInfiniteLow = -1;
    sSceneCameraParamMgrTimeouts.mInfiniteHigh = -1;
    sSceneCameraParamMgrTimeouts.mZeroLow = 0;
    sSceneCameraParamMgrTimeouts.mZeroHigh = 0;
}

void initDynamicMeshStatics()
{
    sDynamicMeshTimeouts.mInfiniteLow = -1;
    sDynamicMeshTimeouts.mInfiniteHigh = -1;
    sDynamicMeshTimeouts.mZeroLow = 0;
    sDynamicMeshTimeouts.mZeroHigh = 0;
    data_00709D20 = 3.40282347e38f;
    data_00709D24 = 3.40282347e38f;
}

void initCheckRayBoxStatics()
{
    sCheckRayBoxTimeouts.mInfiniteLow = -1;
    sCheckRayBoxTimeouts.mInfiniteHigh = -1;
    sCheckRayBoxTimeouts.mZeroLow = 0;
    sCheckRayBoxTimeouts.mZeroHigh = 0;
}

void initTimeouts_005E5094()
{
    sTimeouts_00709ED8.mInfiniteLow = -1;
    sTimeouts_00709ED8.mInfiniteHigh = -1;
    sTimeouts_00709ED8.mZeroLow = 0;
    sTimeouts_00709ED8.mZeroHigh = 0;
}

void initArrowPaneNames36()
{
    sArrowPaneNames36Timeouts.mInfiniteLow = -1;
    sArrowPaneNames36Timeouts.mInfiniteHigh = -1;
    sArrowPaneNames36Timeouts.mZeroLow = 0;
    sArrowPaneNames36Timeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames36) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0073548C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00735494) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0073549C) sead::SafeString("N_ArrowR_00");
    new ((void*)sItemNames27) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0073538C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00735394) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_0073539C) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_007353A4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_007353AC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_007353B4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_007353BC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_007353C4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_007353CC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_007353D4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_007353DC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007353E4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007353EC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_007353F4) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_007353FC) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00735404) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0073540C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00735414) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0073541C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00735424) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0073542C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00735434) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0073543C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00735444) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0073544C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00735454) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0073545C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00735464) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0073546C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00735474) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0073547C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initTimeouts_005E548C()
{
    sTimeouts_00709F90.mInfiniteLow = -1;
    sTimeouts_00709F90.mInfiniteHigh = -1;
    sTimeouts_00709F90.mZeroLow = 0;
    sTimeouts_00709F90.mZeroHigh = 0;
}

void initEnemyBlackShueyesStatics()
{
    sEnemyBlackShueyesTimeouts.mInfiniteLow = -1;
    sEnemyBlackShueyesTimeouts.mInfiniteHigh = -1;
    sEnemyBlackShueyesTimeouts.mZeroLow = 0;
    sEnemyBlackShueyesTimeouts.mZeroHigh = 0;
    s32 v = data_00695710;
    s32 v2 = data_00695714;
    copy<2>((void*)data_00737FB8, (void*)data_00695718);
    sBlackShueyesFormationStates[0].mEnter[0] = v;
    sBlackShueyesFormationStates[0].mEnter[1] = v2;
    copy<2>((void*)data_00737FC0, (void*)data_006957D8);
    copy<4>((void*)data_00737FC8, (void*)data_00695720);
    copy<2>((void*)data_00737FD8, (void*)data_006957D8);
    copy<4>((void*)data_00737FE0, (void*)data_00695730);
    copy<2>((void*)data_00737FF0, (void*)data_006957D8);
    f32 x = data_00695740;
    f32 x2 = data_00695744;
    f32 x3 = data_0069574C;
    (f32&)sBlackShueyesFormationStates[3].mCalc[0] = data_00695748;
    (f32&)sBlackShueyesFormationStates[3].mCalc[1] = x3;
    (f32&)sBlackShueyesFormationStates[3].mEnter[0] = x;
    (f32&)sBlackShueyesFormationStates[3].mEnter[1] = x2;
    copy<2>((void*)data_00738008, (void*)data_006957D8);
    copy<4>((void*)data_00738010, (void*)data_00695750);
    copy<2>((void*)data_00738020, (void*)data_006957D8);
    copy<4>((void*)data_00738028, (void*)data_00695760);
    copy<2>((void*)data_00738038, (void*)data_006957D8);
    f32 x4 = data_00695774;
    f32 x5 = data_00695778;
    f32 x6 = data_0069577C;
    f32 x7 = data_00695780;
    f32 x8 = data_00695784;
    (f32&)sBlackShueyesFormationStates[6].mEnter[0] = data_00695770;
    (f32&)sBlackShueyesFormationStates[6].mEnter[1] = x4;
    (f32&)sBlackShueyesFormationStates[6].mCalc[0] = x5;
    (f32&)sBlackShueyesFormationStates[6].mCalc[1] = x6;
    (f32&)sBlackShueyesFormationStates[6].mExit[0] = x7;
    (f32&)sBlackShueyesFormationStates[6].mExit[1] = x8;
    copy<4>((void*)data_00738058, (void*)data_00695788);
    copy<2>((void*)data_00738068, (void*)data_006957D8);
    copy<4>((void*)data_00738070, (void*)data_00695798);
    copy<2>((void*)data_00738080, (void*)data_006957D8);
    copy<4>((void*)data_00738088, (void*)data_006957A8);
    copy<2>((void*)data_00738098, (void*)data_006957D8);
    copy<4>((void*)data_007380A0, (void*)data_006957B8);
    copy<2>((void*)data_007380B0, (void*)data_006957D8);
    copy<4>((void*)data_007380B8, (void*)data_006957C8);
    s32 v3 = data_006957DC;
    sBlackShueyesFormationStates[11].mExit[0] = (s32&)data_006957D8;
    sBlackShueyesFormationStates[11].mExit[1] = v3;
    new ((void*)sEnemyBlackShueyesAnimNames) sead::SafeString("walk_st");
    new ((void*)data_007380D8) sead::SafeString("walk_md");
    new ((void*)data_007380E0) sead::SafeString("walk_ed");
    new ((void*)data_007380E8) sead::SafeString("wait");
    new ((void*)data_007380F0) sead::SafeString("revive");
    new ((void*)data_007380F8) sead::SafeString("ice_wait");
    new ((void*)data_00738100) sead::SafeString("end_st");
    new ((void*)data_00738108) sead::SafeString("end_ed");
    new ((void*)data_00738110) sead::SafeString("fall_st");
    new ((void*)data_00738118) sead::SafeString("fall_ed");
    new ((void*)data_00738120) sead::SafeString("freeze_st");
    new ((void*)data_00738128) sead::SafeString("freeze_ed");
    new ((void*)data_00738130) sead::SafeString("ice_child_attack");
    new ((void*)data_00738138) sead::SafeString("ice_damage");
    new ((void*)data_00738140) sead::SafeString("ice_damage2");
    new ((void*)data_00738148) sead::SafeString("ice_triangle_attack");
    new ((void*)data_00738150) sead::SafeString("opening_warp");
    new ((void*)data_00738158) sead::SafeString("warp_st");
    new ((void*)data_00738160) sead::SafeString("warp_ed");
    new ((void*)data_00738168) sead::SafeString("transform_warp");
    new ((void*)sEnemyBlackShueyesMaterialAnimNames) sead::SafeString("end_st");
    new ((void*)data_00738178) sead::SafeString("water");
    new ((void*)data_00738180) sead::SafeString("transform_warp");
    new ((void*)data_00738188) sead::SafeString("water_stop");
    sBlackShueyesTurnStep = degToAngle(3.5f);
    sBlackShueyesMinPointAngle = degToAngle(40.0f);
    sBlackShueyesRingSpeed = degToAngle(1.5f);
    sBlackShueyesRingSpeedFast = degToAngle(3.0f);
    sBlackShueyesRingAcceleration = degToAngle(0.075f);
    sBlackShueyesSubAttackAngle = degToAngle(90.0f);
    sBlackShueyesBounceStep = degToAngle(24.0f);
    sBlackShueyesBounceStepBig = degToAngle(45.0f);
    s32 spinSpeedMax = degToAngle(10.0f);
    sBlackShueyesSpinSpeedMax = spinSpeedMax;
    s32 spinAcceleration = degToAngle(0.1f);
    sBlackShueyesSpinAcceleration = spinAcceleration;
    sBlackShueyesEscapeTurnMax = degToAngle(13.0f);
    sBlackShueyesRecoverSpinMax = spinSpeedMax;
    sBlackShueyesRecoverSpinAcceleration = degToAngle(0.2f);
    data_0070A670 = spinAcceleration;
    data_0070A674 = degToAngle(20.0f);
    sBlackShueyesAppearCameraOffset.x = 0.0f;
    sBlackShueyesAppearCameraOffset.y = -0.8f;
    sBlackShueyesAppearCameraOffset.z = -0.8f;
    sBlackShueyesRecoverCameraOffset.x = 0.0f;
    sBlackShueyesRecoverCameraOffset.y = -1.0f;
    sBlackShueyesRecoverCameraOffset.z = 0.5f;
    sBlackShueyesDieCameraOffset.x = 0.0f;
    sBlackShueyesDieCameraOffset.y = 0.0f;
    sBlackShueyesDieCameraOffset.z = -0.6f;
    sEnemyBlackShueyesShapeIndices.mAttack = 0;
    sEnemyBlackShueyesShapeIndices.mBody = 0;
    sEnemyBlackShueyesShapeIndices.mCollision = 0;
    sEnemyBlackShueyesShapeIndices.mAttack2 = 1;
    sEnemyBlackShueyesShapeIndices.mBody2 = 0xFF;
    new ((void*)&sEnemyBlackShueyesParam) EnemyParam("BlackShueyes", 0, 1, 0, &sEnemyBlackShueyesShapeIndices, 0xB);
    sEnemyBlackShueyesActionSlotNames.mPtrs = (void**)data_00737D54;
    sEnemyBlackShueyesActionSlotNames.mPtrNumMax = 5;
    sEnemyBlackShueyesActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyBlackShueyesBaseScale;
    if (!baseScale) baseScale = &sEnemyBlackShueyesDefaultBaseScale;
    new ((void*)&sEnemyBlackShueyesProfile) ActorProfile((s32)&createEnemyBlackShueyes, cActorId_EnemyBlackShueyes, "EnemyBlackShueyes", (sead::PtrArrayImpl*)&sEnemyBlackShueyesActionSlotNames, "\225\130\203\173\203\130" /* 氷ボス */, baseScale);
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initWallRingStatics()
{
    sWallRingTimeouts.mInfiniteLow = -1;
    sWallRingTimeouts.mInfiniteHigh = -1;
    sWallRingTimeouts.mZeroLow = 0;
    sWallRingTimeouts.mZeroHigh = 0;
}

void initEnemyHagureShieldStatics()
{
    EnemyShapeIndices shapes;
    sEnemyHagureShieldTimeouts.mInfiniteLow = -1;
    sEnemyHagureShieldTimeouts.mInfiniteHigh = -1;
    sEnemyHagureShieldTimeouts.mZeroLow = 0;
    sEnemyHagureShieldTimeouts.mZeroHigh = 0;
    s32 noSpeed = degToAngle(0.0f);
    sEnemyHagureShieldAngleSpeedX = noSpeed;
    sEnemyHagureShieldAngleSpeedY = noSpeed;
    sEnemyHagureShieldAngleSpeedZ = degToAngle(10.0f);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mAttack2 = -1;
    shapes.mBody2 = -1;
    new ((void*)&sEnemyHagureShieldParam) EnemyParam("HagureBoss_shield", 2, 0, 0, &shapes, 0xB);
    sEnemyHagureShieldActionSlotNames.mPtrNumMax = 5;
    sEnemyHagureShieldActionSlotNames.mPtrs = (void**)data_0073D3A0;
    sEnemyHagureShieldActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyHagureShieldBaseScale;
    if (!baseScale) baseScale = &sEnemyHagureShieldDefaultBaseScale;
    new ((void*)&sEnemyHagureShieldProfile) ActorProfile((s32)&createEnemyHagureShield, cActorId_EnemyHagureShield, "EnemyHagureShield", (sead::PtrArrayImpl*)&sEnemyHagureShieldActionSlotNames, "\202\315\202\256\202\352\203\173\203\130\227\160\217\202" /* はぐれボス用盾 */, baseScale);
}

void initShadowLinkResultEventStatics()
{
    sShadowLinkResultEventTimeouts.mInfiniteLow = -1;
    sShadowLinkResultEventTimeouts.mInfiniteHigh = -1;
    sShadowLinkResultEventTimeouts.mZeroLow = 0;
    sShadowLinkResultEventTimeouts.mZeroHigh = 0;
    new ((void*)sCrossBattleResultArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0074F16C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0074F174) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0074F17C) sead::SafeString("N_ArrowR_00");
    new ((void*)sCrossBattleResultItemNames) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0074F06C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_0074F074) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_0074F07C) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_0074F084) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_0074F08C) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_0074F094) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_0074F09C) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_0074F0A4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_0074F0AC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_0074F0B4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_0074F0BC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_0074F0C4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_0074F0CC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_0074F0D4) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074F0DC) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_0074F0E4) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0074F0EC) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_0074F0F4) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0074F0FC) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_0074F104) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0074F10C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_0074F114) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0074F11C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_0074F124) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0074F12C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_0074F134) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0074F13C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_0074F144) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0074F14C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_0074F154) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0074F15C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    new ((void*)&sCrossBattleResultFlowName) sead::SafeString("CrossBattleResult");
    __aeabi_atexit();
}

void initPauseMenuStatics()
{
    sPauseMenuTimeouts.mInfiniteLow = -1;
    sPauseMenuTimeouts.mInfiniteHigh = -1;
    sPauseMenuTimeouts.mZeroLow = 0;
    sPauseMenuTimeouts.mZeroHigh = 0;
    new ((void*)sPauseMenuArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0074FAB8) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0074FAC0) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0074FAC8) sead::SafeString("N_ArrowR_00");
    new ((void*)sPauseMenuItemNames) sead::SafeString("Continue");
    new ((void*)data_0074FAD8) sead::SafeString("Exit");
    sPauseMenuWidth = 90.0f;
    sPauseMenuHeight = 28.0f;
    sPauseMenuX = 155.0f;
    sPauseMenuY = 138.0f;
}

void initMojCandleBaseStatics()
{
    sMojCandleBaseTimeouts.mInfiniteLow = -1;
    sMojCandleBaseTimeouts.mInfiniteHigh = -1;
    sMojCandleBaseTimeouts.mZeroLow = 0;
    sMojCandleBaseTimeouts.mZeroHigh = 0;
    sMojCandleFloorActionSlotNames.mPtrNumMax = 5;
    sMojCandleFloorActionSlotNames.mPtrs = (void**)data_00751334;
    sMojCandleFloorActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojCandleFloorProfile) ActorProfile((s32)&createMojCandleFloor, cActorId_MojCandleFloor, "MojCandleFloor", (sead::PtrArrayImpl*)&sMojCandleFloorActionSlotNames, "\220\103\221\344\201\151\217\260\222\165\202\253\201\152" /* 燭台（床置き） */, NULL);
    sMojCandleWallActionSlotNames.mPtrNumMax = 5;
    sMojCandleWallActionSlotNames.mPtrs = (void**)data_0075159C;
    sMojCandleWallActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojCandleWallProfile) ActorProfile((s32)&createMojCandleWall, cActorId_MojCandleWall, "MojCandleWall", (sead::PtrArrayImpl*)&sMojCandleWallActionSlotNames, "\220\103\221\344\201\151\225\307\222\165\202\253\201\152" /* 燭台（壁置き） */, NULL);
    sMojCandleFloorHyruleActionSlotNames.mPtrNumMax = 5;
    sMojCandleFloorHyruleActionSlotNames.mPtrs = (void**)data_00751804;
    sMojCandleFloorHyruleActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojCandleFloorHyruleProfile) ActorProfile((s32)&createMojCandleFloorHyrule, cActorId_MojCandleFloorHyrule, "MojCandleFloorHyrule", (sead::PtrArrayImpl*)&sMojCandleFloorHyruleActionSlotNames, "\220\103\221\344\201\151\217\260\222\165\202\253\201\105\203\156\203\103\203\211\203\213\217\351\201\152" /* 燭台（床置き・ハイラル城） */, NULL);
    sMojCandleWallDokuroActionSlotNames.mPtrNumMax = 5;
    sMojCandleWallDokuroActionSlotNames.mPtrs = (void**)data_00751A6C;
    sMojCandleWallDokuroActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojCandleWallDokuroProfile) ActorProfile((s32)&createMojCandleWallDokuro, cActorId_MojCandleWallDokuro, "MojCandleWallDokuro", (sead::PtrArrayImpl*)&sMojCandleWallDokuroActionSlotNames, "\220\103\221\344\201\151\225\307\222\165\202\253\201\105\203\150\203\116\203\215\202\314\220\130\201\152" /* 燭台（壁置き・ドクロの森） */, NULL);
    sMojCandleWallWindActionSlotNames.mPtrNumMax = 5;
    sMojCandleWallWindActionSlotNames.mPtrs = (void**)data_00751CD4;
    sMojCandleWallWindActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojCandleWallWindProfile) ActorProfile((s32)&createMojCandleWallWind, cActorId_MojCandleWallWind, "MojCandleWallWind", (sead::PtrArrayImpl*)&sMojCandleWallWindActionSlotNames, "\220\103\221\344\201\151\225\307\222\165\202\253\201\105\225\227\202\314\212\331\211\256\223\340\201\152" /* 燭台（壁置き・風の館屋内） */, NULL);
    sMojCandleWallWindOutSideActionSlotNames.mPtrNumMax = 5;
    sMojCandleWallWindOutSideActionSlotNames.mPtrs = (void**)data_00751F3C;
    sMojCandleWallWindOutSideActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojCandleWallWindOutSideProfile) ActorProfile((s32)&createMojCandleWallWindOutSide, cActorId_MojCandleWallWindOutSide, "MojCandleWallWindOutSide", (sead::PtrArrayImpl*)&sMojCandleWallWindOutSideActionSlotNames, "\220\103\221\344\201\151\225\307\222\165\202\253\201\105\225\227\202\314\212\331\211\256\212\117\201\152" /* 燭台（壁置き・風の館屋外） */, NULL);
}

void initMojCaveZoraPillarStatics()
{
    sMojCaveZoraPillarTimeouts.mInfiniteLow = -1;
    sMojCaveZoraPillarTimeouts.mInfiniteHigh = -1;
    sMojCaveZoraPillarTimeouts.mZeroLow = 0;
    sMojCaveZoraPillarTimeouts.mZeroHigh = 0;
    sMojCaveZoraPillarActionSlotNames.mPtrNum = 0;
    sMojCaveZoraPillarActionSlotNames.mPtrNumMax = 5;
    sMojCaveZoraPillarActionSlotNames.mPtrs = (void**)data_007521A4;
    new ((void*)&sMojCaveZoraPillarProfile) ActorProfile((s32)&createMojCaveZoraPillar, cActorId_MojCaveZoraPillar, "MojCaveZoraPillar", (sead::PtrArrayImpl*)&sMojCaveZoraPillarActionSlotNames, "\203\135\201\133\203\211\202\314\220\362\202\314\222\214" /* ゾーラの泉の柱 */, NULL);
}

void initMojCaveZoraSpringStatics()
{
    sMojCaveZoraSpringTimeouts.mInfiniteLow = -1;
    sMojCaveZoraSpringTimeouts.mInfiniteHigh = -1;
    sMojCaveZoraSpringTimeouts.mZeroLow = 0;
    sMojCaveZoraSpringTimeouts.mZeroHigh = 0;
    new ((void*)sMojCaveZoraSpringMaterialAnimNames) sead::SafeString("Water_Cave");
    sMojCaveZoraSpringFirstColor0.r = 0.2f;
    sMojCaveZoraSpringFirstColor0.g = 0.0f;
    sMojCaveZoraSpringFirstColor0.b = 0.2f;
    sMojCaveZoraSpringFirstColor0.a = 1.0f;
    sMojCaveZoraSpringFirstColor1.r = 0.1f;
    sMojCaveZoraSpringFirstColor1.g = 0.0f;
    sMojCaveZoraSpringFirstColor1.b = 0.2f;
    sMojCaveZoraSpringFirstColor1.a = 1.0f;
    sMojCaveZoraSpringSecondColor0.r = 1.0f;
    sMojCaveZoraSpringSecondColor0.g = 1.0f;
    sMojCaveZoraSpringSecondColor0.b = 1.0f;
    sMojCaveZoraSpringSecondColor0.a = 1.0f;
    sMojCaveZoraSpringSecondColor1.r = 0.7f;
    sMojCaveZoraSpringSecondColor1.a = 1.0f;
    sMojCaveZoraSpringSecondColor1.g = 0.7f;
    sMojCaveZoraSpringSecondColor1.b = 0.4f;
    sMojCaveZoraSpringLastColor0.r = 0.2f;
    sMojCaveZoraSpringLastColor0.g = 0.3f;
    sMojCaveZoraSpringLastColor0.b = 0.5f;
    sMojCaveZoraSpringLastColor0.a = 0.7f;
    sMojCaveZoraSpringLastColor1.b = 0.7f;
    sMojCaveZoraSpringLastColor1.a = 1.0f;
    sMojCaveZoraSpringLastColor1.r = 0.4f;
    sMojCaveZoraSpringLastColor1.g = 0.5f;
    sMojCaveZoraSpringActionSlotNames.mPtrNum = 0;
    sMojCaveZoraSpringActionSlotNames.mPtrNumMax = 5;
    sMojCaveZoraSpringActionSlotNames.mPtrs = (void**)data_0075240C;
    new ((void*)&sMojCaveZoraSpringProfile) ActorProfile((s32)&createMojCaveZoraSpring, cActorId_MojCaveZoraSpring, "MojCaveZoraSpring", (sead::PtrArrayImpl*)&sMojCaveZoraSpringActionSlotNames, "\203\135\201\133\203\211\202\314\220\362" /* ゾーラの泉 */, NULL);
}

void initMojDoorHyruleGateStatics()
{
    sMojDoorHyruleGateTimeouts.mInfiniteLow = -1;
    sMojDoorHyruleGateTimeouts.mInfiniteHigh = -1;
    sMojDoorHyruleGateTimeouts.mZeroLow = 0;
    sMojDoorHyruleGateTimeouts.mZeroHigh = 0;
    sMojDoorHyruleGateActionSlotNames.mPtrNum = 0;
    sMojDoorHyruleGateActionSlotNames.mPtrNumMax = 5;
    sMojDoorHyruleGateActionSlotNames.mPtrs = (void**)data_00755364;
    new ((void*)&sMojDoorHyruleGateProfile) ActorProfile((s32)&createMojDoorHyruleGate, cActorId_MojDoorHyruleGate, "MojDoorHyruleGate", (sead::PtrArrayImpl*)&sMojDoorHyruleGateActionSlotNames, "\203\156\203\103\203\211\203\213\217\351\226\345" /* ハイラル城門 */, NULL);
}

void initMojHeartStatics()
{
    sMojHeartTimeouts.mInfiniteLow = -1;
    sMojHeartTimeouts.mInfiniteHigh = -1;
    sMojHeartTimeouts.mZeroLow = 0;
    sMojHeartTimeouts.mZeroHigh = 0;
    new ((void*)sMojHeartContainerArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_007583A0) sead::SafeString("N_ArrowB_00");
    new ((void*)data_007583A8) sead::SafeString("N_ArrowL_00");
    new ((void*)data_007583B0) sead::SafeString("N_ArrowR_00");
    sMojHeartContainerActionSlotNames.mPtrNumMax = 5;
    sMojHeartContainerActionSlotNames.mPtrs = (void**)data_00757ED4;
    sMojHeartContainerActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojHeartContainerProfile) ActorProfile((s32)&createMojHeart, cActorId_MojHeartContainer, "MojHeartContainer", (sead::PtrArrayImpl*)&sMojHeartContainerActionSlotNames, "\203\156\201\133\203\147\202\314\212\355" /* ハートの器 */, NULL);
    sMojHeartPieceActionSlotNames.mPtrNumMax = 5;
    sMojHeartPieceActionSlotNames.mPtrs = (void**)data_0075813C;
    sMojHeartPieceActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojHeartPieceProfile) ActorProfile((s32)&createMojHeart, cActorId_MojHeartPiece, "MojHeartPiece", (sead::PtrArrayImpl*)&sMojHeartPieceActionSlotNames, "\203\156\201\133\203\147\202\314\202\251\202\257\202\347" /* ハートのかけら */, NULL);
}

void initMojPushPullStatics()
{
    sMojPushPullTimeouts.mInfiniteLow = -1;
    sMojPushPullTimeouts.mInfiniteHigh = -1;
    sMojPushPullTimeouts.mZeroLow = 0;
    sMojPushPullTimeouts.mZeroHigh = 0;
    sMojPushPullMaxAxisAngle = degToAngle(45.0f);
    sMojPushPullStatueActionSlotNames.mPtrs = (void**)data_0075B29C;
    sMojPushPullStatueActionSlotNames.mPtrNumMax = 5;
    sMojPushPullStatueActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojPushPullStatueProfile) ActorProfile((s32)&createMojPushPull, cActorId_MojPushPullStatue, "MojPushPullStatue", (sead::PtrArrayImpl*)&sMojPushPullStatueActionSlotNames, "\211\237\202\265\210\370\202\253\220\316\221\234" /* 押し引き石像 */, NULL);
    sMojPushPullLowralStatueActionSlotNames.mPtrNumMax = 5;
    sMojPushPullLowralStatueActionSlotNames.mPtrs = (void**)data_0075B504;
    sMojPushPullLowralStatueActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojPushPullLowralStatueProfile) ActorProfile((s32)&createMojPushPull, cActorId_MojPushPullLowralStatue, "MojPushPullLowralStatue", (sead::PtrArrayImpl*)&sMojPushPullLowralStatueActionSlotNames, "\211\237\202\265\210\370\202\253\220\316\221\234\201\151\203\215\203\105\203\211\203\213\217\351\201\152" /* 押し引き石像（ロウラル城） */, NULL);
}

void initMojSagesPlaceStepStatics()
{
    sMojSagesPlaceStepTimeouts.mInfiniteLow = -1;
    sMojSagesPlaceStepTimeouts.mInfiniteHigh = -1;
    sMojSagesPlaceStepTimeouts.mZeroLow = 0;
    sMojSagesPlaceStepTimeouts.mZeroHigh = 0;
    new ((void*)sMojSagesPlaceStepArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0075D214) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0075D21C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0075D224) sead::SafeString("N_ArrowR_00");
    new ((void*)sMojSagesPlaceStepJointNames) sead::SafeString("point1");
    new ((void*)data_0075D234) sead::SafeString("point2");
    new ((void*)data_0075D23C) sead::SafeString("point3");
    new ((void*)data_0075D244) sead::SafeString("point4");
    new ((void*)data_0075D24C) sead::SafeString("point5");
    new ((void*)data_0075D254) sead::SafeString("point6");
    new ((void*)data_0075D25C) sead::SafeString("point7");
    new ((void*)sMojSagesPlaceStepAnimNames) sead::SafeString("SagesAppear1");
    new ((void*)data_0075D26C) sead::SafeString("SagesAppear2");
    new ((void*)data_0075D274) sead::SafeString("SagesAppear3");
    new ((void*)data_0075D27C) sead::SafeString("SagesAppear4");
    new ((void*)data_0075D284) sead::SafeString("SagesAppear5");
    new ((void*)data_0075D28C) sead::SafeString("SagesAppear6");
    new ((void*)data_0075D294) sead::SafeString("SagesAppear7");
    sMojSagesPlaceStepActionSlotNames.mPtrNum = 0;
    sMojSagesPlaceStepActionSlotNames.mPtrNumMax = 5;
    sMojSagesPlaceStepActionSlotNames.mPtrs = (void**)data_0075CFB0;
    new ((void*)&sMojSagesPlaceStepProfile) ActorProfile((s32)&createMojSagesPlaceStep, cActorId_MojSagesPlaceStep, "MojSagesPlaceStep", (sead::PtrArrayImpl*)&sMojSagesPlaceStepActionSlotNames, "\214\253\216\322\202\314\212\324\202\314\221\253\217\352" /* 賢者の間の足場 */, NULL);
}

void initMojSignboardStoneStatics()
{
    sMojSignboardStoneTimeouts.mInfiniteLow = -1;
    sMojSignboardStoneTimeouts.mInfiniteHigh = -1;
    sMojSignboardStoneTimeouts.mZeroLow = 0;
    sMojSignboardStoneTimeouts.mZeroHigh = 0;
    new ((void*)sMojSignboardStoneArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0075DCB4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0075DCBC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0075DCC4) sead::SafeString("N_ArrowR_00");
    new ((void*)&sSignboardBackMessageLabel) sead::SafeString("MessageBoad_Back");
    new ((void*)&sSignboardDarkMessageLabel) sead::SafeString("MessageBoad_Dark");
    sMojSignboardStoneActionSlotNames.mPtrNum = 0;
    sMojSignboardStoneActionSlotNames.mPtrNumMax = 5;
    sMojSignboardStoneActionSlotNames.mPtrs = (void**)data_0075DA50;
    new ((void*)&sMojSignboardStoneProfile) ActorProfile((s32)&createMojSignboardStone, cActorId_MojSignboardStone, "MojSignboardStone", (sead::PtrArrayImpl*)&sMojSignboardStoneActionSlotNames, "\220\316\224\305" /* 石版 */, NULL);
}

void initMojSwitchSunlightStatics()
{
    sMojSwitchSunlightTimeouts.mInfiniteLow = -1;
    sMojSwitchSunlightTimeouts.mInfiniteHigh = -1;
    sMojSwitchSunlightTimeouts.mZeroLow = 0;
    sMojSwitchSunlightTimeouts.mZeroHigh = 0;
    sMojSwitchSunlightActionSlotNames.mPtrNum = 0;
    sMojSwitchSunlightActionSlotNames.mPtrNumMax = 5;
    sMojSwitchSunlightActionSlotNames.mPtrs = (void**)data_0075F018;
    new ((void*)&sMojSwitchSunlightProfile) ActorProfile((s32)&createMojSwitchSunlight, cActorId_MojSwitchSunlight, "MojSwitchSunlight", (sead::PtrArrayImpl*)&sMojSwitchSunlightActionSlotNames, "\226\332\213\312\203\130\203\103\203\142\203\140" /* 目玉スイッチ */, NULL);
}

void initMojWindowSunlightStatics()
{
    sMojWindowSunlightTimeouts.mInfiniteLow = -1;
    sMojWindowSunlightTimeouts.mInfiniteHigh = -1;
    sMojWindowSunlightTimeouts.mZeroLow = 0;
    sMojWindowSunlightTimeouts.mZeroHigh = 0;
    sMojWindowSunlightActionSlotNames.mPtrNum = 0;
    sMojWindowSunlightActionSlotNames.mPtrNumMax = 5;
    sMojWindowSunlightActionSlotNames.mPtrs = (void**)data_0076627C;
    new ((void*)&sMojWindowSunlightProfile) ActorProfile((s32)&createMojWindowSunlight, cActorId_MojWindowSunlight, "MojWindowSunlight", (sead::PtrArrayImpl*)&sMojWindowSunlightActionSlotNames, "\214\365\215\267\202\267\221\213" /* 光差す窓 */, NULL);
}

// The actors that NpcStandard is enough for: how each of them turns, looks and talks, and its entry in the list of actors.
void initNpcStandardActorsStatics()
{
    sNpcStandardActorsTimeouts.mInfiniteLow = -1;
    sNpcStandardActorsTimeouts.mInfiniteHigh = -1;
    sNpcStandardActorsTimeouts.mZeroLow = 0;
    sNpcStandardActorsTimeouts.mZeroHigh = 0;
    new ((void*)sNpcStandardArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0077D0A0) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077D0A8) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0077D0B0) sead::SafeString("N_ArrowR_00");
    sNpcDanpeiUraParam.set(0xF, -0x12, -0x14, 0.026f, 1.0f, 1.5f, 5.0f, 3.0f, 1.2f, 0xF, 0x28, 0xA, 0x5F, 0xB4);
    sNpcPriestParam.set(0x12, -0x12, -0x14, 0.04f, 1.0f, 1.5f, 5.0f, 3.0f, 0.9f, 0xF, 0x1E, 0xA, 0x5F, 0xB4);
    sNpcPriestUraParam.set(0xD, -0x12, -0x14, 0.04f, 1.0f, 1.5f, 5.0f, 3.0f, 1.0f, 0xF, 0x1E, 0xA, 0x5F, 0xB4);
    sNpcOldLadyParam.set(0xF, -0x12, -0x14, 0.01f, 1.0f, 1.5f, 5.0f, 3.0f, 1.1f, 0xF, 0x1E, 0xA, 0x55, 0xB4);
    sNpcOldLadyUraParam.set(0xF, -0x12, -0x14, 0.01f, 1.0f, 1.5f, 5.0f, 3.0f, 1.1f, 0xF, 0x23, 1, 0x5F, 0xB4);
    sNpcBugBoyParam.set(0xF, -0x10, -0x12, 0.05f, 1.0f, 1.5f, 5.0f, 3.0f, 0.9f, 0xF, 0x14, 0x14, 0x50, 0xB4);
    sNpcMiddleManParam.set(0xC, -0x12, -0x14, 0.028f, 1.0f, 1.5f, 5.0f, 3.0f, 1.2f, 0xF, 0x1E, 0xA, 0x5F, 0xB4);
    sNpcMiddleLadyParam.set(0xE, -0x18, -0x14, 0.02f, 1.0f, 1.5f, 5.0f, 3.0f, 1.2f, 0xF, 0x1E, 0xF, 0x5A, 0xB4);
    sNpcWoodcutterParam.set(0xA, -0x12, -0x14, 0.04f, 1.0f, 1.5f, 5.0f, 3.0f, 0.5f, 0xF, 0x32, 0x1E, 0x5F, 0xB4);
    sNpcBlacksmithParam.set(0xF, -0x12, -0x14, 0.05f, 1.0f, 1.5f, 5.0f, 3.0f, 0.5f, 0xF, 0x1E, 0x14, 0x5F, 0xB4);
    sNpcBlacksmithUraParam.set(0xF, -0x12, -0x14, 0.05f, 0.98f, 1.5f, 5.0f, 3.0f, 0.5f, 0xF, 0x1E, 1, 0x5A, 0xB4);
    sNpcBlacksmithWifeParam.set(0xF, -0x12, -0x14, 0.04f, 1.0f, 1.5f, 5.0f, 3.0f, 0.8f, 0xF, 0x1E, 0x14, 0x5F, 0xB4);
    sNpcLakeManParam.set(0xF, -0x12, -0x14, 0.05f, 1.0f, 1.5f, 5.0f, 3.0f, 0.5f, 0xF, 0x28, 0x14, 0x5F, 0xB4);
    sNpcKakarikoGirlParam.set(0xA, -0x12, -0x14, 0.025f, 1.0f, 1.5f, 5.0f, 3.0f, 0.8f, 0xF, 0x1E, 0x14, 0x5F, 0xB4);
    sNpcKakarikoBoyParam.set(0xE, -0x14, -0x14, 0.02f, 1.0f, 1.5f, 5.0f, 3.0f, 0.9f, 0xF, 0x28, 0x14, 0x5F, 0xB4);
    sNpcMiddleLadyUraParam.set(0xF, -0x12, -0x14, 0.04f, 1.0f, 1.5f, 5.0f, 3.0f, 1.0f, 0xF, 0x28, 0xA, 0x5F, 0xB4);
    sNpcMiddleManUraParam.set(0xD, -0x12, -0x14, 0.04f, 1.0f, 1.5f, 5.0f, 3.0f, 1.0f, 0xF, 0x1E, 0xA, 0x5F, 0xB4);
    sNpcMobManUraParam.set(0xA, -0x12, -0x14, 0.04f, 1.0f, 1.5f, 5.0f, 3.0f, 0.5f, 0xF, 0x32, 0x1E, 0x5F, 0xB4);
    sNpcMobWomanUraParam.set(0xD, -0x14, -0x14, 0.04f, 1.0f, 1.5f, 5.0f, 3.0f, 1.0f, 0xF, 0x1E, 5, 0x5F, 0xB4);
    sNpcDwarfParam.set(0xF, -0x12, -0x14, 0.06f, 1.0f, 1.5f, 5.0f, 3.0f, 1.0f, 0xF, 0x1E, 0xA, 0x5A, 0xB4);
    sNpcDwarfUraParam.set(0xD, -0x12, -0x14, 0.06f, 1.0f, 1.5f, 5.0f, 3.0f, 1.2f, 0xF, 0x1E, 0xA, 0x5F, 0xB4);
    sNpcMediumGanonParam.set(0xA, -0x12, -0x14, 0.04f, 1.0f, 1.5f, 5.0f, 3.0f, 0.5f, 0xF, 0x32, 0x1E, 0x5F, 0xB4);
    sNpcBridgeManParam.set(0xC, -0x19, -0x14, 0.04f, 1.0f, 1.5f, 4.0f, 3.0f, 0.8f, 1, 0x1E, 1, 0x5F, 0x78);
    sNpcBridgeManUraParam.set(0xF, -0x19, -0x14, 0.04f, 1.0f, 1.5f, 4.0f, 3.0f, 1.0f, 1, 0x1E, 1, 0x5F, 0xB4);
    sNpcCustomerParam.set(0xF, -0x14, -0x12, 0.03f, 1.0f, 1.5f, 5.0f, 3.0f, 0.5f, 0xF, 0xA, 5, 0x96, 0xB4);
    sNpcCustomerUraParam.set(0xD, -0x12, -0x14, 0.05f, 1.0f, 1.5f, 5.0f, 3.0f, 1.0f, 0xF, 0x1E, 0xA, 0x5F, 0xB4);
    sNpcDressWomanParam.set(0xF, -0x12, -0x16, 0.02f, 1.0f, 1.0f, 5.0f, 3.0f, 1.2f, 0xA, 0x28, 0x14, 0x5F, 0xB4);
    sNpcItemHusbandParam.set(0xA, -0x12, -0x16, 0.02f, 1.0f, 1.0f, 5.0f, 3.0f, 1.2f, 0xA, 0x28, 0x14, 0x5F, 0xB4);
    sNpcMaskPriestParam.set(0xF, -0x12, -0x16, 0.02f, 1.15f, 1.0f, 6.0f, 3.0f, 1.9f, 0xA, 0x1E, 0xA, 0x5F, 0xB4);
    sNpcMaskWomanParam.set(0xE, -0x12, -0x16, 0.02f, 1.0f, 1.0f, 5.0f, 3.0f, 0.9f, 0xA, 0x1E, 0x14, 0x5F, 0xB4);
    sNpcMaskManParam.set(0xD, -0x16, -0x16, 0.02f, 1.0f, 1.0f, 7.0f, 3.0f, 0.8f, 0xA, 0x1E, 0xF, 0x5F, 0xB4);
    sNpcShopManGoldenBeeParam.set(0xE, -0x12, -0x16, 0.02f, 1.0f, 1.0f, 5.0f, 3.0f, 0.8f, 0xA, 0x14, 5, 0x5F, 0xB4);
    sNpcScholarParam.set(0xF, -0x12, -0x16, 0.02f, 1.0f, 1.5f, 7.0f, 3.0f, 0.5f, 0xA, 0x28, 0x14, 0x5F, 0xB4);
    sNpcGossipManParam.set(0xF, -0x12, -0x16, 0.02f, 1.0f, 1.0f, 5.0f, 3.0f, 1.2f, 0xA, 0x28, 0x14, 0x5F, 0xB4);
    sNpcDungeonStartParam.set(0xC, -0x12, -0x16, 0.02f, 1.0f, 1.0f, 5.0f, 3.0f, 1.0f, 0xA, 0x1E, 0x14, 0x5F, 0xB4);
    sNpcDungeonGoalParam.set(0xC, -0x12, -0x16, 0.02f, 1.0f, 1.0f, 5.0f, 3.0f, 1.0f, 0xA, 0x1E, 0x14, 0x5F, 0xB4);
    sNpcBardUraParam.set(0xC, -0x12, -0x16, 0.02f, 1.0f, 1.0f, 5.0f, 3.0f, 1.2f, 0xA, 0x1E, 1, 0x5F, 0xB4);
    sNpcBardFluteUraParam.set(0xD, -0x12, -0x16, 0.03f, 1.0f, 1.0f, 5.0f, 3.0f, 1.0f, 0xA, 0x28, 0x14, 0x5F, 0xB4);
    sNpcCommanderUraParam.set(0xD, -0x16, -0x16, 0.02f, 1.0f, 1.0f, 5.0f, 3.0f, 1.0f, 0xA, 0x1E, 0xA, 0x5F, 0xB4);
    sNpcThiefGirlMaskParam.set(0xE, -0x12, -0x16, 0.02f, 0.98f, 1.0f, 5.0f, 3.0f, 0.9f, 0xA, 0x1E, 0x14, 0x5F, 0xB4);
    sNpcDanpeiUraActionSlotNames.mPtrs = (void**)data_00777064;
    sNpcDanpeiUraActionSlotNames.mPtrNumMax = 5;
    sNpcDanpeiUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcDanpeiUraProfile) ActorProfile((s32)&createNpcDanpeiUra, cActorId_NpcDanpeiUra, "NpcDanpeiUra", (sead::PtrArrayImpl*)&sNpcDanpeiUraActionSlotNames, "\203\137\203\223\203\171\203\103\201\151\210\305\201\152" /* ダンペイ（闇） */, NULL);
    sNpcPriestActionSlotNames.mPtrNumMax = 5;
    sNpcPriestActionSlotNames.mPtrs = (void**)data_007772CC;
    sNpcPriestActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcPriestProfile) ActorProfile((s32)&createNpcPriest, cActorId_NpcPriest, "NpcPriest", (sead::PtrArrayImpl*)&sNpcPriestActionSlotNames, "\220\137\225\203\201\151\214\365\201\152" /* 神父（光） */, NULL);
    sNpcPriestUraActionSlotNames.mPtrNumMax = 5;
    sNpcPriestUraActionSlotNames.mPtrs = (void**)data_00777534;
    sNpcPriestUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcPriestUraProfile) ActorProfile((s32)&createNpcPriestUra, cActorId_NpcPriestUra, "NpcPriestUra", (sead::PtrArrayImpl*)&sNpcPriestUraActionSlotNames, "\220\137\225\203\201\151\210\305\201\152" /* 神父（闇） */, NULL);
    sNpcOldLadyActionSlotNames.mPtrNumMax = 5;
    sNpcOldLadyActionSlotNames.mPtrs = (void**)data_0077779C;
    sNpcOldLadyActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcOldLadyProfile) ActorProfile((s32)&createNpcOldLady, cActorId_NpcOldLady, "NpcOldLady", (sead::PtrArrayImpl*)&sNpcOldLadyActionSlotNames, "\211\306\220\255\225\167\202\263\202\361\201\151\214\365\201\152" /* 家政婦さん（光） */, NULL);
    sNpcOldLadyUraActionSlotNames.mPtrNumMax = 5;
    sNpcOldLadyUraActionSlotNames.mPtrs = (void**)data_00777A04;
    sNpcOldLadyUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcOldLadyUraProfile) ActorProfile((s32)&createNpcOldLadyUra, cActorId_NpcOldLadyUra, "NpcOldLadyUra", (sead::PtrArrayImpl*)&sNpcOldLadyUraActionSlotNames, "\211\306\220\255\225\167\202\263\202\361\201\151\210\305\201\152" /* 家政婦さん（闇） */, NULL);
    sNpcBugBoyActionSlotNames.mPtrNumMax = 5;
    sNpcBugBoyActionSlotNames.mPtrs = (void**)data_00777C6C;
    sNpcBugBoyActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcBugBoyProfile) ActorProfile((s32)&createNpcBugBoy, cActorId_NpcBugBoy, "NpcBugBoy", (sead::PtrArrayImpl*)&sNpcBugBoyActionSlotNames, "\222\216\216\346\202\350\202\250\202\266\202\263\202\361" /* 虫取りおじさん */, NULL);
    sNpcMiddleManActionSlotNames.mPtrNumMax = 5;
    sNpcMiddleManActionSlotNames.mPtrs = (void**)data_00777ED4;
    sNpcMiddleManActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcMiddleManProfile) ActorProfile((s32)&createNpcMiddleMan, cActorId_NpcMiddleMan, "NpcMiddleMan", (sead::PtrArrayImpl*)&sNpcMiddleManActionSlotNames, "\202\250\202\266\202\263\202\361" /* おじさん */, NULL);
    sNpcMiddleLadyActionSlotNames.mPtrNumMax = 5;
    sNpcMiddleLadyActionSlotNames.mPtrs = (void**)data_0077813C;
    sNpcMiddleLadyActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcMiddleLadyProfile) ActorProfile((s32)&createNpcMiddleLady, cActorId_NpcMiddleLady, "NpcMiddleLady", (sead::PtrArrayImpl*)&sNpcMiddleLadyActionSlotNames, "\202\250\202\316\202\263\202\361" /* おばさん */, NULL);
    sNpcWoodcutterActionSlotNames.mPtrNumMax = 5;
    sNpcWoodcutterActionSlotNames.mPtrs = (void**)data_007783A4;
    sNpcWoodcutterActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcWoodcutterProfile) ActorProfile((s32)&createNpcWoodcutter, cActorId_NpcWoodcutter, "NpcWoodcutter", (sead::PtrArrayImpl*)&sNpcWoodcutterActionSlotNames, "\202\253\202\261\202\350" /* きこり */, NULL);
    sNpcBlacksmithActionSlotNames.mPtrs = (void**)data_0077860C;
    sNpcBlacksmithActionSlotNames.mPtrNumMax = 5;
    sNpcBlacksmithActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcBlacksmithProfile) ActorProfile((s32)&createNpcBlacksmith, cActorId_NpcBlacksmith, "NpcBlacksmith", (sead::PtrArrayImpl*)&sNpcBlacksmithActionSlotNames, "\222\142\226\350\211\256\202\314\220\145\225\373\201\151\214\365\201\152" /* 鍛冶屋の親方（光） */, NULL);
    sNpcBlacksmithUraActionSlotNames.mPtrNumMax = 5;
    sNpcBlacksmithUraActionSlotNames.mPtrs = (void**)data_00778874;
    sNpcBlacksmithUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcBlacksmithUraProfile) ActorProfile((s32)&createNpcBlacksmithUra, cActorId_NpcBlacksmithUra, "NpcBlacksmithUra", (sead::PtrArrayImpl*)&sNpcBlacksmithUraActionSlotNames, "\222\142\226\350\211\256\202\314\220\145\225\373\201\151\210\305\201\152" /* 鍛冶屋の親方（闇） */, NULL);
    sNpcBlacksmithWifeActionSlotNames.mPtrNumMax = 5;
    sNpcBlacksmithWifeActionSlotNames.mPtrs = (void**)data_00778ADC;
    sNpcBlacksmithWifeActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcBlacksmithWifeProfile) ActorProfile((s32)&createNpcBlacksmithWife, cActorId_NpcBlacksmithWife, "NpcBlacksmithWife", (sead::PtrArrayImpl*)&sNpcBlacksmithWifeActionSlotNames, "\222\142\226\350\211\256\202\314\215\310" /* 鍛冶屋の妻 */, NULL);
    sNpcLakeManActionSlotNames.mPtrs = (void**)data_00778D44;
    sNpcLakeManActionSlotNames.mPtrNumMax = 5;
    sNpcLakeManActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcLakeManProfile) ActorProfile((s32)&createNpcLakeMan, cActorId_NpcLakeMan, "NpcLakeMan", (sead::PtrArrayImpl*)&sNpcLakeManActionSlotNames, "\203\156\203\103\203\212\203\101\214\316\202\314\202\250\214\132\202\263\202\361" /* ハイリア湖のお兄さん */, NULL);
    sNpcKakarikoGirlActionSlotNames.mPtrNumMax = 5;
    sNpcKakarikoGirlActionSlotNames.mPtrs = (void**)data_00778FAC;
    sNpcKakarikoGirlActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcKakarikoGirlProfile) ActorProfile((s32)&createNpcKakarikoGirl, cActorId_NpcKakarikoGirl, "NpcKakarikoGirl", (sead::PtrArrayImpl*)&sNpcKakarikoGirlActionSlotNames, "\217\227\202\314\216\161" /* 女の子 */, NULL);
    sNpcKakarikoBoyActionSlotNames.mPtrNumMax = 5;
    sNpcKakarikoBoyActionSlotNames.mPtrs = (void**)data_00779214;
    sNpcKakarikoBoyActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcKakarikoBoyProfile) ActorProfile((s32)&createNpcKakarikoBoy, cActorId_NpcKakarikoBoy, "NpcKakarikoBoy", (sead::PtrArrayImpl*)&sNpcKakarikoBoyActionSlotNames, "\222\152\202\314\216\161" /* 男の子 */, NULL);
    sNpcMiddleLadyUraActionSlotNames.mPtrNumMax = 5;
    sNpcMiddleLadyUraActionSlotNames.mPtrs = (void**)data_0077947C;
    sNpcMiddleLadyUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcMiddleLadyUraProfile) ActorProfile((s32)&createNpcMiddleLadyUra, cActorId_NpcMiddleLadyUra, "NpcMiddleLadyUra", (sead::PtrArrayImpl*)&sNpcMiddleLadyUraActionSlotNames, "\202\250\202\316\202\263\202\361\201\151\210\305\201\152" /* おばさん（闇） */, NULL);
    sNpcMiddleManUraActionSlotNames.mPtrNumMax = 5;
    sNpcMiddleManUraActionSlotNames.mPtrs = (void**)data_007796E4;
    sNpcMiddleManUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcMiddleManUraProfile) ActorProfile((s32)&createNpcMiddleManUra, cActorId_NpcMiddleManUra, "NpcMiddleManUra", (sead::PtrArrayImpl*)&sNpcMiddleManUraActionSlotNames, "\202\250\202\266\202\263\202\361\201\151\210\305\201\152" /* おじさん（闇） */, NULL);
    sNpcMobManUraActionSlotNames.mPtrNumMax = 5;
    sNpcMobManUraActionSlotNames.mPtrs = (void**)data_0077994C;
    sNpcMobManUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcMobManUraProfile) ActorProfile((s32)&createNpcMobManUra, cActorId_NpcMobManUra, "NpcMobManUra", (sead::PtrArrayImpl*)&sNpcMobManUraActionSlotNames, "\216\341\202\242\222\152\201\151\210\305\201\152" /* 若い男（闇） */, NULL);
    sNpcMobWomanUraActionSlotNames.mPtrNumMax = 5;
    sNpcMobWomanUraActionSlotNames.mPtrs = (void**)data_00779BB4;
    sNpcMobWomanUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcMobWomanUraProfile) ActorProfile((s32)&createNpcMobWomanUra, cActorId_NpcMobWomanUra, "NpcMobWomanUra", (sead::PtrArrayImpl*)&sNpcMobWomanUraActionSlotNames, "\216\341\202\242\217\227\201\151\210\305\201\152" /* 若い女（闇） */, NULL);
    sNpcDwarfActionSlotNames.mPtrNumMax = 5;
    sNpcDwarfActionSlotNames.mPtrs = (void**)data_00779E1C;
    sNpcDwarfActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcDwarfProfile) ActorProfile((s32)&createNpcDwarf, cActorId_NpcDwarf, "NpcDwarf", (sead::PtrArrayImpl*)&sNpcDwarfActionSlotNames, "\222\142\226\350\211\256\202\314\220\105\220\154\201\151\214\365\201\152" /* 鍛冶屋の職人（光） */, NULL);
    sNpcDwarfUraActionSlotNames.mPtrs = (void**)data_0077A084;
    sNpcDwarfUraActionSlotNames.mPtrNumMax = 5;
    sNpcDwarfUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcDwarfUraProfile) ActorProfile((s32)&createNpcDwarfUra, cActorId_NpcDwarfUra, "NpcDwarfUra", (sead::PtrArrayImpl*)&sNpcDwarfUraActionSlotNames, "\222\142\226\350\211\256\202\314\220\105\220\154\201\151\210\305\201\152" /* 鍛冶屋の職人（闇） */, NULL);
    sNpcMediumGanonActionSlotNames.mPtrNumMax = 5;
    sNpcMediumGanonActionSlotNames.mPtrs = (void**)data_0077A2EC;
    sNpcMediumGanonActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcMediumGanonProfile) ActorProfile((s32)&createNpcMediumGanon, cActorId_NpcMediumGanon, "NpcMediumGanon", (sead::PtrArrayImpl*)&sNpcMediumGanonActionSlotNames, "NPC\203\201\203\146\203\102\203\105\203\200\203\113\203\155\203\223" /* NPCメディウムガノン */, NULL);
    sNpcBridgeManActionSlotNames.mPtrs = (void**)data_0077A554;
    sNpcBridgeManActionSlotNames.mPtrNumMax = 5;
    sNpcBridgeManActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcBridgeManProfile) ActorProfile((s32)&createNpcBridgeMan, cActorId_NpcBridgeMan, "NpcBridgeMan", (sead::PtrArrayImpl*)&sNpcBridgeManActionSlotNames, "\213\264\202\314\211\272\202\250\202\266\202\263\202\361\201\151\214\365\201\152" /* 橋の下おじさん（光） */, NULL);
    sNpcBridgeManUraActionSlotNames.mPtrNumMax = 5;
    sNpcBridgeManUraActionSlotNames.mPtrs = (void**)data_0077A7BC;
    sNpcBridgeManUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcBridgeManUraProfile) ActorProfile((s32)&createNpcBridgeManUra, cActorId_NpcBridgeManUra, "NpcBridgeManUra", (sead::PtrArrayImpl*)&sNpcBridgeManUraActionSlotNames, "\213\264\202\314\211\272\202\250\202\266\202\263\202\361\201\151\210\305\201\152" /* 橋の下おじさん（闇） */, NULL);
    sNpcCustomerActionSlotNames.mPtrs = (void**)data_0077AA24;
    sNpcCustomerActionSlotNames.mPtrNumMax = 5;
    sNpcCustomerActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcCustomerProfile) ActorProfile((s32)&createNpcCustomer, cActorId_NpcCustomer, "NpcCustomer", (sead::PtrArrayImpl*)&sNpcCustomerActionSlotNames, "\217\355\230\101\213\161\201\151\214\365\201\152" /* 常連客（光） */, NULL);
    sNpcCustomerUraActionSlotNames.mPtrNumMax = 5;
    sNpcCustomerUraActionSlotNames.mPtrs = (void**)data_0077AC8C;
    sNpcCustomerUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcCustomerUraProfile) ActorProfile((s32)&createNpcCustomerUra, cActorId_NpcCustomerUra, "NpcCustomerUra", (sead::PtrArrayImpl*)&sNpcCustomerUraActionSlotNames, "\217\355\230\101\213\161\201\151\210\305\201\152" /* 常連客（闇） */, NULL);
    sNpcDressWomanActionSlotNames.mPtrNumMax = 5;
    sNpcDressWomanActionSlotNames.mPtrs = (void**)data_0077AEF4;
    sNpcDressWomanActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcDressWomanProfile) ActorProfile((s32)&createNpcDressWoman, cActorId_NpcDressWoman, "NpcDressWoman", (sead::PtrArrayImpl*)&sNpcDressWomanActionSlotNames, "\202\250\202\313\202\246\202\263\202\361" /* おねえさん */, NULL);
    sNpcItemHusbandActionSlotNames.mPtrNumMax = 5;
    sNpcItemHusbandActionSlotNames.mPtrs = (void**)data_0077B15C;
    sNpcItemHusbandActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcItemHusbandProfile) ActorProfile((s32)&createNpcItemHusband, cActorId_NpcItemHusband, "NpcItemHusband", (sead::PtrArrayImpl*)&sNpcItemHusbandActionSlotNames, "\203\101\203\103\203\145\203\200\211\256\202\314\225\166" /* アイテム屋の夫 */, NULL);
    sNpcMaskPriestActionSlotNames.mPtrs = (void**)data_0077B3C4;
    sNpcMaskPriestActionSlotNames.mPtrNumMax = 5;
    sNpcMaskPriestActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcMaskPriestProfile) ActorProfile((s32)&createNpcMaskPriest, cActorId_NpcMaskPriest, "NpcMaskPriest", (sead::PtrArrayImpl*)&sNpcMaskPriestActionSlotNames, "\211\274\226\312\202\314\213\263\221\143" /* 仮面の教祖 */, NULL);
    sNpcMaskWomanActionSlotNames.mPtrNumMax = 5;
    sNpcMaskWomanActionSlotNames.mPtrs = (void**)data_0077B62C;
    sNpcMaskWomanActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcMaskWomanProfile) ActorProfile((s32)&createNpcMaskWoman, cActorId_NpcMaskWoman, "NpcMaskWoman", (sead::PtrArrayImpl*)&sNpcMaskWomanActionSlotNames, "\211\274\226\312\202\314\220\115\216\322\201\151\217\227\220\253\201\152" /* 仮面の信者（女性） */, NULL);
    sNpcMaskManActionSlotNames.mPtrNumMax = 5;
    sNpcMaskManActionSlotNames.mPtrs = (void**)data_0077B894;
    sNpcMaskManActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcMaskManProfile) ActorProfile((s32)&createNpcMaskMan, cActorId_NpcMaskMan, "NpcMaskMan", (sead::PtrArrayImpl*)&sNpcMaskManActionSlotNames, "\211\274\226\312\202\314\220\115\216\322\201\151\222\152\220\253\201\152" /* 仮面の信者（男性） */, NULL);
    sNpcShopManGoldenBeeActionSlotNames.mPtrNumMax = 5;
    sNpcShopManGoldenBeeActionSlotNames.mPtrs = (void**)data_0077BAFC;
    sNpcShopManGoldenBeeActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcShopManGoldenBeeProfile) ActorProfile((s32)&createNpcShopManGoldenBee, cActorId_NpcShopManGoldenBee, "NpcShopManGoldenBee", (sead::PtrArrayImpl*)&sNpcShopManGoldenBeeActionSlotNames, "\211\251\213\340\202\314\203\156\203\140\211\256" /* 黄金のハチ屋 */, NULL);
    sNpcScholarActionSlotNames.mPtrNumMax = 5;
    sNpcScholarActionSlotNames.mPtrs = (void**)data_0077BD64;
    sNpcScholarActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcScholarProfile) ActorProfile((s32)&createNpcScholar, cActorId_NpcScholar, "NpcScholar", (sead::PtrArrayImpl*)&sNpcScholarActionSlotNames, "\202\250\217\351\202\314\225\266\212\257" /* お城の文官 */, NULL);
    sNpcGossipManActionSlotNames.mPtrNumMax = 5;
    sNpcGossipManActionSlotNames.mPtrs = (void**)data_0077BFCC;
    sNpcGossipManActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcGossipManProfile) ActorProfile((s32)&createNpcGossipMan, cActorId_NpcGossipMan, "NpcGossipMan", (sead::PtrArrayImpl*)&sNpcGossipManActionSlotNames, "\203\123\203\126\203\142\203\166\202\263\202\361" /* ゴシップさん */, NULL);
    sNpcDungeonStartActionSlotNames.mPtrNumMax = 5;
    sNpcDungeonStartActionSlotNames.mPtrs = (void**)data_0077C234;
    sNpcDungeonStartActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcDungeonStartProfile) ActorProfile((s32)&createNpcDungeonStart, cActorId_NpcDungeonStart, "NpcDungeonStart", (sead::PtrArrayImpl*)&sNpcDungeonStartActionSlotNames, "\203\137\203\223\203\127\203\207\203\223\214\132\222\355\201\151\214\132\201\152" /* ダンジョン兄弟（兄） */, NULL);
    sNpcDungeonGoalActionSlotNames.mPtrNumMax = 5;
    sNpcDungeonGoalActionSlotNames.mPtrs = (void**)data_0077C49C;
    sNpcDungeonGoalActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcDungeonGoalProfile) ActorProfile((s32)&createNpcDungeonGoal, cActorId_NpcDungeonGoal, "NpcDungeonGoal", (sead::PtrArrayImpl*)&sNpcDungeonGoalActionSlotNames, "\203\137\203\223\203\127\203\207\203\223\214\132\222\355\201\151\222\355\201\152" /* ダンジョン兄弟（弟） */, NULL);
    sNpcBardUraActionSlotNames.mPtrNumMax = 5;
    sNpcBardUraActionSlotNames.mPtrs = (void**)data_0077C704;
    sNpcBardUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcBardUraProfile) ActorProfile((s32)&createNpcBardUra, cActorId_NpcBardUra, "NpcBardUra", (sead::PtrArrayImpl*)&sNpcBardUraActionSlotNames, "\213\341\227\126\216\215\220\154\201\151\210\305\201\152" /* 吟遊詩人（闇） */, NULL);
    sNpcBardFluteUraActionSlotNames.mPtrNumMax = 5;
    sNpcBardFluteUraActionSlotNames.mPtrs = (void**)data_0077C96C;
    sNpcBardFluteUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcBardFluteUraProfile) ActorProfile((s32)&createNpcBardFluteUra, cActorId_NpcBardFluteUra, "NpcBardFluteUra", (sead::PtrArrayImpl*)&sNpcBardFluteUraActionSlotNames, "\223\112\220\201\202\253\217\255\224\116\201\151\210\305\201\152" /* 笛吹き少年（闇） */, NULL);
    sNpcCommanderUraActionSlotNames.mPtrNumMax = 5;
    sNpcCommanderUraActionSlotNames.mPtrs = (void**)data_0077CBD4;
    sNpcCommanderUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcCommanderUraProfile) ActorProfile((s32)&createNpcCommanderUra, cActorId_NpcCommanderUra, "NpcCommanderUra", (sead::PtrArrayImpl*)&sNpcCommanderUraActionSlotNames, "\225\272\216\155\222\267\201\151\210\305\201\152" /* 兵士長（闇） */, NULL);
    sNpcThiefGirlMaskActionSlotNames.mPtrNumMax = 5;
    sNpcThiefGirlMaskActionSlotNames.mPtrs = (void**)data_0077CE3C;
    sNpcThiefGirlMaskActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcThiefGirlMaskProfile) ActorProfile((s32)&createNpcThiefGirlMask, cActorId_NpcThiefGirlMask, "NpcThiefGirlMask", (sead::PtrArrayImpl*)&sNpcThiefGirlMaskActionSlotNames, "\211\274\226\312\202\360\202\302\202\257\202\275\217\227\223\220\221\257" /* 仮面をつけた女盗賊 */, NULL);
    new ((void*)sNpcPriestAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E6E8) sead::SafeString("talk");
    new ((void*)data_0070E6F4) sead::SafeString("step");
    new ((void*)data_0070E700) sead::SafeString("fall");
    new ((void*)sNpcOldLadyAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E718) sead::SafeString("talk");
    new ((void*)data_0070E724) sead::SafeString("step");
    new ((void*)data_0070E730) sead::SafeString("walk");
    new ((void*)data_0070E73C) sead::SafeString("cry_run");
    new ((void*)sNpcBugBoyAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E754) sead::SafeString("talk");
    new ((void*)data_0070E760) sead::SafeString("step");
    new ((void*)data_0070E76C) sead::SafeString("random");
    new ((void*)sNpcBlacksmithUraAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E784) sead::SafeString("talk");
    new ((void*)data_0070E790) sead::SafeString("step");
    new ((void*)data_0070E79C) sead::SafeString("walk");
    new ((void*)data_0070E7A8) sead::SafeString("wait_sit");
    new ((void*)sNpcBlacksmithWifeAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E7C0) sead::SafeString("talk");
    new ((void*)data_0070E7CC) sead::SafeString("step");
    new ((void*)data_0070E7D8) sead::SafeString("walk");
    new ((void*)data_0070E7E4) sead::SafeString("wait_sad");
    new ((void*)data_0070E7F0) sead::SafeString("talk_sad");
    new ((void*)sNpcLakeManAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E808) sead::SafeString("talk");
    new ((void*)data_0070E814) sead::SafeString("step");
    new ((void*)data_0070E820) sead::SafeString("random");
    new ((void*)sNpcMobWomanUraAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E838) sead::SafeString("talk");
    new ((void*)data_0070E844) sead::SafeString("random");
    new ((void*)sNpcDwarfAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E85C) sead::SafeString("talk");
    new ((void*)data_0070E868) sead::SafeString("step");
    new ((void*)data_0070E874) sead::SafeString("walk");
    new ((void*)data_0070E880) sead::SafeString("knock");
    new ((void*)sNpcDwarfUraAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E898) sead::SafeString("talk");
    new ((void*)data_0070E8A4) sead::SafeString("step");
    new ((void*)data_0070E8B0) sead::SafeString("walk");
    new ((void*)data_0070E8BC) sead::SafeString("knock");
    new ((void*)sNpcCustomerAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E8D4) sead::SafeString("talk");
    new ((void*)data_0070E8E0) sead::SafeString("step");
    new ((void*)data_0070E8EC) sead::SafeString("drink");
    new ((void*)sNpcCustomerUraAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E904) sead::SafeString("talk");
    new ((void*)data_0070E910) sead::SafeString("step");
    new ((void*)data_0070E91C) sead::SafeString("laugh");
    new ((void*)sNpcItemHusbandAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E934) sead::SafeString("talk");
    new ((void*)data_0070E940) sead::SafeString("step");
    new ((void*)data_0070E94C) sead::SafeString("random");
    new ((void*)sNpcMaskPriestAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E964) sead::SafeString("talk");
    new ((void*)data_0070E970) sead::SafeString("step");
    new ((void*)data_0070E97C) sead::SafeString("random");
    new ((void*)sNpcBardFluteUraAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E994) sead::SafeString("talk");
    new ((void*)data_0070E9A0) sead::SafeString("step");
    new ((void*)data_0070E9AC) sead::SafeString("walk");
    new ((void*)data_0070E9B8) sead::SafeString("search");
    new ((void*)sNpcCommanderUraAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E9D0) sead::SafeString("talk");
    new ((void*)data_0070E9DC) sead::SafeString("step");
    new ((void*)data_0070E9E8) sead::SafeString("drink");
    new ((void*)sNpcStandardStepAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E6AC) sead::SafeString("talk");
    new ((void*)data_0070E6B8) sead::SafeString("step");
    new ((void*)sNpcStandardTalkAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E6D0) sead::SafeString("talk");
}
