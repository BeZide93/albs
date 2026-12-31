#include "System/StaticInitializersObjIceBlock.hpp"

#include "Actor/ActorFactories1B.hpp"
#include "Actor/ActorFactories2.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyDegTailSegment.hpp"
#include "Actor/Boss/EnemyDegTailStates.hpp"
#include "Actor/Boss/GuardContact.hpp"
#include "Actor/Boss/ObjMediumSummons.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyCreepee.hpp"
#include "Actor/Enemy/EnemyCreepeeStates.hpp"
#include "Actor/Enemy/EnemyEyegoreParts.hpp"
#include "Actor/Enemy/EnemyFunguinParts.hpp"
#include "Actor/Enemy/EnemyFunguinStates.hpp"
#include "Actor/Enemy/EnemyHipLoop.hpp"
#include "Actor/Enemy/EnemyKodongo.hpp"
#include "Actor/Enemy/EnemyKuChase.hpp"
#include "Actor/Enemy/EnemyOctorok.hpp"
#include "Actor/Enemy/EnemyOctorokStates.hpp"
#include "Actor/Enemy/EnemyShooter.hpp"
#include "Actor/Enemy/EnemySoldier.hpp"
#include "Actor/Enemy/EnemySoldierSpeeds.hpp"
#include "Actor/Enemy/ObjJavelin.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcShopManMagicBaseParts.hpp"
#include "Actor/Npc/NpcZelda.hpp"
#include "Actor/Object/MassIceBlock.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Actor/Object/ObjDisplay.hpp"
#include "Actor/Object/ObjRentalItem.hpp"
#include "Actor/Object/ObjSquirrel.hpp"
#include "Actor/Object/ObjTriForce.hpp"
#include "Actor/Object/ObjZoraFire.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Heap/HeapMgrInitialize.hpp"
#include "Heap/UnitHeapParts.hpp"
#include "Layout/AnimLayoutLoad.hpp"
#include "Library/FileBase.hpp"
#include "Library/FrameHeap.hpp"
#include "Library/GxCommands.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/ServiceManager.hpp"
#include "Math/Angle.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Net/BoxName.hpp"
#include "Net/CrossIcons.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/Crc8Table.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays10.hpp"
#include "System/StaticArrays11.hpp"
#include "System/StaticArrays15.hpp"
#include "System/StaticArrays19.hpp"
#include "System/StaticArrays2.hpp"
#include "System/StaticArrays3.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "System/TaskRoot.hpp"
#include "System/ThreadLocalStorage.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

