#include "System/StaticInitializersMojWarpSages.hpp"

#include "Actor/ActorCallbacks3.hpp"
#include "Actor/ActorFactories1B.hpp"
#include "Actor/ActorFactories1C.hpp"
#include "Actor/ActorFactories4.hpp"
#include "Actor/ActorFactories5.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/DampedSwing.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Item/ObjFairy.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Object/MojWarpSages.hpp"
#include "Actor/Object/MojWaterExit.hpp"
#include "Actor/Object/ObjBoomerangBaseParts.hpp"
#include "Actor/Object/ObjLynelFire.hpp"
#include "Actor/Object/ObjSquirrel_BattleStates.hpp"
#include "Layout/TouchButtonParts.hpp"
#include "Library/GxCommands.hpp"
#include "Library/SystemClock.hpp"
#include "Math/Angle.hpp"
#include "Net/CrossMessageParam.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmTracks.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays2.hpp"
#include "System/StaticArrays3.hpp"
#include "System/StaticArrays5.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "System/StaticInitializersObjIceBlock.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern u8 data_006B47B4[];
extern TimeoutConstants sMojWarpSagesTimeouts;
extern TimeoutConstants sMojWaterExitTimeouts;
extern TimeoutConstants sMojWaterFlowTimeouts;
extern TimeoutConstants sActorExtraNameTimeouts;
extern TimeoutConstants sNpcAttentionTimeouts;
extern TimeoutConstants sNpcCommanderTimeouts;
extern u8 data_0070DB2C[];
extern u8 data_0070DB38[];
extern u8 data_0070DB44[];
extern u8 data_0070DB50[];
extern u8 data_0070DB5C[];
extern TimeoutConstants sNpcGameKokkoTimeouts;
extern u8 data_0070DE4C[];
extern u8 data_0070DE58[];
extern TimeoutConstants sNpcGameTowerTimeouts;
extern u8 data_0070DFDC[];
extern u8 data_0070DFE8[];
extern TimeoutConstants sNpcHintGhostTimeouts;
extern u8 data_0070E25C[];
extern u8 data_0070E268[];
extern u8 data_0070E274[];
extern u8 data_0070E280[];
extern u8 data_0070E28C[];
extern TimeoutConstants sNpcSahasGirlTimeouts;
extern u8 data_0070EA5C[];
extern u8 data_0070EA68[];
extern u8 data_0070EA74[];
extern u8 data_0070EA80[];
extern u8 data_0070EA8C[];
extern u8 data_0070EA98[];
extern u8 data_0070EAA4[];
extern u8 data_0070EAB0[];
extern u8 data_0070EAC8[];
extern u8 data_0070EAD4[];
extern u8 data_0070EAE0[];
extern u8 data_0070EAEC[];
extern TimeoutConstants sNpcZoraQueenTimeouts;
extern u8 data_0070F284[];
extern u8 data_0070F290[];
extern u8 data_0070F29C[];
extern u8 data_0070F2A8[];
extern u8 data_0070F2B4[];
extern u8 data_0070F2CC[];
extern u8 data_0070F2D8[];
extern u8 data_0070F2E4[];
extern TimeoutConstants sObjBoomerangTimeouts;
extern TimeoutConstants sObjDemonBaseTimeouts;
extern TimeoutConstants sObjDemonBlueTimeouts;
extern TimeoutConstants sObjGrassLiftTimeouts;
extern TimeoutConstants sObjJewelMaskTimeouts;
extern TimeoutConstants sObjLynelFireTimeouts;
extern TimeoutConstants sRupeeActorIdsTimeouts;
extern TimeoutConstants sObjRupeeGoldTimeouts;
extern TimeoutConstants sObjScarecrowTimeouts;
extern TimeoutConstants sObjShockWaveTimeouts;
extern s32 data_0070FA60;
extern s32 data_0070FA64;
extern TimeoutConstants sObjSwordBeamTimeouts;
extern TimeoutConstants sPlayerObjectTimeouts;
extern TimeoutConstants sTimeouts_00711DD8;
extern TimeoutConstants sTimeouts_00712400;
extern TimeoutConstants sGameResourceMgrTimeouts;
extern TimeoutConstants sBackgroundThreadMgrTimeouts;
extern TimeoutConstants sTagEnvEffectTimeouts;
extern TimeoutConstants sTagEventTalkTimeouts;
extern TimeoutConstants sTagItemEventTimeouts;
extern TimeoutConstants sTimeouts_00712F38;
extern TimeoutConstants sTimeouts_00713320;
extern TimeoutConstants sTimeouts_00713350;
extern TimeoutConstants sTimeouts_00713380;
extern TimeoutConstants sTimeouts_00714210;
extern TimeoutConstants sCounterDisplayTimeouts;
extern TimeoutConstants sHeartIconTimeouts;
extern TimeoutConstants sItemNameTimeouts;
extern TimeoutConstants sTimeouts_007147F0;
extern TimeoutConstants sTimeouts_00714810;
extern TimeoutConstants sInitAllocatorTimeouts;
extern TimeoutConstants sTimeouts_00714AD8;
extern s32 data_00714B98;
extern s32 data_00714C70;
extern TimeoutConstants sTimeouts_00714E98;
extern TimeoutConstants sTimeouts_00714EA8;
extern TimeoutConstants sTimeouts_00715068;
extern TimeoutConstants sTimeouts_007150A8;
extern TimeoutConstants sTimeouts_00715170;
extern TimeoutConstants sTimeouts_007151E0;
extern TimeoutConstants sTimeouts_007153C0;
extern TimeoutConstants sTimeouts_00716460;
extern s32 data_00716488;
extern s32 data_0071648C;
extern s32 data_00716490;
extern s32 data_00716494;
extern TimeoutConstants sTimeouts_007165A8;
extern TimeoutConstants sTimeouts_007166B8;
extern TimeoutConstants sTimeouts_00725808;
extern ActionSlotNames sMojWarpSagesActionSlotNames;
extern u8 data_00764060[];
extern ActorProfile sMojWarpSagesProfile;
extern ActionSlotNames sMojWaterExitActionSlotNames;
extern u8 data_007642C8[];
extern ActorProfile sMojWaterExitProfile;
extern ActionSlotNames sMojWaterFlowActionSlotNames;
extern u8 data_00764530[];
extern ActorProfile sMojWaterFlowProfile;
extern u8 data_00764794[];
extern ActionSlotNames sNpcAttention1ActionSlotNames;
extern u8 data_0076FF4C[];
extern ActorProfile sNpcAttention1Profile;
extern ActionSlotNames sNpcAttention2ActionSlotNames;
extern u8 data_007701B4[];
extern ActorProfile sNpcAttention2Profile;
extern ActionSlotNames sNpcAttention3ActionSlotNames;
extern u8 data_0077041C[];
extern ActorProfile sNpcAttention3Profile;
extern u8 data_00770680[];
extern u8 data_00770688[];
extern u8 data_00770690[];
extern ActionSlotNames sNpcCommanderActionSlotNames;
extern u8 data_007714C0[];
extern ActorProfile sNpcCommanderProfile;
extern u8 data_00771724[];
extern u8 data_0077172C[];
extern u8 data_00771734[];
extern ActionSlotNames sNpcGameKokkoActionSlotNames;
extern u8 data_00772FC0[];
extern ActorProfile sNpcGameKokkoProfile;
extern u8 data_00773224[];
extern u8 data_0077322C[];
extern u8 data_00773234[];
extern ActionSlotNames sNpcGameTowerActionSlotNames;
extern u8 data_00773FA0[];
extern ActorProfile sNpcGameTowerProfile;
extern u8 data_00774204[];
extern u8 data_0077420C[];
extern u8 data_00774214[];
extern ActionSlotNames sNpcHintGhostActionSlotNames;
extern u8 data_00775250[];
extern ActorProfile sNpcHintGhostProfile;
extern u8 data_007754B4[];
extern u8 data_007754BC[];
extern u8 data_007754C4[];
extern ActionSlotNames sNpcSahasGirlActionSlotNames;
extern u8 data_0077D9B4[];
extern ActorProfile sNpcSahasGirlProfile;
extern u8 data_0077DC18[];
extern u8 data_0077DC20[];
extern u8 data_0077DC28[];
extern ActionSlotNames sNpcZoraQueenBigActionSlotNames;
extern u8 data_0078181C[];
extern ActorProfile sNpcZoraQueenBigProfile;
extern ActionSlotNames sNpcZoraQueenSmallActionSlotNames;
extern u8 data_00781A84[];
extern ActorProfile sNpcZoraQueenSmallProfile;
extern u8 data_00781CE8[];
extern u8 data_00781CF0[];
extern u8 data_00781CF8[];
extern u8 data_00783078[];
extern u8 data_00783080[];
extern u8 data_00783088[];
extern u8 data_00783090[];
extern u8 data_00783098[];
extern u8 data_007830A0[];
extern u8 data_007830A8[];
extern u8 data_007830B0[];
extern u8 data_007830B8[];
extern u8 data_007830C0[];
extern u8 data_007830C8[];
extern u8 data_007830D0[];
extern u8 data_007830D8[];
extern u8 data_007830E0[];
extern u8 data_007830E8[];
extern u8 data_007830F0[];
extern u8 data_007830F8[];
extern u8 data_00783100[];
extern u8 data_00783108[];
extern u8 data_00783110[];
extern u8 data_00783118[];
extern u8 data_00783120[];
extern u8 data_00783128[];
extern u8 data_00783130[];
extern u8 data_00783138[];
extern u8 data_00783140[];
extern u8 data_00783148[];
extern u8 data_00783150[];
extern u8 data_00783158[];
extern u8 data_00783160[];
extern u8 data_00783168[];
extern ActionSlotNames sObjBoomerangActionSlotNames;
extern u8 data_0078317C[];
extern ActorProfile sObjBoomerangProfile;
extern ActionSlotNames sObjBoomerangRentalActionSlotNames;
extern u8 data_007833E4[];
extern ActorProfile sObjBoomerangRentalProfile;
extern ActionSlotNames sObjBoomerangHyphaActionSlotNames;
extern u8 data_0078364C[];
extern ActorProfile sObjBoomerangHyphaProfile;
extern ActionSlotNames sObjDemonBlueActionSlotNames;
extern u8 data_007844FC[];
extern ActorProfile sObjDemonBlueProfile;
extern ActionSlotNames sObjGrassLiftActionSlotNames;
extern u8 data_00786F80[];
extern ActorProfile sObjGrassLiftProfile;
extern ActionSlotNames sObjGrassLiftDarkActionSlotNames;
extern u8 data_007871E8[];
extern ActorProfile sObjGrassLiftDarkProfile;
extern ActionSlotNames sObjJewelMaskActionSlotNames;
extern u8 data_00789218[];
extern ActorProfile sObjJewelMaskProfile;
extern u8 data_0078947C[];
extern ActionSlotNames sObjLynelFireActionSlotNames;
extern u8 data_0078AB98[];
extern ActorProfile sObjLynelFireProfile;
extern ActionSlotNames sObjRupeeGoldActionSlotNames;
extern u8 data_00790A48[];
extern ActorProfile sObjRupeeGoldProfile;
extern ActionSlotNames sObjScarecrowActionSlotNames;
extern u8 data_00791AB8[];
extern ActorProfile sObjScarecrowProfile;
extern u8 data_00791D1C[];
extern u8 data_00791D24[];
extern ActionSlotNames sObjShockWaveActionSlotNames;
extern u8 data_00791D44[];
extern ActorProfile sObjShockWaveProfile;
extern ActionSlotNames sObjSwordBeamActionSlotNames;
extern u8 data_00793F74[];
extern ActorProfile sObjSwordBeamProfile;
extern ActionSlotNames sPlayerObjectActionSlotNames;
extern u8 data_0079619C[];
extern ActorProfile sPlayerObjectProfile;
extern u8 data_00796400[];
extern u8 data_00796408[];
extern u8 data_00796410[];
extern f32 data_00796418;
extern f32 data_0079641C;
extern f32 data_00796420;
extern ActionSlotNames sTagEnvEffectActionSlotNames;
extern u8 data_00798C50[];
extern ActorProfile sTagEnvEffectProfile;
extern ActionSlotNames sTagEventTalkActionSlotNames;
extern u8 data_00798EB8[];
extern ActorProfile sTagEventTalkProfile;
extern u8 data_0079911C[];
extern u8 data_00799124[];
extern u8 data_0079912C[];
extern ActionSlotNames sTagItemEventActionSlotNames;
extern u8 data_00799610[];
extern ActorProfile sTagItemEventProfile;
extern u8 data_00799874[];
extern u8 data_0079987C[];
extern u8 data_00799884[];
extern u8 data_0079C884[];
extern u8 data_0079C88C[];
extern u8 data_0079C894[];
extern u8 data_0079C8E4[];
extern u8 data_0079C8EC[];
extern u8 data_0079C8F4[];
extern u8 data_0079C8FC[];
extern u8 data_0079C904[];
extern u8 data_0079C90C[];
extern u8 data_0079C914[];
extern u8 data_0079C91C[];
extern u8 data_0079C924[];
extern u8 data_0079C92C[];
extern u8 data_0079C934[];
extern s32 data_007A0444;
extern s32 data_007A0448;
extern s32 data_007A044C;
extern s32 data_007A0450;
extern s32 data_007A88F4;
extern s32 data_007A88F8;
extern s32 data_007A88FC;

