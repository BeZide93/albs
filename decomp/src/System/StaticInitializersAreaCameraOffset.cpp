#include "System/StaticInitializersAreaCameraOffset.hpp"

#include "Actor/ActorFactories3.hpp"
#include "Actor/ActorFactories4.hpp"
#include "Actor/ActorFactories5.hpp"
#include "Actor/ActorFactories6.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyMediumGanonStates1.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonBall.hpp"
#include "Actor/Boss/ObjMediumSummons.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBigIceGimosParts.hpp"
#include "Actor/Enemy/EnemyBigIceGimosStates2.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyHinoxChargeParts.hpp"
#include "Actor/Enemy/EnemyIronSoldierBase.hpp"
#include "Actor/Enemy/EnemyShooter.hpp"
#include "Actor/Enemy/EnemyShooterStateBaseParts.hpp"
#include "Actor/Enemy/EnemySoldier.hpp"
#include "Actor/Enemy/EnemySoldierBase2.hpp"
#include "Actor/Enemy/EnemySoldierBombParts.hpp"
#include "Actor/Enemy/ObjJavelin.hpp"
#include "Actor/Object/MassGrassUnit.hpp"
#include "Actor/Object/ObjFlatLightArrow.hpp"
#include "Collision/SweepQuery.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/ModelTextureInit.hpp"
#include "Library/GxCommands.hpp"
#include "Math/Angle.hpp"
#include "Minigame/MiniGameRSCrowly.hpp"
#include "Minigame/MiniGameRSMgr.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays10.hpp"
#include "System/StaticArrays17.hpp"
#include "System/StaticArrays6.hpp"
#include "System/StaticArrays9.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern f32 sEnemyBigIceGimosDefaultBaseScale;
extern f32 sEnemyHinoxChargeDefaultBaseScale;
extern f32 sEnemyIronSoldierDefaultBaseScale;
extern f32 sEnemyIronSoldierSilverDefaultBaseScale;
extern f32 sEnemyIronSoldierFireDefaultBaseScale;
extern f32 sEnemyMediumGanonDefaultBaseScale;
extern f32 sEnemySoldierBombDefaultBaseScale;
extern f32 sMiniGameRSCrowlyDefaultBaseScale;
extern TimeoutConstants sTimeouts_00708748;
extern TimeoutConstants sAreaCameraOffsetTimeouts;
extern TimeoutConstants sAreaDropTimeouts;
extern TimeoutConstants sTimeouts_007088F0;
extern TimeoutConstants sTimeouts_007089C0;
extern TimeoutConstants sTimeouts_00708A30;
extern TimeoutConstants sCameraParamTimeouts;
extern TimeoutConstants sKclTimeouts;
extern TimeoutConstants sTimeouts_00709E50;
extern TimeoutConstants sTimeouts_00709F20;
extern TimeoutConstants sEffectSystemTimeouts;
extern f32* sEnemyBigIceGimosBaseScale;
extern TimeoutConstants sEnemyBigIceGimosTimeouts;
extern f32* sEnemyHinoxChargeBaseScale;
extern TimeoutConstants sEnemyHinoxChargeTimeouts;
extern f32* sEnemyIronSoldierBaseScale;
extern f32* sEnemyIronSoldierSilverBaseScale;
extern f32* sEnemyIronSoldierFireBaseScale;
extern TimeoutConstants sEnemyIronSoldierTimeouts;
extern f32* sEnemyMediumGanonBaseScale;
extern s32 data_0070AD78;
extern TimeoutConstants sEnemyMediumGanonTimeouts;
extern TimeoutConstants sEnemySoldierShapeTimeouts;
extern f32* sEnemySoldierBombBaseScale;
extern TimeoutConstants sEnemySoldierBombTimeouts;
extern TimeoutConstants sTimeouts_0070B698;
extern TimeoutConstants sTimeouts_0070B6A8;
extern TimeoutConstants sTimeouts_0070B6B8;
extern TimeoutConstants sTimeouts_0070B740;
extern TimeoutConstants sTimeouts_0070B918;
extern TimeoutConstants sModelTextureTimeouts;
extern f32* sMiniGameRSCrowlyBaseScale;
extern TimeoutConstants sMiniGameRSCrowlyTimeouts;
extern ActionSlotNames sAreaCameraOffsetActionSlotNames;
extern u8 data_0072B18C[];
extern ActorProfile sAreaCameraOffsetProfile;
extern ActionSlotNames sAreaDropAppleTreeActionSlotNames;
extern u8 data_0072C008[];
extern ActorProfile sAreaDropAppleTreeProfile;
extern ActionSlotNames sAreaDropKinStaTreeActionSlotNames;
extern u8 data_0072C270[];
extern ActorProfile sAreaDropKinStaTreeProfile;
extern ActionSlotNames sAreaDropOnSwitchActionSlotNames;
extern u8 data_0072C4D8[];
extern ActorProfile sAreaDropOnSwitchProfile;
extern ActionSlotNames sAreaDropRupeeTreeActionSlotNames;
extern u8 data_0072C740[];
extern ActorProfile sAreaDropRupeeTreeProfile;
extern ActionSlotNames sAreaDropBombTreeActionSlotNames;
extern u8 data_0072C9A8[];
extern ActorProfile sAreaDropBombTreeProfile;
extern ActionSlotNames sAreaDropFairyTreeActionSlotNames;
extern u8 data_0072CC10[];
extern ActorProfile sAreaDropFairyTreeProfile;
extern ActionSlotNames sAreaDropBeeTreeActionSlotNames;
extern u8 data_0072CE78[];
extern ActorProfile sAreaDropBeeTreeProfile;
extern ActionSlotNames sAreaDropRandom1TreeActionSlotNames;
extern u8 data_0072D0E0[];
extern ActorProfile sAreaDropRandom1TreeProfile;
extern ActionSlotNames sAreaDropRandom2TreeActionSlotNames;
extern u8 data_0072D348[];
extern ActorProfile sAreaDropRandom2TreeProfile;
extern ActionSlotNames sAreaDropRandom3TreeActionSlotNames;
extern u8 data_0072D5B0[];
extern ActorProfile sAreaDropRandom3TreeProfile;
extern u8 data_0072D814[];
extern u8 data_0072D81C[];
extern u8 data_0072D824[];
extern u8 data_0073524C[];
extern u8 data_00735254[];
extern u8 data_0073525C[];
extern u8 data_00735264[];
extern u8 data_0073526C[];
extern u8 data_00735274[];
extern u8 data_0073527C[];
extern u8 data_00735284[];
extern u8 data_0073528C[];
extern u8 data_00735294[];
extern u8 data_0073529C[];
extern u8 data_007352A4[];
extern u8 data_007352AC[];
extern u8 data_007352B4[];
extern u8 data_007352BC[];
extern u8 data_007352C4[];
extern u8 data_007352CC[];
extern u8 data_007352D4[];
extern u8 data_007352DC[];
extern u8 data_007352E4[];
extern u8 data_007352EC[];
extern u8 data_007352F4[];
extern u8 data_007352FC[];
extern u8 data_00735304[];
extern u8 data_0073530C[];
extern u8 data_00735314[];
extern u8 data_0073531C[];
extern u8 data_00735324[];
extern u8 data_0073532C[];
extern u8 data_00735334[];
extern u8 data_0073533C[];
extern u8 data_0073534C[];
extern u8 data_00735354[];
extern u8 data_0073535C[];
extern s32 data_00735E34;
extern s32 data_00735E38;
extern s32 data_00735E3C;
extern f32 data_00735E40;
extern f32 data_00735E44;
extern f32 data_00735E48;
extern ActionSlotNames sEnemyBigIceGimosActionSlotNames;
extern u8 data_00736D78[];
extern ActorProfile sEnemyBigIceGimosProfile;
extern u8 data_00736FDC[];
extern u8 data_00736FE4[];
extern u8 data_00736FEC[];
extern u8 data_00736FF4[];
extern ActionSlotNames sEnemyHinoxChargeActionSlotNames;
extern u8 data_0073DBE0[];
extern ActorProfile sEnemyHinoxChargeProfile;
extern u8 data_0073DE44[];
extern u8 data_0073DE4C[];
extern u8 data_0073DE54[];
extern u8 data_0073DE5C[];
extern u8 data_0073DE64[];
extern u8 data_0073DE6C[];
extern u8 data_0073DE74[];
extern ActionSlotNames sEnemyIronSoldierActionSlotNames;
extern u8 data_0073F034[];
extern ActorProfile sEnemyIronSoldierProfile;
extern ActionSlotNames sEnemyIronSoldierSilverActionSlotNames;
extern u8 data_0073F29C[];
extern ActorProfile sEnemyIronSoldierSilverProfile;
extern ActionSlotNames sEnemyIronSoldierFireActionSlotNames;
extern u8 data_0073F504[];
extern ActorProfile sEnemyIronSoldierFireProfile;
extern u8 data_0073F768[];
extern u8 data_0073F770[];
extern u8 data_0073F778[];
extern u8 data_0073F780[];
extern u8 data_0073F788[];
extern u8 data_0073F790[];
extern u8 data_0073F798[];
extern u8 data_0073F7A0[];
extern u8 data_0073F7A8[];
extern u8 data_0073F7B0[];
extern u8 data_0073F7B8[];
extern u8 data_0073F7C0[];
extern u8 data_0073F7C8[];
extern u8 data_0073F7D0[];
extern u8 data_0073F7D8[];
extern u8 data_0073F7E8[];
extern u8 data_0073F7F0[];
extern u8 data_0073F7F8[];
extern u8 data_0073F808[];
extern u8 data_0073F810[];
extern u8 data_0073F818[];
extern ActionSlotNames sEnemyMediumGanonActionSlotNames;
extern const char**sEnemyMediumGanonActionSlots;
extern u8 data_0074221C[];
extern ActorProfile sEnemyMediumGanonProfile;
extern u8 data_00742480[];
extern u8 data_00742488[];
extern u8 data_00742490[];
extern u8 data_007424A0[];
extern u8 data_007424A8[];
extern u8 data_007424B0[];
extern u8 data_007424B8[];
extern u8 data_007424C0[];
extern u8 data_007424C8[];
extern u8 data_007424D0[];
extern u8 data_007424D8[];
extern u8 data_007424E0[];
extern u8 data_007424E8[];
extern u8 data_007424F0[];
extern u8 data_007424F8[];
extern u8 data_00742500[];
extern u8 data_00742508[];
extern u8 data_00742510[];
extern u8 data_00742518[];
extern u8 data_00742520[];
extern u8 data_00742528[];
extern u8 data_00742530[];
extern u8 data_00742538[];
extern u8 data_00742540[];
extern u8 data_00742548[];
extern u8 data_00742550[];
extern u8 data_00742558[];
extern u8 data_00742560[];
extern u8 data_00742568[];
extern u8 data_00742570[];
extern u8 data_00742578[];
extern u8 data_00742580[];
extern u8 data_00742588[];
extern u8 data_00742590[];
extern u8 data_00742598[];
extern u8 data_007425A0[];
extern u8 data_007425A8[];
extern u8 data_007425B0[];
extern u8 data_007425B8[];
extern u8 data_007425C0[];
extern u8 data_007425C8[];
extern u8 data_007425D0[];
extern u8 data_007425D8[];
extern u8 data_007425E0[];
extern u8 data_007425E8[];
extern u8 data_007425F8[];
extern u8 data_00742600[];
extern u8 data_00742608[];
extern u8 data_00742610[];
extern u8 data_00742618[];
extern u8 data_00742620[];
extern u8 data_00742628[];
extern u8 data_00742630[];
extern u8 data_00742638[];
extern u8 data_00742640[];
extern u8 data_00742648[];
extern u8 data_00742658[];
extern u8 data_00742660[];
extern u8 data_00742668[];
extern u8 data_0074B604[];
extern u8 data_0074B60C[];
extern u8 data_0074B614[];
extern u8 data_0074B61C[];
extern u8 data_0074B624[];
extern u8 data_0074B62C[];
extern u8 data_0074B634[];
extern u8 data_0074B63C[];
extern u8 data_0074B644[];
extern u8 data_0074B64C[];
extern u8 data_0074B654[];
extern u8 data_0074B65C[];
extern ActionSlotNames sEnemySoldierBombActionSlotNames;
extern u8 data_0074B720[];
extern ActorProfile sEnemySoldierBombProfile;
extern u8 data_0074B984[];
extern u8 data_0074B98C[];
extern u8 data_0074B994[];
extern u8 data_0074B99C[];
extern u8 data_0074B9A4[];
extern u8 data_0074B9AC[];
extern u8 data_0074B9B4[];
extern u8 data_0074B9BC[];
extern u8 data_0074B9C4[];
extern u8 data_0074B9CC[];
extern u8 data_0074B9D4[];
extern u8 data_0074F1AC[];
extern u8 data_0074F1B4[];
extern u8 data_0074F1BC[];
extern u8 data_0074F4F4[];
extern u8 data_0074F4FC[];
extern u8 data_0074F504[];
extern f32 data_0074F6C0;
extern f32 data_0074F6C4;
extern f32 data_0074F6C8;
extern f32 data_0074F6CC;
extern ActionSlotNames sMiniGameRSCrowlyActionSlotNames;
extern u8 data_0076F11C[];
extern ActorProfile sMiniGameRSCrowlyProfile;
extern u8 data_0076F380[];
extern u8 data_0076F388[];
extern u8 data_0076F390[];
extern u8 data_0076F3A0[];
extern u8 data_0076F3A8[];
extern u8 data_0076F3B0[];
extern u8 data_0076F3B8[];
extern u8 data_0076F3C0[];