void func_004355D4();
void func_00689E08();
extern f32 sEnemyCreepeeDefaultBaseScale;
extern f32 sEnemyIceCreepeeDefaultBaseScale;
extern f32 sEnemyDegTailDefaultBaseScale;
extern f32 sEnemyDegTail2DefaultBaseScale;
extern f32 sEnemyEyegoreDefaultBaseScale;
extern f32 sEnemyBlueEyegoreDefaultBaseScale;
extern f32 sEnemyRedEyegoreDefaultBaseScale;
extern f32 sEnemyFunguinDefaultBaseScale;
extern f32 sEnemyHipLoopDefaultBaseScale;
extern f32 sEnemyKodongoDefaultBaseScale;
extern f32 sEnemyKuChaseDefaultBaseScale;
extern f32 sEnemyOctorokDefaultBaseScale;
extern f32 sEnemySlarokDefaultBaseScale;
extern f32 sEnemyShooterArrowDefaultBaseScale;
extern f32 sEnemyShooterSpearDefaultBaseScale;
extern f32 sEnemyMoriblinShooterSpearDefaultBaseScale;
extern f32 sEnemyShooterGreatDefaultBaseScale;
extern f32 sEnemySoldierGreenDefaultBaseScale;
extern f32 sEnemySoldierBlueDefaultBaseScale;
extern f32 sEnemySoldierDaggerDefaultBaseScale;
extern f32 sEnemySoldierGreenSpearDefaultBaseScale;
extern f32 sEnemySoldierRedSpearDefaultBaseScale;
extern f32 sEnemyMoriblinSwordDefaultBaseScale;
extern f32 sEnemyMoriblinSpearDefaultBaseScale;
extern f32 sEnemyTarosBlueDefaultBaseScale;
extern f32 sEnemyTarosRedDefaultBaseScale;
extern f32 sEnemySoldierGreatDefaultBaseScale;
extern u8 data_006F75FC[];
extern TimeoutConstants sTimeouts_00706E58;
extern TimeoutConstants sAreaWarpHoleTimeouts;
extern TimeoutConstants sAreaWarpTileTimeouts;
extern TimeoutConstants sTimeouts_00709C40;
extern TimeoutConstants sReactionGroupTimeouts;
extern TimeoutConstants sTimeouts_00709CA8;
extern TimeoutConstants sCollisionShapePolygonTimeouts;
extern TimeoutConstants sTimeouts_00709E40;
extern TimeoutConstants sCrossIconsTimeouts;
extern TimeoutConstants sTimeouts_0070A1E0;
extern f32* sEnemyCreepeeBaseScale;
extern f32* sEnemyIceCreepeeBaseScale;
extern TimeoutConstants sEnemyCreepeeTimeouts;
extern f32* sEnemyDegTailBaseScale;
extern f32* sEnemyDegTail2BaseScale;
extern TimeoutConstants sEnemyDegTailTimeouts;
extern f32* sEnemyEyegoreBaseScale;
extern f32* sEnemyBlueEyegoreBaseScale;
extern f32* sEnemyRedEyegoreBaseScale;
extern TimeoutConstants sEnemyEyegoreTimeouts;
extern f32* sEnemyFunguinBaseScale;
extern TimeoutConstants sEnemyFunguinTimeouts;
extern f32* sEnemyHipLoopBaseScale;
extern TimeoutConstants sEnemyHipLoopTimeouts;
extern f32* sEnemyKodongoBaseScale;
extern s32 data_0070AC0C;
extern TimeoutConstants sEnemyKodongoTimeouts;
extern f32* sEnemyKuChaseBaseScale;
extern TimeoutConstants sEnemyKuChaseTimeouts;
extern f32* sEnemyOctorokBaseScale;
extern f32* sEnemySlarokBaseScale;
extern TimeoutConstants sEnemyOctorokTimeouts;
extern f32* sEnemyShooterArrowBaseScale;
extern f32* sEnemyShooterSpearBaseScale;
extern f32* sEnemyMoriblinShooterSpearBaseScale;
extern f32* sEnemyShooterGreatBaseScale;
extern TimeoutConstants sEnemyShooterTimeouts;
extern f32* sEnemySoldierGreenBaseScale;
extern f32* sEnemySoldierBlueBaseScale;
extern f32* sEnemySoldierDaggerBaseScale;
extern f32* sEnemySoldierGreenSpearBaseScale;
extern f32* sEnemySoldierRedSpearBaseScale;
extern f32* sEnemyMoriblinSwordBaseScale;
extern f32* sEnemyMoriblinSpearBaseScale;
extern f32* sEnemyTarosBlueBaseScale;
extern f32* sEnemyTarosRedBaseScale;
extern f32* sEnemySoldierGreatBaseScale;
extern TimeoutConstants sEnemySoldierTimeouts;
extern TimeoutConstants sObjIceBlockTimeouts;
extern TimeoutConstants sObjIceFloorTimeouts;
extern TimeoutConstants sObjKeySmallTimeouts;
extern TimeoutConstants sObjKinSta10Timeouts;
extern TimeoutConstants sObjPotMagicTimeouts;
extern TimeoutConstants sObjRentalItemTimeouts;
extern TimeoutConstants sObjSquirrelTimeouts;
extern u8 data_0070FA40[];
extern u8 data_0070FA48[];
extern TimeoutConstants sObjTriForceTimeouts;
extern TimeoutConstants sObjWirtBeamTimeouts;
extern TimeoutConstants sObjZoraFireTimeouts;
extern TimeoutConstants sTimeouts_00712180;
extern TimeoutConstants sPadMgrTimeouts;
extern TimeoutConstants sTimeouts_00713180;
extern TimeoutConstants sTimeouts_00713360;
extern TimeoutConstants sTimeouts_00714198;
extern TimeoutConstants sTimeouts_007147E0;
extern TimeoutConstants sTimeouts_00714800;
extern TimeoutConstants sTimeouts_00714878;
extern TimeoutConstants sTimeouts_00714AA0;
extern TimeoutConstants sTimeouts_00714BA0;
extern TimeoutConstants sTimeouts_00714CF8;
extern TimeoutConstants sTimeouts_00715078;
extern TimeoutConstants sTimeouts_007151F0;
extern TimeoutConstants sHeapMgrTimeouts;
extern TimeoutConstants sTimeouts_00715348;
extern s32 data_007158B8;
extern s32 data_007158BC;
extern s32 data_007158C0;
extern s32 data_007158C4;
extern s32 data_007158C8;
extern s32 data_007158CC;
extern s32 data_007158D0;
extern s32 data_007158D4;
extern s32 data_007158D8;
extern s32 data_007158DC;
extern s32 data_007158E0;
extern s32 data_007158E4;
extern TimeoutConstants sTimeouts_00716290;
extern s32 data_007256F8;
extern ActionSlotNames sAreaWarpHoleActionSlotNames;
extern u8 data_007301CC[];
extern ActorProfile sAreaWarpHoleProfile;
extern ActionSlotNames sAreaWarpTileActionSlotNames;
extern u8 data_00730434[];
extern ActorProfile sAreaWarpTileProfile;
extern ActionSlotNames sEnemyCreepeeActionSlotNames;
extern u8 data_00739068[];
extern ActorProfile sEnemyCreepeeProfile;
extern ActionSlotNames sEnemyIceCreepeeActionSlotNames;
extern u8 data_007392D0[];
extern ActorProfile sEnemyIceCreepeeProfile;
extern u8 data_00739534[];
extern u8 data_0073953C[];
extern u8 data_00739544[];
extern u8 data_0073954C[];
extern ActionSlotNames sEnemyDegTailActionSlotNames;
extern u8 data_00739E48[];
extern ActorProfile sEnemyDegTailProfile;
extern ActionSlotNames sEnemyDegTail2ActionSlotNames;
extern u8 data_0073A0B0[];
extern ActorProfile sEnemyDegTail2Profile;
extern u8 data_0073A314[];
extern u8 data_0073A31C[];
extern u8 data_0073A32C[];
extern u8 data_0073A334[];
extern u8 data_0073A33C[];
extern u8 data_0073A344[];
extern u8 data_0073A34C[];
extern u8 data_0073A354[];
extern u8 data_0073A364[];
extern u8 data_0073A36C[];
extern u8 data_0073A374[];
extern u8 data_0073A37C[];
extern u8 data_0073A384[];
extern u8 data_0073A38C[];
extern u8 data_0073A39C[];
extern u8 data_0073A3A4[];
extern u8 data_0073A3AC[];
extern u8 data_0073A3B4[];
extern u8 data_0073A3BC[];
extern u8 data_0073A3C4[];
extern u8 data_0073A3D4[];
extern u8 data_0073A3E4[];
extern u8 data_0073A3F4[];
extern ActionSlotNames sEnemyEyegoreActionSlotNames;
extern u8 data_0073AC8C[];
extern ActorProfile sEnemyEyegoreProfile;
extern ActionSlotNames sEnemyBlueEyegoreActionSlotNames;
extern u8 data_0073AEF4[];
extern ActorProfile sEnemyBlueEyegoreProfile;
extern ActionSlotNames sEnemyRedEyegoreActionSlotNames;
extern u8 data_0073B15C[];
extern ActorProfile sEnemyRedEyegoreProfile;
extern u8 data_0073B3C0[];
extern u8 data_0073B3C8[];
extern u8 data_0073B3D0[];
extern u8 data_0073B3D8[];
extern u8 data_0073B3E0[];
extern u8 data_0073B3E8[];
extern u8 data_0073B3F0[];
extern u8 data_0073B3F8[];
extern ActionSlotNames sEnemyFunguinActionSlotNames;
extern u8 data_0073B71C[];
extern ActorProfile sEnemyFunguinProfile;
extern u8 data_0073B980[];
extern u8 data_0073B988[];
extern u8 data_0073B990[];
extern u8 data_0073B998[];
extern u8 data_0073B9A0[];
extern u8 data_0073B9A8[];
extern u8 data_0073B9B0[];
extern u8 data_0073B9B8[];
extern u8 data_0073B9C0[];
extern u8 data_0073B9C8[];
extern u8 data_0073B9D0[];
extern u8 data_0073B9D8[];
extern u8 data_0073B9E0[];
extern ActionSlotNames sEnemyHipLoopActionSlotNames;
extern u8 data_0073DED0[];
extern ActorProfile sEnemyHipLoopProfile;
extern u8 data_0073E134[];
extern u8 data_0073E13C[];
extern u8 data_0073E144[];
extern u8 data_0073E14C[];
extern u8 data_0073E154[];
extern u8 data_0073E15C[];
extern u8 data_0073E164[];
extern u8 data_0073E16C[];
extern u8 data_0073E174[];
extern u8 data_0073E17C[];
extern u8 data_0073E184[];
extern ActionSlotNames sEnemyKodongoActionSlotNames;
extern u8 data_00740930[];
extern ActorProfile sEnemyKodongoProfile;
extern u8 data_00740B94[];
extern u8 data_00740B9C[];
extern u8 data_00740BA4[];
extern u8 data_00740BAC[];
extern u8 data_00740BB4[];
extern u8 data_00740BBC[];
extern u8 data_00740BC4[];
extern u8 data_00740BCC[];
extern u8 data_00740BD4[];
extern u8 data_00740BDC[];
extern u8 data_00740BE4[];
extern u8 data_00740BEC[];
extern ActionSlotNames sEnemyKuChaseActionSlotNames;
extern u8 data_00740C54[];
extern ActorProfile sEnemyKuChaseProfile;
extern u8 data_00740EB8[];
extern u8 data_00740EC0[];
extern u8 data_00740EC8[];
extern u8 data_00740ED0[];
extern u8 data_00740ED8[];
extern u8 data_00740EE0[];
extern u8 data_00740EE8[];
extern u8 data_00740EF0[];
extern u8 data_00740EF8[];
extern ActionSlotNames sEnemyOctorokActionSlotNames;
extern u8 data_00743068[];
extern ActorProfile sEnemyOctorokProfile;
extern ActionSlotNames sEnemySlarokActionSlotNames;
extern u8 data_007432D0[];
extern ActorProfile sEnemySlarokProfile;
extern u8 data_00743534[];
extern u8 data_0074353C[];
extern u8 data_00743544[];
extern u8 data_0074354C[];
extern u8 data_00743554[];
extern u8 data_0074355C[];
extern u8 data_00743564[];
extern u8 data_0074356C[];
extern ActionSlotNames sEnemyShooterArrowActionSlotNames;
extern u8 data_007493B8[];
extern ActorProfile sEnemyShooterArrowProfile;
extern ActionSlotNames sEnemyShooterSpearActionSlotNames;
extern u8 data_00749620[];
extern ActorProfile sEnemyShooterSpearProfile;
extern ActionSlotNames sEnemyMoriblinShooterSpearActionSlotNames;
extern u8 data_00749888[];
extern ActorProfile sEnemyMoriblinShooterSpearProfile;
extern ActionSlotNames sEnemyShooterGreatActionSlotNames;
extern u8 data_00749AF0[];
extern ActorProfile sEnemyShooterGreatProfile;
extern u8 data_00749D54[];
extern u8 data_00749D5C[];
extern u8 data_00749D64[];
extern u8 data_00749D6C[];
extern u8 data_00749D74[];
extern u8 data_00749D7C[];
extern u8 data_00749D84[];
extern u8 data_00749D8C[];
extern u8 data_00749D94[];
extern u8 data_00749D9C[];
extern u8 data_00749DA4[];
extern u8 data_00749DAC[];
extern u8 data_00749DB4[];
extern u8 data_00749DBC[];
extern u8 data_00749DCC[];
extern ActionSlotNames sEnemySoldierGreenActionSlotNames;
extern u8 data_00749DE0[];
extern ActorProfile sEnemySoldierGreenProfile;
extern ActionSlotNames sEnemySoldierBlueActionSlotNames;
extern u8 data_0074A048[];
extern ActorProfile sEnemySoldierBlueProfile;
extern ActionSlotNames sEnemySoldierDaggerActionSlotNames;
extern u8 data_0074A2B0[];
extern ActorProfile sEnemySoldierDaggerProfile;
extern ActionSlotNames sEnemySoldierGreenSpearActionSlotNames;
extern u8 data_0074A518[];
extern ActorProfile sEnemySoldierGreenSpearProfile;
extern ActionSlotNames sEnemySoldierRedSpearActionSlotNames;
extern u8 data_0074A780[];
extern ActorProfile sEnemySoldierRedSpearProfile;
extern ActionSlotNames sEnemyMoriblinSwordActionSlotNames;
extern u8 data_0074A9E8[];
extern ActorProfile sEnemyMoriblinSwordProfile;
extern ActionSlotNames sEnemyMoriblinSpearActionSlotNames;
extern u8 data_0074AC50[];
extern ActorProfile sEnemyMoriblinSpearProfile;
extern ActionSlotNames sEnemyTarosBlueActionSlotNames;
extern u8 data_0074AEB8[];
extern ActorProfile sEnemyTarosBlueProfile;
extern ActionSlotNames sEnemyTarosRedActionSlotNames;
extern u8 data_0074B120[];
extern ActorProfile sEnemyTarosRedProfile;
extern ActionSlotNames sEnemySoldierGreatActionSlotNames;
extern u8 data_0074B388[];
extern ActorProfile sEnemySoldierGreatProfile;
extern ActionSlotNames sObjIceBlockActionSlotNames;
extern u8 data_00788290[];
extern ActorProfile sObjIceBlockProfile;
extern ActionSlotNames sObjIceFloorActionSlotNames;
extern u8 data_00788760[];
extern ActorProfile sObjIceFloorProfile;
extern ActionSlotNames sObjKeySmallActionSlotNames;
extern u8 data_007896F8[];
extern ActorProfile sObjKeySmallProfile;
extern ActionSlotNames sObjKinSta10ActionSlotNames;
extern u8 data_00789C50[];
extern ActorProfile sObjKinSta10Profile;
extern u8 data_00789EB4[];
extern u8 data_00789EBC[];
extern u8 data_00789EC4[];
extern ActionSlotNames sObjPotMagicActionSlotNames;
extern u8 data_0078F6F0[];
extern ActorProfile sObjPotMagicProfile;
extern ActionSlotNames sObjPotMagicSActionSlotNames;
extern u8 data_0078F958[];
extern ActorProfile sObjPotMagicSProfile;
extern ActionSlotNames sObjRentalItemActionSlotNames;
extern u8 data_00791FAC[];
extern ActorProfile sObjRentalItemProfile;
extern ActionSlotNames sObjGtEvBottleEmptyActionSlotNames;
extern u8 data_00792214[];
extern ActorProfile sObjGtEvBottleEmptyProfile;
extern ActionSlotNames sObjPotShopActionSlotNames;
extern u8 data_0079247C[];
extern ActorProfile sObjPotShopProfile;
extern ActionSlotNames sObjHeartShopActionSlotNames;
extern u8 data_007926E4[];
extern ActorProfile sObjHeartShopProfile;
extern ActionSlotNames sObjStoneBeautyActionSlotNames;
extern u8 data_0079294C[];
extern ActorProfile sObjStoneBeautyProfile;
extern ActionSlotNames sObjGtEvShieldActionSlotNames;
extern u8 data_00792BB4[];
extern ActorProfile sObjGtEvShieldProfile;
extern ActionSlotNames sObjFruitEscapeActionSlotNames;
extern u8 data_00792E1C[];
extern ActorProfile sObjFruitEscapeProfile;
extern ActionSlotNames sObjFruitStopActionSlotNames;
extern u8 data_00793084[];
extern ActorProfile sObjFruitStopProfile;
extern ActionSlotNames sObjGtEvHintGlassesActionSlotNames;
extern u8 data_007932EC[];
extern ActorProfile sObjGtEvHintGlassesProfile;
extern ActionSlotNames sObjDisplayBeeActionSlotNames;
extern u8 data_00793554[];
extern ActorProfile sObjDisplayBeeProfile;
extern ActionSlotNames sObjDisplayFairyActionSlotNames;
extern u8 data_007937BC[];
extern ActorProfile sObjDisplayFairyProfile;
extern u8 data_00793A20[];
extern u8 data_00793A28[];
extern u8 data_00793A30[];
extern u8 data_00793A40[];
extern u8 data_00793A48[];
extern u8 data_00793A58[];
extern ActionSlotNames sObjSquirrelActionSlotNames;
extern u8 data_00793A6C[];
extern ActorProfile sObjSquirrelProfile;
extern u8 data_00793CD0[];
extern u8 data_00793CD8[];
extern u8 data_00793CE0[];
extern ActionSlotNames sObjTriForceActionSlotNames;
extern u8 data_0079495C[];
extern ActorProfile sObjTriForceProfile;
extern ActionSlotNames sObjWirtBeamActionSlotNames;
extern u8 data_00795B78[];
extern ActorProfile sObjWirtBeamProfile;
extern ActionSlotNames sObjZoraFireActionSlotNames;
extern u8 data_00795DE0[];
extern ActorProfile sObjZoraFireProfile;
extern sead::Heap* sRootHeapBuffer[4];
extern s32 data_0079E084;
extern sead::Heap* sIndependentHeapBuffer[4];
extern u8 data_007A8838[];
extern s32 data_007A8FBC;
extern s32 data_007A8FC0;
extern s32 data_007A8FC4;
extern s32 data_007A8FC8;
extern u8 data_007A8FCC;
extern s32 data_007A8FD0;
extern u8 data_007A8FD4;
extern u8 data_007A901C;
extern Crc8Table sCrc8Table_007A9020;

void initObjIceBlockStatics()
{
    sObjIceBlockTimeouts.mInfiniteLow = -1;
    sObjIceBlockTimeouts.mInfiniteHigh = -1;
    sObjIceBlockTimeouts.mZeroLow = 0;
    sObjIceBlockTimeouts.mZeroHigh = 0;
    sObjIceBlockActionSlotNames.mPtrNum = 0;
    sObjIceBlockActionSlotNames.mPtrNumMax = 5;
    sObjIceBlockActionSlotNames.mPtrs = (void**)data_00788290;
    new ((void*)&sObjIceBlockProfile) ActorProfile((s32)&createObjIceBlock, cActorId_ObjIceBlock, "ObjIceBlock", (sead::PtrArrayImpl*)&sObjIceBlockActionSlotNames, "\225\130\203\165\203\215\203\142\203\116\201\151\216\235\202\277\217\343\202\260\217\254\201\152" /* 氷ブロック（持ち上げ小） */, NULL);
}

void initObjIceFloorStatics()
{
    sObjIceFloorTimeouts.mInfiniteLow = -1;
    sObjIceFloorTimeouts.mInfiniteHigh = -1;
    sObjIceFloorTimeouts.mZeroLow = 0;
    sObjIceFloorTimeouts.mZeroHigh = 0;
    sObjIceFloorActionSlotNames.mPtrNum = 0;
    sObjIceFloorActionSlotNames.mPtrNumMax = 5;
    sObjIceFloorActionSlotNames.mPtrs = (void**)data_00788760;
    new ((void*)&sObjIceFloorProfile) ActorProfile((s32)&createObjIceFloor, cActorId_ObjIceFloor, "ObjIceFloor", (sead::PtrArrayImpl*)&sObjIceFloorActionSlotNames, "\225\130\217\260" /* 氷床 */, NULL);
}