void initMojWarpSagesStatics()
{
    sMojWarpSagesTimeouts.mInfiniteLow = -1;
    sMojWarpSagesTimeouts.mInfiniteHigh = -1;
    sMojWarpSagesTimeouts.mZeroLow = 0;
    sMojWarpSagesTimeouts.mZeroHigh = 0;
    sSageRoomCameraMgrActorId = getActorIdFromIndex(0x36);
    sMojWarpSagesActionSlotNames.mPtrNum = 0;
    sMojWarpSagesActionSlotNames.mPtrNumMax = 5;
    sMojWarpSagesActionSlotNames.mPtrs = (void**)data_00764060;
    new ((void*)&sMojWarpSagesProfile) ActorProfile((s32)&createMojWarpSages, cActorId_MojWarpSages, "MojWarpSages", (sead::PtrArrayImpl*)&sMojWarpSagesActionSlotNames, "\214\253\216\322\202\314\212\324\203\217\201\133\203\166\203\111\203\165\203\127\203\106" /* 賢者の間ワープオブジェ */, NULL);
}

void initMojWaterExitStatics()
{
    sMojWaterExitTimeouts.mInfiniteLow = -1;
    sMojWaterExitTimeouts.mInfiniteHigh = -1;
    sMojWaterExitTimeouts.mZeroLow = 0;
    sMojWaterExitTimeouts.mZeroHigh = 0;
    new ((void*)sMojWaterExitAnimNames) sead::SafeString("WaterExit");
    sMojWaterExitActionSlotNames.mPtrNum = 0;
    sMojWaterExitActionSlotNames.mPtrNumMax = 5;
    sMojWaterExitActionSlotNames.mPtrs = (void**)data_007642C8;
    new ((void*)&sMojWaterExitProfile) ActorProfile((s32)&createMojWaterExit, cActorId_MojWaterExit, "MojWaterExit", (sead::PtrArrayImpl*)&sMojWaterExitActionSlotNames, "\220\205\227\254\217\157\214\373" /* 水流出口 */, NULL);
}

