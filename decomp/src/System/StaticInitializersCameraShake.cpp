#include "System/StaticInitializersCameraShake.hpp"

#include "Actor/ActorFactories5.hpp"
#include "Actor/ActorFactories6.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/EnemyKnuckleMasterStates.hpp"
#include "Actor/Boss/EnemySandBossChildParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjJewelRockBullet.hpp"
#include "Actor/Boss/ObjMediumGanonBallStates.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/GetItemModelParts.hpp"
#include "Gfx/RenderStateCommands.hpp"
#include "Hud/LiverBlueCounter.hpp"
#include "Hud/LiverCounterParts.hpp"
#include "Hud/LiverPurpleCounter.hpp"
#include "Hud/LiverYellowCounter.hpp"
#include "Hud/MiniGameTextParts.hpp"
#include "Hud/RupeeCounterParts.hpp"
#include "Input/ControllerBaseParts.hpp"
#include "Library/EmitterComplexCalc.hpp"
#include "Library/GxCommands.hpp"
#include "Math/Angle.hpp"
#include "Menu/DestinationIcon.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/LinkCheckerParts.hpp"
#include "Menu/PinParts.hpp"
#include "Menu/RaceGoalIcon.hpp"
#include "Menu/SelectButtonBase.hpp"
#include "Menu/SelectFrameParts.hpp"
#include "Menu/SelectPowerUp.hpp"
#include "Menu/SelectWarpPointParts.hpp"
#include "Menu/SellKimoTextSearcher.hpp"
#include "Menu/TimeUp.hpp"
#include "Raw.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays1.hpp"
#include "System/StaticArrays10.hpp"
#include "System/StaticArrays19.hpp"
#include "System/StaticArrays2.hpp"
#include "System/StaticArrays20.hpp"
#include "System/StaticArrays3.hpp"
#include "System/StaticArrays5.hpp"
#include "System/StaticArrays9.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern f32 sEnemyKnuckleMasterDefaultBaseScale;
extern f32 sEnemySandBossChildDefaultBaseScale;
extern u8 data_006A1F64[];
extern TimeoutConstants sCameraShakeTimeouts;
extern TimeoutConstants sShadowLinkMedalsTimeouts;
extern TimeoutConstants sEventPlayerTimeouts;
extern f32* sEnemyKnuckleMasterBaseScale;
extern TimeoutConstants sEnemyKnuckleMasterTimeouts;
extern f32* sEnemySandBossChildBaseScale;
extern TimeoutConstants sEnemySandBossChildTimeouts;
extern TimeoutConstants sMojJewelRockCandleTimeouts;
extern TimeoutConstants sMojWaterMoveStatueTimeouts;
extern TimeoutConstants sTalkerTimeouts;
extern TimeoutConstants sObjJewelRockBulletTimeouts;
extern TimeoutConstants sObjMediumGanonBallTimeouts;
extern TimeoutConstants sPlayerMgrTimeouts;
extern TimeoutConstants sPlayerCollidersTimeouts;
extern TimeoutConstants sPlayerActionTimeouts;
extern s32 data_00710F94;
extern TimeoutConstants sGetItemModelParamTimeouts;
extern TimeoutConstants sPlayerStateDamageTimeouts;
extern TimeoutConstants sPlayerStateFireRodTimeouts;
extern TimeoutConstants sPlayerStateSandRodTimeouts;
extern TimeoutConstants sPlayerStateTornadeTimeouts;
extern TimeoutConstants sTimeouts_00711F10;
extern TimeoutConstants sTimeouts_007124E0;
extern TimeoutConstants sTimeouts_00712578;
extern TimeoutConstants sTagActivateCheckerTimeouts;
extern TimeoutConstants sTimeouts_007131F0;
extern TimeoutConstants sTimeouts_007132C0;
extern TimeoutConstants sTimeouts_007133C0;
extern TimeoutConstants sLiverCounterTimeouts;
extern sead::SafeString sLiverCounterSEName;
extern TimeoutConstants sRupeeCounterTimeouts;
extern TimeoutConstants sTimeouts_00713588;
extern TimeoutConstants sLoadIconTimeouts;
extern TimeoutConstants sTimeUpTimeouts;
extern TimeoutConstants sLinkCheckerTimeouts;
extern TimeoutConstants sPinTimeouts;
extern TimeoutConstants sMiniGameTextTimeouts;
extern TimeoutConstants sItemGuideTimeouts;
extern TimeoutConstants sSelectFrameTimeouts;
extern TimeoutConstants sSellKimoTimeouts;
extern TimeoutConstants sSelectWarpPointTimeouts;
extern TimeoutConstants sItemIconTimeouts;
extern u8 data_0071440C;
extern u8 data_00714414;
extern u8 data_0071441C;
extern u8 data_00714424;
extern u8 data_0071442C;
extern u8 data_00714434;
extern u8 data_0071443C;
extern u8 data_00714444;
extern u8 data_0071444C;
extern u8 data_00714454;
extern u8 data_0071445C;
extern u8 data_00714464;
extern u8 data_0071446C;
extern u8 data_00714474;
extern u8 data_0071447C;
extern u8 data_00714484;
extern u8 data_0071448C;
extern u8 data_00714494;
extern u8 data_0071449C;
extern u8 data_007144A4;
extern u8 data_007144AC;
extern u8 data_007144B4;
extern u8 data_007144BC;
extern u8 data_007144C4;
extern u8 data_007144CC;
extern u8 data_007144D4;
extern u8 data_007144DC;
extern u8 data_007144E4;
extern u8 data_007144EC;
extern u8 data_007144F4;
extern u8 data_007144FC;
extern TimeoutConstants sBossEventTimeouts;
extern TimeoutConstants sTimeouts_00714790;
extern TimeoutConstants sTimeouts_00714A80;
extern TimeoutConstants sTimeouts_00714AF8;
extern TimeoutConstants sTimeouts_00714B08;
extern TimeoutConstants sAudioPlayerTimeouts;
extern sead::SafeString sAudioPlayerName;
extern TimeoutConstants sAudioSystemTimeouts;
extern sead::SafeString sAudioSystemName;
extern TimeoutConstants sControllerBaseTimeouts;
extern TimeoutConstants sTimeouts_00715008;
extern TimeoutConstants sFrameBufferCtrTimeouts;
extern TimeoutConstants sTimeouts_007152C0;
extern TimeoutConstants sTimeouts_007159B8;
extern TimeoutConstants sRegexNfaBuilderTimeouts;
extern TimeoutConstants sParticleRendererTimeouts;
extern TimeoutConstants sTimeouts_007162A0;
extern TimeoutConstants sTimeouts_007162B0;
extern TimeoutConstants sTimeouts_00716470;
extern TimeoutConstants sTimeouts_00716608;
extern TimeoutConstants sTimeouts_00716770;
extern TimeoutConstants sTimeouts_00722A98;
extern TimeoutConstants sTimeouts_007256E0;
extern TimeoutConstants sTimeouts_00725878;
extern ActionSlotNames sEnemyKnuckleMasterActionSlotNames;
extern u8 data_00740674[];
extern ActorProfile sEnemyKnuckleMasterProfile;
extern ActionSlotNames sEnemySandBossChildActionSlotNames;
extern u8 data_00746844[];
extern ActorProfile sEnemySandBossChildProfile;
extern u8 data_00746AA8[];
extern u8 data_00746AB0[];
extern u8 data_00746AB8[];
extern ActionSlotNames sMojJewelRockCandleActionSlotNames;
extern u8 data_00758D94[];
extern ActorProfile sMojJewelRockCandleProfile;
extern u8 data_00758FF8[];
extern u8 data_00759000[];
extern ActionSlotNames sMojWaterMoveStatueActionSlotNames;
extern u8 data_00765B24[];
extern ActorProfile sMojWaterMoveStatueProfile;
extern u8 data_0076EDB0[];
extern u8 data_0076EDB8[];
extern u8 data_0076EDC0[];
extern ActionSlotNames sObjJewelRockBulletActionSlotNames;
extern u8 data_00789490[];
extern ActorProfile sObjJewelRockBulletProfile;
extern ActionSlotNames sObjMediumGanonBallActionSlotNames;
extern u8 data_0078B838[];
extern ActorProfile sObjMediumGanonBallProfile;
extern u8 data_00796044[];
extern u8 data_0079604C[];
extern u8 data_00796054[];
extern u8 data_00796454[];
extern u8 data_0079645C[];
extern u8 data_00796464[];
extern ActionSlotNames sTagActivateCheckerActionSlotNames;
extern u8 data_00796838[];
extern ActorProfile sTagActivateCheckerProfile;
extern ActionSlotNames sTagActivateOnEventCheckerActionSlotNames;
extern u8 data_00796AA0[];
extern ActorProfile sTagActivateOnEventCheckerProfile;
extern u8 data_0079BA5C[];
extern u8 data_0079BA64[];
extern u8 data_0079BA6C[];
extern u8 data_0079BA7C[];
extern u8 data_0079BA84[];
extern u8 data_0079BA8C[];
extern u8 data_0079BD9C[];
extern u8 data_0079BDA4[];
extern u8 data_0079BDAC[];
extern u8 data_0079BDB4[];
extern u8 data_0079BDBC[];
extern u8 data_0079BDCC[];
extern u8 data_0079BDD4[];
extern u8 data_0079BDDC[];
extern u8 data_0079BDE4[];
extern u8 data_0079BDEC[];
extern u8 data_0079BDFC[];
extern u8 data_0079BE04[];
extern u8 data_0079BE0C[];
extern u8 data_0079BE14[];
extern u8 data_0079BE1C[];
extern u8 data_0079C38C[];
extern u8 data_0079C394[];
extern u8 data_0079C39C[];
extern u8 data_0079C3CC[];
extern u8 data_0079C3D4[];
extern u8 data_0079C3DC[];
extern u8 data_0079C4F4[];
extern u8 data_0079C4FC[];
extern u8 data_0079C504[];
extern u8 data_0079C514[];
extern u8 data_0079C51C[];
extern u8 data_0079C524[];
extern u8 data_0079C52C[];
extern u8 data_0079C784[];
extern u8 data_0079C78C[];
extern u8 data_0079C794[];
extern u8 data_0079C7A4[];
extern u8 data_0079C7AC[];
extern u8 data_0079C7BC[];
extern u8 data_0079C7CC[];
extern u8 data_0079C7D4[];
extern u8 data_0079C7DC[];
extern u8 data_0079C844[];
extern u8 data_0079C84C[];
extern u8 data_0079C854[];
extern u8 data_0079CAA0[];
extern u8 data_0079CAA8[];
extern u8 data_0079CAB0[];

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initCameraShakeStatics()
{
    sCameraShakeTimeouts.mInfiniteLow = -1;
    sCameraShakeTimeouts.mInfiniteHigh = -1;
    sCameraShakeTimeouts.mZeroLow = 0;
    sCameraShakeTimeouts.mZeroHigh = 0;
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initShadowLinkMedalsStatics()
{
    sShadowLinkMedalsTimeouts.mInfiniteLow = -1;
    sShadowLinkMedalsTimeouts.mInfiniteHigh = -1;
    sShadowLinkMedalsTimeouts.mZeroLow = 0;
    sShadowLinkMedalsTimeouts.mZeroHigh = 0;
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initEventPlayerStatics()
{
    sEventPlayerTimeouts.mInfiniteLow = -1;
    sEventPlayerTimeouts.mInfiniteHigh = -1;
    sEventPlayerTimeouts.mZeroLow = 0;
    sEventPlayerTimeouts.mZeroHigh = 0;
}

void initEnemyKnuckleMasterStatics()
{
    EnemyShapeIndices shapes;
    sEnemyKnuckleMasterTimeouts.mInfiniteLow = -1;
    sEnemyKnuckleMasterTimeouts.mInfiniteHigh = -1;
    sEnemyKnuckleMasterTimeouts.mZeroLow = 0;
    sEnemyKnuckleMasterTimeouts.mZeroHigh = 0;
    sEnemyKnuckleMasterActionSlotNames.mPtrNumMax = 5;
    sEnemyKnuckleMasterActionSlotNames.mPtrs = (void**)data_00740674;
    sEnemyKnuckleMasterActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemyKnuckleMasterBaseScale;
    if (!baseScale) baseScale = &sEnemyKnuckleMasterDefaultBaseScale;
    new ((void*)&sEnemyKnuckleMasterProfile) ActorProfile((s32)&createEnemyKnuckleMaster, cActorId_EnemyKnuckleMaster, "EnemyKnuckleMaster", (sead::PtrArrayImpl*)&sEnemyKnuckleMasterActionSlotNames, "\203\151\203\142\203\116\203\213\203\175\203\130\203\136\201\133" /* ナックルマスター */, baseScale);
    sEnemyKnuckleMasterAreaOffset.x = 0.2f;
    sEnemyKnuckleMasterAreaOffset.y = 0.0f;
    sEnemyKnuckleMasterAreaOffset.z = 1.4f;
    shapes.mAttack = 0;
    shapes.mBody = 1;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyKnuckleMasterParam) EnemyParam(4, 1, 0, 0, &shapes, 0xB);
}

void initEnemySandBossChildStatics()
{
    EnemyShapeIndices shapes;
    sEnemySandBossChildTimeouts.mInfiniteLow = -1;
    sEnemySandBossChildTimeouts.mInfiniteHigh = -1;
    sEnemySandBossChildTimeouts.mZeroLow = 0;
    sEnemySandBossChildTimeouts.mZeroHigh = 0;
    new ((void*)sEnemySandBossChildAnimNames) sead::SafeString("fly_st");
    new ((void*)data_00746AA8) sead::SafeString("fly");
    new ((void*)data_00746AB0) sead::SafeString("damage");
    new ((void*)data_00746AB8) sead::SafeString("piyopiyo");
    sEnemySandBossChildTurnSpeed = degToAngle(18.0f);
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemySandBossChildParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
    sEnemySandBossChildActionSlotNames.mPtrNumMax = 5;
    sEnemySandBossChildActionSlotNames.mPtrs = (void**)data_00746844;
    sEnemySandBossChildActionSlotNames.mPtrNum = 0;
    f32* baseScale = sEnemySandBossChildBaseScale;
    if (!baseScale) baseScale = &sEnemySandBossChildDefaultBaseScale;
    new ((void*)&sEnemySandBossChildProfile) ActorProfile((s32)(ActorBase* (*)(ActorParam*))&createEnemySandBossChild, cActorId_EnemySandBossChild, "EnemySandBossChild", (sead::PtrArrayImpl*)&sEnemySandBossChildActionSlotNames, "\215\273\224\231\202\314\220\137\223\141\203\173\203\130\201\151\216\161\201\152" /* 砂漠の神殿ボス（子） */, baseScale);
}

void initMojJewelRockCandleStatics()
{
    sMojJewelRockCandleTimeouts.mInfiniteLow = -1;
    sMojJewelRockCandleTimeouts.mInfiniteHigh = -1;
    sMojJewelRockCandleTimeouts.mZeroLow = 0;
    sMojJewelRockCandleTimeouts.mZeroHigh = 0;
    new ((void*)sMojJewelRockCandleMaterialAnimNames) sead::SafeString("fade1");
    new ((void*)data_00758FF8) sead::SafeString("fade2");
    new ((void*)data_00759000) sead::SafeString("fade3");
    sMojJewelRockCandleActionSlotNames.mPtrNum = 0;
    sMojJewelRockCandleActionSlotNames.mPtrNumMax = 5;
    sMojJewelRockCandleActionSlotNames.mPtrs = (void**)data_00758D94;
    new ((void*)&sMojJewelRockCandleProfile) ActorProfile((s32)&createMojJewelRockCandle, cActorId_MojJewelRockCandle, "MojJewelRockCandle", (sead::PtrArrayImpl*)&sMojJewelRockCandleActionSlotNames, "\203\127\203\205\203\107\203\213\203\215\203\142\203\116\202\314\230\130\220\103" /* ジュエルロックの蝋燭 */, NULL);
}

void initMojWaterMoveStatueStatics()
{
    sMojWaterMoveStatueTimeouts.mInfiniteLow = -1;
    sMojWaterMoveStatueTimeouts.mInfiniteHigh = -1;
    sMojWaterMoveStatueTimeouts.mZeroLow = 0;
    sMojWaterMoveStatueTimeouts.mZeroHigh = 0;
    sMojWaterMoveStatueMaxAxisAngle = degToAngle(45.0f);
    sMojWaterMoveStatueActionSlotNames.mPtrNum = 0;
    sMojWaterMoveStatueActionSlotNames.mPtrNumMax = 5;
    sMojWaterMoveStatueActionSlotNames.mPtrs = (void**)data_00765B24;
    new ((void*)&sMojWaterMoveStatueProfile) ActorProfile((s32)&createMojWaterMoveStatue, cActorId_MojWaterMoveStatue, "MojWaterMoveStatue", (sead::PtrArrayImpl*)&sMojWaterMoveStatueActionSlotNames, "\211\237\202\265\210\370\202\253\226\330\221\234" /* 押し引き木像 */, NULL);
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initTalkerStatics()
{
    sTalkerTimeouts.mInfiniteLow = -1;
    sTalkerTimeouts.mInfiniteHigh = -1;
    sTalkerTimeouts.mZeroLow = 0;
    sTalkerTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames48) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0076EDB0) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0076EDB8) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0076EDC0) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initObjJewelRockBulletStatics()
{
    sObjJewelRockBulletTimeouts.mInfiniteLow = -1;
    sObjJewelRockBulletTimeouts.mInfiniteHigh = -1;
    sObjJewelRockBulletTimeouts.mZeroLow = 0;
    sObjJewelRockBulletTimeouts.mZeroHigh = 0;
    sJewelRockBulletMaxPitch = degToAngle(30.0f);
    sObjJewelRockBulletActionSlotNames.mPtrNum = 0;
    sObjJewelRockBulletActionSlotNames.mPtrNumMax = 5;
    sObjJewelRockBulletActionSlotNames.mPtrs = (void**)data_00789490;
    new ((void*)&sObjJewelRockBulletProfile) ActorProfile((s32)&createObjJewelRockBullet, cActorId_ObjJewelRockBullet, "ObjJewelRockBullet", (sead::PtrArrayImpl*)&sObjJewelRockBulletActionSlotNames, "\203\127\203\205\203\107\203\213\203\215\203\142\203\116\202\314\222\145\212\333" /* ジュエルロックの弾丸 */, NULL);
}

