#include "System/StaticInitializersDspInterface.hpp"

#include "Actor/ActorCallbacks3.hpp"
#include "Actor/ActorFactories1.hpp"
#include "Actor/ActorFactories1B.hpp"
#include "Actor/ActorFactories4.hpp"
#include "Actor/ActorFactories5.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyMediumStates3.hpp"
#include "Actor/Boss/LineXZ.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyBubble.hpp"
#include "Actor/Enemy/EnemyClione.hpp"
#include "Actor/Enemy/EnemyCrowlyStates.hpp"
#include "Actor/Enemy/EnemyShadowLinkSweepContact.hpp"
#include "Actor/Item/PickupItem.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcBirdLift.hpp"
#include "Actor/Npc/NpcBirdLiftCollect.hpp"
#include "Actor/Npc/NpcBirdLiftCollectSandRod.hpp"
#include "Actor/Npc/NpcFairyBig.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcGameGiriGiriBase.hpp"
#include "Actor/Npc/NpcGameRace.hpp"
#include "Actor/Npc/NpcWoodGirl.hpp"
#include "Actor/Object/MaterialInfo.hpp"
#include "Actor/Object/MojPillarUp.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjOmugaiShell.hpp"
#include "Collision/MaterialTable.hpp"
#include "Event/GameOverEvent.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/GxCommands.hpp"
#include "Library/SndDspInterface.hpp"
#include "Math/Angle.hpp"
#include "Menu/GiriGiriResultParts.hpp"
#include "Message/MessageWriterPage.hpp"
#include "Net/CrossMessageParam.hpp"
#include "Sound/AudioRenderer.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/S_00727A20.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays10.hpp"
#include "System/StaticArrays13.hpp"
#include "System/StaticArrays15.hpp"
#include "System/StaticArrays16.hpp"
#include "System/StaticArrays17.hpp"
#include "System/StaticArrays18.hpp"
#include "System/StaticArrays19.hpp"
#include "System/StaticArrays3.hpp"
#include "System/StaticArrays5.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern f32 sEnemyBubbleDefaultBaseScale;
extern f32 sEnemyClioneDefaultBaseScale;
extern f32 sEnemyCrowlyDefaultBaseScale;
extern f32 sEnemyKyuneDefaultBaseScale;
extern f32 sEnemyGapuraDefaultBaseScale;
extern f32 sEnemyKuLandDefaultBaseScale;
extern f32 sEnemyLeeverDefaultBaseScale;
extern f32 sEnemyMediumDefaultBaseScale;
extern f32 sEnemyOmugaiDefaultBaseScale;
extern f32 sEnemyTainonDefaultBaseScale;
extern f32 sEnemyTendolDefaultBaseScale;
extern f32 sNpcBirdLiftDefaultBaseScale;
extern TimeoutConstants sActorTimeouts;
extern TimeoutConstants sTimeouts_00708738;
extern TimeoutConstants sTimeouts_00708880;
extern TimeoutConstants sAreaThunderTimeouts;
extern TimeoutConstants sTimeouts_00708A40;
extern TimeoutConstants sTimeouts_00709A18;
extern TimeoutConstants sMaterialInfoTimeouts;
extern TimeoutConstants sTimeouts_00709D90;
extern TimeoutConstants sCrossMgrTimeouts;
extern f32* sEnemyBubbleBaseScale;
extern TimeoutConstants sEnemyBubbleTimeouts;
extern f32* sEnemyClioneBaseScale;
extern TimeoutConstants sEnemyClioneTimeouts;
extern f32* sEnemyCrowlyBaseScale;
extern f32* sEnemyKyuneBaseScale;
extern TimeoutConstants sEnemyCrowlyTimeouts;
extern f32* sEnemyGapuraBaseScale;
extern TimeoutConstants sEnemyGapuraTimeouts;
extern f32* sEnemyKuLandBaseScale;
extern TimeoutConstants sEnemyKuLandTimeouts;
extern f32* sEnemyLeeverBaseScale;
extern TimeoutConstants sEnemyLeeverTimeouts;
extern f32* sEnemyMediumBaseScale;
extern TimeoutConstants sEnemyMediumTimeouts;
extern f32* sEnemyOmugaiBaseScale;
extern TimeoutConstants sEnemyOmugaiTimeouts;
extern f32* sEnemyTainonBaseScale;
extern TimeoutConstants sEnemyTainonTimeouts;
extern f32* sEnemyTendolBaseScale;
extern TimeoutConstants sEnemyTendolTimeouts;
extern TimeoutConstants sTimeouts_0070B688;
extern TimeoutConstants sTimeouts_0070B7D0;
extern TimeoutConstants sTimeouts_0070B830;
extern TimeoutConstants sWindowFocusMgrTimeouts;
extern TimeoutConstants sAnimLayoutTimeouts;
extern TimeoutConstants sTimeouts_0070B8E8;
extern TimeoutConstants sLightMgrTimeouts;
extern TimeoutConstants sTimeouts_0070BB30;
extern TimeoutConstants sFilterMgrTimeouts;
extern TimeoutConstants sTimeouts_0070BC50;
extern TimeoutConstants sTimeouts_0070BD08;
extern TimeoutConstants sMojBossSandTimeouts;
extern TimeoutConstants sMojDoorBossTimeouts;
extern TimeoutConstants sMojEyeStandTimeouts;
extern TimeoutConstants sMojPillarUpTimeouts;
extern TimeoutConstants sMojSunlightTimeouts;
extern u8 data_0070C460;
extern TimeoutConstants sTimeouts_0070C470;
extern TimeoutConstants sMassFloorBgTimeouts;
extern TimeoutConstants sMassTileIceTimeouts;
extern TimeoutConstants sMessageWriterTimeouts;
extern TimeoutConstants sMiniGameMgrTimeouts;
extern TimeoutConstants sNpcBirdLiftTimeouts;
extern TimeoutConstants sNpcFairyBigTimeouts;
extern u8 data_0070DC84[];
extern u8 data_0070DC90[];
extern u8 data_0070DC9C[];
extern u8 data_0070DCA8[];
extern TimeoutConstants sNpcFollowerTimeouts;
extern u8 data_0070DD24[];
extern u8 data_0070DD30[];
extern u8 data_0070DD3C[];
extern u8 data_0070DD48[];
extern u8 data_0070DD54[];
extern u8 data_0070DD60[];
extern u8 data_0070DD6C[];
extern u8 data_0070DD78[];
extern u8 data_0070DD84[];
extern u8 data_0070DD90[];
extern TimeoutConstants sNpcGameRaceTimeouts;
extern u8 data_0070DED4[];
extern u8 data_0070DEE0[];
extern u8 data_0070DEEC[];
extern u8 data_0070DEF8[];
extern u8 data_0070DF10[];
extern u8 data_0070DF1C[];
extern u8 data_0070DF28[];
extern u8 data_0070DF34[];
extern TimeoutConstants sNpcGuardManTimeouts;
extern u8 data_0070E0A4[];
extern u8 data_0070E0B0[];
extern u8 data_0070E0BC[];
extern u8 data_0070E0C8[];
extern u8 data_0070E0D4[];
extern TimeoutConstants sNpcKokkoBigTimeouts;
extern u8 data_0070E33C[];
extern u8 data_0070E348[];
extern u8 data_0070E354[];
extern TimeoutConstants sNpcMobwomanTimeouts;
extern u8 data_0070E594[];
extern u8 data_0070E5A0[];
extern u8 data_0070E5AC[];
extern u8 data_0070E5B8[];
extern u8 data_0070E5C4[];
extern TimeoutConstants sNpcWoodGirlTimeouts;
extern u8 data_0070F05C[];
extern u8 data_0070F068[];
extern u8 data_0070F074[];
extern u8 data_0070F080[];
extern u8 data_0070F08C[];
extern u8 data_0070F098[];
extern TimeoutConstants sObjFireBallTimeouts;
extern TimeoutConstants sObjHookShotTimeouts;
extern s32 data_00727A1C;
extern S_00727A20* data_00727A20;
extern s32 data_00727A24;
extern u8 data_00727A28[];
extern ActionSlotNames sAreaThunderActionSlotNames;
extern u8 data_0072FF64[];
extern ActorProfile sAreaThunderProfile;
extern ActionSlotNames sEnemyBubbleActionSlotNames;
extern u8 data_007384D8[];
extern ActorProfile sEnemyBubbleProfile;
extern u8 data_0073873C[];
extern u8 data_00738744[];
extern u8 data_0073874C[];
extern u8 data_00738754[];
extern u8 data_0073875C[];
extern u8 data_00738764[];
extern u8 data_0073876C[];
extern u8 data_00738774[];
extern ActionSlotNames sEnemyClioneActionSlotNames;
extern u8 data_00738A8C[];
extern ActorProfile sEnemyClioneProfile;
extern u8 data_00738CF0[];
extern u8 data_00738CF8[];
extern u8 data_00738D00[];
extern u8 data_00738D08[];
extern u8 data_00738D10[];
extern ActionSlotNames sEnemyCrowlyActionSlotNames;
extern u8 data_007395F0[];
extern ActorProfile sEnemyCrowlyProfile;
extern ActionSlotNames sEnemyKyuneActionSlotNames;
extern u8 data_00739858[];
extern ActorProfile sEnemyKyuneProfile;
extern u8 data_00739ABC[];
extern u8 data_00739AC4[];
extern u8 data_00739ACC[];
extern u8 data_00739AD4[];
extern u8 data_00739ADC[];
extern ActionSlotNames sEnemyGapuraActionSlotNames;
extern u8 data_0073BA48[];
extern ActorProfile sEnemyGapuraProfile;
extern u8 data_0073BCAC[];
extern u8 data_0073BCB4[];
extern u8 data_0073BCBC[];
extern u8 data_0073BCC4[];
extern u8 data_0073BCCC[];
extern u8 data_0073BCD4[];
extern u8 data_0073BCDC[];
extern u8 data_0073BCE4[];
extern u8 data_0073BCEC[];
extern u8 data_0073BCF4[];
extern u8 data_0073BCFC[];
extern u8 data_0073BD04[];
extern u8 data_0073BD0C[];
extern u8 data_0073BD14[];
extern u8 data_0073BD1C[];
extern u8 data_0073BD24[];
extern u8 data_0073BD2C[];
extern u8 data_0073BD34[];
extern ActionSlotNames sEnemyKuLandActionSlotNames;
extern u8 data_00740F54[];
extern ActorProfile sEnemyKuLandProfile;
extern u8 data_007411B8[];
extern u8 data_007411C0[];
extern u8 data_007411C8[];
extern u8 data_007411D0[];
extern u8 data_007411D8[];
extern u8 data_007411E0[];
extern u8 data_007411E8[];
extern ActionSlotNames sEnemyLeeverActionSlotNames;
extern u8 data_00741504[];
extern ActorProfile sEnemyLeeverProfile;
extern u8 data_00741768[];
extern u8 data_00741770[];
extern u8 data_00741778[];
extern u8 data_00741780[];
extern u8 data_00741788[];
extern ActionSlotNames sEnemyMediumActionSlotNames;
extern u8 data_00741E20[];
extern ActorProfile sEnemyMediumProfile;
extern u8 data_00742084[];
extern u8 data_0074208C[];
extern u8 data_00742094[];
extern u8 data_007420B0[];
extern u8 data_007420B8[];
extern u8 data_007420C0[];
extern u8 data_007420C8[];
extern u8 data_007420D0[];
extern u8 data_007420D8[];
extern u8 data_007420E0[];
extern u8 data_007420E8[];
extern u8 data_007420F0[];
extern u8 data_007420F8[];
extern u8 data_00742100[];
extern u8 data_00742108[];
extern u8 data_00742110[];
extern u8 data_00742118[];
extern u8 data_00742120[];
extern u8 data_00742128[];
extern u8 data_00742138[];
extern u8 data_00742140[];
extern u8 data_00742148[];
extern u8 data_00742150[];
extern u8 data_00742158[];
extern u8 data_00742160[];
extern u8 data_00742168[];
extern u8 data_00742170[];
extern u8 data_00742178[];
extern u8 data_00742180[];
extern u8 data_00742188[];
extern u8 data_00742190[];
extern u8 data_00742198[];
extern u8 data_007421A0[];
extern u8 data_007421A8[];
extern u8 data_007421B0[];
extern u8 data_007421C0[];
extern ActionSlotNames sEnemyOmugaiActionSlotNames;
extern u8 data_007435C8[];
extern ActorProfile sEnemyOmugaiProfile;
extern u8 data_0074382C[];
extern u8 data_00743834[];
extern u8 data_0074383C[];
extern u8 data_00743844[];
extern u8 data_0074384C[];
extern u8 data_00743854[];
extern u8 data_0074385C[];
extern u8 data_00743864[];
extern u8 data_0074386C[];
extern u8 data_00743874[];
extern u8 data_0074387C[];
extern u8 data_00743884[];
extern u8 data_0074388C[];
extern u8 data_00743894[];
extern u8 data_0074389C[];
extern ActionSlotNames sEnemyTainonActionSlotNames;
extern u8 data_0074C818[];
extern ActorProfile sEnemyTainonProfile;
extern u8 data_0074CA7C[];
extern u8 data_0074CA84[];
extern u8 data_0074CA8C[];
extern u8 data_0074CA94[];
extern u8 data_0074CA9C[];
extern u8 data_0074CAA4[];
extern ActionSlotNames sEnemyTendolActionSlotNames;
extern u8 data_0074CDF8[];
extern ActorProfile sEnemyTendolProfile;
extern u8 data_0074D05C[];
extern u8 data_0074D064[];
extern u8 data_0074D06C[];
extern u8 data_0074D074[];
extern u8 data_0074D07C[];
extern u8 data_0074D084[];
extern u8 data_0074D08C[];
extern u8 data_0074D094[];
extern u8 data_0074D09C[];
extern u8 data_0074D0A4[];
extern ActionSlotNames sMojBossSandActionSlotNames;
extern u8 data_00750E64[];
extern ActorProfile sMojBossSandProfile;
extern ActionSlotNames sMojBossSandThroughActionSlotNames;
extern u8 data_007510CC[];
extern ActorProfile sMojBossSandThroughProfile;
extern ActionSlotNames sMojDoorBossActionSlotNames;
extern u8 data_007535DC[];
extern ActorProfile sMojDoorBossProfile;
extern ActionSlotNames sMojEyeStandActionSlotNames;
extern u8 data_0075645C[];
extern ActorProfile sMojEyeStandProfile;
extern ActionSlotNames sMojPillarUpActionSlotNames;
extern u8 data_0075ADBC[];
extern ActorProfile sMojPillarUpProfile;
extern ActionSlotNames sMojPillarUpLActionSlotNames;
extern u8 data_0075B024[];
extern ActorProfile sMojPillarUpLProfile;
extern u8 data_0075B288[];
extern ActionSlotNames sMojSunlightActionSlotNames;
extern u8 data_0075E1A8[];
extern ActorProfile sMojSunlightProfile;
extern ActionSlotNames sMassFloorBgActionSlotNames;
extern u8 data_00769B14[];
extern ActorProfile sMassFloorBgProfile;
extern ActionSlotNames sMassTileIceActionSlotNames;
extern u8 data_0076C8FC[];
extern ActorProfile sMassTileIceProfile;
extern u8 data_0076F0F8[];
extern u8 data_0076F100[];
extern u8 data_0076F108[];
extern ActionSlotNames sNpcBirdLiftActionSlotNames;
extern u8 data_00770C20[];
extern ActorProfile sNpcBirdLiftProfile;
extern u8 data_00770E84[];
extern u8 data_00770E8C[];
extern u8 data_00770E94[];
extern u8 data_00770EEC[];
extern u8 data_00770EF4[];
extern u8 data_00770EFC[];
extern u8 data_00770F04[];
extern u8 data_00770F0C[];
extern u8 data_00770F14[];
extern u8 data_00770F1C[];
extern u8 data_00770F24[];
extern u8 data_00770F2C[];
extern u8 data_00770F34[];
extern u8 data_00770F3C[];
extern u8 data_00770F44[];
extern s32 data_00770F4C;
extern const char* data_00770F50;
extern ActionSlotNames sNpcFairyBigActionSlotNames;
extern u8 data_00771CF0[];
extern ActorProfile sNpcFairyBigProfile;
extern u8 data_00771F54[];
extern u8 data_00771F5C[];
extern u8 data_00771F64[];
extern ActionSlotNames sNpcFollowerActionSlotNames;
extern u8 data_00772280[];
extern ActorProfile sNpcFollowerProfile;
extern u8 data_007724E4[];
extern u8 data_007724EC[];
extern u8 data_007724F4[];
extern ActionSlotNames sNpcGameRaceStartActionSlotNames;
extern u8 data_00773520[];
extern ActorProfile sNpcGameRaceStartProfile;
extern ActionSlotNames sNpcGameRaceGoalActionSlotNames;
extern u8 data_00773788[];
extern ActorProfile sNpcGameRaceGoalProfile;
extern u8 data_007739EC[];
extern u8 data_007739F4[];
extern u8 data_007739FC[];
extern ActionSlotNames sNpcGuardManActionSlotNames;
extern u8 data_00774A40[];
extern ActorProfile sNpcGuardManProfile;
extern u8 data_00774CA4[];
extern u8 data_00774CAC[];
extern u8 data_00774CB4[];
extern ActionSlotNames sNpcKokkoBigActionSlotNames;
extern u8 data_00775A60[];
extern ActorProfile sNpcKokkoBigProfile;
extern u8 data_00775CC4[];
extern u8 data_00775CCC[];
extern u8 data_00775CD4[];
extern ActionSlotNames sNpcMobwomanActionSlotNames;
extern u8 data_00776A98[];
extern ActorProfile sNpcMobwomanProfile;
extern u8 data_00776CFC[];
extern u8 data_00776D04[];
extern u8 data_00776D0C[];
extern ActionSlotNames sNpcWoodGirlActionSlotNames;
extern u8 data_00780D0C[];
extern ActorProfile sNpcWoodGirlProfile;
extern u8 data_00780F70[];
extern u8 data_00780F78[];
extern u8 data_00780F80[];
extern ActionSlotNames sObjFireBallActionSlotNames;
extern u8 data_007860D4[];
extern ActorProfile sObjFireBallProfile;
extern u8 data_00787F24[];
extern u8 data_00787F2C[];
extern u8 data_00787F34[];
extern u8 data_00787F3C[];
extern u8 data_00787F44[];
extern u8 data_00787F4C[];
extern u8 data_00787F54[];
extern u8 data_00787F5C[];
extern u8 data_00787F64[];
extern u8 data_00787F6C[];
extern u8 data_00787F74[];
extern u8 data_00787F7C[];
extern u8 data_00787F84[];
extern u8 data_00787F8C[];
extern u8 data_00787F94[];
extern u8 data_00787F9C[];
extern u8 data_00787FA4[];
extern u8 data_00787FAC[];
extern u8 data_00787FB4[];
extern u8 data_00787FBC[];
extern u8 data_00787FC4[];
extern u8 data_00787FCC[];
extern u8 data_00787FD4[];
extern u8 data_00787FDC[];
extern u8 data_00787FE4[];
extern u8 data_00787FEC[];
extern u8 data_00787FF4[];
extern u8 data_00787FFC[];
extern u8 data_00788004[];
extern u8 data_0078800C[];
extern u8 data_00788014[];
extern ActionSlotNames sObjHookShotActionSlotNames;
extern u8 data_00788028[];
extern ActorProfile sObjHookShotProfile;