void initMojWaterFlowStatics()
{
    sMojWaterFlowTimeouts.mInfiniteLow = -1;
    sMojWaterFlowTimeouts.mInfiniteHigh = -1;
    sMojWaterFlowTimeouts.mZeroLow = 0;
    sMojWaterFlowTimeouts.mZeroHigh = 0;
    sMojWaterFlowActionSlotNames.mPtrNum = 0;
    sMojWaterFlowActionSlotNames.mPtrNumMax = 5;
    sMojWaterFlowActionSlotNames.mPtrs = (void**)data_00764530;
    new ((void*)&sMojWaterFlowProfile) ActorProfile((s32)&createMojWaterFlow, cActorId_MojWaterFlow, "MojWaterFlow", (sead::PtrArrayImpl*)&sMojWaterFlowActionSlotNames, "\220\205\227\254" /* 水流 */, NULL);
    new ((void*)sMojWaterFlowMaterialAnimNames) sead::SafeString("appear");
    new ((void*)data_00764794) sead::SafeString("fade");
}

void initActorExtraNameStatics()
{
    sActorExtraNameTimeouts.mInfiniteLow = -1;
    sActorExtraNameTimeouts.mInfiniteHigh = -1;
    sActorExtraNameTimeouts.mZeroLow = 0;
    sActorExtraNameTimeouts.mZeroHigh = 0;
}

void initNpcAttentionStatics()
{
    sNpcAttentionTimeouts.mInfiniteLow = -1;
    sNpcAttentionTimeouts.mInfiniteHigh = -1;
    sNpcAttentionTimeouts.mZeroLow = 0;
    sNpcAttentionTimeouts.mZeroHigh = 0;
    new ((void*)sNpcAttentionArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00770680) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00770688) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00770690) sead::SafeString("N_ArrowR_00");
    sNpcAttention1ActionSlotNames.mPtrNumMax = 5;
    sNpcAttention1ActionSlotNames.mPtrs = (void**)data_0076FF4C;
    sNpcAttention1ActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcAttention1Profile) ActorProfile((s32)&createNpcAttention, cActorId_NpcAttention1, "NpcAttention1", (sead::PtrArrayImpl*)&sNpcAttention1ActionSlotNames, "\222\215\226\332\203\116\203\2231" /* 注目クン1 */, NULL);
    sNpcAttention2ActionSlotNames.mPtrNumMax = 5;
    sNpcAttention2ActionSlotNames.mPtrs = (void**)data_007701B4;
    sNpcAttention2ActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcAttention2Profile) ActorProfile((s32)&createNpcAttention, cActorId_NpcAttention2, "NpcAttention2", (sead::PtrArrayImpl*)&sNpcAttention2ActionSlotNames, "\222\215\226\332\203\116\203\2232" /* 注目クン2 */, NULL);
    sNpcAttention3ActionSlotNames.mPtrNumMax = 5;
    sNpcAttention3ActionSlotNames.mPtrs = (void**)data_0077041C;
    sNpcAttention3ActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcAttention3Profile) ActorProfile((s32)&createNpcAttention, cActorId_NpcAttention3, "NpcAttention3", (sead::PtrArrayImpl*)&sNpcAttention3ActionSlotNames, "\222\215\226\332\203\116\203\2233" /* 注目クン3 */, NULL);
}

void initNpcCommanderStatics()
{
    sNpcCommanderTimeouts.mInfiniteLow = -1;
    sNpcCommanderTimeouts.mInfiniteHigh = -1;
    sNpcCommanderTimeouts.mZeroLow = 0;
    sNpcCommanderTimeouts.mZeroHigh = 0;
    new ((void*)sNpcCommanderArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00771724) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077172C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00771734) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcCommanderAnimTable) sead::SafeString("wait");
    new ((void*)data_0070DB2C) sead::SafeString("talk");
    new ((void*)data_0070DB38) sead::SafeString("wait_shield");
    new ((void*)data_0070DB44) sead::SafeString("walk_shield");
    new ((void*)data_0070DB50) sead::SafeString("step_shield");
    new ((void*)data_0070DB5C) sead::SafeString("talk_shield");
    new ((void*)sNpcCommanderExtraAnimNames) sead::SafeString("shield");
    sNpcCommanderParam.mWalkSpeed = 0.05f;
    sNpcCommanderParam.mScale = 1.0f;
    sNpcCommanderParam.mLookTurnMin = 1.5f;
    sNpcCommanderParam.mLookTurnMax = 5.0f;
    sNpcCommanderParam.mLookDistance = 5.0f;
    sNpcCommanderParam.mInteractRadius = 1.5f;
    sNpcCommanderParam.mBlendFrames = 0xD;
    sNpcCommanderParam.mLookAngle = 0x5A;
    sNpcCommanderParam.mTalkAngle = 0xB4;
    sNpcCommanderParam.mCameraPitch = 0xEE;
    sNpcCommanderParam.mMinHeadPitch = 0xEC;
    sNpcCommanderParam.mMaxHeadPitch = 0xF;
    sNpcCommanderParam.mMaxHeadYaw = 0x1E;
    sNpcCommanderParam.mMaxSpineYaw = 0xA;
    sNpcCommanderModelInfo.mType = 1;
    sNpcCommanderModelInfo.mModelIndex = 0;
    sNpcCommanderModelInfo.mIndex = 0;
    sNpcCommanderModelInfo.mInteractShapeIndex = 0;
    sNpcCommanderModelInfo.unkD = 1;
    sNpcCommanderActionSlotNames.mPtrNum = 0;
    sNpcCommanderActionSlotNames.mPtrNumMax = 5;
    sNpcCommanderActionSlotNames.mPtrs = (void**)data_007714C0;
    new ((void*)&sNpcCommanderProfile) ActorProfile((s32)&createNpcCommander, cActorId_NpcCommander, "NpcCommander", (sead::PtrArrayImpl*)&sNpcCommanderActionSlotNames, "\225\272\216\155\221\340\222\267" /* 兵士隊長 */, NULL);
}

void initNpcGameKokkoStatics()
{
    sNpcGameKokkoTimeouts.mInfiniteLow = -1;
    sNpcGameKokkoTimeouts.mInfiniteHigh = -1;
    sNpcGameKokkoTimeouts.mZeroLow = 0;
    sNpcGameKokkoTimeouts.mZeroHigh = 0;
    new ((void*)sNpcGameKokkoArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00773224) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077322C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00773234) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcGameKokkoAnimTable) sead::SafeString("wait");
    new ((void*)data_0070DE4C) sead::SafeString("talk");
    new ((void*)data_0070DE58) sead::SafeString("step");
    new ((void*)&sNpcGameKokkoResultLabel) sead::SafeString("kokko_finish");
    sNpcGameKokkoParam.mWalkSpeed = 0.04f;
    sNpcGameKokkoParam.mScale = 1.0f;
    sNpcGameKokkoParam.mLookTurnMin = 1.5f;
    sNpcGameKokkoParam.mLookTurnMax = 5.0f;
    sNpcGameKokkoParam.mLookDistance = 3.0f;
    sNpcGameKokkoParam.mInteractRadius = 1.25f;
    sNpcGameKokkoParam.mBlendFrames = 0xD;
    sNpcGameKokkoParam.mLookAngle = 0x5F;
    sNpcGameKokkoParam.mTalkAngle = 0xB4;
    sNpcGameKokkoParam.mCameraPitch = 0xEE;
    sNpcGameKokkoParam.mMinHeadPitch = 0xEC;
    sNpcGameKokkoParam.mMaxHeadPitch = 0xF;
    sNpcGameKokkoParam.mMaxHeadYaw = 0x1E;
    sNpcGameKokkoParam.mMaxSpineYaw = 0xF;
    sNpcGameKokkoActionSlotNames.mPtrNum = 0;
    sNpcGameKokkoActionSlotNames.mPtrNumMax = 5;
    sNpcGameKokkoActionSlotNames.mPtrs = (void**)data_00772FC0;
    new ((void*)&sNpcGameKokkoProfile) ActorProfile((s32)&createNpcGameKokko, cActorId_NpcGameKokko, "NpcGameKokko", (sead::PtrArrayImpl*)&sNpcGameKokkoActionSlotNames, "\203\122\203\142\203\122\211\256" /* コッコ屋 */, NULL);
}