void initTimeouts_005DCF88()
{
    sTimeouts_00708748.mInfiniteLow = -1;
    sTimeouts_00708748.mInfiniteHigh = -1;
    sTimeouts_00708748.mZeroLow = 0;
    sTimeouts_00708748.mZeroHigh = 0;
}

void initAreaCameraOffsetStatics()
{
    sAreaCameraOffsetTimeouts.mInfiniteLow = -1;
    sAreaCameraOffsetTimeouts.mInfiniteHigh = -1;
    sAreaCameraOffsetTimeouts.mZeroLow = 0;
    sAreaCameraOffsetTimeouts.mZeroHigh = 0;
    sAreaCameraOffsetActionSlotNames.mPtrNum = 0;
    sAreaCameraOffsetActionSlotNames.mPtrNumMax = 5;
    sAreaCameraOffsetActionSlotNames.mPtrs = (void**)data_0072B18C;
    new ((void*)&sAreaCameraOffsetProfile) ActorProfile((s32)&createAreaCameraOffset, cActorId_AreaCameraOffset, "AreaCameraOffset", (sead::PtrArrayImpl*)&sAreaCameraOffsetActionSlotNames, "\203\112\203\201\203\211\203\111\203\164\203\132\203\142\203\147\203\107\203\212\203\101" /* カメラオフセットエリア */, NULL);
}

void initAreaDropStatics()
{
    sAreaDropTimeouts.mInfiniteLow = -1;
    sAreaDropTimeouts.mInfiniteHigh = -1;
    sAreaDropTimeouts.mZeroLow = 0;
    sAreaDropTimeouts.mZeroHigh = 0;
    new ((void*)sAreaDropArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0072D814) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0072D81C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0072D824) sead::SafeString("N_ArrowR_00");
    sAreaDropAppleTreeActionSlotNames.mPtrs = (void**)data_0072C008;
    sAreaDropAppleTreeActionSlotNames.mPtrNumMax = 5;
    sAreaDropAppleTreeActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaDropAppleTreeProfile) ActorProfile((s32)&createAreaDropAppleTree, cActorId_AreaDropAppleTree, "AreaDropAppleTree", (sead::PtrArrayImpl*)&sAreaDropAppleTreeActionSlotNames, "\203\212\203\223\203\123\227\216\211\272\203\107\203\212\203\101" /* リンゴ落下エリア */, NULL);
    sAreaDropKinStaTreeActionSlotNames.mPtrNumMax = 5;
    sAreaDropKinStaTreeActionSlotNames.mPtrs = (void**)data_0072C270;
    sAreaDropKinStaTreeActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaDropKinStaTreeProfile) ActorProfile((s32)&createAreaDropKinStaTree, cActorId_AreaDropKinStaTree, "AreaDropKinStaTree", (sead::PtrArrayImpl*)&sAreaDropKinStaTreeActionSlotNames, "\203\114\203\223\203\130\203\136\227\216\211\272\203\107\203\212\203\101" /* キンスタ落下エリア */, NULL);
    sAreaDropOnSwitchActionSlotNames.mPtrNumMax = 5;
    sAreaDropOnSwitchActionSlotNames.mPtrs = (void**)data_0072C4D8;
    sAreaDropOnSwitchActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaDropOnSwitchProfile) ActorProfile((s32)&createAreaDropOnSwitch, cActorId_AreaDropOnSwitch, "AreaDropOnSwitch", (sead::PtrArrayImpl*)&sAreaDropOnSwitchActionSlotNames, "\223\313\220\151\203\130\203\103\203\142\203\140\203\111\203\223\203\107\203\212\203\101" /* 突進スイッチオンエリア */, NULL);
    sAreaDropRupeeTreeActionSlotNames.mPtrNumMax = 5;
    sAreaDropRupeeTreeActionSlotNames.mPtrs = (void**)data_0072C740;
    sAreaDropRupeeTreeActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaDropRupeeTreeProfile) ActorProfile((s32)&createAreaDropRupeeTree, cActorId_AreaDropRupeeTree, "AreaDropRupeeTree", (sead::PtrArrayImpl*)&sAreaDropRupeeTreeActionSlotNames, "\203\213\203\163\201\133\227\216\211\272\203\107\203\212\203\101" /* ルピー落下エリア */, NULL);
    sAreaDropBombTreeActionSlotNames.mPtrNumMax = 5;
    sAreaDropBombTreeActionSlotNames.mPtrs = (void**)data_0072C9A8;
    sAreaDropBombTreeActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaDropBombTreeProfile) ActorProfile((s32)&createAreaDropBombTree, cActorId_AreaDropBombTree, "AreaDropBombTree", (sead::PtrArrayImpl*)&sAreaDropBombTreeActionSlotNames, "\203\157\203\116\203\137\203\223\227\216\211\272\203\107\203\212\203\101" /* バクダン落下エリア */, NULL);
    sAreaDropFairyTreeActionSlotNames.mPtrNumMax = 5;
    sAreaDropFairyTreeActionSlotNames.mPtrs = (void**)data_0072CC10;
    sAreaDropFairyTreeActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaDropFairyTreeProfile) ActorProfile((s32)&createAreaDropFairyTree, cActorId_AreaDropFairyTree, "AreaDropFairyTree", (sead::PtrArrayImpl*)&sAreaDropFairyTreeActionSlotNames, "\227\144\220\270\227\216\211\272\203\107\203\212\203\101" /* 妖精落下エリア */, NULL);
    sAreaDropBeeTreeActionSlotNames.mPtrNumMax = 5;
    sAreaDropBeeTreeActionSlotNames.mPtrs = (void**)data_0072CE78;
    sAreaDropBeeTreeActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaDropBeeTreeProfile) ActorProfile((s32)&createAreaDropBeeTree, cActorId_AreaDropBeeTree, "AreaDropBeeTree", (sead::PtrArrayImpl*)&sAreaDropBeeTreeActionSlotNames, "\203\156\203\140\227\216\211\272\203\107\203\212\203\101" /* ハチ落下エリア */, NULL);
    sAreaDropRandom1TreeActionSlotNames.mPtrNumMax = 5;
    sAreaDropRandom1TreeActionSlotNames.mPtrs = (void**)data_0072D0E0;
    sAreaDropRandom1TreeActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaDropRandom1TreeProfile) ActorProfile((s32)&createAreaDropRandom1Tree, cActorId_AreaDropRandom1Tree, "AreaDropRandom1Tree", (sead::PtrArrayImpl*)&sAreaDropRandom1TreeActionSlotNames, "\203\211\203\223\203\137\203\200\203\213\203\163\201\133\227\216\211\272\203\107\203\212\203\101" /* ランダムルピー落下エリア */, NULL);
    sAreaDropRandom2TreeActionSlotNames.mPtrs = (void**)data_0072D348;
    sAreaDropRandom2TreeActionSlotNames.mPtrNumMax = 5;
    sAreaDropRandom2TreeActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaDropRandom2TreeProfile) ActorProfile((s32)&createAreaDropRandom2Tree, cActorId_AreaDropRandom2Tree, "AreaDropRandom2Tree", (sead::PtrArrayImpl*)&sAreaDropRandom2TreeActionSlotNames, "\203\211\203\223\203\137\203\200\227\216\211\272\203\107\203\212\203\101\201\151\227\144\220\270\202\310\202\265\201\152" /* ランダム落下エリア（妖精なし） */, NULL);
    sAreaDropRandom3TreeActionSlotNames.mPtrNumMax = 5;
    sAreaDropRandom3TreeActionSlotNames.mPtrs = (void**)data_0072D5B0;
    sAreaDropRandom3TreeActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaDropRandom3TreeProfile) ActorProfile((s32)&createAreaDropRandom3Tree, cActorId_AreaDropRandom3Tree, "AreaDropRandom3Tree", (sead::PtrArrayImpl*)&sAreaDropRandom3TreeActionSlotNames, "\203\211\203\223\203\137\203\200\227\216\211\272\203\107\203\212\203\101\201\151\227\144\220\270\202\240\202\350\201\152" /* ランダム落下エリア（妖精あり） */, NULL);
}

void initTimeouts_005DD7C4()
{
    sTimeouts_007088F0.mInfiniteLow = -1;
    sTimeouts_007088F0.mInfiniteHigh = -1;
    sTimeouts_007088F0.mZeroLow = 0;
    sTimeouts_007088F0.mZeroHigh = 0;
}

void initTimeouts_005DD7F0()
{
    sTimeouts_007089C0.mInfiniteLow = -1;
    sTimeouts_007089C0.mInfiniteHigh = -1;
    sTimeouts_007089C0.mZeroLow = 0;
    sTimeouts_007089C0.mZeroHigh = 0;
}