void initDspInterfaceStatics()
{
    sDspInterface.mInterruptEvent = 0;
    sDspInterface.mSemaphoreEvent = 0;
    sDspInterface.mLock.mLock = 0;
    sDspInterface.mLock.mOwner = 0;
    sDspInterface.mLock.mLockCount = -1;
    sDspInterface.mIsInitialized = false;
    sDspInterface.mCycleLimit = 0x97FC7;
    __aeabi_atexit();
}

void initActorStatics()
{
    sActorTimeouts.mInfiniteLow = -1;
    sActorTimeouts.mInfiniteHigh = -1;
    sActorTimeouts.mZeroLow = 0;
    sActorTimeouts.mZeroHigh = 0;
    data_00727A20 = (S_00727A20*)data_00727A28;
    data_00727A24 = 0x200;
    data_00727A20->unk1FF = 0;
    data_00727A20->unk0 = 0;
    data_00727A1C = (s32)data_006F5C84;
    __aeabi_atexit();
}

void initTimeouts_005A9170()
{
    sTimeouts_00708738.mInfiniteLow = -1;
    sTimeouts_00708738.mInfiniteHigh = -1;
    sTimeouts_00708738.mZeroLow = 0;
    sTimeouts_00708738.mZeroHigh = 0;
}

void initTimeouts_005A919C()
{
    sTimeouts_00708880.mInfiniteLow = -1;
    sTimeouts_00708880.mInfiniteHigh = -1;
    sTimeouts_00708880.mZeroLow = 0;
    sTimeouts_00708880.mZeroHigh = 0;
}