void initNpcGameTowerStatics()
{
    sNpcGameTowerTimeouts.mInfiniteLow = -1;
    sNpcGameTowerTimeouts.mInfiniteHigh = -1;
    sNpcGameTowerTimeouts.mZeroLow = 0;
    sNpcGameTowerTimeouts.mZeroHigh = 0;
    new ((void*)sNpcGameTowerArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00774204) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077420C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00774214) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcGameTowerAnimTable) sead::SafeString("wait");
    new ((void*)data_0070DFDC) sead::SafeString("talk");
    new ((void*)data_0070DFE8) sead::SafeString("step");
    sNpcGameTowerParam.mWalkSpeed = 0.04f;
    sNpcGameTowerParam.mScale = 0.9f;
    sNpcGameTowerParam.mLookTurnMin = 1.5f;
    sNpcGameTowerParam.mLookTurnMax = 5.0f;
    sNpcGameTowerParam.mLookDistance = 3.0f;
    sNpcGameTowerParam.mInteractRadius = 1.25f;
    sNpcGameTowerParam.mBlendFrames = 0xF;
    sNpcGameTowerParam.mLookAngle = 0x5F;
    sNpcGameTowerParam.mTalkAngle = 0xB4;
    sNpcGameTowerParam.mCameraPitch = 0xEE;
    sNpcGameTowerParam.mMinHeadPitch = 0xEC;
    sNpcGameTowerParam.mMaxHeadPitch = 0xF;
    sNpcGameTowerParam.mMaxHeadYaw = 0x1E;
    sNpcGameTowerParam.mMaxSpineYaw = 0xF;
    sNpcGameTowerActionSlotNames.mPtrNum = 0;
    sNpcGameTowerActionSlotNames.mPtrNumMax = 5;
    sNpcGameTowerActionSlotNames.mPtrs = (void**)data_00773FA0;
    new ((void*)&sNpcGameTowerProfile) ActorProfile((s32)&createNpcGameTower, cActorId_NpcGameTower, "NpcGameTower", (sead::PtrArrayImpl*)&sNpcGameTowerActionSlotNames, "\223\107\202\314\223\203\211\256" /* 敵の塔屋 */, NULL);
}

void initNpcHintGhostStatics()
{
    sNpcHintGhostTimeouts.mInfiniteLow = -1;
    sNpcHintGhostTimeouts.mInfiniteHigh = -1;
    sNpcHintGhostTimeouts.mZeroLow = 0;
    sNpcHintGhostTimeouts.mZeroHigh = 0;
    new ((void*)sNpcHintGhostArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_007754B4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_007754BC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_007754C4) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcHintGhostAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E25C) sead::SafeString("talk");
    new ((void*)data_0070E268) sead::SafeString("surprise_st");
    new ((void*)data_0070E274) sead::SafeString("surprise_loop");
    new ((void*)data_0070E280) sead::SafeString("book");
    new ((void*)data_0070E28C) sead::SafeString("sleep");
    sNpcHintGhostParam.mWalkSpeed = 0.04f;
    sNpcHintGhostParam.mScale = 1.15f;
    sNpcHintGhostParam.mLookTurnMin = 1.5f;
    sNpcHintGhostParam.mLookTurnMax = 5.0f;
    sNpcHintGhostParam.mLookDistance = 3.0f;
    sNpcHintGhostParam.mInteractRadius = 0.5f;
    sNpcHintGhostParam.mBlendFrames = 0xC;
    sNpcHintGhostParam.mLookAngle = 0x5F;
    sNpcHintGhostParam.mTalkAngle = 0xB4;
    sNpcHintGhostParam.mCameraPitch = 0;
    sNpcHintGhostParam.mMinHeadPitch = 0xFF;
    sNpcHintGhostParam.mMaxHeadPitch = 1;
    sNpcHintGhostParam.mMaxHeadYaw = 1;
    sNpcHintGhostParam.mMaxSpineYaw = 1;
    new ((void*)&sNpcHintGhostTalkLabel) sead::SafeString("HintGhost");
    sNpcHintGhostActionSlotNames.mPtrNum = 0;
    sNpcHintGhostActionSlotNames.mPtrNumMax = 5;
    sNpcHintGhostActionSlotNames.mPtrs = (void**)data_00775250;
    new ((void*)&sNpcHintGhostProfile) ActorProfile((s32)&createNpcHintGhost, cActorId_NpcHintGhost, "NpcHintGhost", (sead::PtrArrayImpl*)&sNpcHintGhostActionSlotNames, "\203\161\203\223\203\147\227\110\227\354" /* ヒント幽霊 */, NULL);
}

void initNpcSahasGirlStatics()
{
    sNpcSahasGirlTimeouts.mInfiniteLow = -1;
    sNpcSahasGirlTimeouts.mInfiniteHigh = -1;
    sNpcSahasGirlTimeouts.mZeroLow = 0;
    sNpcSahasGirlTimeouts.mZeroHigh = 0;
    new ((void*)sNpcSahasGirlArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0077DC18) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077DC20) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0077DC28) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcSahasGirlSubModelAnimTable) sead::SafeString("wait");
    new ((void*)data_0070EA5C) sead::SafeString("talk");
    new ((void*)data_0070EA68) sead::SafeString("step");
    new ((void*)data_0070EA74) sead::SafeString("walk");
    new ((void*)data_0070EA80) sead::SafeString("shock_wait");
    new ((void*)data_0070EA8C) sead::SafeString("wait_rod");
    new ((void*)data_0070EA98) sead::SafeString("talk_rod");
    new ((void*)data_0070EAA4) sead::SafeString("step_rod");
    new ((void*)data_0070EAB0) sead::SafeString("walk_rod");
    new ((void*)sNpcSahasGirlAnimTable) sead::SafeString("wait");
    new ((void*)data_0070EAC8) sead::SafeString("talk");
    new ((void*)data_0070EAD4) sead::SafeString("step");
    new ((void*)data_0070EAE0) sead::SafeString("walk");
    new ((void*)data_0070EAEC) sead::SafeString("shock_wait");
    new ((void*)&sNpcSahasGirlSubModelName) sead::SafeString("HandR");
    sNpcSahasGirlParam.mWalkSpeed = 0.035f;
    sNpcSahasGirlParam.mScale = 1.0f;
    sNpcSahasGirlParam.mLookTurnMin = 3.0f;
    sNpcSahasGirlParam.mLookTurnMax = 5.0f;
    sNpcSahasGirlParam.mLookDistance = 3.0f;
    sNpcSahasGirlParam.mInteractRadius = 1.5f;
    sNpcSahasGirlParam.mBlendFrames = 0xE;
    sNpcSahasGirlParam.mLookAngle = 0x5F;
    sNpcSahasGirlParam.mTalkAngle = 0xB4;
    sNpcSahasGirlParam.mCameraPitch = -0x12;
    sNpcSahasGirlParam.mMinHeadPitch = -0x14;
    sNpcSahasGirlParam.mMaxHeadPitch = 0xF;
    sNpcSahasGirlParam.mMaxHeadYaw = 0x28;
    sNpcSahasGirlParam.mMaxSpineYaw = 0xA;
    sNpcSahasGirlActionSlotNames.mPtrNum = 0;
    sNpcSahasGirlActionSlotNames.mPtrNumMax = 5;
    sNpcSahasGirlActionSlotNames.mPtrs = (void**)data_0077D9B4;
    new ((void*)&sNpcSahasGirlProfile) ActorProfile((s32)&createNpcSahasGirl, cActorId_NpcSahasGirl, "NpcSahasGirl", (sead::PtrArrayImpl*)&sNpcSahasGirlActionSlotNames, "NPC\203\101\203\130\203\164\203\100\203\213(\203\211\203\116\203\140\203\203)" /* NPCアスファル(ラクチャ) */, NULL);
}