void initTimeouts_005DD81C()
{
    sTimeouts_00708A30.mInfiniteLow = -1;
    sTimeouts_00708A30.mInfiniteHigh = -1;
    sTimeouts_00708A30.mZeroLow = 0;
    sTimeouts_00708A30.mZeroHigh = 0;
}

void initCameraParamStatics()
{
    sCameraParamTimeouts.mInfiniteLow = -1;
    sCameraParamTimeouts.mInfiniteHigh = -1;
    sCameraParamTimeouts.mZeroLow = 0;
    sCameraParamTimeouts.mZeroHigh = 0;
    sCameraParams[0].mAngleX = 0xE38E38E;
    sCameraParams[0].mAngleY = 0;
    sCameraParams[0].mAtOffset.x = 0.0f;
    sCameraParams[0].mAtOffset.y = 0.0f;
    sCameraParams[0].mAtOffset.z = 0.0f;
    sCameraParams[1].mAngleX = 0xE38E38E;
    sCameraParams[1].mAngleY = 0;
    sCameraParams[1].mAtOffset.x = 0.0f;
    sCameraParams[1].mAtOffset.y = 0.5f;
    sCameraParams[1].mAtOffset.z = 0.0f;
    sCameraParams[2].mAngleX = 0xE38E38E;
    sCameraParams[2].mAngleY = 0;
    sCameraParams[2].mAtOffset.x = 0.0f;
    sCameraParams[2].mAtOffset.y = 0.0f;
    sCameraParams[2].mAtOffset.z = 0.0f;
    sCameraParams[3].mAngleX = 0xE38E38E;
    sCameraParams[3].mAngleY = 0;
    sCameraParams[3].mAtOffset.x = 0.0f;
    sCameraParams[3].mAtOffset.y = 0.0f;
    sCameraParams[3].mAtOffset.z = 0.0f;
    sCameraParams[4].mAngleX = 0x2AAAAAAA;
    sCameraParams[4].mAngleY = 0;
    sCameraParams[4].mAtOffset.x = 0.0f;
    sCameraParams[4].mAtOffset.y = 0.3f;
    sCameraParams[4].mAtOffset.z = 0.0f;
    sCameraParams[5].mAngleX = 0x3AAAAAAA;
    sCameraParams[5].mAngleY = 0;
    sCameraParams[5].mAtOffset.x = 0.0f;
    sCameraParams[5].mAtOffset.y = 0.3f;
    sCameraParams[5].mAtOffset.z = 0.0f;
    sCameraParams[6].mAngleX = 0x3AAAAAAA;
    sCameraParams[6].mAngleY = 0;
    sCameraParams[6].mAtOffset.x = 0.0f;
    sCameraParams[6].mAtOffset.y = 0.5f;
    sCameraParams[6].mAtOffset.z = 0.0f;
    sCameraParams[7].mAngleX = 0x3AAAAAAA;
    sCameraParams[7].mAngleY = 0;
    sCameraParams[7].mAtOffset.x = 0.0f;
    sCameraParams[7].mAtOffset.y = 0.0f;
    sCameraParams[7].mAtOffset.z = 0.0f;
    sCameraParams[8].mAngleX = 0x37777777;
    sCameraParams[8].mAngleY = 0;
    sCameraParams[8].mAtOffset.x = 0.0f;
    sCameraParams[8].mAtOffset.y = 0.0f;
    sCameraParams[8].mAtOffset.z = -0.35f;
    sCameraParams[9].mAngleX = (0xE38E38E >> 1) + 0xE38E38E;
    sCameraParams[9].mAngleY = 0;
    sCameraParams[9].mAtOffset.x = 0.0f;
    sCameraParams[9].mAtOffset.y = 0.5f;
    sCameraParams[9].mAtOffset.z = 0.0f;
    sCameraParams[10].mAngleY = 0;
    sCameraParams[10].mAngleX = 0x3AAAAAAA;
    sCameraParams[10].mAtOffset.x = 0.0f;
    sCameraParams[10].mAtOffset.y = 0.0f;
    sCameraParams[10].mAtOffset.z = 0.7f;
    sCameraParams[11].mAngleY = 0;
    sCameraParams[11].mAngleX = 0x3AAAAAAA;
    sCameraParams[11].mAtOffset.x = 0.0f;
    sCameraParams[11].mAtOffset.y = 0.0f;
    sCameraParams[11].mAtOffset.z = 0.0f;
    sCameraParams[12].mAngleY = 0;
    sCameraParams[12].mAngleX = 0x3AAAAAAA;
    sCameraParams[12].mAtOffset.x = 0.0f;
    sCameraParams[12].mAtOffset.y = 0.0f;
    sCameraParams[12].mAtOffset.z = 0.0f;
    sCameraParams[13].mAngleY = 0;
    sCameraParams[13].mAngleX = 0x3AAAAAAA;
    sCameraParams[13].mAtOffset.x = 0.0f;
    sCameraParams[13].mAtOffset.y = 0.0f;
    sCameraParams[13].mAtOffset.z = 0.0f;
    sCameraParams[14].mAngleY = 0;
    sCameraParams[14].mAngleX = 0x3AAAAAAA;
    sCameraParams[14].mAtOffset.x = 0.0f;
    sCameraParams[14].mAtOffset.y = 0.0f;
    sCameraParams[14].mAtOffset.z = -1.5f;
    sCameraParams[15].mAngleY = 0;
    sCameraParams[15].mAngleX = 0x3AAAAAAA;
    sCameraParams[15].mAtOffset.x = 0.0f;
    sCameraParams[15].mAtOffset.y = 0.0f;
    sCameraParams[15].mAtOffset.z = 0.0f;
    sCameraParams[16].mAngleY = 0;
    sCameraParams[16].mAngleX = 0x3AAAAAAA;
    sCameraParams[16].mAtOffset.x = 0.0f;
    sCameraParams[16].mAtOffset.y = 0.0f;
    sCameraParams[16].mAtOffset.z = 0.0f;
    sCameraParams[17].mAngleY = 0;
    sCameraParams[17].mAngleX = 0x3AAAAAAA;
    sCameraParams[17].mAtOffset.x = 0.0f;
    sCameraParams[17].mAtOffset.y = 0.0f;
    sCameraParams[17].mAtOffset.z = 0.0f;
    sCameraParams[18].mAngleY = 0;
    sCameraParams[18].mAngleX = 0x3AAAAAAA;
    sCameraParams[18].mAtOffset.x = 0.0f;
    sCameraParams[18].mAtOffset.y = 0.0f;
    sCameraParams[18].mAtOffset.z = 0.0f;
    sCameraParams[19].mAngleY = 0;
    sCameraParams[19].mAngleX = 0x3AAAAAAA;
    sCameraParams[19].mAtOffset.x = 0.0f;
    sCameraParams[19].mAtOffset.y = 0.0f;
    sCameraParams[19].mAtOffset.z = -1.5f;
    sCameraParams[20].mAngleY = 0;
    sCameraParams[20].mAngleX = 0x3AAAAAAA;
    sCameraParams[20].mAtOffset.x = 0.0f;
    sCameraParams[20].mAtOffset.y = 0.0f;
    sCameraParams[20].mAtOffset.z = 0.0f;
    sCameraParams[21].mAngleY = 0;
    sCameraParams[21].mAngleX = 0x3AAAAAAA;
    sCameraParams[21].mAtOffset.x = 0.0f;
    sCameraParams[21].mAtOffset.y = 0.0f;
    sCameraParams[21].mAtOffset.z = 0.0f;
    sCameraParams[22].mAngleY = 0;
    sCameraParams[22].mAngleX = 0x3AAAAAAA;
    sCameraParams[22].mAtOffset.x = 0.0f;
    sCameraParams[22].mAtOffset.y = 0.0f;
    sCameraParams[22].mAtOffset.z = 0.0f;
    sCameraParams[23].mAngleY = 0;
    sCameraParams[23].mAngleX = 0x3AAAAAAA;
    sCameraParams[23].mAtOffset.x = 0.0f;
    sCameraParams[23].mAtOffset.y = 0.0f;
    sCameraParams[23].mAtOffset.z = -1.5f;
    sCameraParams[24].mAngleX = 0x35B05B05;
    sCameraParams[24].mAngleY = 0;
    sCameraParams[24].mAtOffset.x = 0.0f;
    sCameraParams[24].mAtOffset.y = 0.0f;
    sCameraParams[24].mAtOffset.z = 1.0f;
    sCameraParams[25].mAngleX = 0x3AAAAAAA;
    sCameraParams[25].mAngleY = 0;
    sCameraParams[25].mAtOffset.x = 0.0f;
    sCameraParams[25].mAtOffset.y = 0.0f;
    sCameraParams[25].mAtOffset.z = 0.0f;
    sCameraParams[26].mAngleX = 0x3AAAAAAA;
    sCameraParams[26].mAngleY = 0;
    sCameraParams[26].mAtOffset.x = 0.0f;
    sCameraParams[26].mAtOffset.y = 0.0f;
    sCameraParams[26].mAtOffset.z = -2.5f;
    sCameraParams[27].mAngleX = 0x3AAAAAAA;
    sCameraParams[27].mAngleY = 0;
    sCameraParams[27].mAtOffset.x = 0.0f;
    sCameraParams[27].mAtOffset.y = 0.0f;
    sCameraParams[27].mAtOffset.z = -2.5f;
    sCameraParams[28].mAngleX = 0x3AAAAAAA;
    sCameraParams[28].mAngleY = 0;
    sCameraParams[28].mAtOffset.x = 0.0f;
    sCameraParams[28].mAtOffset.y = 0.0f;
    sCameraParams[28].mAtOffset.z = -2.5f;
    sCameraParams[29].mAngleX = 0x3AAAAAAA;
    sCameraParams[29].mAngleY = 0;
    sCameraParams[29].mAtOffset.x = 0.0f;
    sCameraParams[29].mAtOffset.y = 0.0f;
    sCameraParams[29].mAtOffset.z = -2.5f;
    sCameraParams[30].mAngleX = 0x3AAAAAAA;
    sCameraParams[30].mAngleY = 0;
    sCameraParams[30].mAtOffset.x = 0.0f;
    sCameraParams[30].mAtOffset.y = 0.0f;
    sCameraParams[30].mAtOffset.z = 0.0f;
    sCameraParams[31].mAngleX = 0x3AAAAAAA;
    sCameraParams[31].mAngleY = 0;
    sCameraParams[31].mAtOffset.x = 0.0f;
    sCameraParams[31].mAtOffset.y = 0.0f;
    sCameraParams[31].mAtOffset.z = 0.0f;
    sCameraParams[32].mAngleX = 0x3AAAAAAA;
    sCameraParams[32].mAngleY = 0;
    sCameraParams[32].mAtOffset.x = 0.0f;
    sCameraParams[32].mAtOffset.y = 0.0f;
    sCameraParams[32].mAtOffset.z = 0.0f;
    sCameraParams[33].mAngleX = 0x1C71C71C;
    sCameraParams[33].mAngleY = 0x1C71C71C;
    sCameraParams[33].mAtOffset.x = 0.0f;
    sCameraParams[33].mAtOffset.y = 1.73f;
    sCameraParams[33].mAtOffset.z = 0.75f;
    sCameraParams[34].mAngleX = 0x1C71C71C;
    sCameraParams[34].mAngleY = 0x37777777 & (s32)0x91111111;
    sCameraParams[34].mAtOffset.x = -0.3f;
    sCameraParams[34].mAtOffset.y = 1.82f;
    sCameraParams[34].mAtOffset.z = 0.75f;
    sCameraParams[35].mAngleX = 0x2AAAAAAA;
    sCameraParams[35].mAngleY = 0;
    sCameraParams[35].mAtOffset.x = 0.0f;
    sCameraParams[35].mAtOffset.y = 0.0f;
    sCameraParams[35].mAtOffset.z = 0.0f;
    sCameraParams[36].mAngleX = 0x2AAAAAAA;
    sCameraParams[36].mAngleY = 0;
    sCameraParams[36].mAtOffset.x = 0.0f;
    sCameraParams[36].mAtOffset.y = 0.0f;
    sCameraParams[36].mAtOffset.z = 0.0f;
    sCameraParams[37].mAngleX = 0x3AAAAAAA;
    sCameraParams[37].mAngleY = 0;
    sCameraParams[37].mAtOffset.x = 0.0f;
    sCameraParams[37].mAtOffset.y = 0.5f;
    sCameraParams[37].mAtOffset.z = 0.0f;
    sCameraParams[38].mAngleX = (0xE38E38E >> 2) + 0xE38E38E;
    sCameraParams[38].mAngleY = (s32)(s32)0xBFFFFFFF;
    sCameraParams[38].mAtOffset.x = 0.0f;
    sCameraParams[38].mAtOffset.y = 0.0f;
    sCameraParams[38].mAtOffset.z = 0.0f;
    sCameraParams[39].mAngleX = 0x3AAAAAAA;
    sCameraParams[39].mAngleY = 0;
    sCameraParams[39].mAtOffset.x = 0.0f;
    sCameraParams[39].mAtOffset.y = 0.0f;
    sCameraParams[39].mAtOffset.z = 0.0f;
    sCameraParams[40].mAngleX = 0x31C71C71;
    sCameraParams[40].mAngleY = 0;
    sCameraParams[40].mAtOffset.x = 0.0f;
    sCameraParams[40].mAtOffset.y = 0.0f;
    sCameraParams[40].mAtOffset.z = 0.0f;
    sCameraParams[41].mAngleX = 0x3E26AF37;
    sCameraParams[41].mAngleY = 0;
    sCameraParams[41].mAtOffset.x = 0.0f;
    sCameraParams[41].mAtOffset.y = 0.0f;
    sCameraParams[41].mAtOffset.z = 0.0f;
    sCameraParams[42].mAngleX = 0x2AAAAAAA;
    sCameraParams[42].mAngleY = 0;
    sCameraParams[42].mAtOffset.x = 0.0f;
    sCameraParams[42].mAtOffset.y = 1.5f;
    sCameraParams[42].mAtOffset.z = 0.0f;
    sCameraParams[43].mAngleX = 0x2E38E38E;
    sCameraParams[43].mAngleY = 0;
    sCameraParams[43].mAtOffset.x = 0.0f;
    sCameraParams[43].mAtOffset.y = 0.0f;
    sCameraParams[43].mAtOffset.z = 1.0f;
    sCameraParams[44].mAngleX = (s32)(s32)0xF1C71C72;
    sCameraParams[44].mAngleY = 0;
    sCameraParams[44].mAtOffset.x = 0.0f;
    sCameraParams[44].mAtOffset.y = 0.0f;
    sCameraParams[44].mAtOffset.z = 0.0f;
    sCameraParams[45].mAngleX = 0x1C71C71C;
    sCameraParams[45].mAngleY = 0;
    sCameraParams[45].mAtOffset.x = 0.0f;
    sCameraParams[45].mAtOffset.y = 4.6f;
    sCameraParams[45].mAtOffset.z = 3.6f;
    sCameraParams[46].mAngleX = 0x3AAAAAAA;
    sCameraParams[46].mAngleY = 0;
    sCameraParams[46].mAtOffset.x = 0.0f;
    sCameraParams[46].mAtOffset.y = 0.0f;
    sCameraParams[46].mAtOffset.z = 0.0f;
    sCameraParams[47].mAngleX = 0x18E38E38;
    sCameraParams[47].mAngleY = 0;
    sCameraParams[47].mAtOffset.x = 0.0f;
    sCameraParams[47].mAtOffset.y = 0.8f;
    sCameraParams[47].mAtOffset.z = 0.0f;
    sCameraParams[48].mAngleX = 0x18E38E38;
    sCameraParams[48].mAngleY = 0;
    sCameraParams[48].mAtOffset.x = 0.0f;
    sCameraParams[48].mAtOffset.y = 0.8f;
    sCameraParams[48].mAtOffset.z = 0.0f;
    sCameraParams[49].mAngleX = 0xE38E38E;
    sCameraParams[49].mAngleY = 0;
    sCameraParams[49].mAtOffset.x = 0.0f;
    sCameraParams[49].mAtOffset.y = 0.0f;
    sCameraParams[49].mAtOffset.z = 0.0f;
    sCameraParams[50].mAngleX = (0xE38E38E >> 1) + 0xE38E38E;
    sCameraParams[50].mAngleY = 0x7FFFFFFF;
    sCameraParams[50].mAtOffset.x = 0.0f;
    sCameraParams[50].mAtOffset.y = -1.0f;
    sCameraParams[50].mAtOffset.z = 0.0f;
    sCameraParams[51].mAngleX = 0;
    sCameraParams[51].mAngleY = 0x7FFFFFFF;
    sCameraParams[51].mAtOffset.x = 0.0f;
    sCameraParams[51].mAtOffset.y = 15.0f;
    sCameraParams[51].mAtOffset.z = 0.0f;
    sCameraParams[52].mAngleX = 0xE38E38E;
    sCameraParams[52].mAngleY = 0;
    sCameraParams[52].mAtOffset.x = 0.0f;
    sCameraParams[52].mAtOffset.y = 0.0f;
    sCameraParams[52].mAtOffset.z = 0.0f;
    sCameraParams[53].mAngleX = 0xE38E38E;
    sCameraParams[53].mAngleY = (s32)(s32)0xDACD414E;
    sCameraParams[53].mAtOffset.x = 0.0f;
    sCameraParams[53].mAtOffset.y = 0.0f;
    sCameraParams[53].mAtOffset.z = 0.0f;
    sCameraParams[54].mAngleX = 0xE38E38E;
    sCameraParams[54].mAngleY = (s32)(s32)0xB716FBAC;
    sCameraParams[54].mAtOffset.x = 0.0f;
    sCameraParams[54].mAtOffset.y = 0.0f;
    sCameraParams[54].mAtOffset.z = 0.0f;
    sCameraParams[55].mAngleX = 0xE38E38E;
    sCameraParams[55].mAngleY = (s32)(s32)0x92E4EBBE;
    sCameraParams[55].mAtOffset.x = 0.0f;
    sCameraParams[55].mAtOffset.y = 0.0f;
    sCameraParams[55].mAtOffset.z = 0.0f;
    sCameraParams[56].mAngleX = 0xE38E38E;
    sCameraParams[56].mAngleY = 0x6E1F6714;
    sCameraParams[56].mAtOffset.x = 0.0f;
    sCameraParams[56].mAtOffset.y = 0.0f;
    sCameraParams[56].mAtOffset.z = 0.0f;
    sCameraParams[57].mAngleX = 0xE38E38E;
    sCameraParams[57].mAngleY = 0x49CC928B;
    sCameraParams[57].mAtOffset.x = 0.0f;
    sCameraParams[57].mAtOffset.y = 0.0f;
    sCameraParams[57].mAtOffset.z = 0.0f;
    sCameraParams[58].mAngleX = 0xE38E38E;
    sCameraParams[58].mAngleY = 0x2446164C;
    sCameraParams[58].mAtOffset.x = 0.0f;
    sCameraParams[58].mAtOffset.y = 0.0f;
    sCameraParams[58].mAtOffset.z = 0.0f;
    sCameraParams[59].mAngleX = 0x1C71C71C >> 2;
    sCameraParams[59].mAngleY = 0x6E1F6714;
    sCameraParams[59].mAtOffset.x = 0.0f;
    sCameraParams[59].mAtOffset.y = -6.0f;
    sCameraParams[59].mAtOffset.z = 0.0f;
    sCameraParams[60].mAngleX = 0x1C71C71C >> 2;
    sCameraParams[60].mAngleY = 0;
    sCameraParams[60].mAtOffset.x = 0.0f;
    sCameraParams[60].mAtOffset.y = -6.0f;
    sCameraParams[60].mAtOffset.z = 0.0f;
    sCameraParams[61].mAngleX = 0x1C71C71C >> 2;
    sCameraParams[61].mAngleY = (s32)(s32)0xDACD414E;
    sCameraParams[61].mAtOffset.x = 0.0f;
    sCameraParams[61].mAtOffset.y = -6.0f;
    sCameraParams[61].mAtOffset.z = 0.0f;
    sCameraParams[62].mAngleX = 0x1C71C71C >> 2;
    sCameraParams[62].mAngleY = (s32)(s32)0xB716FBAC;
    sCameraParams[62].mAtOffset.x = 0.0f;
    sCameraParams[62].mAtOffset.y = -6.0f;
    sCameraParams[62].mAtOffset.z = 0.0f;
    sCameraParams[63].mAngleX = 0x1C71C71C >> 2;
    sCameraParams[63].mAngleY = (s32)(s32)0x92E4EBBE;
    sCameraParams[63].mAtOffset.x = 0.0f;
    sCameraParams[63].mAtOffset.y = -6.0f;
    sCameraParams[63].mAtOffset.z = 0.0f;
    sCameraParams[64].mAngleX = 0x1C71C71C >> 2;
    sCameraParams[64].mAngleY = 0x6E1F6714;
    sCameraParams[64].mAtOffset.x = 0.0f;
    sCameraParams[64].mAtOffset.y = -6.0f;
    sCameraParams[64].mAtOffset.z = 0.0f;
    sCameraParams[65].mAngleX = 0x1C71C71C >> 2;
    sCameraParams[65].mAngleY = 0x49CC928B;
    sCameraParams[65].mAtOffset.x = 0.0f;
    sCameraParams[65].mAtOffset.y = -6.0f;
    sCameraParams[65].mAtOffset.z = 0.0f;
    sCameraParams[66].mAngleX = 0x1C71C71C >> 2;
    sCameraParams[66].mAngleY = 0x2446164C;
    sCameraParams[66].mAtOffset.x = 0.0f;
    sCameraParams[66].mAtOffset.y = -6.0f;
    sCameraParams[66].mAtOffset.z = 0.0f;
    sCameraParams[67].mAngleX = 0x1FFFFFFF;
    sCameraParams[67].mAngleY = 0;
    sCameraParams[67].mAtOffset.x = 0.0f;
    sCameraParams[67].mAtOffset.y = 0.0f;
    sCameraParams[67].mAtOffset.z = 0.0f;
    sCameraParams[68].mAngleX = 0xAAAAAAA;
    sCameraParams[68].mAngleY = 0;
    sCameraParams[68].mAtOffset.x = 0.0f;
    sCameraParams[68].mAtOffset.y = 0.0f;
    sCameraParams[68].mAtOffset.z = 0.0f;
    sCameraParams[69].mAngleX = 0x3AAAAAAA;
    sCameraParams[69].mAngleY = 0;
    sCameraParams[69].mAtOffset.x = 0.0f;
    sCameraParams[69].mAtOffset.y = 0.0f;
    sCameraParams[69].mAtOffset.z = 0.0f;
    sCameraParams[70].mAngleX = 0x3AAAAAAA;
    sCameraParams[70].mAngleY = 0;
    sCameraParams[70].mAtOffset.x = 0.0f;
    sCameraParams[70].mAtOffset.y = 0.0f;
    sCameraParams[70].mAtOffset.z = 0.0f;
    sCameraParams[71].mAngleX = 0x3E26AF37;
    sCameraParams[71].mAngleY = 0;
    sCameraParams[71].mAtOffset.x = 0.0f;
    sCameraParams[71].mAtOffset.y = 0.0f;
    sCameraParams[71].mAtOffset.z = 0.0f;
    sCameraParams[72].mAngleX = 0x3AAAAAAA;
    sCameraParams[72].mAngleY = 0;
    sCameraParams[72].mAtOffset.x = 0.0f;
    sCameraParams[72].mAtOffset.y = 0.0f;
    sCameraParams[72].mAtOffset.z = -2.0f;
    sCameraParams[73].mAngleX = 0x3AAAAAAA;
    sCameraParams[73].mAngleY = 0;
    sCameraParams[73].mAtOffset.x = 0.0f;
    sCameraParams[73].mAtOffset.y = 0.0f;
    sCameraParams[73].mAtOffset.z = 0.0f;
    sCameraParams[74].mAngleX = 0x2E38E38E;
    sCameraParams[74].mAngleY = 0;
    sCameraParams[74].mAtOffset.x = 0.0f;
    sCameraParams[74].mAtOffset.y = 0.0f;
    sCameraParams[74].mAtOffset.z = -2.5f;
    sCameraParams[75].mAngleX = 0x3AAAAAAA;
    sCameraParams[75].mAngleY = 0;
    s32 v = (0x1C71C71C >> 2) + 0x1C71C71C;
    sCameraParams[75].mAtOffset.x = 0.0f;
    sCameraParams[75].mAtOffset.y = 0.0f;
    sCameraParams[75].mAtOffset.z = 0.0f;
    sCameraParams[76].mAngleX = 0x37777777;
    sCameraParams[76].mAngleY = 0;
    sCameraParams[76].mAtOffset.x = 0.0f;
    sCameraParams[76].mAtOffset.y = 0.0f;
    sCameraParams[76].mAtOffset.z = 1.0f;
    sCameraParams[77].mAngleX = v;
    sCameraParams[77].mAngleY = 0;
    sCameraParams[77].mAtOffset.x = 0.0f;
    sCameraParams[77].mAtOffset.y = 0.0f;
    sCameraParams[77].mAtOffset.z = -1.0f;
    sCameraParams[78].mAngleX = 0xCCCCCCC;
    sCameraParams[78].mAngleY = 0;
    sCameraParams[78].mAtOffset.x = 0.0f;
    sCameraParams[78].mAtOffset.y = 0.25f;
    sCameraParams[78].mAtOffset.z = 0.0f;
    sCameraParams[79].mAngleX = v ^ 0x30000000;
    sCameraParams[79].mAngleY = 0;
    sCameraParams[79].mAtOffset.x = 0.0f;
    sCameraParams[79].mAtOffset.y = 0.0f;
    sCameraParams[79].mAtOffset.z = 0.0f;
    sCameraParams[80].mAngleX = (0x1C71C71C >> 2) + 0x2E38E38E;
    sCameraParams[80].mAngleY = 0;
    sCameraParams[80].mAtOffset.x = 0.0f;
    sCameraParams[80].mAtOffset.y = 0.0f;
    sCameraParams[80].mAtOffset.z = 0.0f;
    sCameraParams[81].mAngleX = 0x1C71C71C;
    sCameraParams[81].mAngleY = (s32)(s32)0xEEEEEEEE;
    sCameraParams[81].mAtOffset.x = 0.0f;
    sCameraParams[81].mAtOffset.y = 1.73f;
    sCameraParams[81].mAtOffset.z = 0.75f;
    sCameraParams[82].mAngleX = 0x1C71C71C;
    sCameraParams[82].mAngleY = 0x1C71C71C ^ (s32)0xEEEEEEEE >> 0x1C;
    sCameraParams[82].mAtOffset.x = 0.0f;
    sCameraParams[82].mAtOffset.y = 1.73f;
    sCameraParams[82].mAtOffset.z = 0.75f;
    sCameraParams[83].mAngleX = 0;
    sCameraParams[83].mAngleY = 0;
    sCameraParams[83].mAtOffset.x = 0.0f;
    sCameraParams[83].mAtOffset.y = 2.87f;
    sCameraParams[83].mAtOffset.z = 0.0f;
    sCameraParams[84].mAngleX = v ^ 0x30000000;
    sCameraParams[84].mAngleY = 0;
    sCameraParams[84].mAtOffset.x = 0.0f;
    sCameraParams[84].mAtOffset.y = 0.0f;
    sCameraParams[84].mAtOffset.z = 0.0f;
    sCameraParams[85].mAngleX = 0x37777777;
    sCameraParams[85].mAngleY = 0;
    sCameraParams[85].mAtOffset.x = 0.0f;
    sCameraParams[85].mAtOffset.y = 0.0f;
    sCameraParams[85].mAtOffset.z = -0.35f;
    sCameraParams[86].mAngleX = 0x37777777;
    sCameraParams[86].mAngleY = 0x49CC928B;
    sCameraParams[86].mAtOffset.x = 0.0f;
    sCameraParams[86].mAtOffset.y = 0.0f;
    sCameraParams[86].mAtOffset.z = -0.35f;
    sCameraParams[87].mAngleX = 0x2D82D82;
    sCameraParams[87].mAngleY = 0x2446164C;
    sCameraParams[87].mAtOffset.x = 0.0f;
    sCameraParams[87].mAtOffset.y = 0.95f;
    sCameraParams[87].mAtOffset.z = 0.0f;
    sCameraParams[88].mAngleX = 0x1C71C71C;
    sCameraParams[88].mAngleY = v;
    sCameraParams[88].mAtOffset.z = 3.6f;
    sCameraParams[88].mAtOffset.x = 0.0f;
    sCameraParams[88].mAtOffset.y = 3.2f;
    sCameraParams[89].mAngleX = 0x35B05B05;
    sCameraParams[89].mAngleY = 0;
    sCameraParams[89].mAtOffset.x = 0.0f;
    sCameraParams[89].mAtOffset.y = 0.0f;
    sCameraParams[89].mAtOffset.z = 0.0f;
}