void initAreaThunderStatics()
{
    sAreaThunderTimeouts.mInfiniteLow = -1;
    sAreaThunderTimeouts.mInfiniteHigh = -1;
    sAreaThunderTimeouts.mZeroLow = 0;
    sAreaThunderTimeouts.mZeroHigh = 0;
    sAreaThunderActionSlotNames.mPtrNum = 0;
    sAreaThunderActionSlotNames.mPtrNumMax = 5;
    sAreaThunderActionSlotNames.mPtrs = (void**)data_0072FF64;
    new ((void*)&sAreaThunderProfile) ActorProfile((s32)&createAreaThunder, cActorId_AreaThunder, "AreaThunder", (sead::PtrArrayImpl*)&sAreaThunderActionSlotNames, "\227\213\203\136\203\117" /* 雷タグ */, NULL);
}

void initTimeouts_005A9294()
{
    sTimeouts_00708A40.mInfiniteLow = -1;
    sTimeouts_00708A40.mInfiniteHigh = -1;
    sTimeouts_00708A40.mZeroLow = 0;
    sTimeouts_00708A40.mZeroHigh = 0;
}

void initTimeouts_005A92C0()
{
    sTimeouts_00709A18.mInfiniteLow = -1;
    sTimeouts_00709A18.mInfiniteHigh = -1;
    sTimeouts_00709A18.mZeroLow = 0;
    sTimeouts_00709A18.mZeroHigh = 0;
}

void initMaterialInfoStatics()
{
    sMaterialInfoTimeouts.mInfiniteLow = -1;
    sMaterialInfoTimeouts.mInfiniteHigh = -1;
    sMaterialInfoTimeouts.mZeroLow = 0;
    sMaterialInfoTimeouts.mZeroHigh = 0;
    sMaterialInfos[0].mPassFlags = 0;
    sMaterialInfos[1].mPassFlags = 0;
    sMaterialInfos[2].mPassFlags = 0;
    sMaterialInfos[3].mPassFlags = 0;
    sMaterialInfos[4].mPassFlags = 0;
    sMaterialInfos[5].mPassFlags = 0;
    sMaterialInfos[6].mPassFlags = 0;
    sMaterialInfos[7].mPassFlags = 0;
    sMaterialInfos[8].mPassFlags = 0;
    sMaterialInfos[9].mPassFlags = 0;
    sMaterialInfos[10].mPassFlags = 0;
    sMaterialInfos[11].mPassFlags = 0;
    sMaterialInfos[12].mPassFlags = 0;
    sMaterialInfos[13].mPassFlags = 0;
    sMaterialInfos[14].mPassFlags = 8;
    sMaterialInfos[15].mPassFlags = 0;
    sMaterialInfos[16].mPassFlags = 0;
    sMaterialInfos[17].mPassFlags = 0;
    sMaterialInfos[18].mPassFlags = 0xF;
    sMaterialInfos[19].mPassFlags = 0xF;
    sMaterialInfos[20].mPassFlags = 0;
    sMaterialInfos[21].mPassFlags = 0;
    sMaterialInfos[22].mPassFlags = 0;
    sMaterialInfos[23].mPassFlags = 0;
    sMaterialInfos[24].mPassFlags = 0;
}

void initTimeouts_005A939C()
{
    sTimeouts_00709D90.mInfiniteLow = -1;
    sTimeouts_00709D90.mInfiniteHigh = -1;
    sTimeouts_00709D90.mZeroLow = 0;
    sTimeouts_00709D90.mZeroHigh = 0;
}

void initCrossMgrStatics()
{
    sCrossMgrTimeouts.mInfiniteLow = -1;
    sCrossMgrTimeouts.mInfiniteHigh = -1;
    sCrossMgrTimeouts.mZeroLow = 0;
    sCrossMgrTimeouts.mZeroHigh = 0;
    new ((void*)&sCrossMessageFileName) sead::SafeString("Common");
    new ((void*)&sCrossBoxTitleLabel) sead::SafeString("cmn_cross_title");
    new ((void*)&sCrossMessageTitleLabel) sead::SafeString("cmn_cross_message");
    __aeabi_atexit();
}

void initEnemyBubbleStatics()
{
    EnemyShapeIndices shapes;
    sEnemyBubbleTimeouts.mInfiniteLow = -1;
    sEnemyBubbleTimeouts.mInfiniteHigh = -1;
    sEnemyBubbleTimeouts.mZeroLow = 0;
    sEnemyBubbleTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyBubbleAnimNames) sead::SafeString("wait");
    new ((void*)data_0073873C) sead::SafeString("tornado");
    new ((void*)data_00738744) sead::SafeString("fall");
    new ((void*)data_0073874C) sead::SafeString("escape");
    new ((void*)data_00738754) sead::SafeString("revival");
    new ((void*)data_0073875C) sead::SafeString("jitabata");
    new ((void*)data_00738764) sead::SafeString("piyopiyo");
    new ((void*)data_0073876C) sead::SafeString("damage");
    new ((void*)data_00738774) sead::SafeString("dead");
    new ((void*)sEnemyBubbleMaterialAnimNames) sead::SafeString("Bubble");
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyBubbleParam) EnemyParam(0, 0, 0, 0, &shapes, 0xB);
    sEnemyBubbleActionSlotNames.mPtrNumMax = 5;
    sEnemyBubbleActionSlotNames.mPtrs = (void**)data_007384D8;
    sEnemyBubbleActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyBubbleBaseScale;
    if (!baseScale) baseScale = &sEnemyBubbleDefaultBaseScale;
    new ((void*)&sEnemyBubbleProfile) ActorProfile((s32)&createEnemyBubble, cActorId_EnemyBubble, "EnemyBubble", (sead::PtrArrayImpl*)&sEnemyBubbleActionSlotNames, "\203\157\203\165\203\213" /* バブル */, baseScale);
}

void initEnemyClioneStatics()
{
    EnemyShapeIndices shapes;
    sEnemyClioneTimeouts.mInfiniteLow = -1;
    sEnemyClioneTimeouts.mInfiniteHigh = -1;
    sEnemyClioneTimeouts.mZeroLow = 0;
    sEnemyClioneTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyClioneAnimNames) sead::SafeString("appear");
    new ((void*)data_00738CF0) sead::SafeString("wait");
    new ((void*)data_00738CF8) sead::SafeString("bomb_st");
    new ((void*)data_00738D00) sead::SafeString("bomb_end");
    new ((void*)data_00738D08) sead::SafeString("damage");
    new ((void*)data_00738D10) sead::SafeString("dead");
    sEnemyClioneExtraSphereOffset.x = 0.0f;
    sEnemyClioneExtraSphereOffset.y = 0.5f;
    sEnemyClioneExtraSphereOffset.z = -0.5f;
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyClioneParam) EnemyParam("Clione", 0, 1, 0, &shapes, 0xB);
    sEnemyClioneActionSlotNames.mPtrs = (void**)data_00738A8C;
    sEnemyClioneActionSlotNames.mPtrNumMax = 5;
    sEnemyClioneActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyClioneBaseScale;
    if (!baseScale) baseScale = &sEnemyClioneDefaultBaseScale;
    new ((void*)&sEnemyClioneProfile) ActorProfile((s32)&createEnemyClione, cActorId_EnemyClione, "EnemyClione", (sead::PtrArrayImpl*)&sEnemyClioneActionSlotNames, "\203\154\203\111\203\212\201\133\203\116" /* ネオリーク */, baseScale);
}

void initEnemyCrowlyStatics()
{
    EnemyShapeIndices shapes;
    sEnemyCrowlyTimeouts.mInfiniteLow = -1;
    sEnemyCrowlyTimeouts.mInfiniteHigh = -1;
    sEnemyCrowlyTimeouts.mZeroLow = 0;
    sEnemyCrowlyTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyCrowlyAnimNames) sead::SafeString("wait");
    new ((void*)data_00739ABC) sead::SafeString("fly");
    new ((void*)data_00739AC4) sead::SafeString("fly");
    new ((void*)data_00739ACC) sead::SafeString("damage");
    new ((void*)data_00739AD4) sead::SafeString("dead");
    new ((void*)data_00739ADC) sead::SafeString("piyopiyo");
    sEnemyCrowlyTurnMax = degToAngle(15.0f);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyCrowlyParam) EnemyParam(0, 0, 0, 0, &shapes, 0xB);
    sEnemyCrowlyActionSlotNames.mPtrNumMax = 5;
    sEnemyCrowlyActionSlotNames.mPtrs = (void**)data_007395F0;
    sEnemyCrowlyActionSlotNames.mPtrNum = 0;
    f32* crowlyBaseScale = sEnemyCrowlyBaseScale;
    if (!crowlyBaseScale) crowlyBaseScale = &sEnemyCrowlyDefaultBaseScale;
    new ((void*)&sEnemyCrowlyProfile) ActorProfile((s32)&createEnemyCrowly, cActorId_EnemyCrowly, "EnemyCrowly", (sead::PtrArrayImpl*)&sEnemyCrowlyActionSlotNames, "\203\116\203\215\203\105\203\212\201\133" /* クロウリー */, crowlyBaseScale);
    sEnemyKyuneActionSlotNames.mPtrNumMax = 5;
    sEnemyKyuneActionSlotNames.mPtrs = (void**)data_00739858;
    sEnemyKyuneActionSlotNames.mPtrNum = 0;
    f32* kyuneBaseScale = sEnemyKyuneBaseScale;
    if (!kyuneBaseScale) kyuneBaseScale = &sEnemyKyuneDefaultBaseScale;
    new ((void*)&sEnemyKyuneProfile) ActorProfile((s32)&createEnemyCrowly, cActorId_EnemyKyune, "EnemyKyune", (sead::PtrArrayImpl*)&sEnemyKyuneActionSlotNames, "\203\114\203\205\201\133\203\154" /* キューネ */, kyuneBaseScale);
}

void initEnemyGapuraStatics()
{
    EnemyShapeIndices shapes;
    sEnemyGapuraTimeouts.mInfiniteLow = -1;
    sEnemyGapuraTimeouts.mInfiniteHigh = -1;
    sEnemyGapuraTimeouts.mZeroLow = 0;
    sEnemyGapuraTimeouts.mZeroHigh = 0;
    sEnemyGapuraActionSlotNames.mPtrs = (void**)data_0073BA48;
    sEnemyGapuraActionSlotNames.mPtrNumMax = 5;
    sEnemyGapuraActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyGapuraBaseScale;
    if (!baseScale) baseScale = &sEnemyGapuraDefaultBaseScale;
    new ((void*)&sEnemyGapuraProfile) ActorProfile((s32)&createEnemyGapura, cActorId_EnemyGapura, "EnemyGapura", (sead::PtrArrayImpl*)&sEnemyGapuraActionSlotNames, "\203\113\203\166\203\211" /* ガプラ */, baseScale);
    new ((void*)sEnemyGapuraAnimNames) sead::SafeString("wait");
    new ((void*)data_0073BCAC) sead::SafeString("walk_st");
    new ((void*)data_0073BCB4) sead::SafeString("walk_md");
    new ((void*)data_0073BCBC) sead::SafeString("walk_ed");
    new ((void*)data_0073BCC4) sead::SafeString("attack_l_st");
    new ((void*)data_0073BCCC) sead::SafeString("attack_l_md");
    new ((void*)data_0073BCD4) sead::SafeString("attack_l_ed");
    new ((void*)data_0073BCDC) sead::SafeString("attack_r_st");
    new ((void*)data_0073BCE4) sead::SafeString("attack_r_md");
    new ((void*)data_0073BCEC) sead::SafeString("attack_r_ed");
    new ((void*)data_0073BCF4) sead::SafeString("turn_l_st");
    new ((void*)data_0073BCFC) sead::SafeString("turn_l_ed");
    new ((void*)data_0073BD04) sead::SafeString("turn_r_st");
    new ((void*)data_0073BD0C) sead::SafeString("turn_r_ed");
    new ((void*)data_0073BD14) sead::SafeString("damage");
    new ((void*)data_0073BD1C) sead::SafeString("piyopiyo");
    new ((void*)data_0073BD24) sead::SafeString("dead_st");
    new ((void*)data_0073BD2C) sead::SafeString("dead_ed");
    new ((void*)data_0073BD34) sead::SafeString("jitabata");
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyGapuraParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
}