void initNpcZoraQueenStatics()
{
    sNpcZoraQueenTimeouts.mInfiniteLow = -1;
    sNpcZoraQueenTimeouts.mInfiniteHigh = -1;
    sNpcZoraQueenTimeouts.mZeroLow = 0;
    sNpcZoraQueenTimeouts.mZeroHigh = 0;
    new ((void*)sNpcZoraQueenBigArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00781CE8) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00781CF0) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00781CF8) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcZoraQueenBigAnimTable) sead::SafeString("wait");
    new ((void*)data_0070F284) sead::SafeString("talk");
    new ((void*)data_0070F290) sead::SafeString("eat");
    new ((void*)data_0070F29C) sead::SafeString("dive");
    new ((void*)data_0070F2A8) sead::SafeString("struggle_before");
    new ((void*)data_0070F2B4) sead::SafeString("struggle_after");
    new ((void*)sNpcZoraQueenSmallAnimTable) sead::SafeString("wait");
    new ((void*)data_0070F2CC) sead::SafeString("talk");
    new ((void*)data_0070F2D8) sead::SafeString("step");
    new ((void*)data_0070F2E4) sead::SafeString("jump");
    sNpcZoraQueenBigParam.mLookTurnMax = 5.0f;
    sNpcZoraQueenBigParam.mLookDistance = 3.0f;
    sNpcZoraQueenBigParam.mInteractRadius = 2.0f;
    sNpcZoraQueenBigParam.mWalkSpeed = 0.04f;
    sNpcZoraQueenBigParam.mScale = 1.0f;
    sNpcZoraQueenBigParam.mLookTurnMin = 1.5f;
    sNpcZoraQueenBigParam.mBlendFrames = 0xA;
    sNpcZoraQueenBigParam.mLookAngle = 0x5F;
    sNpcZoraQueenBigParam.mTalkAngle = 0xB4;
    sNpcZoraQueenBigParam.mCameraPitch = 0;
    sNpcZoraQueenBigParam.mMinHeadPitch = 0xEC;
    sNpcZoraQueenBigParam.mMaxHeadPitch = 0xF;
    sNpcZoraQueenBigParam.mMaxHeadYaw = 0x1E;
    sNpcZoraQueenBigParam.mMaxSpineYaw = 0xA;
    sNpcZoraQueenSmallParam.mLookTurnMax = 5.0f;
    sNpcZoraQueenSmallParam.mLookDistance = 3.0f;
    sNpcZoraQueenSmallParam.mInteractRadius = 3.5f;
    sNpcZoraQueenSmallParam.mWalkSpeed = 0.04f;
    sNpcZoraQueenSmallParam.mScale = 1.0f;
    sNpcZoraQueenSmallParam.mLookTurnMin = 1.5f;
    sNpcZoraQueenSmallParam.mBlendFrames = 0xF;
    sNpcZoraQueenSmallParam.mLookAngle = 0x5F;
    sNpcZoraQueenSmallParam.mTalkAngle = 0xB4;
    sNpcZoraQueenSmallParam.mCameraPitch = 0xEC;
    sNpcZoraQueenSmallParam.mMinHeadPitch = 0xD8;
    sNpcZoraQueenSmallParam.mMaxHeadPitch = 0x14;
    sNpcZoraQueenSmallParam.mMaxHeadYaw = 0x14;
    sNpcZoraQueenSmallParam.mMaxSpineYaw = 0xA;
    sNpcZoraQueenBigActionSlotNames.mPtrs = (void**)data_0078181C;
    sNpcZoraQueenBigActionSlotNames.mPtrNumMax = 5;
    sNpcZoraQueenBigActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcZoraQueenBigProfile) ActorProfile((s32)&createNpcZoraQueenBig, cActorId_NpcZoraQueenBig, "NpcZoraQueenBig", (sead::PtrArrayImpl*)&sNpcZoraQueenBigActionSlotNames, "\203\135\201\133\203\211\217\227\211\244(\221\345)" /* ゾーラ女王(大) */, NULL);
    sNpcZoraQueenSmallActionSlotNames.mPtrs = (void**)data_00781A84;
    sNpcZoraQueenSmallActionSlotNames.mPtrNumMax = 5;
    sNpcZoraQueenSmallActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcZoraQueenSmallProfile) ActorProfile((s32)&createNpcZoraQueenSmall, cActorId_NpcZoraQueenSmall, "NpcZoraQueenSmall", (sead::PtrArrayImpl*)&sNpcZoraQueenSmallActionSlotNames, "\203\135\201\133\203\211\217\227\211\244(\217\254)" /* ゾーラ女王(小) */, NULL);
}

void initObjBoomerangStatics()
{
    sObjBoomerangTimeouts.mInfiniteLow = -1;
    sObjBoomerangTimeouts.mInfiniteHigh = -1;
    sObjBoomerangTimeouts.mZeroLow = 0;
    sObjBoomerangTimeouts.mZeroHigh = 0;
    new ((void*)sObjBoomerangItemNames) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00783078) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00783080) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00783088) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00783090) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00783098) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_007830A0) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_007830A8) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_007830B0) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_007830B8) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_007830C0) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_007830C8) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007830D0) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007830D8) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_007830E0) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_007830E8) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_007830F0) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_007830F8) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00783100) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00783108) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00783110) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00783118) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00783120) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00783128) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00783130) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00783138) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00783140) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00783148) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00783150) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00783158) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00783160) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00783168) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sBoomerangMaxHitAngle = degToAngle(85.0f);
    sBoomerangSpinSpeed = degToAngle(30.0f);
    sBoomerangSpinSpeedLv2 = degToAngle(50.0f);
    sBoomerangMaxTurn = degToAngle(100.0f);
    sBoomerangLavaEffectAngle = degToAngle(0.0f);
    sObjBoomerangActionSlotNames.mPtrs = (void**)data_0078317C;
    sObjBoomerangActionSlotNames.mPtrNumMax = 5;
    sObjBoomerangActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjBoomerangProfile) ActorProfile((s32)&createObjBoomerang, cActorId_ObjBoomerang, "ObjBoomerang", (sead::PtrArrayImpl*)&sObjBoomerangActionSlotNames, "\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */, NULL);
    sObjBoomerangRentalActionSlotNames.mPtrNumMax = 5;
    sObjBoomerangRentalActionSlotNames.mPtrs = (void**)data_007833E4;
    sObjBoomerangRentalActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjBoomerangRentalProfile) ActorProfile((s32)&createObjBoomerangRental, cActorId_ObjBoomerangRental, "ObjBoomerangRental", (sead::PtrArrayImpl*)&sObjBoomerangRentalActionSlotNames, "\203\165\201\133\203\201\203\211\203\223(\203\214\203\223\203\136\203\213)" /* ブーメラン(レンタル) */, NULL);
    sObjBoomerangHyphaActionSlotNames.mPtrNumMax = 5;
    sObjBoomerangHyphaActionSlotNames.mPtrs = (void**)data_0078364C;
    sObjBoomerangHyphaActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjBoomerangHyphaProfile) ActorProfile((s32)&createObjBoomerangHypha, cActorId_ObjBoomerangHypha, "ObjBoomerangHypha", (sead::PtrArrayImpl*)&sObjBoomerangHyphaActionSlotNames, "\203\165\201\133\203\201\203\211\203\223(\213\255\211\273\224\305)" /* ブーメラン(強化版) */, NULL);
}

void initObjDemonBaseStatics()
{
    sObjDemonBaseTimeouts.mInfiniteLow = -1;
    sObjDemonBaseTimeouts.mInfiniteHigh = -1;
    sObjDemonBaseTimeouts.mZeroLow = 0;
    sObjDemonBaseTimeouts.mZeroHigh = 0;
    sObjDemonMiniGameAngleX = degToAngle(-25.0f);
    sDemonActorIds[0] = cActorId_ObjDemonPurple;
    sDemonActorIds[1] = cActorId_ObjDemonBlue;
    sDemonActorIds[2] = cActorId_ObjDemonYellow;
}