void initObjKeySmallStatics()
{
    sObjKeySmallTimeouts.mInfiniteLow = -1;
    sObjKeySmallTimeouts.mInfiniteHigh = -1;
    sObjKeySmallTimeouts.mZeroLow = 0;
    sObjKeySmallTimeouts.mZeroHigh = 0;
    sObjKeySmallActionSlotNames.mPtrNum = 0;
    sObjKeySmallActionSlotNames.mPtrNumMax = 5;
    sObjKeySmallActionSlotNames.mPtrs = (void**)data_007896F8;
    new ((void*)&sObjKeySmallProfile) ActorProfile((s32)&createObjKeySmall, cActorId_ObjKeySmall, "ObjKeySmall", (sead::PtrArrayImpl*)&sObjKeySmallActionSlotNames, "\217\254\214\256" /* 小鍵 */, NULL);
}

void initObjKinSta10Statics()
{
    sObjKinSta10Timeouts.mInfiniteLow = -1;
    sObjKinSta10Timeouts.mInfiniteHigh = -1;
    sObjKinSta10Timeouts.mZeroLow = 0;
    sObjKinSta10Timeouts.mZeroHigh = 0;
    new ((void*)sObjKinSta10ArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00789EB4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00789EBC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00789EC4) sead::SafeString("N_ArrowR_00");
    new ((void*)sObjKinSta10AnimNames) sead::SafeString("KinStaTen");
    sObjKinSta10ActionSlotNames.mPtrNum = 0;
    sObjKinSta10ActionSlotNames.mPtrNumMax = 5;
    sObjKinSta10ActionSlotNames.mPtrs = (void**)data_00789C50;
    new ((void*)&sObjKinSta10Profile) ActorProfile((s32)&createObjKinSta10, cActorId_ObjKinSta10, "ObjKinSta10", (sead::PtrArrayImpl*)&sObjKinSta10ActionSlotNames, "\203\114\203\223\203\130\203\13610" /* キンスタ10 */, NULL);
}

void initObjPotMagicStatics()
{
    sObjPotMagicTimeouts.mInfiniteLow = -1;
    sObjPotMagicTimeouts.mInfiniteHigh = -1;
    sObjPotMagicTimeouts.mZeroLow = 0;
    sObjPotMagicTimeouts.mZeroHigh = 0;
    sObjPotMagicActionSlotNames.mPtrNumMax = 5;
    sObjPotMagicActionSlotNames.mPtrs = (void**)data_0078F6F0;
    sObjPotMagicActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjPotMagicProfile) ActorProfile((s32)&createObjPotMagic, cActorId_ObjPotMagic, "ObjPotMagic", (sead::PtrArrayImpl*)&sObjPotMagicActionSlotNames, "\226\202\226\100\202\250\202\316\202\316\202\314\203\143\203\173" /* 魔法おばばのツボ */, NULL);
    sObjPotMagicSActionSlotNames.mPtrNumMax = 5;
    sObjPotMagicSActionSlotNames.mPtrs = (void**)data_0078F958;
    sObjPotMagicSActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjPotMagicSProfile) ActorProfile((s32)&createObjPotMagic, cActorId_ObjPotMagicS, "ObjPotMagicS", (sead::PtrArrayImpl*)&sObjPotMagicSActionSlotNames, "\203\101\203\103\203\212\203\223\202\314\203\143\203\173" /* アイリンのツボ */, NULL);
}

void initObjRentalItemStatics()
{
    sObjRentalItemTimeouts.mInfiniteLow = -1;
    sObjRentalItemTimeouts.mInfiniteHigh = -1;
    sObjRentalItemTimeouts.mZeroLow = 0;
    sObjRentalItemTimeouts.mZeroHigh = 0;
    new ((void*)sObjRentalItemArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00793A20) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00793A28) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00793A30) sead::SafeString("N_ArrowR_00");
    new ((void*)sObjRentalItemMaterialAnimNames) sead::SafeString("PotShop");
    new ((void*)data_00793A40) sead::SafeString("Bee");
    new ((void*)data_00793A48) sead::SafeString("twinkle");
    new ((void*)sObjRentalItemAnimNames) sead::SafeString("DisplayBee");
    new ((void*)data_00793A58) sead::SafeString("DisplayFairy");
    sObjRentalItemActionSlotNames.mPtrs = (void**)data_00791FAC;
    sObjRentalItemActionSlotNames.mPtrNumMax = 5;
    sObjRentalItemActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjRentalItemProfile) ActorProfile((s32)&createObjRentalItem, cActorId_ObjRentalItem, "ObjRentalItem", (sead::PtrArrayImpl*)&sObjRentalItemActionSlotNames, "\203\214\203\223\203\136\203\213\203\101\203\103\203\145\203\200" /* レンタルアイテム */, NULL);
    sObjGtEvBottleEmptyActionSlotNames.mPtrNumMax = 5;
    sObjGtEvBottleEmptyActionSlotNames.mPtrs = (void**)data_00792214;
    sObjGtEvBottleEmptyActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjGtEvBottleEmptyProfile) ActorProfile((s32)&createObjRentalItem, cActorId_ObjGtEvBottleEmpty, "ObjGtEvBottleEmpty", (sead::PtrArrayImpl*)&sObjGtEvBottleEmptyActionSlotNames, "\203\162\203\223" /* ビン */, NULL);
    sObjPotShopActionSlotNames.mPtrNumMax = 5;
    sObjPotShopActionSlotNames.mPtrs = (void**)data_0079247C;
    sObjPotShopActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjPotShopProfile) ActorProfile((s32)&createObjRentalItem, cActorId_ObjPotShop, "ObjPotShop", (sead::PtrArrayImpl*)&sObjPotShopActionSlotNames, "\203\116\203\130\203\212\203\113\203\201" /* クスリガメ */, NULL);
    sObjHeartShopActionSlotNames.mPtrNumMax = 5;
    sObjHeartShopActionSlotNames.mPtrs = (void**)data_007926E4;
    sObjHeartShopActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjHeartShopProfile) ActorProfile((s32)&createObjRentalItem, cActorId_ObjHeartShop, "ObjHeartShop", (sead::PtrArrayImpl*)&sObjHeartShopActionSlotNames, "\223\130\224\204\202\350\202\314\203\156\201\133\203\147" /* 店売りのハート */, NULL);
    sObjStoneBeautyActionSlotNames.mPtrNumMax = 5;
    sObjStoneBeautyActionSlotNames.mPtrs = (void**)data_0079294C;
    sObjStoneBeautyActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjStoneBeautyProfile) ActorProfile((s32)&createObjRentalItem, cActorId_ObjStoneBeauty, "ObjStoneBeauty", (sead::PtrArrayImpl*)&sObjStoneBeautyActionSlotNames, "\203\130\203\170\203\130\203\170\220\316" /* スベスベ石 */, NULL);
    sObjGtEvShieldActionSlotNames.mPtrNumMax = 5;
    sObjGtEvShieldActionSlotNames.mPtrs = (void**)data_00792BB4;
    sObjGtEvShieldActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjGtEvShieldProfile) ActorProfile((s32)&createObjRentalItem, cActorId_ObjGtEvShield, "ObjGtEvShield", (sead::PtrArrayImpl*)&sObjGtEvShieldActionSlotNames, "\223\130\224\204\202\350\202\314\217\202" /* 店売りの盾 */, NULL);
    sObjFruitEscapeActionSlotNames.mPtrNumMax = 5;
    sObjFruitEscapeActionSlotNames.mPtrs = (void**)data_00792E1C;
    sObjFruitEscapeActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjFruitEscapeProfile) ActorProfile((s32)&createObjRentalItem, cActorId_ObjFruitEscape, "ObjFruitEscape", (sead::PtrArrayImpl*)&sObjFruitEscapeActionSlotNames, "\203\150\203\215\203\223\202\314\211\312\216\300" /* ドロンの果実 */, NULL);
    sObjFruitStopActionSlotNames.mPtrNumMax = 5;
    sObjFruitStopActionSlotNames.mPtrs = (void**)data_00793084;
    sObjFruitStopActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjFruitStopProfile) ActorProfile((s32)&createObjRentalItem, cActorId_ObjFruitStop, "ObjFruitStop", (sead::PtrArrayImpl*)&sObjFruitStopActionSlotNames, "\203\137\203\212\203\101\203\223\202\314\211\312\216\300" /* ダリアンの果実 */, NULL);
    sObjGtEvHintGlassesActionSlotNames.mPtrNumMax = 5;
    sObjGtEvHintGlassesActionSlotNames.mPtrs = (void**)data_007932EC;
    sObjGtEvHintGlassesActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjGtEvHintGlassesProfile) ActorProfile((s32)&createObjRentalItem, cActorId_ObjGtEvHintGlasses, "ObjGtEvHintGlasses", (sead::PtrArrayImpl*)&sObjGtEvHintGlassesActionSlotNames, "\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */, NULL);
    sObjDisplayBeeActionSlotNames.mPtrNumMax = 5;
    sObjDisplayBeeActionSlotNames.mPtrs = (void**)data_00793554;
    sObjDisplayBeeActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjDisplayBeeProfile) ActorProfile((s32)&createObjDisplay, cActorId_ObjDisplayBee, "ObjDisplayBee", (sead::PtrArrayImpl*)&sObjDisplayBeeActionSlotNames, "\223\130\224\204\202\350\202\314\203\156\203\140" /* 店売りのハチ */, NULL);
    sObjDisplayFairyActionSlotNames.mPtrNumMax = 5;
    sObjDisplayFairyActionSlotNames.mPtrs = (void**)data_007937BC;
    sObjDisplayFairyActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjDisplayFairyProfile) ActorProfile((s32)&createObjDisplay, cActorId_ObjDisplayFairy, "ObjDisplayFairy", (sead::PtrArrayImpl*)&sObjDisplayFairyActionSlotNames, "\223\130\224\204\202\350\202\314\227\144\220\270" /* 店売りの妖精 */, NULL);
}

void initObjSquirrelStatics()
{
    sObjSquirrelTimeouts.mInfiniteLow = -1;
    sObjSquirrelTimeouts.mInfiniteHigh = -1;
    sObjSquirrelTimeouts.mZeroLow = 0;
    sObjSquirrelTimeouts.mZeroHigh = 0;
    new ((void*)sObjSquirrelAnimNames) sead::SafeString("wait");
    new ((void*)data_00793CD0) sead::SafeString("eat");
    new ((void*)data_00793CD8) sead::SafeString("search");
    new ((void*)data_00793CE0) sead::SafeString("walk");
    new ((void*)&sObjSquirrelHeadJointName) sead::SafeString("Head");
    new ((void*)&sObjSquirrelBodyJointName) sead::SafeString("Body");
    new ((void*)data_0070FA40) sead::SafeString("Tail_1");
    new ((void*)data_0070FA48) sead::SafeString("Tail_2");
    sObjSquirrelActionSlotNames.mPtrNum = 0;
    sObjSquirrelActionSlotNames.mPtrNumMax = 5;
    sObjSquirrelActionSlotNames.mPtrs = (void**)data_00793A6C;
    new ((void*)&sObjSquirrelProfile) ActorProfile((s32)&createObjSquirrel, cActorId_ObjSquirrel, "ObjSquirrel", (sead::PtrArrayImpl*)&sObjSquirrelActionSlotNames, "\203\212\203\130" /* リス */, NULL);
}