void initEnemyKuLandStatics()
{
    EnemyShapeIndices shapes;
    sEnemyKuLandTimeouts.mInfiniteLow = -1;
    sEnemyKuLandTimeouts.mInfiniteHigh = -1;
    sEnemyKuLandTimeouts.mZeroLow = 0;
    sEnemyKuLandTimeouts.mZeroHigh = 0;
    sEnemyKuLandActionSlotNames.mPtrNumMax = 5;
    sEnemyKuLandActionSlotNames.mPtrs = (void**)data_00740F54;
    sEnemyKuLandActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyKuLandBaseScale;
    if (!baseScale) baseScale = &sEnemyKuLandDefaultBaseScale;
    new ((void*)&sEnemyKuLandProfile) ActorProfile((s32)&createEnemyKuLand, cActorId_EnemyKuLand, "EnemyKuLand", (sead::PtrArrayImpl*)&sEnemyKuLandActionSlotNames, "\227\244\217\343\203\116\201\133" /* 陸上クー */, baseScale);
    new ((void*)sEnemyKuLandAnimNames) sead::SafeString("wait");
    new ((void*)data_007411B8) sead::SafeString("run");
    new ((void*)data_007411C0) sead::SafeString("water_to_field_st");
    new ((void*)data_007411C8) sead::SafeString("water_to_field_ed");
    new ((void*)data_007411D0) sead::SafeString("damage");
    new ((void*)data_007411D8) sead::SafeString("jitabata");
    new ((void*)data_007411E0) sead::SafeString("piyopiyo");
    new ((void*)data_007411E8) sead::SafeString("dead");
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyKuLandParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
}

void initEnemyLeeverStatics()
{
    EnemyShapeIndices shapes;
    sEnemyLeeverTimeouts.mInfiniteLow = -1;
    sEnemyLeeverTimeouts.mInfiniteHigh = -1;
    sEnemyLeeverTimeouts.mZeroLow = 0;
    sEnemyLeeverTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyLeeverAnimNames) sead::SafeString("up");
    new ((void*)data_00741768) sead::SafeString("wait");
    new ((void*)data_00741770) sead::SafeString("piyopiyo");
    new ((void*)data_00741778) sead::SafeString("jitabata");
    new ((void*)data_00741780) sead::SafeString("down");
    new ((void*)data_00741788) sead::SafeString("damage");
    sEnemyLeeverTurnMax = degToAngle(1.5f);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyLeeverParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
    sEnemyLeeverActionSlotNames.mPtrNumMax = 5;
    sEnemyLeeverActionSlotNames.mPtrs = (void**)data_00741504;
    sEnemyLeeverActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyLeeverBaseScale;
    if (!baseScale) baseScale = &sEnemyLeeverDefaultBaseScale;
    new ((void*)&sEnemyLeeverProfile) ActorProfile((s32)&createEnemyLeever, cActorId_EnemyLeever, "EnemyLeever", (sead::PtrArrayImpl*)&sEnemyLeeverActionSlotNames, "\203\212\201\133\203\157" /* リーバ */, baseScale);
}

void initEnemyMediumStatics()
{
    EnemyShapeIndices shapes;
    sEnemyMediumTimeouts.mInfiniteLow = -1;
    sEnemyMediumTimeouts.mInfiniteHigh = -1;
    sEnemyMediumTimeouts.mZeroLow = 0;
    sEnemyMediumTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyMediumArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00742084) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0074208C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00742094) sead::SafeString("N_ArrowR_00");
    sAngryCameraOffset.x = 0.0f;
    sAngryCameraOffset.y = -2.0f;
    sAngryCameraOffset.z = -0.3f;
    new ((void*)sEnemyMediumAnimNames) sead::SafeString("npc_wait");
    new ((void*)data_007420B0) sead::SafeString("wait");
    new ((void*)data_007420B8) sead::SafeString("magic");
    new ((void*)data_007420C0) sead::SafeString("towall_st");
    new ((void*)data_007420C8) sead::SafeString("towall_ed");
    new ((void*)data_007420D0) sead::SafeString("escape_ed");
    new ((void*)data_007420D8) sead::SafeString("wait");
    new ((void*)data_007420E0) sead::SafeString("emerge_st");
    new ((void*)data_007420E8) sead::SafeString("emerge_ed");
    new ((void*)data_007420F0) sead::SafeString("flinch");
    new ((void*)data_007420F8) sead::SafeString("damage");
    new ((void*)data_00742100) sead::SafeString("hit");
    new ((void*)data_00742108) sead::SafeString("revival");
    new ((void*)data_00742110) sead::SafeString("guard");
    new ((void*)data_00742118) sead::SafeString("angry_st");
    new ((void*)data_00742120) sead::SafeString("angry");
    new ((void*)data_00742128) sead::SafeString("angry_ed");
    new ((void*)sEnemyMediumStickAnimNames) sead::SafeString("npc_wait_stick");
    new ((void*)data_00742138) sead::SafeString("wait_stick");
    new ((void*)data_00742140) sead::SafeString("magic_stick");
    new ((void*)data_00742148) sead::SafeString("towall_st_stick");
    new ((void*)data_00742150) sead::SafeString("towall_ed_stick");
    new ((void*)data_00742158) sead::SafeString("escape_ed_stick");
    new ((void*)data_00742160) sead::SafeString("wait_stick");
    new ((void*)data_00742168) sead::SafeString("emerge_st_stick");
    new ((void*)data_00742170) sead::SafeString("emerge_ed_stick");
    new ((void*)data_00742178) sead::SafeString("flinch_stick");
    new ((void*)data_00742180) sead::SafeString("damage_stick");
    new ((void*)data_00742188) sead::SafeString("hit_stick");
    new ((void*)data_00742190) sead::SafeString("revival_stick");
    new ((void*)data_00742198) sead::SafeString("guard_stick");
    new ((void*)data_007421A0) sead::SafeString("angry_st_stick");
    new ((void*)data_007421A8) sead::SafeString("angry_stick");
    new ((void*)data_007421B0) sead::SafeString("angry_ed_stick");
    new ((void*)sEnemyMediumFlatAnimNames) sead::SafeString("FlatMediumSide_walkL");
    new ((void*)data_007421C0) sead::SafeString("FlatMediumSide_walkR");
    sFlatTextureWidth = 128;
    sFlatTextureHeight = 128;
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mBody2 = 0xFF;
    shapes.mCollision = 0;
    shapes.mAttack2 = 0;
    new ((void*)&sEnemyMediumParam) EnemyParam("Medium_Enemy", 0, 1, 0, &shapes, 0xB);
    sEnemyMediumActionSlotNames.mPtrNumMax = 5;
    sEnemyMediumActionSlotNames.mPtrs = (void**)data_00741E20;
    sEnemyMediumActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyMediumBaseScale;
    if (!baseScale) baseScale = &sEnemyMediumDefaultBaseScale;
    new ((void*)&sEnemyMediumProfile) ActorProfile((s32)&createEnemyMedium, cActorId_EnemyMedium, "EnemyMedium", (sead::PtrArrayImpl*)&sEnemyMediumActionSlotNames, "\203\201\203\146\203\102\203\105\203\200" /* メディウム */, baseScale);
}

void initEnemyOmugaiStatics()
{
    EnemyShapeIndices shapes;
    sEnemyOmugaiTimeouts.mInfiniteLow = -1;
    sEnemyOmugaiTimeouts.mInfiniteHigh = -1;
    sEnemyOmugaiTimeouts.mZeroLow = 0;
    sEnemyOmugaiTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyOmugaiAnimNames) sead::SafeString("fly_wait");
    new ((void*)data_0074382C) sead::SafeString("wait");
    new ((void*)data_00743834) sead::SafeString("walk_st");
    new ((void*)data_0074383C) sead::SafeString("walk_ed");
    new ((void*)data_00743844) sead::SafeString("catch");
    new ((void*)data_0074384C) sead::SafeString("fly_hide_st");
    new ((void*)data_00743854) sead::SafeString("fly_hide_md");
    new ((void*)data_0074385C) sead::SafeString("fly_hide_ed");
    new ((void*)data_00743864) sead::SafeString("damage");
    new ((void*)data_0074386C) sead::SafeString("dead_st");
    new ((void*)data_00743874) sead::SafeString("dead_ed");
    new ((void*)data_0074387C) sead::SafeString("up");
    new ((void*)data_00743884) sead::SafeString("fly_hide_guard");
    new ((void*)data_0074388C) sead::SafeString("jitabata");
    new ((void*)data_00743894) sead::SafeString("piyopiyo");
    new ((void*)data_0074389C) sead::SafeString("fly_jitabata");
    sEnemyOmugaiShellOffset.x = 0.0f;
    sEnemyOmugaiShellOffset.y = 0.8f;
    sEnemyOmugaiShellOffset.z = -0.6f;
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyOmugaiParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
    sEnemyOmugaiActionSlotNames.mPtrNumMax = 5;
    sEnemyOmugaiActionSlotNames.mPtrs = (void**)data_007435C8;
    sEnemyOmugaiActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyOmugaiBaseScale;
    if (!baseScale) baseScale = &sEnemyOmugaiDefaultBaseScale;
    new ((void*)&sEnemyOmugaiProfile) ActorProfile((s32)&createEnemyOmugai, cActorId_EnemyOmugai, "EnemyOmugai", (sead::PtrArrayImpl*)&sEnemyOmugaiActionSlotNames, "\203\111\203\105\203\200\203\113\203\103" /* オウムガイ */, baseScale);
}