void initObjDemonBlueStatics()
{
    sObjDemonBlueTimeouts.mInfiniteLow = -1;
    sObjDemonBlueTimeouts.mInfiniteHigh = -1;
    sObjDemonBlueTimeouts.mZeroLow = 0;
    sObjDemonBlueTimeouts.mZeroHigh = 0;
    sObjDemonBlueActionSlotNames.mPtrNum = 0;
    sObjDemonBlueActionSlotNames.mPtrNumMax = 5;
    sObjDemonBlueActionSlotNames.mPtrs = (void**)data_007844FC;
    new ((void*)&sObjDemonBlueProfile) ActorProfile((s32)&createObjDemonBlue, cActorId_ObjDemonBlue, "ObjDemonBlue", (sead::PtrArrayImpl*)&sObjDemonBlueActionSlotNames, "\226\202\225\250\202\314\212\314\201\151\220\302\201\152" /* 魔物の肝（青） */, NULL);
}

void initObjGrassLiftStatics()
{
    sObjGrassLiftTimeouts.mInfiniteLow = -1;
    sObjGrassLiftTimeouts.mInfiniteHigh = -1;
    sObjGrassLiftTimeouts.mZeroLow = 0;
    sObjGrassLiftTimeouts.mZeroHigh = 0;
    sObjGrassLiftActionSlotNames.mPtrNumMax = 5;
    sObjGrassLiftActionSlotNames.mPtrs = (void**)data_00786F80;
    sObjGrassLiftActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjGrassLiftProfile) ActorProfile((s32)&createObjGrassLift, cActorId_ObjGrassLift, "ObjGrassLift", (sead::PtrArrayImpl*)&sObjGrassLiftActionSlotNames, "\221\220\201\151\214\365\201\105\216\235\202\277\217\343\202\260\227\160\201\152" /* 草（光・持ち上げ用） */, NULL);
    sObjGrassLiftDarkActionSlotNames.mPtrNumMax = 5;
    sObjGrassLiftDarkActionSlotNames.mPtrs = (void**)data_007871E8;
    sObjGrassLiftDarkActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjGrassLiftDarkProfile) ActorProfile((s32)&createObjGrassLift, cActorId_ObjGrassLiftDark, "ObjGrassLiftDark", (sead::PtrArrayImpl*)&sObjGrassLiftDarkActionSlotNames, "\221\220\201\151\210\305\201\105\216\235\202\277\217\343\202\260\227\160\201\152" /* 草（闇・持ち上げ用） */, NULL);
}

void initObjJewelMaskStatics()
{
    sObjJewelMaskTimeouts.mInfiniteLow = -1;
    sObjJewelMaskTimeouts.mInfiniteHigh = -1;
    sObjJewelMaskTimeouts.mZeroLow = 0;
    sObjJewelMaskTimeouts.mZeroHigh = 0;
    new ((void*)sObjJewelMaskAnimNames) sead::SafeString("wait");
    new ((void*)data_0078947C) sead::SafeString("break");
    new ((void*)sObjJewelMaskMaterialAnimNames) sead::SafeString("JewelMask");
    sObjJewelMaskActionSlotNames.mPtrNum = 0;
    sObjJewelMaskActionSlotNames.mPtrNumMax = 5;
    sObjJewelMaskActionSlotNames.mPtrs = (void**)data_00789218;
    new ((void*)&sObjJewelMaskProfile) ActorProfile((s32)&createObjJewelMask, cActorId_ObjJewelMask, "ObjJewelMask", (sead::PtrArrayImpl*)&sObjJewelMaskActionSlotNames, "\203\127\203\205\203\107\203\213\203\175\203\130\203\116" /* ジュエルマスク */, NULL);
}

void initObjLynelFireStatics()
{
    sObjLynelFireTimeouts.mInfiniteLow = -1;
    sObjLynelFireTimeouts.mInfiniteHigh = -1;
    sObjLynelFireTimeouts.mZeroLow = 0;
    sObjLynelFireTimeouts.mZeroHigh = 0;
    sObjLynelFireActionSlotNames.mPtrNum = 0;
    sObjLynelFireActionSlotNames.mPtrNumMax = 5;
    sObjLynelFireActionSlotNames.mPtrs = (void**)data_0078AB98;
    new ((void*)&sObjLynelFireProfile) ActorProfile((s32)&createObjLynelFire, cActorId_ObjLynelFire, "ObjLynelFire", (sead::PtrArrayImpl*)&sObjLynelFireActionSlotNames, "\203\211\203\103\203\154\203\213\211\212" /* ライネル炎 */, NULL);
}

void initRupeeActorIdsStatics()
{
    sRupeeActorIdsTimeouts.mInfiniteLow = -1;
    sRupeeActorIdsTimeouts.mInfiniteHigh = -1;
    sRupeeActorIdsTimeouts.mZeroLow = 0;
    sRupeeActorIdsTimeouts.mZeroHigh = 0;
    sRupeeActorIds[0] = cActorId_ObjRupee;
    sRupeeActorIds[1] = cActorId_ObjRupee;
    sRupeeActorIds[2] = cActorId_ObjRupee;
    sRupeeActorIds[3] = cActorId_ObjRupee;
    sRupeeActorIds[4] = cActorId_ObjRupeeSilver;
    sRupeeActorIds[5] = cActorId_ObjRupeeGold;
}

void initObjRupeeGoldStatics()
{
    sObjRupeeGoldTimeouts.mInfiniteLow = -1;
    sObjRupeeGoldTimeouts.mInfiniteHigh = -1;
    sObjRupeeGoldTimeouts.mZeroLow = 0;
    sObjRupeeGoldTimeouts.mZeroHigh = 0;
    sObjRupeeGoldActionSlotNames.mPtrNum = 0;
    sObjRupeeGoldActionSlotNames.mPtrNumMax = 5;
    sObjRupeeGoldActionSlotNames.mPtrs = (void**)data_00790A48;
    new ((void*)&sObjRupeeGoldProfile) ActorProfile((s32)&createObjRupeeGold, cActorId_ObjRupeeGold, "ObjRupeeGold", (sead::PtrArrayImpl*)&sObjRupeeGoldActionSlotNames, "\202\122\202\117\202\117\203\213\203\163\201\133" /* ３００ルピー */, NULL);
}

void initObjScarecrowStatics()
{
    sObjScarecrowTimeouts.mInfiniteLow = -1;
    sObjScarecrowTimeouts.mInfiniteHigh = -1;
    sObjScarecrowTimeouts.mZeroLow = 0;
    sObjScarecrowTimeouts.mZeroHigh = 0;
    new ((void*)sObjScarecrowAnimNames) sead::SafeString("damage");
    new ((void*)data_00791D1C) sead::SafeString("damage");
    new ((void*)data_00791D24) sead::SafeString("dead");
    sScarecrowHitColor[0] = 0xDC;
    sScarecrowHitColor[1] = 0xFF;
    sScarecrowHitColor[2] = 0xFF;
    sScarecrowHitColor[3] = 0xFF;
    sScarecrowBirdOffset.x = 0.0f;
    sScarecrowBirdOffset.y = 1.7f;
    sScarecrowBirdOffset.z = 0.0f;
    sObjScarecrowActionSlotNames.mPtrNum = 0;
    sObjScarecrowActionSlotNames.mPtrNumMax = 5;
    sObjScarecrowActionSlotNames.mPtrs = (void**)data_00791AB8;
    new ((void*)&sObjScarecrowProfile) ActorProfile((s32)&createObjScarecrow, cActorId_ObjScarecrow, "ObjScarecrow", (sead::PtrArrayImpl*)&sObjScarecrowActionSlotNames, "\202\251\202\251\202\265" /* かかし */, NULL);
}

void initObjShockWaveStatics()
{
    sObjShockWaveTimeouts.mInfiniteLow = -1;
    sObjShockWaveTimeouts.mInfiniteHigh = -1;
    sObjShockWaveTimeouts.mZeroLow = 0;
    sObjShockWaveTimeouts.mZeroHigh = 0;
    sObjShockWaveActionSlotNames.mPtrNum = 0;
    sObjShockWaveActionSlotNames.mPtrNumMax = 5;
    sObjShockWaveActionSlotNames.mPtrs = (void**)data_00791D44;
    new ((void*)&sObjShockWaveProfile) ActorProfile((s32)&createObjShockWave, cActorId_ObjShockWave, "ObjShockWave", (sead::PtrArrayImpl*)&sObjShockWaveActionSlotNames, "\217\325\214\202\224\147" /* 衝撃波 */, NULL);
}