void initObjTriForceStatics()
{
    sObjTriForceTimeouts.mInfiniteLow = -1;
    sObjTriForceTimeouts.mInfiniteHigh = -1;
    sObjTriForceTimeouts.mZeroLow = 0;
    sObjTriForceTimeouts.mZeroHigh = 0;
    new ((void*)sObjTriForceAnimNames) sead::SafeString("float");
    sObjTriForceActionSlotNames.mPtrNum = 0;
    sObjTriForceActionSlotNames.mPtrNumMax = 5;
    sObjTriForceActionSlotNames.mPtrs = (void**)data_0079495C;
    new ((void*)&sObjTriForceProfile) ActorProfile((s32)&createObjTriForce, cActorId_ObjTriForce, "ObjTriForce", (sead::PtrArrayImpl*)&sObjTriForceActionSlotNames, "\203\147\203\211\203\103\203\164\203\110\201\133\203\130" /* トライフォース */, NULL);
}

void initObjWirtBeamStatics()
{
    sObjWirtBeamTimeouts.mInfiniteLow = -1;
    sObjWirtBeamTimeouts.mInfiniteHigh = -1;
    sObjWirtBeamTimeouts.mZeroLow = 0;
    sObjWirtBeamTimeouts.mZeroHigh = 0;
    sObjWirtBeamActionSlotNames.mPtrNum = 0;
    sObjWirtBeamActionSlotNames.mPtrNumMax = 5;
    sObjWirtBeamActionSlotNames.mPtrs = (void**)data_00795B78;
    new ((void*)&sObjWirtBeamProfile) ActorProfile((s32)&createObjWirtBeam, cActorId_ObjWirtBeam, "ObjWirtBeam", (sead::PtrArrayImpl*)&sObjWirtBeamActionSlotNames, "\203\217\201\133\203\147\202\314\203\162\201\133\203\200" /* ワートのビーム */, NULL);
}

void initObjZoraFireStatics()
{
    sObjZoraFireTimeouts.mInfiniteLow = -1;
    sObjZoraFireTimeouts.mInfiniteHigh = -1;
    sObjZoraFireTimeouts.mZeroLow = 0;
    sObjZoraFireTimeouts.mZeroHigh = 0;
    sObjZoraFireActionSlotNames.mPtrNum = 0;
    sObjZoraFireActionSlotNames.mPtrNumMax = 5;
    sObjZoraFireActionSlotNames.mPtrs = (void**)data_00795DE0;
    new ((void*)&sObjZoraFireProfile) ActorProfile((s32)&createObjZoraFire, cActorId_ObjZoraFire, "ObjZoraFire", (sead::PtrArrayImpl*)&sObjZoraFireActionSlotNames, "\203\135\201\133\203\211\202\314\211\316" /* ゾーラの火 */, NULL);
}

void initTimeouts_005AE828()
{
    sTimeouts_00712180.mInfiniteLow = -1;
    sTimeouts_00712180.mInfiniteHigh = -1;
    sTimeouts_00712180.mZeroLow = 0;
    sTimeouts_00712180.mZeroHigh = 0;
}

void initPadMgrStatics()
{
    sPadMgrTimeouts.mInfiniteLow = -1;
    sPadMgrTimeouts.mInfiniteHigh = -1;
    sPadMgrTimeouts.mZeroLow = 0;
    sPadMgrTimeouts.mZeroHigh = 0;
}

void initTimeouts_005AE880()
{
    sTimeouts_00713180.mInfiniteLow = -1;
    sTimeouts_00713180.mInfiniteHigh = -1;
    sTimeouts_00713180.mZeroLow = 0;
    sTimeouts_00713180.mZeroHigh = 0;
}

void initTimeouts_005AE8AC()
{
    sTimeouts_00713360.mInfiniteLow = -1;
    sTimeouts_00713360.mInfiniteHigh = -1;
    sTimeouts_00713360.mZeroLow = 0;
    sTimeouts_00713360.mZeroHigh = 0;
}

void initTimeouts_005AE8D8()
{
    sTimeouts_00714198.mInfiniteLow = -1;
    sTimeouts_00714198.mInfiniteHigh = -1;
    sTimeouts_00714198.mZeroLow = 0;
    sTimeouts_00714198.mZeroHigh = 0;
}

void initTimeouts_005AE904()
{
    sTimeouts_007147E0.mInfiniteLow = -1;
    sTimeouts_007147E0.mInfiniteHigh = -1;
    sTimeouts_007147E0.mZeroLow = 0;
    sTimeouts_007147E0.mZeroHigh = 0;
}

void initTimeouts_005AE930()
{
    sTimeouts_00714800.mInfiniteLow = -1;
    sTimeouts_00714800.mInfiniteHigh = -1;
    sTimeouts_00714800.mZeroLow = 0;
    sTimeouts_00714800.mZeroHigh = 0;
}

void initTimeouts_005AE95C()
{
    sTimeouts_00714878.mInfiniteLow = -1;
    sTimeouts_00714878.mInfiniteHigh = -1;
    sTimeouts_00714878.mZeroLow = 0;
    sTimeouts_00714878.mZeroHigh = 0;
}

void initCecDaemonLock()
{
    sCecDaemonLock.mLock = 0;
    sCecDaemonLock.initialize();
    __aeabi_atexit();
}

void func_005AE9C0()
{
    data_007158B8 = 0x8202;
    data_007158BC = 0x40030;
    data_007158C0 = 0x8F02;
    data_007158C4 = 0x40030;
    data_007158C8 = 0x9802;
    data_007158CC = 0x40030;
    data_007158D0 = 0xA102;
    data_007158D4 = 0x40030;
    data_007158D8 = 0xA902;
    data_007158DC = 0x40030;
    data_007158E0 = 0xB102;
    data_007158E4 = 0x40030;
}

void initCfgInitSession()
{
    sCfgInitSession = 0;
}

void initCfgSession()
{
    sCfgSession = 0;
}

void initTimeouts_005AEA44()
{
    sTimeouts_00716290.mInfiniteLow = -1;
    sTimeouts_00716290.mInfiniteHigh = -1;
    sTimeouts_00716290.mZeroLow = 0;
    sTimeouts_00716290.mZeroHigh = 0;
}

void initTimeouts_005AEA70()
{
    sTimeouts_00714AA0.mInfiniteLow = -1;
    sTimeouts_00714AA0.mInfiniteHigh = -1;
    sTimeouts_00714AA0.mZeroLow = 0;
    sTimeouts_00714AA0.mZeroHigh = 0;
}

void func_005AEA9C()
{
    __aeabi_vec_ctor_nocookie_nodtor((void*)data_007A8838, (void*)&func_003C9E74, 16, 8);
}

void initTimeouts_005AEAB8()
{
    sTimeouts_00714BA0.mInfiniteLow = -1;
    sTimeouts_00714BA0.mInfiniteHigh = -1;
    sTimeouts_00714BA0.mZeroLow = 0;
    sTimeouts_00714BA0.mZeroHigh = 0;
}

void func_005AEAE4()
{
    sRootTypeInfo_007257A8 = 0;
}

void initCrc8Table_005AEAF8()
{
    data_007A8FBC = 0;
    data_007A8FC0 = 0;
    data_007A8FC4 = 0;
    data_007A8FC8 = 0;
    data_007A8FCC = 0;
    data_007A8FD0 = 0;
    data_007A8FD4 = 0;
    data_007A901C = 0xA5;
    sCrc8Table_007A9020.initialize();
}

void initPictureTypeInfo()
{
    sPictureTypeInfo = (s32)&sPaneTypeInfo;
}

void initTextBoxTypeInfo()
{
    sTextBoxTypeInfo = (s32)&sPaneTypeInfo;
}

void initTimeouts_005AEB84()
{
    sTimeouts_00715348.mInfiniteLow = -1;
    sTimeouts_00715348.mInfiniteHigh = -1;
    sTimeouts_00715348.mZeroLow = 0;
    sTimeouts_00715348.mZeroHigh = 0;
}

void initTimeouts_005AEBB0()
{
    sTimeouts_007151F0.mInfiniteLow = -1;
    sTimeouts_007151F0.mInfiniteHigh = -1;
    sTimeouts_007151F0.mZeroLow = 0;
    sTimeouts_007151F0.mZeroHigh = 0;
}

void initHeapMgrStatics()
{
    sHeapMgrTimeouts.mInfiniteLow = -1;
    sHeapMgrTimeouts.mInfiniteHigh = -1;
    sHeapMgrTimeouts.mZeroLow = 0;
    sHeapMgrTimeouts.mZeroHigh = 0;
    (s32&)sHeapMgrInstance = (s32)data_006F75FC;
    sHeapMgrInstance.mAllocFailedCallback = NULL;
    new ((void*)&sDefaultArena) sead::Arena();
    sRootHeapNum = 0;
    sRootHeapMax = 0;
    sHeapMgrRootHeaps = NULL;
    ((sead::PtrArrayImpl*)&sRootHeapNum)->setBuffer(4, (void*)sRootHeapBuffer);
    sIndependentHeapNum = 0;
    data_0079E084 = 0;
    sIndependentHeaps = NULL;
    ((sead::PtrArrayImpl*)&sIndependentHeapNum)->setBuffer(4, (void*)sIndependentHeapBuffer);
    new ((void*)&sHeapTreeLock) sead::CriticalSection();
    __aeabi_atexit();
}

void initTimeouts_005AECAC()
{
    sTimeouts_00715078.mInfiniteLow = -1;
    sTimeouts_00715078.mInfiniteHigh = -1;
    sTimeouts_00715078.mZeroLow = 0;
    sTimeouts_00715078.mZeroHigh = 0;
}

void initTimeouts_005AECD8()
{
    sTimeouts_00714CF8.mInfiniteLow = -1;
    sTimeouts_00714CF8.mInfiniteHigh = -1;
    sTimeouts_00714CF8.mZeroLow = 0;
    sTimeouts_00714CF8.mZeroHigh = 0;
}

void func_005AED04()
{
    data_007256F8 = 0;
}

void initSrvSession()
{
    sSrvSession = 0;
}

void initHeapList()
{
    sHeaps.mNode.mNext = &sHeaps.mNode;
    sHeaps.mCount = 0;
    sHeaps.mNode.mPrev = &sHeaps.mNode;
}

void initTimeouts_005AED4C()
{
    sTimeouts_00706E58.mInfiniteLow = -1;
    sTimeouts_00706E58.mInfiniteHigh = -1;
    sTimeouts_00706E58.mZeroLow = 0;
    sTimeouts_00706E58.mZeroHigh = 0;
}

void initAreaWarpHoleStatics()
{
    sAreaWarpHoleTimeouts.mInfiniteLow = -1;
    sAreaWarpHoleTimeouts.mInfiniteHigh = -1;
    sAreaWarpHoleTimeouts.mZeroLow = 0;
    sAreaWarpHoleTimeouts.mZeroHigh = 0;
    sAreaWarpHoleActionSlotNames.mPtrNum = 0;
    sAreaWarpHoleActionSlotNames.mPtrNumMax = 5;
    sAreaWarpHoleActionSlotNames.mPtrs = (void**)data_007301CC;
    new ((void*)&sAreaWarpHoleProfile) ActorProfile((s32)&createAreaWarpHole, cActorId_AreaWarpHole, "AreaWarpHole", (sead::PtrArrayImpl*)&sAreaWarpHoleActionSlotNames, "\203\217\201\133\203\166\203\172\201\133\203\213" /* ワープホール */, NULL);
}

void initAreaWarpTileStatics()
{
    sAreaWarpTileTimeouts.mInfiniteLow = -1;
    sAreaWarpTileTimeouts.mInfiniteHigh = -1;
    sAreaWarpTileTimeouts.mZeroLow = 0;
    sAreaWarpTileTimeouts.mZeroHigh = 0;
    sAreaWarpTileActionSlotNames.mPtrNum = 0;
    sAreaWarpTileActionSlotNames.mPtrNumMax = 5;
    sAreaWarpTileActionSlotNames.mPtrs = (void**)data_00730434;
    new ((void*)&sAreaWarpTileProfile) ActorProfile((s32)&createAreaWarpTile, cActorId_AreaWarpTile, "AreaWarpTile", (sead::PtrArrayImpl*)&sAreaWarpTileActionSlotNames, "\203\217\201\133\203\166\217\260" /* ワープ床 */, NULL);
}