void initObjMediumGanonBallStatics()
{
    sObjMediumGanonBallTimeouts.mInfiniteLow = -1;
    sObjMediumGanonBallTimeouts.mInfiniteHigh = -1;
    sObjMediumGanonBallTimeouts.mZeroLow = 0;
    sObjMediumGanonBallTimeouts.mZeroHigh = 0;
    sGanonBallPairAngle = degToAngle(0.0f);
    sObjMediumGanonBallActionSlotNames.mPtrNum = 0;
    sObjMediumGanonBallActionSlotNames.mPtrNumMax = 5;
    sObjMediumGanonBallActionSlotNames.mPtrs = (void**)data_0078B838;
    new ((void*)&sObjMediumGanonBallProfile) ActorProfile((s32)&createObjMediumGanonBall, cActorId_ObjMediumGanonBall, "ObjMediumGanonBall", (sead::PtrArrayImpl*)&sObjMediumGanonBallActionSlotNames, "\203\113\203\155\203\223\213\312" /* ガノン玉 */, (f32*)data_006A1F64);
}

void initPlayerMgrStatics()
{
    sPlayerMgrTimeouts.mInfiniteLow = -1;
    sPlayerMgrTimeouts.mInfiniteHigh = -1;
    sPlayerMgrTimeouts.mZeroLow = 0;
    sPlayerMgrTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames4) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00796044) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079604C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00796054) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initPlayerCollidersStatics()
{
    sPlayerCollidersTimeouts.mInfiniteLow = -1;
    sPlayerCollidersTimeouts.mInfiniteHigh = -1;
    sPlayerCollidersTimeouts.mZeroLow = 0;
    sPlayerCollidersTimeouts.mZeroHigh = 0;
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initPlayerActionStatics()
{
    sPlayerActionTimeouts.mInfiniteLow = -1;
    sPlayerActionTimeouts.mInfiniteHigh = -1;
    sPlayerActionTimeouts.mZeroLow = 0;
    sPlayerActionTimeouts.mZeroHigh = 0;
}

void initGetItemModelParamStatics()
{
    sGetItemModelParamTimeouts.mInfiniteLow = -1;
    sGetItemModelParamTimeouts.mInfiniteHigh = -1;
    sGetItemModelParamTimeouts.mZeroLow = 0;
    sGetItemModelParamTimeouts.mZeroHigh = 0;
    sGetItemEffectOffset.x = 0.0f;
    sGetItemEffectOffset.y = 6.0f;
    sGetItemEffectOffset.z = 0.45f;
    sGetItemWobbleStep = degToAngle(9.0f);
    data_00710F94 = (s32)(__aeabi_f2lz(0x5781742E));
}

void initPlayerStateDamageStatics()
{
    sPlayerStateDamageTimeouts.mInfiniteLow = -1;
    sPlayerStateDamageTimeouts.mInfiniteHigh = -1;
    sPlayerStateDamageTimeouts.mZeroLow = 0;
    sPlayerStateDamageTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames12) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00796454) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079645C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00796464) sead::SafeString("N_ArrowR_00");
    sDamageTornadeTurnStep = degToAngle(10.0f);
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initPlayerStateFireRodStatics()
{
    sPlayerStateFireRodTimeouts.mInfiniteLow = -1;
    sPlayerStateFireRodTimeouts.mInfiniteHigh = -1;
    sPlayerStateFireRodTimeouts.mZeroLow = 0;
    sPlayerStateFireRodTimeouts.mZeroHigh = 0;
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initPlayerStateSandRodStatics()
{
    sPlayerStateSandRodTimeouts.mInfiniteLow = -1;
    sPlayerStateSandRodTimeouts.mInfiniteHigh = -1;
    sPlayerStateSandRodTimeouts.mZeroLow = 0;
    sPlayerStateSandRodTimeouts.mZeroHigh = 0;
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initPlayerStateTornadeStatics()
{
    sPlayerStateTornadeTimeouts.mInfiniteLow = -1;
    sPlayerStateTornadeTimeouts.mInfiniteHigh = -1;
    sPlayerStateTornadeTimeouts.mZeroLow = 0;
    sPlayerStateTornadeTimeouts.mZeroHigh = 0;
}

void initTimeouts_005EC870()
{
    sTimeouts_00711F10.mInfiniteLow = -1;
    sTimeouts_00711F10.mInfiniteHigh = -1;
    sTimeouts_00711F10.mZeroLow = 0;
    sTimeouts_00711F10.mZeroHigh = 0;
}

void initTimeouts_005EC89C()
{
    sTimeouts_007124E0.mInfiniteLow = -1;
    sTimeouts_007124E0.mInfiniteHigh = -1;
    sTimeouts_007124E0.mZeroLow = 0;
    sTimeouts_007124E0.mZeroHigh = 0;
}

void initTimeouts_005EC8C8()
{
    sTimeouts_00712578.mInfiniteLow = -1;
    sTimeouts_00712578.mInfiniteHigh = -1;
    sTimeouts_00712578.mZeroLow = 0;
    sTimeouts_00712578.mZeroHigh = 0;
}

void initTagActivateCheckerStatics()
{
    sTagActivateCheckerTimeouts.mInfiniteLow = -1;
    sTagActivateCheckerTimeouts.mInfiniteHigh = -1;
    sTagActivateCheckerTimeouts.mZeroLow = 0;
    sTagActivateCheckerTimeouts.mZeroHigh = 0;
    sTagActivateCheckerActionSlotNames.mPtrNumMax = 5;
    sTagActivateCheckerActionSlotNames.mPtrs = (void**)data_00796838;
    sTagActivateCheckerActionSlotNames.mPtrNum = 0;
    new ((void*)&sTagActivateCheckerProfile) ActorProfile((s32)&createTagActivateChecker, cActorId_TagActivateChecker, "TagActivateChecker", (sead::PtrArrayImpl*)&sTagActivateCheckerActionSlotNames, "\213\116\223\256\203\140\203\106\203\142\203\112" /* 起動チェッカ */, NULL);
    sTagActivateOnEventCheckerActionSlotNames.mPtrNumMax = 5;
    sTagActivateOnEventCheckerActionSlotNames.mPtrs = (void**)data_00796AA0;
    sTagActivateOnEventCheckerActionSlotNames.mPtrNum = 0;
    new ((void*)&sTagActivateOnEventCheckerProfile) ActorProfile((s32)&createTagActivateOnEventChecker, cActorId_TagActivateOnEventChecker, "TagActivateOnEventChecker", (sead::PtrArrayImpl*)&sTagActivateOnEventCheckerActionSlotNames, "\213\116\223\256\203\140\203\106\203\142\203\112(\203\103\203\170\203\223\203\147)" /* 起動チェッカ(イベント) */, NULL);
}

void initTimeouts_005ECA88()
{
    sTimeouts_007131F0.mInfiniteLow = -1;
    sTimeouts_007131F0.mInfiniteHigh = -1;
    sTimeouts_007131F0.mZeroLow = 0;
    sTimeouts_007131F0.mZeroHigh = 0;
}

void initTimeouts_005ECAB4()
{
    sTimeouts_007132C0.mInfiniteLow = -1;
    sTimeouts_007132C0.mInfiniteHigh = -1;
    sTimeouts_007132C0.mZeroLow = 0;
    sTimeouts_007132C0.mZeroHigh = 0;
}

void initTimeouts_005ECAE0()
{
    sTimeouts_007133C0.mInfiniteLow = -1;
    sTimeouts_007133C0.mInfiniteHigh = -1;
    sTimeouts_007133C0.mZeroLow = 0;
    sTimeouts_007133C0.mZeroHigh = 0;
}

void initLiverCounterStatics()
{
    f32 x;
    f32 y;
    sLiverCounterTimeouts.mInfiniteLow = -1;
    sLiverCounterTimeouts.mInfiniteHigh = -1;
    sLiverCounterTimeouts.mZeroLow = 0;
    sLiverCounterTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames46) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079BA5C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079BA64) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079BA6C) sead::SafeString("N_ArrowR_00");
    new ((void*)&sLiverBlueNumberPaneName) sead::SafeString("L_NumKimoB_00");
    new ((void*)&sLiverPurpleNumberPaneName) sead::SafeString("L_NumKimoP_00");
    new ((void*)&sLiverYellowNumberPaneName) sead::SafeString("L_NumKimoY_00");
    new ((void*)&sLiverBluePaneName) sead::SafeString("N_KimoB_00");
    new ((void*)&sLiverPurplePaneName) sead::SafeString("N_KimoP_00");
    new ((void*)&sLiverYellowPaneName) sead::SafeString("N_KimoY_00");
    new ((void*)&sLiverCounterSEName) sead::SafeString("SE_S_LIVER_COUNT");
    if ((sZeroVector3Guard & 1) == 0 && __cxa_guard_acquire(&sZeroVector3Guard) != 0) {
        sZeroVector3.x = 0.0f;
        sZeroVector3.y = 0.0f;
        sZeroVector3.z = 0.0f;
    }
    f32 x5 = sZeroVector3.x;
    y = sZeroVector3.y;
    sSingleLiverPosition.z = sZeroVector3.z;
    sSingleLiverPosition.x = x5;
    sSingleLiverPosition.y = y;
}