void initObjSwordBeamStatics()
{
    sObjSwordBeamTimeouts.mInfiniteLow = -1;
    sObjSwordBeamTimeouts.mInfiniteHigh = -1;
    sObjSwordBeamTimeouts.mZeroLow = 0;
    sObjSwordBeamTimeouts.mZeroHigh = 0;
    data_0070FA60 = degToAngle(25.0f);
    data_0070FA64 = degToAngle(30.0f);
    sObjSwordBeamActionSlotNames.mPtrNum = 0;
    sObjSwordBeamActionSlotNames.mPtrNumMax = 5;
    sObjSwordBeamActionSlotNames.mPtrs = (void**)data_00793F74;
    new ((void*)&sObjSwordBeamProfile) ActorProfile((s32)&createObjSwordBeam, cActorId_ObjSwordBeam, "ObjSwordBeam", (sead::PtrArrayImpl*)&sObjSwordBeamActionSlotNames, "\214\225\203\162\201\133\203\200" /* 剣ビーム */, NULL);
}

void initPlayerObjectStatics()
{
    sPlayerObjectTimeouts.mInfiniteLow = -1;
    sPlayerObjectTimeouts.mInfiniteHigh = -1;
    sPlayerObjectTimeouts.mZeroLow = 0;
    sPlayerObjectTimeouts.mZeroHigh = 0;
    new ((void*)sPlayerObjectArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00796400) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00796408) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00796410) sead::SafeString("N_ArrowR_00");
    data_00796418 = 0.0f;
    data_0079641C = 1.5f;
    data_00796420 = 1.0f;
    sPlayerObjectActionSlotNames.mPtrNum = 0;
    sPlayerObjectActionSlotNames.mPtrNumMax = 5;
    sPlayerObjectActionSlotNames.mPtrs = (void**)data_0079619C;
    new ((void*)&sPlayerObjectProfile) ActorProfile((s32)&createPlayerObject, cActorId_PlayerObject, "PlayerObject", (sead::PtrArrayImpl*)&sPlayerObjectActionSlotNames, "\203\166\203\214\203\103\203\204\201\133\203\111\203\165\203\127\203\106\203\116\203\147" /* プレイヤーオブジェクト */, NULL);
}

void initTimeouts_005B8ACC()
{
    sTimeouts_00711DD8.mInfiniteLow = -1;
    sTimeouts_00711DD8.mInfiniteHigh = -1;
    sTimeouts_00711DD8.mZeroLow = 0;
    sTimeouts_00711DD8.mZeroHigh = 0;
}

void initTimeouts_005B8AF8()
{
    sTimeouts_00712400.mInfiniteLow = -1;
    sTimeouts_00712400.mInfiniteHigh = -1;
    sTimeouts_00712400.mZeroLow = 0;
    sTimeouts_00712400.mZeroHigh = 0;
}

void initGameResourceMgrStatics()
{
    sGameResourceMgrTimeouts.mInfiniteLow = -1;
    sGameResourceMgrTimeouts.mInfiniteHigh = -1;
    sGameResourceMgrTimeouts.mZeroLow = 0;
    sGameResourceMgrTimeouts.mZeroHigh = 0;
}

void initBackgroundThreadMgrStatics()
{
    sBackgroundThreadMgrTimeouts.mInfiniteLow = -1;
    sBackgroundThreadMgrTimeouts.mInfiniteHigh = -1;
    sBackgroundThreadMgrTimeouts.mZeroLow = 0;
    sBackgroundThreadMgrTimeouts.mZeroHigh = 0;
}

void initTagEnvEffectStatics()
{
    sTagEnvEffectTimeouts.mInfiniteLow = -1;
    sTagEnvEffectTimeouts.mInfiniteHigh = -1;
    sTagEnvEffectTimeouts.mZeroLow = 0;
    sTagEnvEffectTimeouts.mZeroHigh = 0;
    sTagEnvEffectActionSlotNames.mPtrNum = 0;
    sTagEnvEffectActionSlotNames.mPtrNumMax = 5;
    sTagEnvEffectActionSlotNames.mPtrs = (void**)data_00798C50;
    new ((void*)&sTagEnvEffectProfile) ActorProfile((s32)&createTagEnvEffect, cActorId_TagEnvEffect, "TagEnvEffect", (sead::PtrArrayImpl*)&sTagEnvEffectActionSlotNames, "\212\302\213\253\203\107\203\164\203\106\203\116\203\147\203\136\203\117" /* 環境エフェクトタグ */, NULL);
}

void initTagEventTalkStatics()
{
    sTagEventTalkTimeouts.mInfiniteLow = -1;
    sTagEventTalkTimeouts.mInfiniteHigh = -1;
    sTagEventTalkTimeouts.mZeroLow = 0;
    sTagEventTalkTimeouts.mZeroHigh = 0;
    new ((void*)sTagEventTalkArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079911C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00799124) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079912C) sead::SafeString("N_ArrowR_00");
    sTagEventTalkActionSlotNames.mPtrNum = 0;
    sTagEventTalkActionSlotNames.mPtrNumMax = 5;
    sTagEventTalkActionSlotNames.mPtrs = (void**)data_00798EB8;
    new ((void*)&sTagEventTalkProfile) ActorProfile((s32)&createTagEventTalk, cActorId_TagEventTalk, "TagEventTalk", (sead::PtrArrayImpl*)&sTagEventTalkActionSlotNames, "\211\357\230\142\203\136\203\117" /* 会話タグ */, NULL);
}

void initTagItemEventStatics()
{
    sTagItemEventTimeouts.mInfiniteLow = -1;
    sTagItemEventTimeouts.mInfiniteHigh = -1;
    sTagItemEventTimeouts.mZeroLow = 0;
    sTagItemEventTimeouts.mZeroHigh = 0;
    new ((void*)sTagItemEventArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00799874) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079987C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00799884) sead::SafeString("N_ArrowR_00");
    sTagItemEventActionSlotNames.mPtrNum = 0;
    sTagItemEventActionSlotNames.mPtrNumMax = 5;
    sTagItemEventActionSlotNames.mPtrs = (void**)data_00799610;
    new ((void*)&sTagItemEventProfile) ActorProfile((s32)&createTagItemEvent, cActorId_TagItemEvent, "TagItemEvent", (sead::PtrArrayImpl*)&sTagItemEventActionSlotNames, "\203\101\203\103\203\145\203\200\203\103\203\170\203\223\203\147\203\136\203\117" /* アイテムイベントタグ */, NULL);
}

void initTimeouts_005B8F14()
{
    sTimeouts_00712F38.mInfiniteLow = -1;
    sTimeouts_00712F38.mInfiniteHigh = -1;
    sTimeouts_00712F38.mZeroLow = 0;
    sTimeouts_00712F38.mZeroHigh = 0;
}

void initTimeouts_005B8F40()
{
    sTimeouts_00713320.mInfiniteLow = -1;
    sTimeouts_00713320.mInfiniteHigh = -1;
    sTimeouts_00713320.mZeroLow = 0;
    sTimeouts_00713320.mZeroHigh = 0;
}

void initTimeouts_005B8F6C()
{
    sTimeouts_00713350.mInfiniteLow = -1;
    sTimeouts_00713350.mInfiniteHigh = -1;
    sTimeouts_00713350.mZeroLow = 0;
    sTimeouts_00713350.mZeroHigh = 0;
}

void initTimeouts_005B8F98()
{
    sTimeouts_00713380.mInfiniteLow = -1;
    sTimeouts_00713380.mInfiniteHigh = -1;
    sTimeouts_00713380.mZeroLow = 0;
    sTimeouts_00713380.mZeroHigh = 0;
}

void initTimeouts_005B8FC4()
{
    sTimeouts_00714210.mInfiniteLow = -1;
    sTimeouts_00714210.mInfiniteHigh = -1;
    sTimeouts_00714210.mZeroLow = 0;
    sTimeouts_00714210.mZeroHigh = 0;
}