void initTimeouts_005AEF24()
{
    sTimeouts_00709C40.mInfiniteLow = -1;
    sTimeouts_00709C40.mInfiniteHigh = -1;
    sTimeouts_00709C40.mZeroLow = 0;
    sTimeouts_00709C40.mZeroHigh = 0;
}

void initReactionGroupStatics()
{
    sReactionGroupTimeouts.mInfiniteLow = -1;
    sReactionGroupTimeouts.mInfiniteHigh = -1;
    sReactionGroupTimeouts.mZeroLow = 0;
    sReactionGroupTimeouts.mZeroHigh = 0;
}

void initTimeouts_005AEF7C()
{
    sTimeouts_00709CA8.mInfiniteLow = -1;
    sTimeouts_00709CA8.mInfiniteHigh = -1;
    sTimeouts_00709CA8.mZeroLow = 0;
    sTimeouts_00709CA8.mZeroHigh = 0;
}

void initCollisionShapePolygonStatics()
{
    f32 x;
    sCollisionShapePolygonTimeouts.mInfiniteLow = -1;
    sCollisionShapePolygonTimeouts.mInfiniteHigh = -1;
    sCollisionShapePolygonTimeouts.mZeroLow = 0;
    sCollisionShapePolygonTimeouts.mZeroHigh = 0;
    __aeabi_vec_ctor_nocookie_nodtor((void*)sPlaneTriangles, (void*)&func_004355D4, 0x68, 2);
    __aeabi_vec_ctor_nocookie_nodtor((void*)sBoxTriangles, (void*)&func_004355D4, 0x68, 0xC);
    sBoxCorners[0].x = -0.5f;
    sBoxCorners[0].y = -0.5f;
    sBoxCorners[0].z = -0.5f;
    sBoxCorners[1].x = -0.5f;
    sBoxCorners[1].y = 0.5f;
    sBoxCorners[1].z = -0.5f;
    sBoxCorners[2].x = -0.5f;
    sBoxCorners[2].y = 0.5f;
    sBoxCorners[2].z = 0.5f;
    sBoxCorners[3].x = -0.5f;
    sBoxCorners[3].y = -0.5f;
    sBoxCorners[3].z = 0.5f;
    sBoxCorners[4].x = 0.5f;
    sBoxCorners[4].y = -0.5f;
    sBoxCorners[4].z = 0.5f;
    sBoxCorners[5].x = 0.5f;
    sBoxCorners[5].y = 0.5f;
    sBoxCorners[5].z = 0.5f;
    sBoxCorners[6].x = 0.5f;
    sBoxCorners[6].y = 0.5f;
    sBoxCorners[6].z = -0.5f;
    sBoxCorners[7].x = 0.5f;
    sBoxCorners[7].y = -0.5f;
    sBoxCorners[7].z = -0.5f;
    sBoxNormals[0].x = -1.0f;
    sBoxNormals[0].y = 0.0f;
    sBoxNormals[0].z = 0.0f;
    sBoxNormals[1].x = -1.0f;
    sBoxNormals[1].y = 0.0f;
    sBoxNormals[1].z = 0.0f;
    sBoxNormals[2].x = 0.0f;
    sBoxNormals[2].y = 0.0f;
    sBoxNormals[2].z = 1.0f;
    sBoxNormals[3].x = 0.0f;
    sBoxNormals[3].y = 0.0f;
    sBoxNormals[3].z = 1.0f;
    sBoxNormals[4].x = 1.0f;
    sBoxNormals[4].y = 0.0f;
    sBoxNormals[4].z = 0.0f;
    sBoxNormals[5].x = 1.0f;
    sBoxNormals[5].y = 0.0f;
    sBoxNormals[5].z = 0.0f;
    sBoxNormals[6].x = 0.0f;
    sBoxNormals[6].y = 0.0f;
    sBoxNormals[6].z = -1.0f;
    sBoxNormals[7].x = 0.0f;
    sBoxNormals[7].y = 0.0f;
    sBoxNormals[7].z = -1.0f;
    sBoxNormals[8].x = 0.0f;
    sBoxNormals[8].y = -1.0f;
    sBoxNormals[8].z = 0.0f;
    sBoxNormals[9].x = 0.0f;
    sBoxNormals[9].y = -1.0f;
    sBoxNormals[9].z = 0.0f;
    sBoxNormals[10].x = 0.0f;
    sBoxNormals[10].y = 1.0f;
    sBoxNormals[10].z = 0.0f;
    sBoxNormals[11].x = 0.0f;
    sBoxNormals[11].y = 1.0f;
    sBoxNormals[11].z = 0.0f;
    __aeabi_vec_ctor_nocookie_nodtor((void*)sShapeTriangles, (void*)&func_00689E08, 8, 0xD);
}

void initTimeouts_005AF154()
{
    sTimeouts_00709E40.mInfiniteLow = -1;
    sTimeouts_00709E40.mInfiniteHigh = -1;
    sTimeouts_00709E40.mZeroLow = 0;
    sTimeouts_00709E40.mZeroHigh = 0;
}

void initCrossIconsStatics()
{
    sCrossIconsTimeouts.mInfiniteLow = -1;
    sCrossIconsTimeouts.mInfiniteHigh = -1;
    sCrossIconsTimeouts.mZeroLow = 0;
    sCrossIconsTimeouts.mZeroHigh = 0;
    new ((void*)&sCrossIconFolder) sead::SafeString("World/Cross");
    new ((void*)&sCrossBoxIconFileName) sead::SafeString("BoxIcon48.ctpk");
    new ((void*)&sCrossMessageIconFileName) sead::SafeString("MessageIcon40.ctpk");
    __aeabi_atexit();
}

void initTimeouts_005AF24C()
{
    sTimeouts_0070A1E0.mInfiniteLow = -1;
    sTimeouts_0070A1E0.mInfiniteHigh = -1;
    sTimeouts_0070A1E0.mZeroLow = 0;
    sTimeouts_0070A1E0.mZeroHigh = 0;
}

void initEnemyCreepeeStatics()
{
    s32 shapes[4];
    sEnemyCreepeeTimeouts.mInfiniteLow = -1;
    sEnemyCreepeeTimeouts.mInfiniteHigh = -1;
    sEnemyCreepeeTimeouts.mZeroLow = 0;
    sEnemyCreepeeTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyCreepeeAnimNames) sead::SafeString("fly");
    new ((void*)data_00739534) sead::SafeString("attack");
    new ((void*)data_0073953C) sead::SafeString("attack_ed");
    new ((void*)data_00739544) sead::SafeString("damage");
    new ((void*)data_0073954C) sead::SafeString("piyopiyo");
    field<u8>(shapes, 0x0) = 0;
    field<u8>(shapes, 0x1) = 0;
    field<u8>(shapes, 0x2) = 0;
    field<u8>(shapes, 0x3) = -1;
    field<u8>(shapes, 0x4) = -1;
    new ((void*)&sEnemyCreepeeParam) EnemyParam("Creepee", 0, 1, 0, (EnemyShapeIndices*)shapes, 0xB);
    field<u8>(shapes, 0x8) = 0;
    field<u8>(shapes, 0x9) = 0;
    field<u8>(shapes, 0xA) = 0;
    field<u8>(shapes, 0xB) = -1;
    field<u8>(shapes, 0xC) = -1;
    new ((void*)&sEnemyIceCreepeeParam) EnemyParam("Creepee", 0, 1, 0, (EnemyShapeIndices*)((s32)shapes + 8), 0xB);
    sEnemyCreepeeActionSlotNames.mPtrNumMax = 5;
    sEnemyCreepeeActionSlotNames.mPtrs = (void**)data_00739068;
    sEnemyCreepeeActionSlotNames.mPtrNum = 0;
    f32* creepeeBaseScale = sEnemyCreepeeBaseScale;
    if (!creepeeBaseScale) creepeeBaseScale = &sEnemyCreepeeDefaultBaseScale;
    new ((void*)&sEnemyCreepeeProfile) ActorProfile((s32)&createEnemyCreepee, cActorId_EnemyCreepee, "EnemyCreepee", (sead::PtrArrayImpl*)&sEnemyCreepeeActionSlotNames, "\203\116\203\212\201\133\203\163\201\133" /* クリーピー */, creepeeBaseScale);
    sEnemyIceCreepeeActionSlotNames.mPtrNumMax = 5;
    sEnemyIceCreepeeActionSlotNames.mPtrs = (void**)data_007392D0;
    sEnemyIceCreepeeActionSlotNames.mPtrNum = 0;
    f32* iceCreepeeBaseScale = sEnemyIceCreepeeBaseScale;
    if (!iceCreepeeBaseScale) iceCreepeeBaseScale = &sEnemyIceCreepeeDefaultBaseScale;
    new ((void*)&sEnemyIceCreepeeProfile) ActorProfile((s32)&createEnemyCreepee, cActorId_EnemyIceCreepee, "EnemyIceCreepee", (sead::PtrArrayImpl*)&sEnemyIceCreepeeActionSlotNames, "\225\130\203\116\203\212\201\133\203\163\201\133" /* 氷クリーピー */, iceCreepeeBaseScale);
}

void initEnemyDegTailStatics()
{
    EnemyShapeIndices shapes;
    sEnemyDegTailTimeouts.mInfiniteLow = -1;
    sEnemyDegTailTimeouts.mInfiniteHigh = -1;
    sEnemyDegTailTimeouts.mZeroLow = 0;
    sEnemyDegTailTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyDegTailModelNames) sead::SafeString("DeguTail1");
    new ((void*)data_0073A314) sead::SafeString("DeguTail2");
    new ((void*)data_0073A31C) sead::SafeString("DeguTail3");
    new ((void*)sEnemyDegTailBody1AnimNames) sead::SafeString("wait01");
    new ((void*)data_0073A32C) sead::SafeString("wait11");
    new ((void*)data_0073A334) sead::SafeString("op01");
    new ((void*)data_0073A33C) sead::SafeString("damage_hit01");
    new ((void*)data_0073A344) sead::SafeString("damage01");
    new ((void*)data_0073A34C) sead::SafeString("piyo01");
    new ((void*)data_0073A354) sead::SafeString("end01");
    new ((void*)sEnemyDegTailBody2AnimNames) sead::SafeString("wait02");
    new ((void*)data_0073A364) sead::SafeString("wait12");
    new ((void*)data_0073A36C) sead::SafeString("op02");
    new ((void*)data_0073A374) sead::SafeString("damage_hit02");
    new ((void*)data_0073A37C) sead::SafeString("damage02");
    new ((void*)data_0073A384) sead::SafeString("piyo02");
    new ((void*)data_0073A38C) sead::SafeString("end02");
    new ((void*)sEnemyDegTailBody3AnimNames) sead::SafeString("wait03");
    new ((void*)data_0073A39C) sead::SafeString("wait13");
    new ((void*)data_0073A3A4) sead::SafeString("op03");
    new ((void*)data_0073A3AC) sead::SafeString("damage_hit03");
    new ((void*)data_0073A3B4) sead::SafeString("damage03");
    new ((void*)data_0073A3BC) sead::SafeString("piyo03");
    new ((void*)data_0073A3C4) sead::SafeString("end03");
    new ((void*)sEnemyDegTailBody1MaterialAnimNames) sead::SafeString("damage_color01");
    new ((void*)data_0073A3D4) sead::SafeString("end01");
    new ((void*)sEnemyDegTailBody2MaterialAnimNames) sead::SafeString("damage_color02");
    new ((void*)data_0073A3E4) sead::SafeString("end02");
    new ((void*)sEnemyDegTailBody3MaterialAnimNames) sead::SafeString("damage_color03");
    new ((void*)data_0073A3F4) sead::SafeString("end03");
    sEnemyDegTailRollEndAngle = degToAngle(5.0f);
    sEnemyDegTailEventOffset.x = 0.0f;
    sEnemyDegTailEventOffset.y = 0.0f;
    sEnemyDegTailEventOffset.z = 0.0f;
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyDegTailParam) EnemyParam(sEnemyDegTailModelNames[0], 4, 1, 0, &shapes, 0xB);
    sEnemyDegTailActionSlotNames.mPtrs = (void**)data_00739E48;
    sEnemyDegTailActionSlotNames.mPtrNumMax = 5;
    sEnemyDegTailActionSlotNames.mPtrNum = 0;
    f32* degTailBaseScale = sEnemyDegTailBaseScale;
    if (!degTailBaseScale) degTailBaseScale = &sEnemyDegTailDefaultBaseScale;
    new ((void*)&sEnemyDegTailProfile) ActorProfile((s32)&createEnemyDegTail, cActorId_EnemyDegTail, "EnemyDegTail", (sead::PtrArrayImpl*)&sEnemyDegTailActionSlotNames, "\203\146\203\117\203\145\201\133\203\213" /* デグテール */, degTailBaseScale);
    sEnemyDegTail2ActionSlotNames.mPtrs = (void**)data_0073A0B0;
    sEnemyDegTail2ActionSlotNames.mPtrNumMax = 5;
    sEnemyDegTail2ActionSlotNames.mPtrNum = 0;
    f32* degTail2BaseScale = sEnemyDegTail2BaseScale;
    if (!degTail2BaseScale) degTail2BaseScale = &sEnemyDegTail2DefaultBaseScale;
    new ((void*)&sEnemyDegTail2Profile) ActorProfile((s32)&createEnemyDegTail, cActorId_EnemyDegTail2, "EnemyDegTail2", (sead::PtrArrayImpl*)&sEnemyDegTail2ActionSlotNames, "\203\146\203\117\203\145\201\133\203\213\202\121" /* デグテール２ */, degTail2BaseScale);
}