void initRupeeCounterStatics()
{
    sRupeeCounterTimeouts.mInfiniteLow = -1;
    sRupeeCounterTimeouts.mInfiniteHigh = -1;
    sRupeeCounterTimeouts.mZeroLow = 0;
    sRupeeCounterTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames53) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079BA7C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079BA84) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079BA8C) sead::SafeString("N_ArrowR_00");
    new ((void*)&sRupeeNumPaneName) sead::SafeString("L_Num_00");
    __aeabi_atexit();
}

void initTimeouts_005ECE5C()
{
    sTimeouts_00713588.mInfiniteLow = -1;
    sTimeouts_00713588.mInfiniteHigh = -1;
    sTimeouts_00713588.mZeroLow = 0;
    sTimeouts_00713588.mZeroHigh = 0;
}

void initLoadIconStatics()
{
    sLoadIconTimeouts.mInfiniteLow = -1;
    sLoadIconTimeouts.mInfiniteHigh = -1;
    sLoadIconTimeouts.mZeroLow = 0;
    sLoadIconTimeouts.mZeroHigh = 0;
    new ((void*)&sLoadIconLayoutName) sead::SafeString("Mn_LoadIconT");
    __aeabi_atexit();
}

void initTimeUpStatics()
{
    sTimeUpTimeouts.mInfiniteLow = -1;
    sTimeUpTimeouts.mInfiniteHigh = -1;
    sTimeUpTimeouts.mZeroLow = 0;
    sTimeUpTimeouts.mZeroHigh = 0;
    new ((void*)&sTimeUpName) sead::SafeString("Gm_TimeUpT");
    new ((void*)sTimeUpTAnimNames) sead::SafeString("InOutNum");
    new ((void*)data_0079BD9C) sead::SafeString("InOutNum");
    new ((void*)data_0079BDA4) sead::SafeString("InOutNum");
    new ((void*)data_0079BDAC) sead::SafeString("InOutNum");
    new ((void*)data_0079BDB4) sead::SafeString("InOutNum");
    new ((void*)data_0079BDBC) sead::SafeString("InOutText");
    new ((void*)sTimeUpTPaneNames) sead::SafeString("G_Num5_00");
    new ((void*)data_0079BDCC) sead::SafeString("G_Num4_00");
    new ((void*)data_0079BDD4) sead::SafeString("G_Num3_00");
    new ((void*)data_0079BDDC) sead::SafeString("G_Num2_00");
    new ((void*)data_0079BDE4) sead::SafeString("G_Num1_00");
    new ((void*)data_0079BDEC) sead::SafeString("G_Text_00");
    new ((void*)sTimeUpTPicturePaneNames) sead::SafeString("P_Num5_00");
    new ((void*)data_0079BDFC) sead::SafeString("P_Num4_00");
    new ((void*)data_0079BE04) sead::SafeString("P_Num3_00");
    new ((void*)data_0079BE0C) sead::SafeString("P_Num2_00");
    new ((void*)data_0079BE14) sead::SafeString("P_Num1_00");
    new ((void*)data_0079BE1C) sead::SafeString("T_Text_00");
    __aeabi_atexit();
}