void initCounterDisplayStatics()
{
    sCounterDisplayTimeouts.mInfiniteLow = -1;
    sCounterDisplayTimeouts.mInfiniteHigh = -1;
    sCounterDisplayTimeouts.mZeroLow = 0;
    sCounterDisplayTimeouts.mZeroHigh = 0;
    new ((void*)&sRupeeLayoutName) sead::SafeString("Gm_RupeeT");
    new ((void*)sRupeeTPaneNames) sead::SafeString("N_KimoB_00");
    new ((void*)data_0079C884) sead::SafeString("N_KimoY_00");
    new ((void*)data_0079C88C) sead::SafeString("N_KimoP_00");
    new ((void*)data_0079C894) sead::SafeString("N_GameCoin_00");
    __aeabi_atexit();
}

void initHeartIconStatics()
{
    sHeartIconTimeouts.mInfiniteLow = -1;
    sHeartIconTimeouts.mInfiniteHigh = -1;
    sHeartIconTimeouts.mZeroLow = 0;
    sHeartIconTimeouts.mZeroHigh = 0;
    new ((void*)sHeartIconAnimNames) sead::SafeString("Life0-1");
    new ((void*)data_0079C8E4) sead::SafeString("Life1-0");
    new ((void*)data_0079C8EC) sead::SafeString("Life1-2");
    new ((void*)data_0079C8F4) sead::SafeString("Life2-1");
    new ((void*)data_0079C8FC) sead::SafeString("Life2-3");
    new ((void*)data_0079C904) sead::SafeString("Life3-2");
    new ((void*)data_0079C90C) sead::SafeString("Life3-4");
    new ((void*)data_0079C914) sead::SafeString("Life4-3");
    new ((void*)data_0079C91C) sead::SafeString("In");
    new ((void*)data_0079C924) sead::SafeString("SetInactive");
    new ((void*)data_0079C92C) sead::SafeString("SetActive");
    new ((void*)data_0079C934) sead::SafeString("WaitActive");
    __aeabi_atexit();
}

void initItemNameStatics()
{
    sItemNameTimeouts.mInfiniteLow = -1;
    sItemNameTimeouts.mInfiniteHigh = -1;
    sItemNameTimeouts.mZeroLow = 0;
    sItemNameTimeouts.mZeroHigh = 0;
}

void initTimeouts_005B9248()
{
    sTimeouts_007147F0.mInfiniteLow = -1;
    sTimeouts_007147F0.mInfiniteHigh = -1;
    sTimeouts_007147F0.mZeroLow = 0;
    sTimeouts_007147F0.mZeroHigh = 0;
}

void initTimeouts_005B9274()
{
    sTimeouts_00714810.mInfiniteLow = -1;
    sTimeouts_00714810.mInfiniteHigh = -1;
    sTimeouts_00714810.mZeroLow = 0;
    sTimeouts_00714810.mZeroHigh = 0;
}

void initTimeouts_005B92A0()
{
    sTimeouts_00714AD8.mInfiniteLow = -1;
    sTimeouts_00714AD8.mInfiniteHigh = -1;
    sTimeouts_00714AD8.mZeroLow = 0;
    sTimeouts_00714AD8.mZeroHigh = 0;
}

void initTimeouts_005B92CC()
{
    sTimeouts_00716460.mInfiniteLow = -1;
    sTimeouts_00716460.mInfiniteHigh = -1;
    sTimeouts_00716460.mZeroLow = 0;
    sTimeouts_00716460.mZeroHigh = 0;
}

void initDateTimeLimits()
{
    (s32&)sDateTime2189 = 0x7898BFF;
    data_00714984 = 0x574;
    (s32&)sDateTime1900 = 0x43323000;
    data_0071497C = -0x2DF;
}

void func_005B9330()
{
    data_00714B98 = (s32)&sTypeInfo_00716484;
}

void func_005B9348()
{
    data_007A88F4 = 0;
    data_007A88F8 = 0;
    data_007A88FC = -1;
    __aeabi_atexit();
}

void func_005B9378()
{
    data_007A0448 = 0;
    data_007A044C = 0;
    data_007A0450 = 0;
    data_007A0444 = (s32)data_006B47B4;
    __aeabi_atexit();
}

void initInitAllocatorStatics()
{
    sInitAllocatorTimeouts.mInfiniteLow = -1;
    sInitAllocatorTimeouts.mInfiniteHigh = -1;
    sInitAllocatorTimeouts.mZeroLow = 0;
    sInitAllocatorTimeouts.mZeroHigh = 0;
}

void func_005B93DC()
{
    data_00716488 = (s32)&sTypeInfo_00714C60;
    data_0071648C = (s32)&data_00716488;
    data_00716490 = (s32)&data_00716488;
    data_00716494 = (s32)&data_00716488;
}

void initBoundingTypeInfo()
{
    sBoundingTypeInfo = (s32)&sPaneTypeInfo;
}

void func_005B9428()
{
    data_00714C70 = 0;
}

void initTimeouts_005B943C()
{
    sTimeouts_007166B8.mInfiniteLow = -1;
    sTimeouts_007166B8.mInfiniteHigh = -1;
    sTimeouts_007166B8.mZeroLow = 0;
    sTimeouts_007166B8.mZeroHigh = 0;
}

void initTimeouts_005B9468()
{
    sTimeouts_007165A8.mInfiniteLow = -1;
    sTimeouts_007165A8.mInfiniteHigh = -1;
    sTimeouts_007165A8.mZeroLow = 0;
    sTimeouts_007165A8.mZeroHigh = 0;
}

void initTimeouts_005B9494()
{
    sTimeouts_007151E0.mInfiniteLow = -1;
    sTimeouts_007151E0.mInfiniteHigh = -1;
    sTimeouts_007151E0.mZeroLow = 0;
    sTimeouts_007151E0.mZeroHigh = 0;
}

void initTimeouts_005B94C0()
{
    sTimeouts_007150A8.mInfiniteLow = -1;
    sTimeouts_007150A8.mInfiniteHigh = -1;
    sTimeouts_007150A8.mZeroLow = 0;
    sTimeouts_007150A8.mZeroHigh = 0;
}

void initTimeouts_005B94EC()
{
    sTimeouts_00715170.mInfiniteLow = -1;
    sTimeouts_00715170.mInfiniteHigh = -1;
    sTimeouts_00715170.mZeroLow = 0;
    sTimeouts_00715170.mZeroHigh = 0;
}

void initTimeouts_005B9518()
{
    sTimeouts_00714E98.mInfiniteLow = -1;
    sTimeouts_00714E98.mInfiniteHigh = -1;
    sTimeouts_00714E98.mZeroLow = 0;
    sTimeouts_00714E98.mZeroHigh = 0;
}

void initTimeouts_005B9544()
{
    sTimeouts_00725808.mInfiniteLow = -1;
    sTimeouts_00725808.mInfiniteHigh = -1;
    sTimeouts_00725808.mZeroLow = 0;
    sTimeouts_00725808.mZeroHigh = 0;
}

void initTimeouts_005B9570()
{
    sTimeouts_00714EA8.mInfiniteLow = -1;
    sTimeouts_00714EA8.mInfiniteHigh = -1;
    sTimeouts_00714EA8.mZeroLow = 0;
    sTimeouts_00714EA8.mZeroHigh = 0;
}

void initTimeouts_005B959C()
{
    sTimeouts_007153C0.mInfiniteLow = -1;
    sTimeouts_007153C0.mInfiniteHigh = -1;
    sTimeouts_007153C0.mZeroLow = 0;
    sTimeouts_007153C0.mZeroHigh = 0;
}

void initTimeouts_005B95C8()
{
    sTimeouts_00715068.mInfiniteLow = -1;
    sTimeouts_00715068.mInfiniteHigh = -1;
    sTimeouts_00715068.mZeroLow = 0;
    sTimeouts_00715068.mZeroHigh = 0;
}