void initEnemyEyegoreStatics()
{
    EnemyShapeIndices shapes;
    sEnemyEyegoreTimeouts.mInfiniteLow = -1;
    sEnemyEyegoreTimeouts.mInfiniteHigh = -1;
    sEnemyEyegoreTimeouts.mZeroLow = 0;
    sEnemyEyegoreTimeouts.mZeroHigh = 0;
    sEnemyEyegoreActionSlotNames.mPtrNumMax = 5;
    sEnemyEyegoreActionSlotNames.mPtrs = (void**)data_0073AC8C;
    sEnemyEyegoreActionSlotNames.mPtrNum = 0;
    f32* eyegoreBaseScale = sEnemyEyegoreBaseScale;
    if (!eyegoreBaseScale) eyegoreBaseScale = &sEnemyEyegoreDefaultBaseScale;
    new ((void*)&sEnemyEyegoreProfile) ActorProfile((s32)&createEnemyEyegore, cActorId_EnemyEyegore, "EnemyEyegore", (sead::PtrArrayImpl*)&sEnemyEyegoreActionSlotNames, "\227\316\203\101\203\103\203\123\201\133\203\213" /* 緑アイゴール */, eyegoreBaseScale);
    sEnemyBlueEyegoreActionSlotNames.mPtrNumMax = 5;
    sEnemyBlueEyegoreActionSlotNames.mPtrs = (void**)data_0073AEF4;
    sEnemyBlueEyegoreActionSlotNames.mPtrNum = 0;
    f32* blueEyegoreBaseScale = sEnemyBlueEyegoreBaseScale;
    if (!blueEyegoreBaseScale) blueEyegoreBaseScale = &sEnemyBlueEyegoreDefaultBaseScale;
    new ((void*)&sEnemyBlueEyegoreProfile) ActorProfile((s32)&createEnemyEyegore, cActorId_EnemyBlueEyegore, "EnemyBlueEyegore", (sead::PtrArrayImpl*)&sEnemyBlueEyegoreActionSlotNames, "\220\302\203\101\203\103\203\123\201\133\203\213" /* 青アイゴール */, blueEyegoreBaseScale);
    sEnemyRedEyegoreActionSlotNames.mPtrNumMax = 5;
    sEnemyRedEyegoreActionSlotNames.mPtrs = (void**)data_0073B15C;
    sEnemyRedEyegoreActionSlotNames.mPtrNum = 0;
    f32* redEyegoreBaseScale = sEnemyRedEyegoreBaseScale;
    if (!redEyegoreBaseScale) redEyegoreBaseScale = &sEnemyRedEyegoreDefaultBaseScale;
    new ((void*)&sEnemyRedEyegoreProfile) ActorProfile((s32)&createEnemyEyegore, cActorId_EnemyRedEyegore, "EnemyRedEyegore", (sead::PtrArrayImpl*)&sEnemyRedEyegoreActionSlotNames, "\220\324\203\101\203\103\203\123\201\133\203\213" /* 赤アイゴール */, redEyegoreBaseScale);
    new ((void*)sEnemyEyegoreAnimNames) sead::SafeString("wait");
    new ((void*)data_0073B3C0) sead::SafeString("walk");
    new ((void*)data_0073B3C8) sead::SafeString("eye_close");
    new ((void*)data_0073B3D0) sead::SafeString("eye_open");
    new ((void*)data_0073B3D8) sead::SafeString("damage");
    new ((void*)data_0073B3E0) sead::SafeString("dead_st");
    new ((void*)data_0073B3E8) sead::SafeString("dead_ed");
    new ((void*)data_0073B3F0) sead::SafeString("piyopiyo");
    new ((void*)data_0073B3F8) sead::SafeString("jitabata");
    s32 walkTurnStep = degToAngle(5.0f);
    sEnemyEyegoreWalkTurnStep = walkTurnStep;
    sEnemyEyegoreTurnStep = degToAngle(7.0f);
    sEnemyEyegoreExtraOffset.x = 0.0f;
    sEnemyEyegoreExtraOffset.y = 1.2f;
    sEnemyEyegoreExtraOffset.z = -0.8f;
    sEnemyEyegoreSwingAmplitude = degToAngle(-7.0f);
    sEnemyEyegoreSwingMaxStep = degToAngle(4.0f);
    sEnemyEyegoreSwingMinStep = walkTurnStep;
    sEnemyEyegoreSwingStopAmplitude = degToAngle(0.5f);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = 2;
    shapes.mAttack2 = 0xFF;
    new ((void*)&sEnemyEyegoreParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
}

void initEnemyFunguinStatics()
{
    EnemyShapeIndices shapes;
    sEnemyFunguinTimeouts.mInfiniteLow = -1;
    sEnemyFunguinTimeouts.mInfiniteHigh = -1;
    sEnemyFunguinTimeouts.mZeroLow = 0;
    sEnemyFunguinTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyFunguinAnimNames) sead::SafeString("wait");
    new ((void*)data_0073B980) sead::SafeString("dead_st");
    new ((void*)data_0073B988) sead::SafeString("dead_ed");
    new ((void*)data_0073B990) sead::SafeString("damage");
    new ((void*)data_0073B998) sead::SafeString("damage_big");
    new ((void*)data_0073B9A0) sead::SafeString("run");
    new ((void*)data_0073B9A8) sead::SafeString("up");
    new ((void*)data_0073B9B0) sead::SafeString("walk");
    new ((void*)data_0073B9B8) sead::SafeString("slip_st");
    new ((void*)data_0073B9C0) sead::SafeString("slip_md");
    new ((void*)data_0073B9C8) sead::SafeString("slip_ed");
    new ((void*)data_0073B9D0) sead::SafeString("appear");
    new ((void*)data_0073B9D8) sead::SafeString("jitabata");
    new ((void*)data_0073B9E0) sead::SafeString("piyopiyo");
    sEnemyFunguinSlideTurnMax = degToAngle(135.0f);
    sEnemyFunguinSlideTurnStep = degToAngle(4.0f);
    sEnemyFunguinExtraOffset.x = 0.0f;
    sEnemyFunguinExtraOffset.y = 0.8f;
    sEnemyFunguinExtraOffset.z = -0.6f;
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyFunguinParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
    sEnemyFunguinActionSlotNames.mPtrNumMax = 5;
    sEnemyFunguinActionSlotNames.mPtrs = (void**)data_0073B71C;
    sEnemyFunguinActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyFunguinBaseScale;
    if (!baseScale) baseScale = &sEnemyFunguinDefaultBaseScale;
    new ((void*)&sEnemyFunguinProfile) ActorProfile((s32)&createEnemyFunguin, cActorId_EnemyFunguin, "EnemyFunguin", (sead::PtrArrayImpl*)&sEnemyFunguinActionSlotNames, "\203\164\203\100\203\223\203\115\203\223" /* ファンギン */, baseScale);
}

void initEnemyHipLoopStatics()
{
    EnemyShapeIndices shapes;
    sEnemyHipLoopTimeouts.mInfiniteLow = -1;
    sEnemyHipLoopTimeouts.mInfiniteHigh = -1;
    sEnemyHipLoopTimeouts.mZeroLow = 0;
    sEnemyHipLoopTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyHipLoopAnimNames) sead::SafeString("wait");
    new ((void*)data_0073E134) sead::SafeString("walk");
    new ((void*)data_0073E13C) sead::SafeString("run");
    new ((void*)data_0073E144) sead::SafeString("shock");
    new ((void*)data_0073E14C) sead::SafeString("guard");
    new ((void*)data_0073E154) sead::SafeString("crash");
    new ((void*)data_0073E15C) sead::SafeString("damage");
    new ((void*)data_0073E164) sead::SafeString("dead_st");
    new ((void*)data_0073E16C) sead::SafeString("dead_ed");
    new ((void*)data_0073E174) sead::SafeString("piyopiyo");
    new ((void*)data_0073E17C) sead::SafeString("jitabata");
    new ((void*)data_0073E184) sead::SafeString("approach");
    sEnemyHipLoopSearchTurnMin = degToAngle(1.0f);
    sEnemyHipLoopSearchTurnMax = degToAngle(8.0f);
    s32 wallAngle = degToAngle(40.0f);
    sEnemyHipLoopWallAngle = wallAngle;
    sEnemyHipLoopSightAngle = wallAngle;
    sEnemyHipLoopMoveTurnMin = degToAngle(0.5f);
    sEnemyHipLoopMoveTurnMax = degToAngle(4.0f);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyHipLoopParam) EnemyParam("HipLoop", 0, 1, 0, &shapes, 0xB);
    sEnemyHipLoopActionSlotNames.mPtrNumMax = 5;
    sEnemyHipLoopActionSlotNames.mPtrs = (void**)data_0073DED0;
    sEnemyHipLoopActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyHipLoopBaseScale;
    if (!baseScale) baseScale = &sEnemyHipLoopDefaultBaseScale;
    new ((void*)&sEnemyHipLoopProfile) ActorProfile((s32)&createEnemyHipLoop, cActorId_EnemyHipLoop, "EnemyHipLoop", (sead::PtrArrayImpl*)&sEnemyHipLoopActionSlotNames, "\203\161\203\142\203\166\203\213\201\133\203\166" /* ヒップループ */, baseScale);
}