void initEnemyTainonStatics()
{
    EnemyShapeIndices shapes;
    sEnemyTainonTimeouts.mInfiniteLow = -1;
    sEnemyTainonTimeouts.mInfiniteHigh = -1;
    sEnemyTainonTimeouts.mZeroLow = 0;
    sEnemyTainonTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyTainonAnimNames) sead::SafeString("freeze");
    new ((void*)data_0074CA7C) sead::SafeString("awake");
    new ((void*)data_0074CA84) sead::SafeString("walk");
    new ((void*)data_0074CA8C) sead::SafeString("walk_sideL");
    new ((void*)data_0074CA94) sead::SafeString("walk_sideR");
    new ((void*)data_0074CA9C) sead::SafeString("damage_fire");
    new ((void*)data_0074CAA4) sead::SafeString("damage_fire");
    sEnemyTainonPitch = degToAngle(-30.0f);
    sEnemyTainonWakeAngle = degToAngle(89.0f);
    sEnemyTainonTurnStep = degToAngle(5.0f);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyTainonParam) EnemyParam(0, 0, 0, 0, &shapes, 0xB);
    sEnemyTainonActionSlotNames.mPtrNumMax = 5;
    sEnemyTainonActionSlotNames.mPtrs = (void**)data_0074C818;
    sEnemyTainonActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyTainonBaseScale;
    if (!baseScale) baseScale = &sEnemyTainonDefaultBaseScale;
    new ((void*)&sEnemyTainonProfile) ActorProfile((s32)&createEnemyTainon, cActorId_EnemyTainon, "EnemyTainon", (sead::PtrArrayImpl*)&sEnemyTainonActionSlotNames, "\203\136\203\103\203\155\203\223" /* タイノン */, baseScale);
}

void initEnemyTendolStatics()
{
    EnemyShapeIndices shapes;
    sEnemyTendolTimeouts.mInfiniteLow = -1;
    sEnemyTendolTimeouts.mInfiniteHigh = -1;
    sEnemyTendolTimeouts.mZeroLow = 0;
    sEnemyTendolTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyTendolAnimNames) sead::SafeString("wait");
    new ((void*)data_0074D05C) sead::SafeString("fly_st");
    new ((void*)data_0074D064) sead::SafeString("fly_l");
    new ((void*)data_0074D06C) sead::SafeString("damage");
    new ((void*)data_0074D074) sead::SafeString("damage");
    new ((void*)data_0074D07C) sead::SafeString("piyopiyo");
    new ((void*)data_0074D084) sead::SafeString("dead");
    new ((void*)data_0074D08C) sead::SafeString("attack_st");
    new ((void*)data_0074D094) sead::SafeString("attack");
    new ((void*)data_0074D09C) sead::SafeString("attack_ed");
    new ((void*)data_0074D0A4) sead::SafeString("hover");
    sEnemyTendolRollAngle = degToAngle(15.0f);
    sEnemyTendolCircleRadius.x = 5.0f;
    sEnemyTendolCircleRadius.y = 0.0f;
    sEnemyTendolCircleRadius.z = 2.5f;
    sEnemyTendolCircleSpeed = degToAngle(2.0f);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyTendolParam) EnemyParam(0, 0, 0, 0, &shapes, 0xB);
    sEnemyTendolActionSlotNames.mPtrNumMax = 5;
    sEnemyTendolActionSlotNames.mPtrs = (void**)data_0074CDF8;
    sEnemyTendolActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyTendolBaseScale;
    if (!baseScale) baseScale = &sEnemyTendolDefaultBaseScale;
    new ((void*)&sEnemyTendolProfile) ActorProfile((s32)&createEnemyTendol, cActorId_EnemyTendol, "EnemyTendol", (sead::PtrArrayImpl*)&sEnemyTendolActionSlotNames, "\203\145\203\223\203\150\203\213" /* テンドル */, baseScale);
}

void initTimeouts_005AAF30()
{
    sTimeouts_0070B688.mInfiniteLow = -1;
    sTimeouts_0070B688.mInfiniteHigh = -1;
    sTimeouts_0070B688.mZeroLow = 0;
    sTimeouts_0070B688.mZeroHigh = 0;
}

void initTimeouts_005AAF5C()
{
    sTimeouts_0070B7D0.mInfiniteLow = -1;
    sTimeouts_0070B7D0.mInfiniteHigh = -1;
    sTimeouts_0070B7D0.mZeroLow = 0;
    sTimeouts_0070B7D0.mZeroHigh = 0;
}

void initTimeouts_005AAF88()
{
    sTimeouts_0070B830.mInfiniteLow = -1;
    sTimeouts_0070B830.mInfiniteHigh = -1;
    sTimeouts_0070B830.mZeroLow = 0;
    sTimeouts_0070B830.mZeroHigh = 0;
}

void initWindowFocusMgrStatics()
{
    sWindowFocusMgrTimeouts.mInfiniteLow = -1;
    sWindowFocusMgrTimeouts.mInfiniteHigh = -1;
    sWindowFocusMgrTimeouts.mZeroLow = 0;
    sWindowFocusMgrTimeouts.mZeroHigh = 0;
}

void initAnimLayoutStatics()
{
    sAnimLayoutTimeouts.mInfiniteLow = -1;
    sAnimLayoutTimeouts.mInfiniteHigh = -1;
    sAnimLayoutTimeouts.mZeroLow = 0;
    sAnimLayoutTimeouts.mZeroHigh = 0;
}

void initTimeouts_005AB00C()
{
    sTimeouts_0070B8E8.mInfiniteLow = -1;
    sTimeouts_0070B8E8.mInfiniteHigh = -1;
    sTimeouts_0070B8E8.mZeroLow = 0;
    sTimeouts_0070B8E8.mZeroHigh = 0;
}

void initLightMgrStatics()
{
    sLightMgrTimeouts.mInfiniteLow = -1;
    sLightMgrTimeouts.mInfiniteHigh = -1;
    sLightMgrTimeouts.mZeroLow = 0;
    sLightMgrTimeouts.mZeroHigh = 0;
    sDarkEffectColor8000.b = 1.0f;
    sDarkEffectColor8000.a = 1.0f;
    sDarkEffectColor8000.r = 0.37f;
    sDarkEffectColor8000.g = 0.22f;
    sDarkEffectColor4000.r = 1.0f;
    sDarkEffectColor4000.g = 1.0f;
    sDarkEffectColor4000.b = 1.0f;
    sDarkEffectColor4000.a = 1.0f;
    sDarkEffectColor2000.b = 1.0f;
    sDarkEffectColor2000.a = 1.0f;
    sDarkEffectColor2000.r = 0.37f;
    sDarkEffectColor2000.g = 0.22f;
}

void initTimeouts_005AB0B4()
{
    sTimeouts_0070BB30.mInfiniteLow = -1;
    sTimeouts_0070BB30.mInfiniteHigh = -1;
    sTimeouts_0070BB30.mZeroLow = 0;
    sTimeouts_0070BB30.mZeroHigh = 0;
}

void initFilterMgrStatics()
{
    sFilterMgrTimeouts.mInfiniteLow = -1;
    sFilterMgrTimeouts.mInfiniteHigh = -1;
    sFilterMgrTimeouts.mZeroLow = 0;
    sFilterMgrTimeouts.mZeroHigh = 0;
    sGlassFilterColor[0] = 0xFF;
    sGlassFilterColor[1] = 0x48;
    sGlassFilterColor[2] = 0xFF;
    sGlassFilterColor[3] = 0xFF;
    sGlassScrollRate.x = -0.034f;
    sGlassScrollRate.y = 0.053f;
    sGlassBlendScrollRate.x = -0.034f;
    sGlassBlendScrollRate.y = 0.053f;
    sGlassLayer0Drift.x = 0.0015f;
    sGlassLayer0Drift.y = 0.0003f;
    sGlassLayer1Drift.x = -0.0001f;
    sGlassLayer1Drift.y = 0.0005f;
}

void initTimeouts_005AB178()
{
    sTimeouts_0070BC50.mInfiniteLow = -1;
    sTimeouts_0070BC50.mInfiniteHigh = -1;
    sTimeouts_0070BC50.mZeroLow = 0;
    sTimeouts_0070BC50.mZeroHigh = 0;
}

void initTimeouts_005AB1A4()
{
    sTimeouts_0070BD08.mInfiniteLow = -1;
    sTimeouts_0070BD08.mInfiniteHigh = -1;
    sTimeouts_0070BD08.mZeroLow = 0;
    sTimeouts_0070BD08.mZeroHigh = 0;
}

void func_005AB1D0()
{
    sTimeouts_0070C470.mInfiniteLow = -1;
    sTimeouts_0070C470.mInfiniteHigh = -1;
    sTimeouts_0070C470.mZeroLow = 0;
    sTimeouts_0070C470.mZeroHigh = 0;
    data_0070C460 = 0;
}

void initMassFloorBgStatics()
{
    sMassFloorBgTimeouts.mInfiniteLow = -1;
    sMassFloorBgTimeouts.mInfiniteHigh = -1;
    sMassFloorBgTimeouts.mZeroLow = 0;
    sMassFloorBgTimeouts.mZeroHigh = 0;
    sMassFloorBgActionSlotNames.mPtrNum = 0;
    sMassFloorBgActionSlotNames.mPtrNumMax = 5;
    sMassFloorBgActionSlotNames.mPtrs = (void**)data_00769B14;
    new ((void*)&sMassFloorBgProfile) ActorProfile((s32)&createMassFloorBg, cActorId_MassFloorBg, "MassFloorBg", (sead::PtrArrayImpl*)&sMassFloorBgActionSlotNames, "\203\175\203\130\217\260\203\122\203\212\203\127\203\207\203\223" /* マス床コリジョン */, NULL);
}

void initMassTileIceStatics()
{
    sMassTileIceTimeouts.mInfiniteLow = -1;
    sMassTileIceTimeouts.mInfiniteHigh = -1;
    sMassTileIceTimeouts.mZeroLow = 0;
    sMassTileIceTimeouts.mZeroHigh = 0;
    sMassTileIceActionSlotNames.mPtrNum = 0;
    sMassTileIceActionSlotNames.mPtrNumMax = 5;
    sMassTileIceActionSlotNames.mPtrs = (void**)data_0076C8FC;
    new ((void*)&sMassTileIceProfile) ActorProfile((s32)&createMassTileIce, cActorId_MassTileIce, "MassTileIce", (sead::PtrArrayImpl*)&sMassTileIceActionSlotNames, "\224\226\225\130" /* 薄氷 */, NULL);
}