void initKclStatics()
{
    sKclTimeouts.mInfiniteLow = -1;
    sKclTimeouts.mInfiniteHigh = -1;
    sKclTimeouts.mZeroLow = 0;
    sKclTimeouts.mZeroHigh = 0;
    sKclMinThickness = 3.40282347e38f;
    sKclMinSphereRadius = 3.40282347e38f;
}

void initTimeouts_005DE4E8()
{
    sTimeouts_00709E50.mInfiniteLow = -1;
    sTimeouts_00709E50.mInfiniteHigh = -1;
    sTimeouts_00709E50.mZeroLow = 0;
    sTimeouts_00709E50.mZeroHigh = 0;
    new ((void*)sArrowPaneNames25) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0073534C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00735354) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0073535C) sead::SafeString("N_ArrowR_00");
    new ((void*)sItemNames14) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0073524C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00735254) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_0073525C) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00735264) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_0073526C) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00735274) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_0073527C) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00735284) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_0073528C) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00735294) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_0073529C) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007352A4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007352AC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_007352B4) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_007352BC) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_007352C4) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_007352CC) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_007352D4) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_007352DC) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_007352E4) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_007352EC) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_007352F4) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_007352FC) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00735304) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0073530C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00735314) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0073531C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00735324) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0073532C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00735334) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0073533C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initTimeouts_005DE8B4()
{
    sTimeouts_00709F20.mInfiniteLow = -1;
    sTimeouts_00709F20.mInfiniteHigh = -1;
    sTimeouts_00709F20.mZeroLow = 0;
    sTimeouts_00709F20.mZeroHigh = 0;
}