void initEnemyKodongoStatics()
{
    EnemyShapeIndices shapes;
    sEnemyKodongoTimeouts.mInfiniteLow = -1;
    sEnemyKodongoTimeouts.mInfiniteHigh = -1;
    sEnemyKodongoTimeouts.mZeroLow = 0;
    sEnemyKodongoTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyKodongoAnimNames) sead::SafeString("wait");
    new ((void*)data_00740B94) sead::SafeString("walk");
    new ((void*)data_00740B9C) sead::SafeString("turn_st");
    new ((void*)data_00740BA4) sead::SafeString("turn_ed");
    new ((void*)data_00740BAC) sead::SafeString("fire_st");
    new ((void*)data_00740BB4) sead::SafeString("fire_md");
    new ((void*)data_00740BBC) sead::SafeString("fire_ed");
    new ((void*)data_00740BC4) sead::SafeString("damage");
    new ((void*)data_00740BCC) sead::SafeString("wait");
    new ((void*)data_00740BD4) sead::SafeString("dead_st");
    new ((void*)data_00740BDC) sead::SafeString("dead_ed");
    new ((void*)data_00740BE4) sead::SafeString("piyopiyo");
    new ((void*)data_00740BEC) sead::SafeString("jitabata");
    s32 pitchMax = degToAngle(60.0f);
    sEnemyKodongoPitchMax = pitchMax;
    sEnemyKodongoSightAngle = pitchMax;
    data_0070AC0C = degToAngle(1.0f);
    sEnemyKodongoFireWidth = 0.8f;
    sEnemyKodongoFireHeight = 0.8f;
    sEnemyKodongoFireLength = 5.2f;
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyKodongoParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
    sEnemyKodongoActionSlotNames.mPtrNumMax = 5;
    sEnemyKodongoActionSlotNames.mPtrs = (void**)data_00740930;
    sEnemyKodongoActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyKodongoBaseScale;
    if (!baseScale) baseScale = &sEnemyKodongoDefaultBaseScale;
    new ((void*)&sEnemyKodongoProfile) ActorProfile((s32)&createEnemyKodongo, cActorId_EnemyKodongo, "EnemyKodongo", (sead::PtrArrayImpl*)&sEnemyKodongoActionSlotNames, "\203\122\203\150\203\223\203\123" /* コドンゴ */, baseScale);
}

void initEnemyKuChaseStatics()
{
    EnemyShapeIndices shapes;
    sEnemyKuChaseTimeouts.mInfiniteLow = -1;
    sEnemyKuChaseTimeouts.mInfiniteHigh = -1;
    sEnemyKuChaseTimeouts.mZeroLow = 0;
    sEnemyKuChaseTimeouts.mZeroHigh = 0;
    sEnemyKuChaseActionSlotNames.mPtrNumMax = 5;
    sEnemyKuChaseActionSlotNames.mPtrs = (void**)data_00740C54;
    sEnemyKuChaseActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyKuChaseBaseScale;
    if (!baseScale) baseScale = &sEnemyKuChaseDefaultBaseScale;
    new ((void*)&sEnemyKuChaseProfile) ActorProfile((s32)&createEnemyKuChase, cActorId_EnemyKuChase, "EnemyKuChase", (sead::PtrArrayImpl*)&sEnemyKuChaseActionSlotNames, "\203\116\201\133\203\140\203\106\203\103\203\130" /* クーチェイス */, baseScale);
    new ((void*)sEnemyKuChaseAnimNames) sead::SafeString("wait");
    new ((void*)data_00740EB8) sead::SafeString("run");
    new ((void*)data_00740EC0) sead::SafeString("field_to_water_st");
    new ((void*)data_00740EC8) sead::SafeString("field_to_water_ed");
    new ((void*)data_00740ED0) sead::SafeString("water_to_field_st");
    new ((void*)data_00740ED8) sead::SafeString("water_to_field_ed");
    new ((void*)data_00740EE0) sead::SafeString("damage");
    new ((void*)data_00740EE8) sead::SafeString("jitabata");
    new ((void*)data_00740EF0) sead::SafeString("piyopiyo");
    new ((void*)data_00740EF8) sead::SafeString("dead");
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyKuChaseParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
}

void initEnemyOctorokStatics()
{
    EnemyShapeIndices shapes;
    sEnemyOctorokTimeouts.mInfiniteLow = -1;
    sEnemyOctorokTimeouts.mInfiniteHigh = -1;
    sEnemyOctorokTimeouts.mZeroLow = 0;
    sEnemyOctorokTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyOctorokAnimNames) sead::SafeString("walk");
    new ((void*)data_00743534) sead::SafeString("wait");
    new ((void*)data_0074353C) sead::SafeString("attack_st");
    new ((void*)data_00743544) sead::SafeString("attack_ed");
    new ((void*)data_0074354C) sead::SafeString("damage");
    new ((void*)data_00743554) sead::SafeString("jitabata");
    new ((void*)data_0074355C) sead::SafeString("piyopiyo");
    new ((void*)data_00743564) sead::SafeString("dead_st");
    new ((void*)data_0074356C) sead::SafeString("dead_ed");
    s32 turnSpeed = degToAngle(18.0f);
    sEnemyOctorokTurnSpeed = turnSpeed;
    sEnemyOctorokAttackTurnSpeed = turnSpeed;
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyOctorokParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
    sEnemyOctorokActionSlotNames.mPtrNumMax = 5;
    sEnemyOctorokActionSlotNames.mPtrs = (void**)data_00743068;
    sEnemyOctorokActionSlotNames.mPtrNum = 0;
    f32* octorokBaseScale = sEnemyOctorokBaseScale;
    if (!octorokBaseScale) octorokBaseScale = &sEnemyOctorokDefaultBaseScale;
    new ((void*)&sEnemyOctorokProfile) ActorProfile((s32)&createEnemyOctorok, cActorId_EnemyOctorok, "EnemyOctorok", (sead::PtrArrayImpl*)&sEnemyOctorokActionSlotNames, "\203\111\203\116\203\136\203\215\203\142\203\116" /* オクタロック */, octorokBaseScale);
    sEnemySlarokActionSlotNames.mPtrNumMax = 5;
    sEnemySlarokActionSlotNames.mPtrs = (void**)data_007432D0;
    sEnemySlarokActionSlotNames.mPtrNum = 0;
    f32* slarokBaseScale = sEnemySlarokBaseScale;
    if (!slarokBaseScale) slarokBaseScale = &sEnemySlarokDefaultBaseScale;
    new ((void*)&sEnemySlarokProfile) ActorProfile((s32)&createEnemyOctorok, cActorId_EnemySlarok, "EnemySlarok", (sead::PtrArrayImpl*)&sEnemySlarokActionSlotNames, "\203\130\203\211\203\215\203\142\203\116" /* スラロック */, slarokBaseScale);
}

void initEnemyShooterStatics()
{
    sEnemyShooterTimeouts.mInfiniteLow = -1;
    sEnemyShooterTimeouts.mInfiniteHigh = -1;
    sEnemyShooterTimeouts.mZeroLow = 0;
    sEnemyShooterTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyShooterAnimNames) sead::SafeString("archer_wait00");
    new ((void*)data_00749D54) sead::SafeString("archer_walk00");
    new ((void*)data_00749D5C) sead::SafeString("archer_walk01");
    new ((void*)data_00749D64) sead::SafeString("archer_find00");
    new ((void*)data_00749D6C) sead::SafeString("archer_kamae00");
    new ((void*)data_00749D74) sead::SafeString("archer_damage00");
    new ((void*)data_00749D7C) sead::SafeString("archer_dead_front_st00");
    new ((void*)data_00749D84) sead::SafeString("archer_dead_front_ed00");
    new ((void*)data_00749D8C) sead::SafeString("archer_dead_back_st00");
    new ((void*)data_00749D94) sead::SafeString("archer_dead_back_ed00");
    new ((void*)data_00749D9C) sead::SafeString("archer_fall00");
    new ((void*)data_00749DA4) sead::SafeString("archer_piyopiyo00");
    new ((void*)data_00749DAC) sead::SafeString("archer_shot00");
    new ((void*)data_00749DB4) sead::SafeString("archer_kusa_appear00");
    new ((void*)data_00749DBC) sead::SafeString("archer_wait01");
    new ((void*)sEnemyShooterBowAnimNames) sead::SafeString("bow_kamae00");
    new ((void*)data_00749DCC) sead::SafeString("bow_shot00");
    sEnemyShooterArrowActionSlotNames.mPtrs = (void**)data_007493B8;
    sEnemyShooterArrowActionSlotNames.mPtrNumMax = 5;
    sEnemyShooterArrowActionSlotNames.mPtrNum = 0;
    f32* shooterArrowBaseScale = sEnemyShooterArrowBaseScale;
    if (!shooterArrowBaseScale) shooterArrowBaseScale = &sEnemyShooterArrowDefaultBaseScale;
    new ((void*)&sEnemyShooterArrowProfile) ActorProfile((s32)&createEnemyShooter, cActorId_EnemyShooterArrow, "EnemyShooterArrow", (sead::PtrArrayImpl*)&sEnemyShooterArrowActionSlotNames, "\225\272\216\155(\225\134\201\105\213\174\226\356\201\105\220\302)" /* 兵士(表・弓矢・青) */, shooterArrowBaseScale);
    sEnemyShooterSpearActionSlotNames.mPtrNumMax = 5;
    sEnemyShooterSpearActionSlotNames.mPtrs = (void**)data_00749620;
    sEnemyShooterSpearActionSlotNames.mPtrNum = 0;
    f32* shooterSpearBaseScale = sEnemyShooterSpearBaseScale;
    if (!shooterSpearBaseScale) shooterSpearBaseScale = &sEnemyShooterSpearDefaultBaseScale;
    new ((void*)&sEnemyShooterSpearProfile) ActorProfile((s32)&createEnemyShooter, cActorId_EnemyShooterSpear, "EnemyShooterSpear", (sead::PtrArrayImpl*)&sEnemyShooterSpearActionSlotNames, "\225\272\216\155(\225\134\201\105\223\212\221\204\201\105\220\324)" /* 兵士(表・投槍・赤) */, shooterSpearBaseScale);
    sEnemyMoriblinShooterSpearActionSlotNames.mPtrNumMax = 5;
    sEnemyMoriblinShooterSpearActionSlotNames.mPtrs = (void**)data_00749888;
    sEnemyMoriblinShooterSpearActionSlotNames.mPtrNum = 0;
    f32* moriblinShooterSpearBaseScale = sEnemyMoriblinShooterSpearBaseScale;
    if (!moriblinShooterSpearBaseScale) moriblinShooterSpearBaseScale = &sEnemyMoriblinShooterSpearDefaultBaseScale;
    new ((void*)&sEnemyMoriblinShooterSpearProfile) ActorProfile((s32)&createEnemyShooter, cActorId_EnemyMoriblinShooterSpear, "EnemyMoriblinShooterSpear", (sead::PtrArrayImpl*)&sEnemyMoriblinShooterSpearActionSlotNames, "\203\202\203\212\203\165\203\212\203\223(\223\212\221\204)" /* モリブリン(投槍) */, moriblinShooterSpearBaseScale);
    sEnemyShooterGreatActionSlotNames.mPtrNumMax = 5;
    sEnemyShooterGreatActionSlotNames.mPtrs = (void**)data_00749AF0;
    sEnemyShooterGreatActionSlotNames.mPtrNum = 0;
    f32* shooterGreatBaseScale = sEnemyShooterGreatBaseScale;
    if (!shooterGreatBaseScale) shooterGreatBaseScale = &sEnemyShooterGreatDefaultBaseScale;
    new ((void*)&sEnemyShooterGreatProfile) ActorProfile((s32)&createEnemyShooter, cActorId_EnemyShooterGreat, "EnemyShooterGreat", (sead::PtrArrayImpl*)&sEnemyShooterGreatActionSlotNames, "\203\215\203\105\203\211\203\213\225\272\216\155(\223\212\221\204)" /* ロウラル兵士(投槍) */, shooterGreatBaseScale);
}