void initMiniGameMgrStatics()
{
    sMiniGameMgrTimeouts.mInfiniteLow = -1;
    sMiniGameMgrTimeouts.mInfiniteHigh = -1;
    sMiniGameMgrTimeouts.mZeroLow = 0;
    sMiniGameMgrTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames41) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0076F0F8) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0076F100) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0076F108) sead::SafeString("N_ArrowR_00");
    sGiriGiriExtraTime = toFrames(10.0f);
    sGiriGiriTime = toFrames(30.0f);
    sGiriGiriUraTime = toFrames(30.0f);
}

void initMojBossSandStatics()
{
    sMojBossSandTimeouts.mInfiniteLow = -1;
    sMojBossSandTimeouts.mInfiniteHigh = -1;
    sMojBossSandTimeouts.mZeroLow = 0;
    sMojBossSandTimeouts.mZeroHigh = 0;
    sMojBossSandActionSlotNames.mPtrNumMax = 5;
    sMojBossSandActionSlotNames.mPtrs = (void**)data_00750E64;
    sMojBossSandActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojBossSandProfile) ActorProfile((s32)&createMojBossSand, cActorId_MojBossSand, "MojBossSand", (sead::PtrArrayImpl*)&sMojBossSandActionSlotNames, "\215\273\217\260(\215\273\224\231\203\173\203\130)" /* 砂床(砂漠ボス) */, NULL);
    sMojBossSandThroughActionSlotNames.mPtrNumMax = 5;
    sMojBossSandThroughActionSlotNames.mPtrs = (void**)data_007510CC;
    sMojBossSandThroughActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojBossSandThroughProfile) ActorProfile((s32)&createMojBossSandThrough, cActorId_MojBossSandThrough, "MojBossSandThrough", (sead::PtrArrayImpl*)&sMojBossSandThroughActionSlotNames, "\227\254\215\273\223\336\227\216(\215\273\224\231\203\173\203\130)" /* 流砂奈落(砂漠ボス) */, NULL);
}

void initMojDoorBossStatics()
{
    sMojDoorBossTimeouts.mInfiniteLow = -1;
    sMojDoorBossTimeouts.mInfiniteHigh = -1;
    sMojDoorBossTimeouts.mZeroLow = 0;
    sMojDoorBossTimeouts.mZeroHigh = 0;
    new ((void*)sMojDoorBossAnimNames) sead::SafeString("DoorBoss");
    sMojDoorBossActionSlotNames.mPtrNum = 0;
    sMojDoorBossActionSlotNames.mPtrNumMax = 5;
    sMojDoorBossActionSlotNames.mPtrs = (void**)data_007535DC;
    new ((void*)&sMojDoorBossProfile) ActorProfile((s32)&createMojDoorBoss, cActorId_MojDoorBoss, "MojDoorBoss", (sead::PtrArrayImpl*)&sMojDoorBossActionSlotNames, "\203\173\203\130\203\150\203\101" /* ボスドア */, NULL);
}

void initMojEyeStandStatics()
{
    sMojEyeStandTimeouts.mInfiniteLow = -1;
    sMojEyeStandTimeouts.mInfiniteHigh = -1;
    sMojEyeStandTimeouts.mZeroLow = 0;
    sMojEyeStandTimeouts.mZeroHigh = 0;
    sMojEyeStandActionSlotNames.mPtrNum = 0;
    sMojEyeStandActionSlotNames.mPtrNumMax = 5;
    sMojEyeStandActionSlotNames.mPtrs = (void**)data_0075645C;
    new ((void*)&sMojEyeStandProfile) ActorProfile((s32)&createMojEyeStand, cActorId_MojEyeStand, "MojEyeStand", (sead::PtrArrayImpl*)&sMojEyeStandActionSlotNames, "\226\332\213\312\221\344" /* 目玉台 */, NULL);
}

void initMojPillarUpStatics()
{
    sMojPillarUpTimeouts.mInfiniteLow = -1;
    sMojPillarUpTimeouts.mInfiniteHigh = -1;
    sMojPillarUpTimeouts.mZeroLow = 0;
    sMojPillarUpTimeouts.mZeroHigh = 0;
    sMojPillarUpActionSlotNames.mPtrNumMax = 5;
    sMojPillarUpActionSlotNames.mPtrs = (void**)data_0075ADBC;
    sMojPillarUpActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojPillarUpProfile) ActorProfile((s32)&createMojPillarUp, cActorId_MojPillarUp, "MojPillarUp", (sead::PtrArrayImpl*)&sMojPillarUpActionSlotNames, "\213\337\225\164\202\255\202\306\217\157\202\351\222\214" /* 近付くと出る柱 */, NULL);
    sMojPillarUpLActionSlotNames.mPtrs = (void**)data_0075B024;
    sMojPillarUpLActionSlotNames.mPtrNumMax = 5;
    sMojPillarUpLActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojPillarUpLProfile) ActorProfile((s32)&createMojPillarUp, cActorId_MojPillarUpL, "MojPillarUpL", (sead::PtrArrayImpl*)&sMojPillarUpLActionSlotNames, "\213\337\225\164\202\255\202\306\217\157\202\351\222\214\201\1512x2\201\152" /* 近付くと出る柱（2x2） */, NULL);
    new ((void*)sMojPillarUpAnimNames) sead::SafeString("up");
    new ((void*)data_0075B288) sead::SafeString("down");
}

void initMojSunlightStatics()
{
    sMojSunlightTimeouts.mInfiniteLow = -1;
    sMojSunlightTimeouts.mInfiniteHigh = -1;
    sMojSunlightTimeouts.mZeroLow = 0;
    sMojSunlightTimeouts.mZeroHigh = 0;
    sMojSunlightActionSlotNames.mPtrNum = 0;
    sMojSunlightActionSlotNames.mPtrNumMax = 5;
    sMojSunlightActionSlotNames.mPtrs = (void**)data_0075E1A8;
    new ((void*)&sMojSunlightProfile) ActorProfile((s32)&createMojSunlight, cActorId_MojSunlight, "MojSunlight", (sead::PtrArrayImpl*)&sMojSunlightActionSlotNames, "\221\213\202\251\202\347\202\314\214\365" /* 窓からの光 */, NULL);
}

void initMessageWriterStatics()
{
    sMessageWriterTimeouts.mInfiniteLow = -1;
    sMessageWriterTimeouts.mInfiniteHigh = -1;
    sMessageWriterTimeouts.mZeroLow = 0;
    sMessageWriterTimeouts.mZeroHigh = 0;
}

void initNpcBirdLiftStatics()
{
    sNpcBirdLiftTimeouts.mInfiniteLow = -1;
    sNpcBirdLiftTimeouts.mInfiniteHigh = -1;
    sNpcBirdLiftTimeouts.mZeroLow = 0;
    sNpcBirdLiftTimeouts.mZeroHigh = 0;
    new ((void*)sNpcBirdLiftArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00770E84) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00770E8C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00770E94) sead::SafeString("N_ArrowR_00");
    sNpcBirdLiftSideAngle = degToAngle(45.0f);
    sNpcBirdLiftHoverAngleSpeed = degToAngle(8.0f);
    sNpcBirdLiftRentalStartOffset.x = -5.0f;
    sNpcBirdLiftRentalStartOffset.y = 1.0f;
    sNpcBirdLiftRentalStartOffset.z = 0.0f;
    sNpcBirdLiftRentalWaitOffset.x = -1.0f;
    sNpcBirdLiftRentalWaitOffset.y = 1.0f;
    sNpcBirdLiftRentalWaitOffset.z = 0.0f;
    sNpcBirdLiftRentalLeaveOffset.x = 12.0f;
    sNpcBirdLiftRentalLeaveOffset.y = 8.0f;
    sNpcBirdLiftRentalLeaveOffset.z = 1.0f;
    sNpcBirdLiftSandRodStartOffset.x = -3.5f;
    sNpcBirdLiftSandRodStartOffset.y = 3.5f;
    sNpcBirdLiftSandRodStartOffset.z = -10.0f;
    sNpcBirdLiftSandRodWaitOffset.x = -3.0f;
    sNpcBirdLiftSandRodWaitOffset.y = 2.0f;
    sNpcBirdLiftSandRodWaitOffset.z = 1.0f;
    sNpcBirdLiftSandRodLeaveOffset.x = 6.0f;
    sNpcBirdLiftSandRodLeaveOffset.y = 10.0f;
    sNpcBirdLiftSandRodLeaveOffset.z = 0.1f;
    new ((void*)sNpcBirdLiftAnimNames) sead::SafeString("wait");
    new ((void*)data_00770EEC) sead::SafeString("surprise_st");
    new ((void*)data_00770EF4) sead::SafeString("surprise_loop");
    new ((void*)data_00770EFC) sead::SafeString("sing");
    new ((void*)data_00770F04) sead::SafeString("twitter");
    new ((void*)data_00770F0C) sead::SafeString("talk_panic");
    new ((void*)data_00770F14) sead::SafeString("talk_negative");
    new ((void*)data_00770F1C) sead::SafeString("question_loop");
    new ((void*)data_00770F24) sead::SafeString("question");
    new ((void*)data_00770F2C) sead::SafeString("happy");
    new ((void*)data_00770F34) sead::SafeString("fool");
    new ((void*)data_00770F3C) sead::SafeString("dogeza_talk");
    new ((void*)data_00770F44) sead::SafeString("clap");
    data_00770F4C = (s32)data_006F5988;
    data_00770F50 = "shock";
    sNpcBirdLiftActionSlotNames.mPtrNum = 0;
    sNpcBirdLiftActionSlotNames.mPtrNumMax = 5;
    sNpcBirdLiftActionSlotNames.mPtrs = (void**)data_00770C20;
    new ((void*)&sNpcBirdLiftProfile) ActorProfile((s32)&createNpcBirdLift, cActorId_NpcBirdLift, "NpcBirdLift", (sead::PtrArrayImpl*)&sNpcBirdLiftActionSlotNames, "\203\212\203\164\203\147\202\255\202\361" /* リフトくん */, &sNpcBirdLiftDefaultBaseScale);
}