void initLinkCheckerStatics()
{
    sLinkCheckerTimeouts.mInfiniteLow = -1;
    sLinkCheckerTimeouts.mInfiniteHigh = -1;
    sLinkCheckerTimeouts.mZeroLow = 0;
    sLinkCheckerTimeouts.mZeroHigh = 0;
    new ((void*)sLinkCheckerArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C38C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C394) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C39C) sead::SafeString("N_ArrowR_00");
    new ((void*)&sLinkCheckerName) sead::SafeString("Gm_LinkChecker");
    new ((void*)&sDestinationIconName) sead::SafeString("Gm_DestinationIcon");
    new ((void*)&sRaceGoalIconName) sead::SafeString("Gm_RaceGoalIcon");
    sRaceGoalIconPosition.x = -48.0f;
    sRaceGoalIconPosition.y = -112.0f;
}

void initPinStatics()
{
    sPinTimeouts.mInfiniteLow = -1;
    sPinTimeouts.mInfiniteHigh = -1;
    sPinTimeouts.mZeroLow = 0;
    sPinTimeouts.mZeroHigh = 0;
    new ((void*)sPinArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C3CC) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C3D4) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C3DC) sead::SafeString("N_ArrowR_00");
    new ((void*)&sPinLayoutName) sead::SafeString("Gm_Pin");
    __aeabi_atexit();
}