void initEnemySoldierStatics()
{
    sEnemySoldierTimeouts.mInfiniteLow = -1;
    sEnemySoldierTimeouts.mInfiniteHigh = -1;
    sEnemySoldierTimeouts.mZeroLow = 0;
    sEnemySoldierTimeouts.mZeroHigh = 0;
    sEnemySoldierSpeeds[0].mWeaponOffset.x = -0.15f;
    sEnemySoldierSpeeds[0].mWeaponOffset.y = 0.4f;
    sEnemySoldierSpeeds[0].mWeaponOffset.z = 1.0f;
    sEnemySoldierSpeeds[1].mWeaponOffset.x = -0.15f;
    sEnemySoldierSpeeds[1].mWeaponOffset.y = 0.4f;
    sEnemySoldierSpeeds[1].mWeaponOffset.z = 1.0f;
    sEnemySoldierSpeeds[2].mWeaponOffset.x = -0.15f;
    sEnemySoldierSpeeds[2].mWeaponOffset.y = 0.4f;
    sEnemySoldierSpeeds[2].mWeaponOffset.z = 1.0f;
    sEnemySoldierSpeeds[3].mWeaponOffset.x = -0.15f;
    sEnemySoldierSpeeds[3].mWeaponOffset.y = 0.4f;
    sEnemySoldierSpeeds[3].mWeaponOffset.z = 1.25f;
    sEnemySoldierSpeeds[4].mWeaponOffset.x = -0.15f;
    sEnemySoldierSpeeds[4].mWeaponOffset.y = 0.4f;
    sEnemySoldierSpeeds[4].mWeaponOffset.z = 1.25f;
    sEnemySoldierSpeeds[5].mWeaponOffset.x = -0.15f;
    sEnemySoldierSpeeds[5].mWeaponOffset.y = 0.4f;
    sEnemySoldierSpeeds[5].mWeaponOffset.z = 1.15f;
    sEnemySoldierSpeeds[6].mWeaponOffset.x = -0.25f;
    sEnemySoldierSpeeds[6].mWeaponOffset.y = 0.4f;
    sEnemySoldierSpeeds[6].mWeaponOffset.z = 1.4f;
    sEnemySoldierSpeeds[7].mWeaponOffset.x = -0.35f;
    sEnemySoldierSpeeds[7].mWeaponOffset.y = 0.4f;
    sEnemySoldierSpeeds[7].mWeaponOffset.z = 1.4f;
    sEnemySoldierSpeeds[8].mWeaponOffset.x = -0.35f;
    sEnemySoldierSpeeds[8].mWeaponOffset.y = 0.4f;
    sEnemySoldierSpeeds[8].mWeaponOffset.z = 1.4f;
    sEnemySoldierSpeeds[9].mWeaponOffset.x = -0.15f;
    sEnemySoldierSpeeds[9].mWeaponOffset.y = 0.4f;
    sEnemySoldierSpeeds[9].mWeaponOffset.z = 1.0f;
    sEnemySoldierShieldOffset.x = 0.0f;
    (f32&)data_0074B5E8 = 0.7f;
    data_0074B5EC = 0.65f;
    sEnemySoldierGreatShieldOffset.x = 0.0f;
    sEnemySoldierGreatShieldOffset.y = 0.8f;
    sEnemySoldierGreatShieldOffset.z = 0.75f;
    sEnemySoldierGreenActionSlotNames.mPtrNumMax = 5;
    sEnemySoldierGreenActionSlotNames.mPtrs = (void**)data_00749DE0;
    sEnemySoldierGreenActionSlotNames.mPtrNum = 0;
    f32* soldierGreenBaseScale = sEnemySoldierGreenBaseScale;
    if (!soldierGreenBaseScale) soldierGreenBaseScale = &sEnemySoldierGreenDefaultBaseScale;
    new ((void*)&sEnemySoldierGreenProfile) ActorProfile((s32)&createEnemySoldier, cActorId_EnemySoldierGreen, "EnemySoldierGreen", (sead::PtrArrayImpl*)&sEnemySoldierGreenActionSlotNames, "\225\272\216\155(\225\134\201\105\214\225\201\105\227\316)" /* 兵士(表・剣・緑) */, soldierGreenBaseScale);
    sEnemySoldierBlueActionSlotNames.mPtrNumMax = 5;
    sEnemySoldierBlueActionSlotNames.mPtrs = (void**)data_0074A048;
    sEnemySoldierBlueActionSlotNames.mPtrNum = 0;
    f32* soldierBlueBaseScale = sEnemySoldierBlueBaseScale;
    if (!soldierBlueBaseScale) soldierBlueBaseScale = &sEnemySoldierBlueDefaultBaseScale;
    new ((void*)&sEnemySoldierBlueProfile) ActorProfile((s32)&createEnemySoldier, cActorId_EnemySoldierBlue, "EnemySoldierBlue", (sead::PtrArrayImpl*)&sEnemySoldierBlueActionSlotNames, "\225\272\216\155(\225\134\201\105\214\225\201\105\220\302)" /* 兵士(表・剣・青) */, soldierBlueBaseScale);
    sEnemySoldierDaggerActionSlotNames.mPtrNumMax = 5;
    sEnemySoldierDaggerActionSlotNames.mPtrs = (void**)data_0074A2B0;
    sEnemySoldierDaggerActionSlotNames.mPtrNum = 0;
    f32* soldierDaggerBaseScale = sEnemySoldierDaggerBaseScale;
    if (!soldierDaggerBaseScale) soldierDaggerBaseScale = &sEnemySoldierDaggerDefaultBaseScale;
    new ((void*)&sEnemySoldierDaggerProfile) ActorProfile((s32)&createEnemySoldier, cActorId_EnemySoldierDagger, "EnemySoldierDagger", (sead::PtrArrayImpl*)&sEnemySoldierDaggerActionSlotNames, "\225\272\216\155(\225\134\201\105\222\132\214\225\201\105\227\316)" /* 兵士(表・短剣・緑) */, soldierDaggerBaseScale);
    sEnemySoldierGreenSpearActionSlotNames.mPtrs = (void**)data_0074A518;
    sEnemySoldierGreenSpearActionSlotNames.mPtrNumMax = 5;
    sEnemySoldierGreenSpearActionSlotNames.mPtrNum = 0;
    f32* soldierGreenSpearBaseScale = sEnemySoldierGreenSpearBaseScale;
    if (!soldierGreenSpearBaseScale) soldierGreenSpearBaseScale = &sEnemySoldierGreenSpearDefaultBaseScale;
    new ((void*)&sEnemySoldierGreenSpearProfile) ActorProfile((s32)&createEnemySoldier, cActorId_EnemySoldierGreenSpear, "EnemySoldierGreenSpear", (sead::PtrArrayImpl*)&sEnemySoldierGreenSpearActionSlotNames, "\225\272\216\155(\225\134\201\105\221\204\201\105\227\316)" /* 兵士(表・槍・緑) */, soldierGreenSpearBaseScale);
    sEnemySoldierRedSpearActionSlotNames.mPtrs = (void**)data_0074A780;
    sEnemySoldierRedSpearActionSlotNames.mPtrNumMax = 5;
    sEnemySoldierRedSpearActionSlotNames.mPtrNum = 0;
    f32* soldierRedSpearBaseScale = sEnemySoldierRedSpearBaseScale;
    if (!soldierRedSpearBaseScale) soldierRedSpearBaseScale = &sEnemySoldierRedSpearDefaultBaseScale;
    new ((void*)&sEnemySoldierRedSpearProfile) ActorProfile((s32)&createEnemySoldier, cActorId_EnemySoldierRedSpear, "EnemySoldierRedSpear", (sead::PtrArrayImpl*)&sEnemySoldierRedSpearActionSlotNames, "\225\272\216\155(\225\134\201\105\221\204\201\105\220\324)" /* 兵士(表・槍・赤) */, soldierRedSpearBaseScale);
    sEnemyMoriblinSwordActionSlotNames.mPtrNumMax = 5;
    sEnemyMoriblinSwordActionSlotNames.mPtrs = (void**)data_0074A9E8;
    sEnemyMoriblinSwordActionSlotNames.mPtrNum = 0;
    f32* moriblinSwordBaseScale = sEnemyMoriblinSwordBaseScale;
    if (!moriblinSwordBaseScale) moriblinSwordBaseScale = &sEnemyMoriblinSwordDefaultBaseScale;
    new ((void*)&sEnemyMoriblinSwordProfile) ActorProfile((s32)&createEnemySoldier, cActorId_EnemyMoriblinSword, "EnemyMoriblinSword", (sead::PtrArrayImpl*)&sEnemyMoriblinSwordActionSlotNames, "\203\202\203\212\203\165\203\212\203\223(\214\225\217\202)" /* モリブリン(剣盾) */, moriblinSwordBaseScale);
    sEnemyMoriblinSpearActionSlotNames.mPtrs = (void**)data_0074AC50;
    sEnemyMoriblinSpearActionSlotNames.mPtrNumMax = 5;
    sEnemyMoriblinSpearActionSlotNames.mPtrNum = 0;
    f32* moriblinSpearBaseScale = sEnemyMoriblinSpearBaseScale;
    if (!moriblinSpearBaseScale) moriblinSpearBaseScale = &sEnemyMoriblinSpearDefaultBaseScale;
    new ((void*)&sEnemyMoriblinSpearProfile) ActorProfile((s32)&createEnemySoldier, cActorId_EnemyMoriblinSpear, "EnemyMoriblinSpear", (sead::PtrArrayImpl*)&sEnemyMoriblinSpearActionSlotNames, "\203\202\203\212\203\165\203\212\203\223(\221\204\217\202)" /* モリブリン(槍盾) */, moriblinSpearBaseScale);
    sEnemyTarosBlueActionSlotNames.mPtrs = (void**)data_0074AEB8;
    sEnemyTarosBlueActionSlotNames.mPtrNumMax = 5;
    sEnemyTarosBlueActionSlotNames.mPtrNum = 0;
    f32* tarosBlueBaseScale = sEnemyTarosBlueBaseScale;
    if (!tarosBlueBaseScale) tarosBlueBaseScale = &sEnemyTarosBlueDefaultBaseScale;
    new ((void*)&sEnemyTarosBlueProfile) ActorProfile((s32)&createEnemySoldier, cActorId_EnemyTarosBlue, "EnemyTarosBlue", (sead::PtrArrayImpl*)&sEnemyTarosBlueActionSlotNames, "\203\136\203\215\203\130(\227\373\217\113\221\204)" /* タロス(練習槍) */, tarosBlueBaseScale);
    sEnemyTarosRedActionSlotNames.mPtrs = (void**)data_0074B120;
    sEnemyTarosRedActionSlotNames.mPtrNumMax = 5;
    sEnemyTarosRedActionSlotNames.mPtrNum = 0;
    f32* tarosRedBaseScale = sEnemyTarosRedBaseScale;
    if (!tarosRedBaseScale) tarosRedBaseScale = &sEnemyTarosRedDefaultBaseScale;
    new ((void*)&sEnemyTarosRedProfile) ActorProfile((s32)&createEnemySoldier, cActorId_EnemyTarosRed, "EnemyTarosRed", (sead::PtrArrayImpl*)&sEnemyTarosRedActionSlotNames, "\203\136\203\215\203\130(\216\117\226\224\221\204)" /* タロス(三又槍) */, tarosRedBaseScale);
    sEnemySoldierGreatActionSlotNames.mPtrNumMax = 5;
    sEnemySoldierGreatActionSlotNames.mPtrs = (void**)data_0074B388;
    sEnemySoldierGreatActionSlotNames.mPtrNum = 0;
    f32* soldierGreatBaseScale = sEnemySoldierGreatBaseScale;
    if (!soldierGreatBaseScale) soldierGreatBaseScale = &sEnemySoldierGreatDefaultBaseScale;
    new ((void*)&sEnemySoldierGreatProfile) ActorProfile((s32)&createEnemySoldier, cActorId_EnemySoldierGreat, "EnemySoldierGreat", (sead::PtrArrayImpl*)&sEnemySoldierGreatActionSlotNames, "\203\215\203\105\203\211\203\213\225\272\216\155(\214\225)" /* ロウラル兵士(剣) */, soldierGreatBaseScale);
}