void initEffectSystemStatics()
{
    sEffectSystemTimeouts.mInfiniteLow = -1;
    sEffectSystemTimeouts.mInfiniteHigh = -1;
    sEffectSystemTimeouts.mZeroLow = 0;
    sEffectSystemTimeouts.mZeroHigh = 0;
    data_00735E34 = 0;
    data_00735E38 = 0;
    data_00735E3C = 0;
    data_00735E40 = 0.0f;
    data_00735E44 = 0.0f;
    data_00735E48 = 0.0f;
    sEffectDebugFlags = 0;
}

void initEnemyBigIceGimosStatics()
{
    EnemyShapeIndices shapes;
    sEnemyBigIceGimosTimeouts.mInfiniteLow = -1;
    sEnemyBigIceGimosTimeouts.mInfiniteHigh = -1;
    sEnemyBigIceGimosTimeouts.mZeroLow = 0;
    sEnemyBigIceGimosTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyBigIceGimosAnimNames) sead::SafeString("move");
    new ((void*)data_00736FDC) sead::SafeString("touchdown");
    new ((void*)data_00736FE4) sead::SafeString("damage");
    new ((void*)data_00736FEC) sead::SafeString("dead");
    new ((void*)data_00736FF4) sead::SafeString("jitabata");
    sEnemyBigIceGimosSphereOffset.x = 0.0f;
    sEnemyBigIceGimosSphereOffset.y = 1.0f;
    sEnemyBigIceGimosSphereOffset.z = -1.5f;
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyBigIceGimosParam) EnemyParam("Big_Ice_Gimos", 0, 1, 0, &shapes, 0xB);
    sEnemyBigIceGimosActionSlotNames.mPtrNumMax = 5;
    sEnemyBigIceGimosActionSlotNames.mPtrs = (void**)data_00736D78;
    sEnemyBigIceGimosActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyBigIceGimosBaseScale;
    if (!baseScale) baseScale = &sEnemyBigIceGimosDefaultBaseScale;
    new ((void*)&sEnemyBigIceGimosProfile) ActorProfile((s32)&createEnemyBigIceGimos, cActorId_EnemyBigIceGimos, "EnemyBigIceGimos", (sead::PtrArrayImpl*)&sEnemyBigIceGimosActionSlotNames, "\203\101\203\103\203\130\203\115\203\202\203\130\201\151\221\345\201\152" /* アイスギモス（大） */, baseScale);
}