void initMiniGameTextStatics()
{
    sMiniGameTextTimeouts.mInfiniteLow = -1;
    sMiniGameTextTimeouts.mInfiniteHigh = -1;
    sMiniGameTextTimeouts.mZeroLow = 0;
    sMiniGameTextTimeouts.mZeroHigh = 0;
    new ((void*)sMGCommonTextArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C4F4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C4FC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C504) sead::SafeString("N_ArrowR_00");
    new ((void*)&sMiniGameTextLayoutName) sead::SafeString("Gm_MGCommonText");
    new ((void*)sMGCommonTextPaneNames) sead::SafeString("N_Start_00");
    new ((void*)data_0079C514) sead::SafeString("N_TimeUp_00");
    new ((void*)data_0079C51C) sead::SafeString("N_Finish_00");
    new ((void*)data_0079C524) sead::SafeString("N_PlayBall");
    new ((void*)data_0079C52C) sead::SafeString("N_Failure_00");
    __aeabi_atexit();
}

// Named by its place among the others, which stand in the order of their files; nothing uses what it sets.
void initItemGuideStatics()
{
    sItemGuideTimeouts.mInfiniteLow = -1;
    sItemGuideTimeouts.mInfiniteHigh = -1;
    sItemGuideTimeouts.mZeroLow = 0;
    sItemGuideTimeouts.mZeroHigh = 0;
}