void initNpcFairyBigStatics()
{
    sNpcFairyBigTimeouts.mInfiniteLow = -1;
    sNpcFairyBigTimeouts.mInfiniteHigh = -1;
    sNpcFairyBigTimeouts.mZeroLow = 0;
    sNpcFairyBigTimeouts.mZeroHigh = 0;
    new ((void*)sNpcFairyBigArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00771F54) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00771F5C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00771F64) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcFairyBigAnimTable) sead::SafeString("wait");
    new ((void*)data_0070DC84) sead::SafeString("talk");
    new ((void*)data_0070DC90) sead::SafeString("step");
    new ((void*)data_0070DC9C) sead::SafeString("life");
    new ((void*)data_0070DCA8) sead::SafeString("fade");
    new ((void*)sNpcFairyBigExtraAnimNames) sead::SafeString("fade");
    sNpcFairyBigParam.mWalkSpeed = 0.04f;
    sNpcFairyBigParam.mScale = 1.0f;
    sNpcFairyBigParam.mLookTurnMin = 1.5f;
    sNpcFairyBigParam.mLookTurnMax = 5.0f;
    sNpcFairyBigParam.mLookDistance = 5.0f;
    sNpcFairyBigParam.mInteractRadius = 1.5f;
    sNpcFairyBigParam.mBlendFrames = 0xA;
    sNpcFairyBigParam.mLookAngle = 0x5F;
    sNpcFairyBigParam.mTalkAngle = 0xB4;
    sNpcFairyBigParam.mCameraPitch = 0xEE;
    sNpcFairyBigParam.mMinHeadPitch = 0xEC;
    sNpcFairyBigParam.mMaxHeadPitch = 0xF;
    sNpcFairyBigParam.mMaxHeadYaw = 0x32;
    sNpcFairyBigParam.mMaxSpineYaw = 0x1E;
    sNpcFairyBigModelInfo.mType = 1;
    sNpcFairyBigModelInfo.mModelIndex = 0;
    sNpcFairyBigModelInfo.mIndex = 0;
    sNpcFairyBigModelInfo.mInteractShapeIndex = 0;
    sNpcFairyBigModelInfo.unkD = 1;
    sNpcFairyBigActionSlotNames.mPtrNum = 0;
    sNpcFairyBigActionSlotNames.mPtrNumMax = 5;
    sNpcFairyBigActionSlotNames.mPtrs = (void**)data_00771CF0;
    new ((void*)&sNpcFairyBigProfile) ActorProfile((s32)&createNpcFairyBig, cActorId_NpcFairyBig, "NpcFairyBig", (sead::PtrArrayImpl*)&sNpcFairyBigActionSlotNames, "\221\345\227\144\220\270" /* 大妖精 */, NULL);
}

void initNpcFollowerStatics()
{
    sNpcFollowerTimeouts.mInfiniteLow = -1;
    sNpcFollowerTimeouts.mInfiniteHigh = -1;
    sNpcFollowerTimeouts.mZeroLow = 0;
    sNpcFollowerTimeouts.mZeroHigh = 0;
    new ((void*)sNpcFollowerArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_007724E4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_007724EC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_007724F4) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcFollowerAnimTable) sead::SafeString("wait");
    new ((void*)data_0070DD24) sead::SafeString("talk");
    new ((void*)data_0070DD30) sead::SafeString("step");
    new ((void*)data_0070DD3C) sead::SafeString("walk");
    new ((void*)data_0070DD48) sead::SafeString("run");
    new ((void*)data_0070DD54) sead::SafeString("catch");
    new ((void*)data_0070DD60) sead::SafeString("fall");
    new ((void*)data_0070DD6C) sead::SafeString("wind");
    new ((void*)data_0070DD78) sead::SafeString("watch");
    new ((void*)data_0070DD84) sead::SafeString("fear");
    new ((void*)data_0070DD90) sead::SafeString("response");
    sNpcFollowerTurnMax = degToAngle(10.0f);
    sNpcFollowerParam.mWalkSpeed = 0.04f;
    sNpcFollowerParam.mScale = 0.9f;
    sNpcFollowerParam.mLookTurnMin = 1.5f;
    sNpcFollowerParam.mLookTurnMax = 5.0f;
    sNpcFollowerParam.mLookDistance = 3.0f;
    sNpcFollowerParam.mInteractRadius = 1.2f;
    sNpcFollowerParam.mBlendFrames = 0xE;
    sNpcFollowerParam.mLookAngle = 0x5F;
    sNpcFollowerParam.mTalkAngle = 0xB4;
    sNpcFollowerParam.mCameraPitch = 0xEE;
    sNpcFollowerParam.mMinHeadPitch = 0xEC;
    sNpcFollowerParam.mMaxHeadPitch = 0xF;
    sNpcFollowerParam.mMaxHeadYaw = 0x1E;
    sNpcFollowerParam.mMaxSpineYaw = 0x14;
    sNpcFollowerModelInfo.mType = 1;
    sNpcFollowerModelInfo.mModelIndex = 0;
    sNpcFollowerModelInfo.mIndex = 0;
    sNpcFollowerModelInfo.mInteractShapeIndex = 1;
    sNpcFollowerModelInfo.unkD = 1;
    sNpcFollowerActionSlotNames.mPtrNum = 0;
    sNpcFollowerActionSlotNames.mPtrNumMax = 5;
    sNpcFollowerActionSlotNames.mPtrs = (void**)data_00772280;
    new ((void*)&sNpcFollowerProfile) ActorProfile((s32)&createNpcFollower, cActorId_NpcFollower, "NpcFollower", (sead::PtrArrayImpl*)&sNpcFollowerActionSlotNames, "NPC\210\370\202\253\230\101\202\352\202\263\202\361" /* NPC引き連れさん */, NULL);
}

void initNpcGameRaceStatics()
{
    sNpcGameRaceTimeouts.mInfiniteLow = -1;
    sNpcGameRaceTimeouts.mInfiniteHigh = -1;
    sNpcGameRaceTimeouts.mZeroLow = 0;
    sNpcGameRaceTimeouts.mZeroHigh = 0;
    new ((void*)sNpcGameRaceArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_007739EC) sead::SafeString("N_ArrowB_00");
    new ((void*)data_007739F4) sead::SafeString("N_ArrowL_00");
    new ((void*)data_007739FC) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcGameRaceAnimTable) sead::SafeString("wait");
    new ((void*)data_0070DED4) sead::SafeString("talk");
    new ((void*)data_0070DEE0) sead::SafeString("step");
    new ((void*)data_0070DEEC) sead::SafeString("random");
    new ((void*)data_0070DEF8) sead::SafeString("shake_flag");
    sNpcGameRaceStartParam.mLookDistance = 2.4f;
    sNpcGameRaceStartParam.mInteractRadius = 1.3f;
    sNpcGameRaceStartParam.mWalkSpeed = 0.04f;
    sNpcGameRaceStartParam.mScale = 1.0f;
    sNpcGameRaceStartParam.mLookTurnMin = 1.5f;
    sNpcGameRaceStartParam.mLookTurnMax = 5.0f;
    sNpcGameRaceStartParam.mBlendFrames = 0xE;
    sNpcGameRaceStartParam.mLookAngle = 0x5A;
    sNpcGameRaceStartParam.mTalkAngle = 0xB4;
    sNpcGameRaceStartParam.mCameraPitch = 0xF6;
    sNpcGameRaceStartParam.mMinHeadPitch = 0xF1;
    sNpcGameRaceStartParam.mMaxHeadPitch = 0x14;
    sNpcGameRaceStartParam.mMaxHeadYaw = 0x14;
    sNpcGameRaceStartParam.mMaxSpineYaw = 0xA;
    sNpcGameRaceGoalParam.mLookDistance = 2.4f;
    sNpcGameRaceGoalParam.mInteractRadius = 1.3f;
    sNpcGameRaceGoalParam.mWalkSpeed = 0.04f;
    sNpcGameRaceGoalParam.mScale = 1.0f;
    sNpcGameRaceGoalParam.mLookTurnMin = 1.5f;
    sNpcGameRaceGoalParam.mLookTurnMax = 5.0f;
    sNpcGameRaceGoalParam.mBlendFrames = 0xE;
    sNpcGameRaceGoalParam.mLookAngle = 0x5A;
    sNpcGameRaceGoalParam.mTalkAngle = 0xB4;
    sNpcGameRaceGoalParam.mCameraPitch = 0xF6;
    sNpcGameRaceGoalParam.mMinHeadPitch = 0xF1;
    sNpcGameRaceGoalParam.mMaxHeadPitch = 0x14;
    sNpcGameRaceGoalParam.mMaxHeadYaw = 0xF;
    sNpcGameRaceGoalParam.mMaxSpineYaw = 0xA;
    new ((void*)sNpcGameRaceSubModelExtraAnimNames) sead::SafeString("RaceFlag");
    new ((void*)sNpcGameRaceSubModelAnimTable) sead::SafeString("wait");
    new ((void*)data_0070DF10) sead::SafeString("talk");
    new ((void*)data_0070DF1C) sead::SafeString("step");
    new ((void*)data_0070DF28) sead::SafeString("random");
    new ((void*)data_0070DF34) sead::SafeString("shake_flag");
    new ((void*)&sNpcGameRaceSubModelJointName) sead::SafeString("HandL");
    sNpcGameRaceStartActionSlotNames.mPtrs = (void**)data_00773520;
    sNpcGameRaceStartActionSlotNames.mPtrNumMax = 5;
    sNpcGameRaceStartActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcGameRaceStartProfile) ActorProfile((s32)&createNpcGameRaceStart, cActorId_NpcGameRaceStart, "NpcGameRaceStart", (sead::PtrArrayImpl*)&sNpcGameRaceStartActionSlotNames, "\203\156\203\103\203\211\203\213\203\214\201\133\203\130\211\256\203\130\203\136\201\133\203\147" /* ハイラルレース屋スタート */, NULL);
    sNpcGameRaceGoalActionSlotNames.mPtrs = (void**)data_00773788;
    sNpcGameRaceGoalActionSlotNames.mPtrNumMax = 5;
    sNpcGameRaceGoalActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcGameRaceGoalProfile) ActorProfile((s32)&createNpcGameRaceGoal, cActorId_NpcGameRaceGoal, "NpcGameRaceGoal", (sead::PtrArrayImpl*)&sNpcGameRaceGoalActionSlotNames, "\203\156\203\103\203\211\203\213\203\214\201\133\203\130\211\256\203\123\201\133\203\213" /* ハイラルレース屋ゴール */, NULL);
}

void initNpcGuardManStatics()
{
    sNpcGuardManTimeouts.mInfiniteLow = -1;
    sNpcGuardManTimeouts.mInfiniteHigh = -1;
    sNpcGuardManTimeouts.mZeroLow = 0;
    sNpcGuardManTimeouts.mZeroHigh = 0;
    new ((void*)sNpcGuardManArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00774CA4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00774CAC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00774CB4) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcGuardManAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E0A4) sead::SafeString("talk");
    new ((void*)data_0070E0B0) sead::SafeString("step");
    new ((void*)data_0070E0BC) sead::SafeString("walk");
    new ((void*)data_0070E0C8) sead::SafeString("surprise");
    new ((void*)data_0070E0D4) sead::SafeString("run");
    sNpcGuardManParam.mWalkSpeed = 0.02f;
    sNpcGuardManParam.mScale = 1.0f;
    sNpcGuardManParam.mLookTurnMin = 1.5f;
    sNpcGuardManParam.mLookTurnMax = 5.0f;
    sNpcGuardManParam.mLookDistance = 3.0f;
    sNpcGuardManParam.mInteractRadius = 1.2f;
    sNpcGuardManParam.mBlendFrames = 0xA;
    sNpcGuardManParam.mLookAngle = 0x5F;
    sNpcGuardManParam.mTalkAngle = 0xB4;
    sNpcGuardManParam.mCameraPitch = 0xEE;
    sNpcGuardManParam.mMinHeadPitch = 0xEC;
    sNpcGuardManParam.mMaxHeadPitch = 0xF;
    sNpcGuardManParam.mMaxHeadYaw = 0x32;
    sNpcGuardManParam.mMaxSpineYaw = 0x1E;
    sNpcGuardManActionSlotNames.mPtrNum = 0;
    sNpcGuardManActionSlotNames.mPtrNumMax = 5;
    sNpcGuardManActionSlotNames.mPtrs = (void**)data_00774A40;
    new ((void*)&sNpcGuardManProfile) ActorProfile((s32)&createNpcGuardMan, cActorId_NpcGuardMan, "NpcGuardMan", (sead::PtrArrayImpl*)&sNpcGuardManActionSlotNames, "\220\366\223\374\203\116\203\223" /* 潜入クン */, NULL);
}