void initEnemyHinoxChargeStatics()
{
    EnemyShapeIndices shapes;
    sEnemyHinoxChargeTimeouts.mInfiniteLow = -1;
    sEnemyHinoxChargeTimeouts.mInfiniteHigh = -1;
    sEnemyHinoxChargeTimeouts.mZeroLow = 0;
    sEnemyHinoxChargeTimeouts.mZeroHigh = 0;
    sEnemyHinoxChargeActionSlotNames.mPtrs = (void**)data_0073DBE0;
    sEnemyHinoxChargeActionSlotNames.mPtrNumMax = 5;
    sEnemyHinoxChargeActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyHinoxChargeBaseScale;
    if (!baseScale) baseScale = &sEnemyHinoxChargeDefaultBaseScale;
    new ((void*)&sEnemyHinoxChargeProfile) ActorProfile((s32)&createEnemyHinoxCharge, cActorId_EnemyHinoxCharge, "EnemyHinoxCharge", (sead::PtrArrayImpl*)&sEnemyHinoxChargeActionSlotNames, "\203\103\203\170\203\223\203\147\227\160\223\313\220\151\203\161\203\155\203\142\203\116\203\130" /* イベント用突進ヒノックス */, baseScale);
    new ((void*)sEnemyHinoxChargeAnimNames) sead::SafeString("wait");
    new ((void*)data_0073DE44) sead::SafeString("walk");
    new ((void*)data_0073DE4C) sead::SafeString("run_st");
    new ((void*)data_0073DE54) sead::SafeString("run");
    new ((void*)data_0073DE5C) sead::SafeString("run_ed");
    new ((void*)data_0073DE64) sead::SafeString("turn_l");
    new ((void*)data_0073DE6C) sead::SafeString("turn_r");
    new ((void*)data_0073DE74) sead::SafeString("damage");
    new ((void*)sEnemyHinoxChargeMaterialAnimNames) sead::SafeString("color_change");
    sNpcHinoxActorId = getActorIdFromIndex(0x1D1);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyHinoxChargeParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
}

void initEnemyIronSoldierStatics()
{
    EnemyShapeIndices greatShapes;
    EnemyShapeIndices shapes;
    sEnemyIronSoldierTimeouts.mInfiniteLow = -1;
    sEnemyIronSoldierTimeouts.mInfiniteHigh = -1;
    sEnemyIronSoldierTimeouts.mZeroLow = 0;
    sEnemyIronSoldierTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyIronSoldierAnimNames) sead::SafeString("ironball_op00");
    new ((void*)data_0073F768) sead::SafeString("ironball_wait00");
    new ((void*)data_0073F770) sead::SafeString("ironball_wait01");
    new ((void*)data_0073F778) sead::SafeString("ironball_walk00");
    new ((void*)data_0073F780) sead::SafeString("ironball_walk01");
    new ((void*)data_0073F788) sead::SafeString("ironball_find00");
    new ((void*)data_0073F790) sead::SafeString("ironball_kamae00");
    new ((void*)data_0073F798) sead::SafeString("ironball_attack00_st");
    new ((void*)data_0073F7A0) sead::SafeString("ironball_attack00_md");
    new ((void*)data_0073F7A8) sead::SafeString("ironball_attack00_ed");
    new ((void*)data_0073F7B0) sead::SafeString("ironball_guard00");
    new ((void*)data_0073F7B8) sead::SafeString("ironball_damge00");
    new ((void*)data_0073F7C0) sead::SafeString("ironball_fall00");
    new ((void*)data_0073F7C8) sead::SafeString("ironball_piyopiyo00");
    new ((void*)data_0073F7D0) sead::SafeString("ironball_dead_st00");
    new ((void*)data_0073F7D8) sead::SafeString("ironball_dead_ed00");
    new ((void*)sEnemyIronSoldierModelNames) sead::SafeString("Heishi1");
    new ((void*)data_0073F7E8) sead::SafeString("Heishi_ironball");
    new ((void*)data_0073F7F0) sead::SafeString("Heishi_ironball_chain");
    new ((void*)data_0073F7F8) sead::SafeString("Heishi_ironball_handle");
    new ((void*)sEnemyIronSoldierGreatModelNames) sead::SafeString("Heishi_great1");
    new ((void*)data_0073F808) sead::SafeString("Heishi_great_ironball");
    new ((void*)data_0073F810) sead::SafeString("Heishi_great_ironball_chain");
    new ((void*)data_0073F818) sead::SafeString("Heishi_great_ironball_handle");
    sIronSoldierSightAngle = degToAngle(45.0f);
    sIronSoldierSwingAccelMin = degToAngle(1.0f);
    sIronSoldierSwingAccelMax = degToAngle(2.0f);
    sIronSoldierSwingSpeed = degToAngle(6.0f);
    sIronSoldierBallRollSpeed = degToAngle(5.0f);
    sIronSoldierSwingHitAngle = degToAngle(135.0f);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mAttack2 = -1;
    shapes.mBody2 = -1;
    new ((void*)&sEnemyIronSoldierParam) EnemyParam(sEnemyIronSoldierModelNames[0], 0, 0, 0, &shapes, 0xB);
    greatShapes.mAttack = 0;
    greatShapes.mBody = 0;
    greatShapes.mCollision = 0;
    greatShapes.mAttack2 = -1;
    greatShapes.mBody2 = -1;
    new ((void*)&sEnemyIronSoldierGreatParam) EnemyParam(sEnemyIronSoldierGreatModelNames[0], 0, 0, 0, &greatShapes, 0xB);
    sEnemyIronSoldierActionSlotNames.mPtrNumMax = 5;
    sEnemyIronSoldierActionSlotNames.mPtrs = (void**)data_0073F034;
    sEnemyIronSoldierActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyIronSoldierBaseScale;
    if (!baseScale) baseScale = &sEnemyIronSoldierDefaultBaseScale;
    new ((void*)&sEnemyIronSoldierProfile) ActorProfile((s32)&createEnemyIronSoldier, cActorId_EnemyIronSoldier, "EnemyIronSoldier", (sead::PtrArrayImpl*)&sEnemyIronSoldierActionSlotNames, "\223\123\213\205\225\272\216\155(\213\340)" /* 鉄球兵士(金) */, baseScale);
    sEnemyIronSoldierSilverActionSlotNames.mPtrs = (void**)data_0073F29C;
    sEnemyIronSoldierSilverActionSlotNames.mPtrNumMax = 5;
    sEnemyIronSoldierSilverActionSlotNames.mPtrNum = 0;
    f32* silverBaseScale = sEnemyIronSoldierSilverBaseScale;
    if (!silverBaseScale) silverBaseScale = &sEnemyIronSoldierSilverDefaultBaseScale;
    new ((void*)&sEnemyIronSoldierSilverProfile) ActorProfile((s32)&createEnemyIronSoldierSilver, cActorId_EnemyIronSoldierSilver, "EnemyIronSoldierSilver", (sead::PtrArrayImpl*)&sEnemyIronSoldierSilverActionSlotNames, "\223\123\213\205\225\272\216\155(\213\342)" /* 鉄球兵士(銀) */, silverBaseScale);
    sEnemyIronSoldierFireActionSlotNames.mPtrNumMax = 5;
    sEnemyIronSoldierFireActionSlotNames.mPtrs = (void**)data_0073F504;
    sEnemyIronSoldierFireActionSlotNames.mPtrNum = 0;
    f32* fireBaseScale = sEnemyIronSoldierFireBaseScale;
    if (!fireBaseScale) fireBaseScale = &sEnemyIronSoldierFireDefaultBaseScale;
    new ((void*)&sEnemyIronSoldierFireProfile) ActorProfile((s32)&createEnemyIronSoldier, cActorId_EnemyIronSoldierFire, "EnemyIronSoldierFire", (sead::PtrArrayImpl*)&sEnemyIronSoldierFireActionSlotNames, "\223\123\213\205\225\272\216\155(\211\212)" /* 鉄球兵士(炎) */, fireBaseScale);
}