void initSelectFrameStatics()
{
    sSelectFrameTimeouts.mInfiniteLow = -1;
    sSelectFrameTimeouts.mInfiniteHigh = -1;
    sSelectFrameTimeouts.mZeroLow = 0;
    sSelectFrameTimeouts.mZeroHigh = 0;
    new ((void*)&sSelectFrameName) sead::SafeString("Cm_SelectFrame");
    new ((void*)&sSelectCursorPaneName) sead::SafeString("W_SelectCursor_00");
    __aeabi_atexit();
}

void initSellKimoStatics()
{
    sSellKimoTimeouts.mInfiniteLow = -1;
    sSellKimoTimeouts.mInfiniteHigh = -1;
    sSellKimoTimeouts.mZeroLow = 0;
    sSellKimoTimeouts.mZeroHigh = 0;
    new ((void*)&sSellKimoName) sead::SafeString("Gm_SellKimoT");
    new ((void*)sSellKimoTAnimNames) sead::SafeString("In");
    new ((void*)data_0079C784) sead::SafeString("Out");
    new ((void*)data_0079C78C) sead::SafeString("OutBtn");
    new ((void*)data_0079C794) sead::SafeString("ChangeMessage");
    new ((void*)sSellKimoTPartsNames) sead::SafeString("L_KimoB_00");
    new ((void*)data_0079C7A4) sead::SafeString("L_KimoY_00");
    new ((void*)data_0079C7AC) sead::SafeString("L_KimoP_00");
    new ((void*)sSellKimoTShoulderButtonNames) sead::SafeString("L_BtnL_00");
    new ((void*)data_0079C7BC) sead::SafeString("L_BtnR_00");
    new ((void*)sSellKimoTTextPaneNames) sead::SafeString("T_Message_00");
    new ((void*)data_0079C7CC) sead::SafeString("T_MessageKimoB_00");
    new ((void*)data_0079C7D4) sead::SafeString("T_MessageKimoY_00");
    new ((void*)data_0079C7DC) sead::SafeString("T_MessageKimoP_00");
    new ((void*)&sSellKimoMessagePaneName) sead::SafeString("T_Message_00");
    __aeabi_atexit();
}