void initNpcKokkoBigStatics()
{
    sNpcKokkoBigTimeouts.mInfiniteLow = -1;
    sNpcKokkoBigTimeouts.mInfiniteHigh = -1;
    sNpcKokkoBigTimeouts.mZeroLow = 0;
    sNpcKokkoBigTimeouts.mZeroHigh = 0;
    new ((void*)sNpcKokkoBigArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00775CC4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00775CCC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00775CD4) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcKokkoBigAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E33C) sead::SafeString("talk");
    new ((void*)data_0070E348) sead::SafeString("step");
    new ((void*)data_0070E354) sead::SafeString("dance");
    new ((void*)sNpcKokkoBigExtraAnimNames) sead::SafeString("dance");
    sNpcKokkoBigParam.mWalkSpeed = 0.04f;
    sNpcKokkoBigParam.mScale = 1.0f;
    sNpcKokkoBigParam.mLookTurnMin = 1.5f;
    sNpcKokkoBigParam.mLookTurnMax = 5.0f;
    sNpcKokkoBigParam.mLookDistance = 5.0f;
    sNpcKokkoBigParam.mInteractRadius = 1.5f;
    sNpcKokkoBigParam.mBlendFrames = 0xA;
    sNpcKokkoBigParam.mLookAngle = 0x5F;
    sNpcKokkoBigParam.mTalkAngle = 0xB4;
    sNpcKokkoBigParam.mCameraPitch = 0xEE;
    sNpcKokkoBigParam.mMinHeadPitch = 0xEC;
    sNpcKokkoBigParam.mMaxHeadPitch = 0xF;
    sNpcKokkoBigParam.mMaxHeadYaw = 0x32;
    sNpcKokkoBigParam.mMaxSpineYaw = 0x1E;
    sNpcKokkoBigModelInfo.mType = 1;
    sNpcKokkoBigModelInfo.mModelIndex = 0;
    sNpcKokkoBigModelInfo.mIndex = 0;
    sNpcKokkoBigModelInfo.mInteractShapeIndex = 0;
    sNpcKokkoBigModelInfo.unkD = 1;
    sNpcKokkoBigActionSlotNames.mPtrNum = 0;
    sNpcKokkoBigActionSlotNames.mPtrNumMax = 5;
    sNpcKokkoBigActionSlotNames.mPtrs = (void**)data_00775A60;
    new ((void*)&sNpcKokkoBigProfile) ActorProfile((s32)&createNpcKokkoBig, cActorId_NpcKokkoBig, "NpcKokkoBig", (sead::PtrArrayImpl*)&sNpcKokkoBigActionSlotNames, "\203\122\203\142\203\122\224\360\202\257\203\112\203\223\203\130\203\147\222\102\220\254NPC" /* コッコ避けカンスト達成NPC */, NULL);
}

void initNpcMobwomanStatics()
{
    sNpcMobwomanTimeouts.mInfiniteLow = -1;
    sNpcMobwomanTimeouts.mInfiniteHigh = -1;
    sNpcMobwomanTimeouts.mZeroLow = 0;
    sNpcMobwomanTimeouts.mZeroHigh = 0;
    new ((void*)sNpcMobwomanArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00776CFC) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00776D04) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00776D0C) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcMobwomanAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E594) sead::SafeString("talk");
    new ((void*)data_0070E5A0) sead::SafeString("step");
    new ((void*)data_0070E5AC) sead::SafeString("walk");
    new ((void*)data_0070E5B8) sead::SafeString("run");
    new ((void*)data_0070E5C4) sead::SafeString("random");
    sNpcMobwomanParam.mWalkSpeed = 0.04f;
    sNpcMobwomanParam.mScale = 1.0f;
    sNpcMobwomanParam.mLookTurnMin = 0.5f;
    sNpcMobwomanParam.mLookTurnMax = 4.0f;
    sNpcMobwomanParam.mLookDistance = 3.0f;
    sNpcMobwomanParam.mInteractRadius = 1.25f;
    sNpcMobwomanParam.mBlendFrames = 0xA;
    sNpcMobwomanParam.mLookAngle = 0x5F;
    sNpcMobwomanParam.mTalkAngle = 0xB4;
    sNpcMobwomanParam.mCameraPitch = -0x14;
    sNpcMobwomanParam.mMinHeadPitch = -0x14;
    sNpcMobwomanParam.mMaxHeadPitch = 0xF;
    sNpcMobwomanParam.mMaxHeadYaw = 0x1E;
    sNpcMobwomanParam.mMaxSpineYaw = 0x14;
    sNpcMobwomanActionSlotNames.mPtrNum = 0;
    sNpcMobwomanActionSlotNames.mPtrNumMax = 5;
    sNpcMobwomanActionSlotNames.mPtrs = (void**)data_00776A98;
    new ((void*)&sNpcMobwomanProfile) ActorProfile((s32)&createNpcMobwoman, cActorId_NpcMobwoman, "NpcMobwoman", (sead::PtrArrayImpl*)&sNpcMobwomanActionSlotNames, "\224\304\227\160\217\227\220\253" /* 汎用女性 */, NULL);
}

void initNpcWoodGirlStatics()
{
    sNpcWoodGirlTimeouts.mInfiniteLow = -1;
    sNpcWoodGirlTimeouts.mInfiniteHigh = -1;
    sNpcWoodGirlTimeouts.mZeroLow = 0;
    sNpcWoodGirlTimeouts.mZeroHigh = 0;
    new ((void*)sNpcWoodGirlArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00780F70) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00780F78) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00780F80) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcWoodGirlAnimTable) sead::SafeString("wait");
    new ((void*)data_0070F05C) sead::SafeString("talk");
    new ((void*)data_0070F068) sead::SafeString("step");
    new ((void*)data_0070F074) sead::SafeString("walk");
    new ((void*)data_0070F080) sead::SafeString("wait_sit");
    new ((void*)data_0070F08C) sead::SafeString("talk_sit");
    new ((void*)data_0070F098) sead::SafeString("run");
    sNpcWoodGirlParam.mWalkSpeed = 0.04f;
    sNpcWoodGirlParam.mScale = 0.96f;
    sNpcWoodGirlParam.mLookTurnMin = 1.5f;
    sNpcWoodGirlParam.mLookTurnMax = 5.0f;
    sNpcWoodGirlParam.mLookDistance = 3.0f;
    sNpcWoodGirlParam.mInteractRadius = 0.5f;
    sNpcWoodGirlParam.mBlendFrames = 0xF;
    sNpcWoodGirlParam.mLookAngle = 0x5F;
    sNpcWoodGirlParam.mTalkAngle = 0xB4;
    sNpcWoodGirlParam.mCameraPitch = -0x14;
    sNpcWoodGirlParam.mMinHeadPitch = -0x14;
    sNpcWoodGirlParam.mMaxHeadPitch = 0xF;
    sNpcWoodGirlParam.mMaxHeadYaw = 0x1E;
    sNpcWoodGirlParam.mMaxSpineYaw = 0x1E;
    sNpcWoodGirlActionSlotNames.mPtrNum = 0;
    sNpcWoodGirlActionSlotNames.mPtrNumMax = 5;
    sNpcWoodGirlActionSlotNames.mPtrs = (void**)data_00780D0C;
    new ((void*)&sNpcWoodGirlProfile) ActorProfile((s32)&createNpcWoodGirl, cActorId_NpcWoodGirl, "NpcWoodGirl", (sead::PtrArrayImpl*)&sNpcWoodGirlActionSlotNames, "\222\142\226\350\211\256\202\314\221\247\216\161" /* 鍛冶屋の息子 */, NULL);
}

void initObjFireBallStatics()
{
    sObjFireBallTimeouts.mInfiniteLow = -1;
    sObjFireBallTimeouts.mInfiniteHigh = -1;
    sObjFireBallTimeouts.mZeroLow = 0;
    sObjFireBallTimeouts.mZeroHigh = 0;
    sObjFireBallActionSlotNames.mPtrNum = 0;
    sObjFireBallActionSlotNames.mPtrNumMax = 5;
    sObjFireBallActionSlotNames.mPtrs = (void**)data_007860D4;
    new ((void*)&sObjFireBallProfile) ActorProfile((s32)&createObjFireBall, cActorId_ObjFireBall, "ObjFireBall", (sead::PtrArrayImpl*)&sObjFireBallActionSlotNames, "\211\316\202\314\213\312" /* 火の玉 */, NULL);
}

void initObjHookShotStatics()
{
    sObjHookShotTimeouts.mInfiniteLow = -1;
    sObjHookShotTimeouts.mInfiniteHigh = -1;
    sObjHookShotTimeouts.mZeroLow = 0;
    sObjHookShotTimeouts.mZeroHigh = 0;
    new ((void*)sObjHookShotItemNames) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00787F24) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00787F2C) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00787F34) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00787F3C) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00787F44) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00787F4C) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00787F54) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00787F5C) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00787F64) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00787F6C) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00787F74) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00787F7C) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00787F84) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00787F8C) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00787F94) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00787F9C) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00787FA4) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00787FAC) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00787FB4) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00787FBC) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00787FC4) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00787FCC) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00787FD4) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00787FDC) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00787FE4) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00787FEC) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00787FF4) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00787FFC) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00788004) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_0078800C) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00788014) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sObjHookShotActionSlotNames.mPtrNum = 0;
    sObjHookShotActionSlotNames.mPtrNumMax = 5;
    sObjHookShotActionSlotNames.mPtrs = (void**)data_00788028;
    new ((void*)&sObjHookShotProfile) ActorProfile((s32)&createObjHookShot, cActorId_ObjHookShot, "ObjHookShot", (sead::PtrArrayImpl*)&sObjHookShotActionSlotNames, "\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */, NULL);
}