void initEnemyMediumGanonStatics()
{
    EnemyShapeIndices shapes;
    sEnemyMediumGanonTimeouts.mInfiniteLow = -1;
    sEnemyMediumGanonTimeouts.mInfiniteHigh = -1;
    sEnemyMediumGanonTimeouts.mZeroLow = 0;
    sEnemyMediumGanonTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyMediumGanonArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00742480) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00742488) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00742490) sead::SafeString("N_ArrowR_00");
    new ((void*)sEnemyMediumGanonAnimNames) sead::SafeString("A_wait");
    new ((void*)data_007424A0) sead::SafeString("A_walk");
    new ((void*)data_007424A8) sead::SafeString("A_op");
    new ((void*)data_007424B0) sead::SafeString("A_attack_tsuki_st");
    new ((void*)data_007424B8) sead::SafeString("A_attack_tsuki_st_loop");
    new ((void*)data_007424C0) sead::SafeString("A_attack_tsuki_md");
    new ((void*)data_007424C8) sead::SafeString("A_attack_tsuki_md_loop");
    new ((void*)data_007424D0) sead::SafeString("A_attack_tsuki_ed");
    new ((void*)data_007424D8) sead::SafeString("A_attack_tsuki_to_harai");
    new ((void*)data_007424E0) sead::SafeString("A_attack_harai_st");
    new ((void*)data_007424E8) sead::SafeString("A_attack_harai_st_loop");
    new ((void*)data_007424F0) sead::SafeString("A_attack_harai_md");
    new ((void*)data_007424F8) sead::SafeString("A_attack_harai_md_loop");
    new ((void*)data_00742500) sead::SafeString("A_attack_harai_ed");
    new ((void*)data_00742508) sead::SafeString("A_attack_harai2_st");
    new ((void*)data_00742510) sead::SafeString("A_attack_harai2_st_loop");
    new ((void*)data_00742518) sead::SafeString("A_attack_harai2_md");
    new ((void*)data_00742520) sead::SafeString("A_attack_harai2_md_loop");
    new ((void*)data_00742528) sead::SafeString("A_attack_harai2_ed");
    new ((void*)data_00742530) sead::SafeString("A_attack_throw_trident");
    new ((void*)data_00742538) sead::SafeString("A_catch_trident");
    new ((void*)data_00742540) sead::SafeString("A_guard");
    new ((void*)data_00742548) sead::SafeString("A_damage");
    new ((void*)data_00742550) sead::SafeString("A_end");
    new ((void*)data_00742558) sead::SafeString("B_wait");
    new ((void*)data_00742560) sead::SafeString("B_walk");
    new ((void*)data_00742568) sead::SafeString("B_op");
    new ((void*)data_00742570) sead::SafeString("B_rally_shoot");
    new ((void*)data_00742578) sead::SafeString("B_rally_kaeshiL");
    new ((void*)data_00742580) sead::SafeString("B_rally_kaeshiR");
    new ((void*)data_00742588) sead::SafeString("B_rally_shoot_multi");
    new ((void*)data_00742590) sead::SafeString("B_rally_hit");
    new ((void*)data_00742598) sead::SafeString("B_landing");
    new ((void*)data_007425A0) sead::SafeString("B_paint_in");
    new ((void*)data_007425A8) sead::SafeString("B_paint_outL");
    new ((void*)data_007425B0) sead::SafeString("B_paint_outR");
    new ((void*)data_007425B8) sead::SafeString("B_chance");
    new ((void*)data_007425C0) sead::SafeString("B_chance_damage");
    new ((void*)data_007425C8) sead::SafeString("B_paint_out_lastL");
    new ((void*)data_007425D0) sead::SafeString("B_paint_out_lastR");
    new ((void*)data_007425D8) sead::SafeString("B_chance_last");
    new ((void*)data_007425E0) sead::SafeString("B_end");
    new ((void*)data_007425E8) sead::SafeString("B_end_loop");
    new ((void*)sEnemyMediumGanonFlatAnimNames) sead::SafeString("FlatMediumGanonSide_walk");
    new ((void*)data_007425F8) sead::SafeString("FlatMediumGanonSide_run");
    new ((void*)data_00742600) sead::SafeString("FlatMediumGanonSide_damage");
    new ((void*)data_00742608) sead::SafeString("FlatMediumGanonSide_walkguard");
    new ((void*)data_00742610) sead::SafeString("FlatMediumGanonSide_walkguard_md");
    new ((void*)data_00742618) sead::SafeString("FlatMediumGanonSide_walkguard_ed");
    new ((void*)data_00742620) sead::SafeString("FlatMediumGanonSide_attack");
    new ((void*)data_00742628) sead::SafeString("FlatMediumGanonSide_guard1");
    new ((void*)data_00742630) sead::SafeString("FlatMediumGanonSide_guard2");
    new ((void*)data_00742638) sead::SafeString("FlatMediumGanonSide_run_st");
    new ((void*)data_00742640) sead::SafeString("FlatMediumGanonSide_run_end");
    new ((void*)data_00742648) sead::SafeString("FlatMediumGanonSide_wallin");
    new ((void*)sEnemyMediumGanonMaterialAnimNames) sead::SafeString("B_end");
    new ((void*)data_00742658) sead::SafeString("AtoB");
    new ((void*)data_00742660) sead::SafeString("B_wait");
    new ((void*)data_00742668) sead::SafeString("B_ibara_disappear");
    sMediumGanonFlatTextureWidth = 0x100;
    sMediumGanonFlatTextureHeight = 0x100;
    sMediumGanonCameraFocusOffset.x = 0.0f;
    sMediumGanonCameraFocusOffset.y = 0.0f;
    sMediumGanonCameraFocusOffset.z = -2.0f;
    sMediumGanonMaxLookAngle = degToAngle(45.0f);
    s32 degrees2 = degToAngle(2.0f);
    sMediumGanonLookTurnSpeed = degrees2;
    sMediumGanonFrontAngle = degToAngle(120.0f);
    sMediumGanonWarpTurnSpeed = degrees2;
    sMediumGanonFloatPhaseSpeed = degToAngle(7.0f);
    sMediumGanonBallOffset.x = 0.75f;
    sMediumGanonBallOffset.y = -1.2f;
    sMediumGanonBallOffset.z = 0.0f;
    s32 degrees60 = degToAngle(60.0f);
    data_0070AD50 = degrees60;
    s32 degrees14 = degToAngle(14.0f);
    sMediumGanonWallWalkPhaseSpeed = degrees14;
    s32 degrees20 = degToAngle(20.0f);
    sMediumGanonFirstWallAttackRange = degrees20;
    sMediumGanonPlayerAngleSpeed = degrees20;
    sMediumGanonWaitAngleRange = degToAngle(90.0f);
    sMediumGanonLastPlayerAngleSpeed = degrees20;
    sMediumGanonLastWaitAngleRange = degToAngle(100.0f);
    sMediumGanonLastWallAttackRange = degrees20;
    sMediumGanonWallAttackRange = degrees60;
    sMediumGanonWallAttackPhaseSpeed = degrees14;
    data_0070AD78 = degrees60;
    sMediumGanonArmTwist = degToAngle(-20.0f);
    sMediumGanonBodyStart.x = 0.0f;
    sMediumGanonBodyStart.y = 3.0f;
    sMediumGanonBodyStart.z = 0.5f;
    sMediumGanonBodyEnd.x = 0.0f;
    sMediumGanonBodyEnd.y = -1.0f;
    sMediumGanonBodyEnd.z = 0.0f;
    sMediumGanonExtraSphereOffset.x = 0.0f;
    sMediumGanonExtraSphereOffset.y = 1.0f;
    sMediumGanonExtraSphereOffset.z = -2.0f;
    sMediumGanonShakeTurnSpeed = degToAngle(-160.0f);
    sMediumGanonRushEffectAngle = degToAngle(16.0f);
    sMediumGanonShadowParams[0].x = 0.0f;
    sMediumGanonShadowParams[0].y = 0.0f;
    sMediumGanonShadowParams[0].z = -0.3f;
    sMediumGanonShadowParams[1].x = 0.0f;
    sMediumGanonShadowParams[1].y = 0.0f;
    sMediumGanonShadowParams[1].z = 1.0f;
    sMediumGanonShadowParams[2].x = 3.8f;
    sMediumGanonShadowParams[2].y = 10.0f;
    sMediumGanonShadowParams[2].z = 3.8f;
    sMediumGanonShadowParams[3].x = -0.25f;
    sMediumGanonShadowParams[3].y = 0.0f;
    sMediumGanonShadowParams[3].z = 0.0f;
    sMediumGanonShadowParams[4].x = 1.0f;
    sMediumGanonShadowParams[4].y = 0.0f;
    sMediumGanonShadowParams[4].z = 0.0f;
    sMediumGanonShadowParams[5].x = 1.5f;
    sMediumGanonShadowParams[5].y = 10.0f;
    sMediumGanonShadowParams[5].z = 2.0f;
    sMediumGanonShadowParams[6].x = 0.0f;
    sMediumGanonShadowParams[6].y = 0.0f;
    sMediumGanonShadowParams[6].z = 0.0f;
    sMediumGanonShadowParams[7].x = 1.0f;
    sMediumGanonShadowParams[7].y = 0.0f;
    sMediumGanonShadowParams[7].z = 0.0f;
    sMediumGanonShadowParams[8].x = 1.0f;
    sMediumGanonShadowParams[8].y = 10.0f;
    sMediumGanonShadowParams[8].z = 1.5f;
    sMediumGanonShadowParams[9].x = 0.0f;
    sMediumGanonShadowParams[9].y = 0.0f;
    sMediumGanonShadowParams[9].z = 0.0f;
    sMediumGanonShadowParams[10].x = 1.0f;
    sMediumGanonShadowParams[10].y = 0.0f;
    sMediumGanonShadowParams[10].z = 0.0f;
    sMediumGanonShadowParams[11].x = 1.0f;
    sMediumGanonShadowParams[11].y = 10.0f;
    sMediumGanonShadowParams[11].z = 1.0f;
    sMediumGanonShadowParams[12].x = 0.0f;
    sMediumGanonShadowParams[12].y = 0.0f;
    sMediumGanonShadowParams[12].z = 0.0f;
    sMediumGanonShadowParams[13].x = -1.0f;
    sMediumGanonShadowParams[13].y = 0.0f;
    sMediumGanonShadowParams[13].z = 0.0f;
    sMediumGanonShadowParams[14].x = 1.5f;
    sMediumGanonShadowParams[14].y = 10.0f;
    sMediumGanonShadowParams[14].z = 2.0f;
    sMediumGanonShadowParams[15].x = 0.0f;
    sMediumGanonShadowParams[15].y = 0.0f;
    sMediumGanonShadowParams[15].z = 0.0f;
    sMediumGanonShadowParams[16].x = -1.0f;
    sMediumGanonShadowParams[16].y = 0.0f;
    sMediumGanonShadowParams[16].z = 0.0f;
    sMediumGanonShadowParams[17].x = 1.0f;
    sMediumGanonShadowParams[17].y = 10.0f;
    sMediumGanonShadowParams[17].z = 1.5f;
    sMediumGanonShadowParams[18].x = 0.0f;
    sMediumGanonShadowParams[18].y = 0.0f;
    sMediumGanonShadowParams[18].z = 0.0f;
    sMediumGanonShadowParams[19].x = -1.0f;
    sMediumGanonShadowParams[19].y = 0.0f;
    sMediumGanonShadowParams[19].z = 0.0f;
    sMediumGanonShadowParams[20].x = 1.0f;
    sMediumGanonShadowParams[20].y = 10.0f;
    sMediumGanonShadowParams[20].z = 1.0f;
    sMediumGanonDie1stCameraOffset.x = 0.0f;
    sMediumGanonDie1stCameraOffset.y = 0.0f;
    sMediumGanonDie1stCameraOffset.z = -1.5f;
    sMediumGanonAppear2ndCameraOffset.x = 0.0f;
    sMediumGanonAppear2ndCameraOffset.y = 0.0f;
    sMediumGanonAppear2ndCameraOffset.z = -1.2f;
    sMediumGanonAppear2ndCameraAngle = degToAngle(55.0f);
    sMediumGanonDie2ndCameraAngle = degToAngle(65.0f);
    sMediumGanonDie2ndCameraOffset.x = 0.0f;
    sMediumGanonDie2ndCameraOffset.y = 0.0f;
    sMediumGanonDie2ndCameraOffset.z = -1.5f;
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyMediumGanonParam) EnemyParam("MediumGanon", 5, 1, 0, &shapes, 0xB);
    sEnemyMediumGanonActionSlotNames.mPtrNumMax = 5;
    sEnemyMediumGanonActionSlots = (const char**)data_0074221C;
    sEnemyMediumGanonActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyMediumGanonBaseScale;
    if (!baseScale) baseScale = &sEnemyMediumGanonDefaultBaseScale;
    new ((void*)&sEnemyMediumGanonProfile) ActorProfile((s32)&createEnemyMediumGanon, cActorId_EnemyMediumGanon, "EnemyMediumGanon", (sead::PtrArrayImpl*)&sEnemyMediumGanonActionSlotNames, "\203\201\203\146\203\102\203\105\203\200\203\113\203\155\203\223\201\151\223\107\201\152" /* メディウムガノン（敵） */, baseScale);
    const char* p = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("WarpIn"))->cstr();
    s32 ptrNum = sEnemyMediumGanonActionSlotNames.mPtrNum;
    const char* warpInName = p;
    if (ptrNum < sEnemyMediumGanonActionSlotNames.mPtrNumMax) {
        const char**sEnemyMediumGanonActionSlots2 = sEnemyMediumGanonActionSlots;
        sEnemyMediumGanonActionSlotNames.mPtrNum = ptrNum + 1;
        sEnemyMediumGanonActionSlots2[ptrNum] = warpInName;
    }
    const char* p3 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("WarpOut"))->cstr();
    s32 ptrNum2 = sEnemyMediumGanonActionSlotNames.mPtrNum;
    const char* warpOutName = p3;
    if (ptrNum2 < sEnemyMediumGanonActionSlotNames.mPtrNumMax) {
        const char**sEnemyMediumGanonActionSlots3 = sEnemyMediumGanonActionSlots;
        sEnemyMediumGanonActionSlotNames.mPtrNum = ptrNum2 + 1;
        sEnemyMediumGanonActionSlots3[ptrNum2] = warpOutName;
    }
    const char* p5 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("WarpInDark"))->cstr();
    s32 ptrNum3 = sEnemyMediumGanonActionSlotNames.mPtrNum;
    const char* warpInDarkName = p5;
    if (ptrNum3 < sEnemyMediumGanonActionSlotNames.mPtrNumMax) {
        const char**sEnemyMediumGanonActionSlots4 = sEnemyMediumGanonActionSlots;
        sEnemyMediumGanonActionSlotNames.mPtrNum = ptrNum3 + 1;
        sEnemyMediumGanonActionSlots4[ptrNum3] = warpInDarkName;
    }
    const char* p7 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("WarpOutDark"))->cstr();
    s32 ptrNum4 = sEnemyMediumGanonActionSlotNames.mPtrNum;
    const char* warpOutDarkName = p7;
    if (ptrNum4 < sEnemyMediumGanonActionSlotNames.mPtrNumMax) {
        const char**sEnemyMediumGanonActionSlots5 = sEnemyMediumGanonActionSlots;
        sEnemyMediumGanonActionSlotNames.mPtrNum = ptrNum4 + 1;
        sEnemyMediumGanonActionSlots5[ptrNum4] = warpOutDarkName;
    }
    const char* p9 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("ChargeTsuki"))->cstr();
    s32 ptrNum5 = sEnemyMediumGanonActionSlotNames.mPtrNum;
    const char* chargeTsukiName = p9;
    if (ptrNum5 < sEnemyMediumGanonActionSlotNames.mPtrNumMax) {
        const char**sEnemyMediumGanonActionSlots6 = sEnemyMediumGanonActionSlots;
        sEnemyMediumGanonActionSlotNames.mPtrNum = ptrNum5 + 1;
        sEnemyMediumGanonActionSlots6[ptrNum5] = chargeTsukiName;
    }
}