void initSelectWarpPointStatics()
{
    sSelectWarpPointTimeouts.mInfiniteLow = -1;
    sSelectWarpPointTimeouts.mInfiniteHigh = -1;
    sSelectWarpPointTimeouts.mZeroLow = 0;
    sSelectWarpPointTimeouts.mZeroHigh = 0;
    new ((void*)sSelectWarpPointTArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C844) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C84C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C854) sead::SafeString("N_ArrowR_00");
    new ((void*)&sSelectWarpPointName) sead::SafeString("Gm_SelectWarpPointT");
    __aeabi_atexit();
}

void initItemIconStatics()
{
    sItemIconTimeouts.mInfiniteLow = -1;
    sItemIconTimeouts.mInfiniteHigh = -1;
    sItemIconTimeouts.mZeroLow = 0;
    sItemIconTimeouts.mZeroHigh = 0;
    data_00714404 = 0x1E;
    data_0071440C = 6;
    data_00714414 = 0xE;
    data_0071441C = 7;
    data_00714424 = 7;
    data_0071442C = 7;
    data_00714434 = 7;
    data_0071443C = 7;
    data_00714444 = 2;
    data_0071444C = 7;
    data_00714454 = 7;
    data_0071445C = 7;
    data_00714464 = 7;
    data_0071446C = 6;
    data_00714474 = 6;
    data_0071447C = 2;
    data_00714484 = 2;
    data_0071448C = 2;
    data_00714494 = 2;
    data_0071449C = 2;
    data_007144A4 = 2;
    data_007144AC = 2;
    data_007144B4 = 2;
    data_007144BC = 2;
    data_007144C4 = 2;
    data_007144CC = 2;
    data_007144D4 = 2;
    data_007144DC = 2;
    data_007144E4 = 2;
    data_007144EC = 2;
    data_007144F4 = 2;
    data_007144FC = 2;
}

void initBossEventStatics()
{
    sBossEventTimeouts.mInfiniteLow = -1;
    sBossEventTimeouts.mInfiniteHigh = -1;
    sBossEventTimeouts.mZeroLow = 0;
    sBossEventTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames54) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079CAA0) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079CAA8) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079CAB0) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initTimeouts_005EDA80()
{
    sTimeouts_00714790.mInfiniteLow = -1;
    sTimeouts_00714790.mInfiniteHigh = -1;
    sTimeouts_00714790.mZeroLow = 0;
    sTimeouts_00714790.mZeroHigh = 0;
}

void initParticleRendererStatics()
{
    sParticleRendererTimeouts.mInfiniteLow = -1;
    sParticleRendererTimeouts.mInfiniteHigh = -1;
    sParticleRendererTimeouts.mZeroLow = 0;
    sParticleRendererTimeouts.mZeroHigh = 0;
    sParticleScale.x = 1.0f;
    sParticleScale.y = 1.0f;
}

void initTimeouts_005EDAEC()
{
    sTimeouts_007162A0.mInfiniteLow = -1;
    sTimeouts_007162A0.mInfiniteHigh = -1;
    sTimeouts_007162A0.mZeroLow = 0;
    sTimeouts_007162A0.mZeroHigh = 0;
}

void initTimeouts_005EDB18()
{
    sTimeouts_007162B0.mInfiniteLow = -1;
    sTimeouts_007162B0.mInfiniteHigh = -1;
    sTimeouts_007162B0.mZeroLow = 0;
    sTimeouts_007162B0.mZeroHigh = 0;
}