void initEnemySoldierShapeStatics()
{
    EnemyShapeIndices shapes;
    sEnemySoldierShapeTimeouts.mInfiniteLow = -1;
    sEnemySoldierShapeTimeouts.mInfiniteHigh = -1;
    sEnemySoldierShapeTimeouts.mZeroLow = 0;
    sEnemySoldierShapeTimeouts.mZeroHigh = 0;
    new ((void*)sEnemySoldierAnimNames) sead::SafeString("wait00");
    new ((void*)data_0074B604) sead::SafeString("walk00");
    new ((void*)data_0074B60C) sead::SafeString("walk01");
    new ((void*)data_0074B614) sead::SafeString("find00");
    new ((void*)data_0074B61C) sead::SafeString("kamae00");
    new ((void*)data_0074B624) sead::SafeString("damage00");
    new ((void*)data_0074B62C) sead::SafeString("dead_front_st00");
    new ((void*)data_0074B634) sead::SafeString("dead_front_ed00");
    new ((void*)data_0074B63C) sead::SafeString("dead_back_st00");
    new ((void*)data_0074B644) sead::SafeString("dead_back_ed00");
    new ((void*)data_0074B64C) sead::SafeString("fall00");
    new ((void*)data_0074B654) sead::SafeString("piyopiyo00");
    new ((void*)data_0074B65C) sead::SafeString("spear_throw00");
    sSoldierWalkSteps[0].x = 0.0f;
    sSoldierWalkSteps[0].y = 0.7f;
    sSoldierWalkSteps[0].z = 0.7f;
    sSoldierWalkSteps[1].x = 0.7f;
    sSoldierWalkSteps[1].y = 0.7f;
    sSoldierWalkSteps[1].z = 0.0f;
    sSoldierWalkSteps[2].x = 0.0f;
    sSoldierWalkSteps[2].y = 0.7f;
    sSoldierWalkSteps[2].z = -0.7f;
    sSoldierWalkSteps[3].x = -0.7f;
    sSoldierWalkSteps[3].y = 0.7f;
    sSoldierWalkSteps[3].z = 0.0f;
    sSoldierViewAngle = 0x20000000;
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mAttack2 = -1;
    shapes.mBody2 = -1;
    new ((void*)&sEnemySoldierParam) EnemyParam(1, 1, 0, 0, &shapes, 0xB);
    sGrassEnemyActorIds[0] = cActorId_EnemySoldierGreen;
    sGrassEnemyActorIds[1] = cActorId_EnemySoldierBlue;
    sGrassEnemyActorIds[2] = cActorId_EnemySoldierDagger;
    sGrassEnemyActorIds[3] = cActorId_EnemySoldierGreenSpear;
    sGrassEnemyActorIds[4] = cActorId_EnemySoldierRedSpear;
    sGrassEnemyActorIds[5] = cActorId_EnemyShooterArrow;
    sGrassEnemyActorIds[6] = cActorId_EnemyShooterSpear;
    sGrassEnemyActorIds[7] = cActorId_EnemyMoriblinSword;
    sGrassEnemyActorIds[8] = cActorId_EnemyMoriblinSpear;
    sGrassEnemyActorIds[9] = cActorId_EnemyMoriblinShooterSpear;
    sGrassEnemyActorIds[10] = cActorId_EnemyTarosBlue;
    sGrassEnemyActorIds[11] = cActorId_EnemyTarosRed;
    sGrassEnemyActorIds[12] = cActorId_EnemySoldierGreat;
    sGrassEnemyActorIds[13] = cActorId_EnemyShooterGreat;
}

void initEnemySoldierBombStatics()
{
    EnemyShapeIndices shapes;
    sEnemySoldierBombTimeouts.mInfiniteLow = -1;
    sEnemySoldierBombTimeouts.mInfiniteHigh = -1;
    sEnemySoldierBombTimeouts.mZeroLow = 0;
    sEnemySoldierBombTimeouts.mZeroHigh = 0;
    sEnemySoldierBombActionSlotNames.mPtrs = (void**)data_0074B720;
    sEnemySoldierBombActionSlotNames.mPtrNumMax = 5;
    sEnemySoldierBombActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemySoldierBombBaseScale;
    if (!baseScale) baseScale = &sEnemySoldierBombDefaultBaseScale;
    new ((void*)&sEnemySoldierBombProfile) ActorProfile((s32)&createEnemySoldierBomb, cActorId_EnemySoldierBomb, "EnemySoldierBomb", (sead::PtrArrayImpl*)&sEnemySoldierBombActionSlotNames, "\203\157\203\116\203\137\203\223\225\272\216\155" /* バクダン兵士 */, baseScale);
    new ((void*)sEnemySoldierBombAnimNames) sead::SafeString("bomb_walk00");
    new ((void*)data_0074B984) sead::SafeString("bomb_walk01");
    new ((void*)data_0074B98C) sead::SafeString("bomb_wait00");
    new ((void*)data_0074B994) sead::SafeString("bomb_wait01");
    new ((void*)data_0074B99C) sead::SafeString("bomb_find00");
    new ((void*)data_0074B9A4) sead::SafeString("bomb_kamae00");
    new ((void*)data_0074B9AC) sead::SafeString("bomb_throw00");
    new ((void*)data_0074B9B4) sead::SafeString("bomb_fall00");
    new ((void*)data_0074B9BC) sead::SafeString("bomb_damage00");
    new ((void*)data_0074B9C4) sead::SafeString("bomb_dead_st00");
    new ((void*)data_0074B9CC) sead::SafeString("bomb_dead_ed00");
    new ((void*)data_0074B9D4) sead::SafeString("bomb_piyopiyo00");
    new ((void*)&sEnemySoldierBombHandName) sead::SafeString("Lhand");
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemySoldierBombParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
}

void initTimeouts_005E08A0()
{
    sTimeouts_0070B698.mInfiniteLow = -1;
    sTimeouts_0070B698.mInfiniteHigh = -1;
    sTimeouts_0070B698.mZeroLow = 0;
    sTimeouts_0070B698.mZeroHigh = 0;
}

void initTimeouts_005E08CC()
{
    sTimeouts_0070B6A8.mInfiniteLow = -1;
    sTimeouts_0070B6A8.mInfiniteHigh = -1;
    sTimeouts_0070B6A8.mZeroLow = 0;
    sTimeouts_0070B6A8.mZeroHigh = 0;
}

void initTimeouts_005E08F8()
{
    sTimeouts_0070B6B8.mInfiniteLow = -1;
    sTimeouts_0070B6B8.mInfiniteHigh = -1;
    sTimeouts_0070B6B8.mZeroLow = 0;
    sTimeouts_0070B6B8.mZeroHigh = 0;
    new ((void*)sArrowPaneNames17) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0074F1AC) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0074F1B4) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0074F1BC) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initTimeouts_005E09A8()
{
    sTimeouts_0070B740.mInfiniteLow = -1;
    sTimeouts_0070B740.mInfiniteHigh = -1;
    sTimeouts_0070B740.mZeroLow = 0;
    sTimeouts_0070B740.mZeroHigh = 0;
    new ((void*)sArrowPaneNames24) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0074F4F4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0074F4FC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0074F504) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initTimeouts_005E0A58()
{
    sTimeouts_0070B918.mInfiniteLow = -1;
    sTimeouts_0070B918.mInfiniteHigh = -1;
    sTimeouts_0070B918.mZeroLow = 0;
    sTimeouts_0070B918.mZeroHigh = 0;
}

void initModelTextureStatics()
{
    sModelTextureTimeouts.mInfiniteLow = -1;
    sModelTextureTimeouts.mInfiniteHigh = -1;
    sModelTextureTimeouts.mZeroLow = 0;
    sModelTextureTimeouts.mZeroHigh = 0;
    data_0074F6C0 = 0.0f;
    data_0074F6C4 = 0.0f;
    data_0074F6C8 = 0.0f;
    data_0074F6CC = 0.0f;
    data_0070BBF8 = degToAngle(180.0f);
    sModelTextureCenter.x = 0.0f;
    sModelTextureCenter.y = 0.89f;
    sModelTextureCenter.z = 0.0f;
}

void initMiniGameRSCrowlyStatics()
{
    EnemyShapeIndices shapes;
    sMiniGameRSCrowlyTimeouts.mInfiniteLow = -1;
    sMiniGameRSCrowlyTimeouts.mInfiniteHigh = -1;
    sMiniGameRSCrowlyTimeouts.mZeroLow = 0;
    sMiniGameRSCrowlyTimeouts.mZeroHigh = 0;
    new ((void*)sMiniGameRSCrowlyArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0076F380) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0076F388) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0076F390) sead::SafeString("N_ArrowR_00");
    new ((void*)sMiniGameRSCrowlyAnimNames) sead::SafeString("wait");
    new ((void*)data_0076F3A0) sead::SafeString("fly");
    new ((void*)data_0076F3A8) sead::SafeString("fly");
    new ((void*)data_0076F3B0) sead::SafeString("damage");
    new ((void*)data_0076F3B8) sead::SafeString("dead");
    new ((void*)data_0076F3C0) sead::SafeString("piyopiyo");
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sMiniGameRSCrowlyParam) EnemyParam(0, 0, 0, 0, &shapes, 0xB);
    sMiniGameRSCrowlyActionSlotNames.mPtrNumMax = 5;
    sMiniGameRSCrowlyActionSlotNames.mPtrs = (void**)data_0076F11C;
    sMiniGameRSCrowlyActionSlotNames.mPtrNum = 0;
    f32* baseScale = sMiniGameRSCrowlyBaseScale;
    if (!baseScale) baseScale = &sMiniGameRSCrowlyDefaultBaseScale;
    new ((void*)&sMiniGameRSCrowlyProfile) ActorProfile((s32)&createMiniGameRSCrowly, cActorId_MiniGameRSCrowly, "MiniGameRSCrowly", (sead::PtrArrayImpl*)&sMiniGameRSCrowlyActionSlotNames, "\203\130\203\136\203\127\203\101\203\200\227\160\203\116\203\215\203\105\203\212\201\133" /* スタジアム用クロウリー */, baseScale);
}