void initTimeouts_005EDB44()
{
    sTimeouts_00714AF8.mInfiniteLow = -1;
    sTimeouts_00714AF8.mInfiniteHigh = -1;
    sTimeouts_00714AF8.mZeroLow = 0;
    sTimeouts_00714AF8.mZeroHigh = 0;
}

void initTimeouts_005EDB70()
{
    sTimeouts_00714B08.mInfiniteLow = -1;
    sTimeouts_00714B08.mInfiniteHigh = -1;
    sTimeouts_00714B08.mZeroLow = 0;
    sTimeouts_00714B08.mZeroHigh = 0;
}

void initTimeouts_005EDB9C()
{
    sTimeouts_00716470.mInfiniteLow = -1;
    sTimeouts_00716470.mInfiniteHigh = -1;
    sTimeouts_00716470.mZeroLow = 0;
    sTimeouts_00716470.mZeroHigh = 0;
}

void initTimeouts_005EDBC8()
{
    sTimeouts_00714A80.mInfiniteLow = -1;
    sTimeouts_00714A80.mInfiniteHigh = -1;
    sTimeouts_00714A80.mZeroLow = 0;
    sTimeouts_00714A80.mZeroHigh = 0;
}

void initTimeouts_005EDBF4()
{
    sTimeouts_00722A98.mInfiniteLow = -1;
    sTimeouts_00722A98.mInfiniteHigh = -1;
    sTimeouts_00722A98.mZeroLow = 0;
    sTimeouts_00722A98.mZeroHigh = 0;
}

void initTimeouts_005EDC20()
{
    sTimeouts_00725878.mInfiniteLow = -1;
    sTimeouts_00725878.mInfiniteHigh = -1;
    sTimeouts_00725878.mZeroLow = 0;
    sTimeouts_00725878.mZeroHigh = 0;
}

void initTimeouts_005EDC4C()
{
    sTimeouts_007159B8.mInfiniteLow = -1;
    sTimeouts_007159B8.mInfiniteHigh = -1;
    sTimeouts_007159B8.mZeroLow = 0;
    sTimeouts_007159B8.mZeroHigh = 0;
}

void initRegexNfaBuilderStatics()
{
    sRegexNfaBuilderTimeouts.mInfiniteLow = -1;
    sRegexNfaBuilderTimeouts.mInfiniteHigh = -1;
    sRegexNfaBuilderTimeouts.mZeroLow = 0;
    sRegexNfaBuilderTimeouts.mZeroHigh = 0;
}

void initTimeouts_005EDCA4()
{
    sTimeouts_007256E0.mInfiniteLow = -1;
    sTimeouts_007256E0.mInfiniteHigh = -1;
    sTimeouts_007256E0.mZeroLow = 0;
    sTimeouts_007256E0.mZeroHigh = 0;
}

void initAudioPlayerStatics()
{
    sAudioPlayerTimeouts.mInfiniteLow = -1;
    sAudioPlayerTimeouts.mInfiniteHigh = -1;
    sAudioPlayerTimeouts.mZeroLow = 0;
    sAudioPlayerTimeouts.mZeroHigh = 0;
    new ((void*)&sAudioPlayerName) sead::SafeString("AudioPlayer");
    __aeabi_atexit();
}

void initAudioSystemStatics()
{
    sAudioSystemTimeouts.mInfiniteLow = -1;
    sAudioSystemTimeouts.mInfiniteHigh = -1;
    sAudioSystemTimeouts.mZeroLow = 0;
    sAudioSystemTimeouts.mZeroHigh = 0;
    new ((void*)&sAudioSystemName) sead::SafeString("AudioSystem");
    __aeabi_atexit();
}

void initControllerBaseStatics()
{
    sControllerBaseTimeouts.mInfiniteLow = -1;
    sControllerBaseTimeouts.mInfiniteHigh = -1;
    sControllerBaseTimeouts.mZeroLow = 0;
    sControllerBaseTimeouts.mZeroHigh = 0;
    sIdlePointer.x = -3.40282347e38f;
    sIdlePointer.y = -3.40282347e38f;
    sIdlePointerInt[0] = (s32)(s32)0x80000000;
    sIdlePointerInt[1] = (s32)(s32)0x80000000;
}

void initTimeouts_005EDDE0()
{
    sTimeouts_00716770.mInfiniteLow = -1;
    sTimeouts_00716770.mInfiniteHigh = -1;
    sTimeouts_00716770.mZeroLow = 0;
    sTimeouts_00716770.mZeroHigh = 0;
}

void initTimeouts_005EDE0C()
{
    sTimeouts_00715008.mInfiniteLow = -1;
    sTimeouts_00715008.mInfiniteHigh = -1;
    sTimeouts_00715008.mZeroLow = 0;
    sTimeouts_00715008.mZeroHigh = 0;
}

void initFrameBufferCtrStatics()
{
    sFrameBufferCtrTimeouts.mInfiniteLow = -1;
    sFrameBufferCtrTimeouts.mInfiniteHigh = -1;
    sFrameBufferCtrTimeouts.mZeroLow = 0;
    sFrameBufferCtrTimeouts.mZeroHigh = 0;
    sCurrentRenderBuffer.construct();
}

void initTimeouts_005EDE6C()
{
    sTimeouts_00716608.mInfiniteLow = -1;
    sTimeouts_00716608.mInfiniteHigh = -1;
    sTimeouts_00716608.mZeroLow = 0;
    sTimeouts_00716608.mZeroHigh = 0;
}

void initTimeouts_005EDE98()
{
    sTimeouts_007152C0.mInfiniteLow = -1;
    sTimeouts_007152C0.mInfiniteHigh = -1;
    sTimeouts_007152C0.mZeroLow = 0;
    sTimeouts_007152C0.mZeroHigh = 0;
}
