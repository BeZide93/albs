#include "System/StaticInitializersMassPot.hpp"

#include "Actor/ActorCallbacks4.hpp"
#include "Actor/ActorFactories1.hpp"
#include "Actor/ActorFactories1B.hpp"
#include "Actor/ActorFactories1C.hpp"
#include "Actor/ActorFactories2.hpp"
#include "Actor/ActorFactories3.hpp"
#include "Actor/ActorFactories5.hpp"
#include "Actor/ActorFactories7.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBee.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyPoe.hpp"
#include "Actor/Enemy/EnemyPoeStates.hpp"
#include "Actor/Npc/NpcBardBase.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Npc/NpcInpa.hpp"
#include "Actor/Npc/NpcMaple.hpp"
#include "Actor/Npc/NpcMapleEvent.hpp"
#include "Actor/Npc/NpcThief.hpp"
#include "Actor/Object/MassPot.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MassTree.hpp"
#include "Actor/Object/MojRaft.hpp"
#include "Actor/Object/MojTombBase.hpp"
#include "Actor/Object/ObjApple.hpp"
#include "Actor/Object/ObjPot.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/TalkFlowPlayerParts.hpp"
#include "Field/MapFieldParts.hpp"
#include "Input/PadStatus.hpp"
#include "Library/ExpHeapAllocator.hpp"
#include "Library/GxCommands.hpp"
#include "Math/Angle.hpp"
#include "Net/BoxName.hpp"
#include "Sound/AudioRenderer.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/S_0078FE24.hpp"
#include "System/S_0079008C.hpp"
#include "System/S_007902F4.hpp"
#include "System/S_0079055C.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays13.hpp"
#include "System/StaticArrays15.hpp"
#include "System/StaticArrays16.hpp"
#include "System/StaticArrays17.hpp"
#include "System/StaticArrays2.hpp"
#include "System/StaticArrays5.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern f32 sEnemyBeeDefaultBaseScale;
extern f32 sEnemyGraveyardPoeDefaultBaseScale;
extern f32 sEnemyForestPoeDefaultBaseScale;
extern f32 sEnemyHyuDefaultBaseScale;
extern f32 sEnemyGhiniDefaultBaseScale;
extern f32 sEnemyLightGhiniDefaultBaseScale;
extern u8 data_006EFD34[];
extern TimeoutConstants sActorMgrTimeouts;
extern TimeoutConstants sTimeouts_00709E60;
extern TimeoutConstants sShadowLinkMgrTimeouts;
extern TimeoutConstants sEffectMgrTimeouts;
extern f32* sEnemyBeeBaseScale;
extern TimeoutConstants sEnemyBeeTimeouts;
extern TimeoutConstants sEnemyMgrTimeouts;
extern f32* sEnemyGraveyardPoeBaseScale;
extern f32* sEnemyForestPoeBaseScale;
extern f32* sEnemyHyuBaseScale;
extern f32* sEnemyGhiniBaseScale;
extern f32* sEnemyLightGhiniBaseScale;
extern TimeoutConstants sEnemyPoeTimeouts;
extern TimeoutConstants sEventMgrTimeouts;
extern TimeoutConstants sTimeouts_0070B820;
extern TimeoutConstants sTimeouts_0070BB70;
extern TimeoutConstants sMojCloudTimeouts;
extern TimeoutConstants sMojDiaryTimeouts;
extern TimeoutConstants sMojRaftTimeouts;
extern TimeoutConstants sMojTombTimeouts;
extern TimeoutConstants sMojWindTimeouts;
extern TimeoutConstants sMapBlockTimeouts;
extern TimeoutConstants sTimeouts_0070C480;
extern TimeoutConstants sMapFieldTimeouts;
extern TimeoutConstants sMapFixedTimeouts;
extern TimeoutConstants sMapFloatTimeouts;
extern TimeoutConstants sMassFireTimeouts;
extern TimeoutConstants sMassPotTimeouts;
extern TimeoutConstants sMassRockTimeouts;
extern TimeoutConstants sMassTreeTimeouts;
extern TimeoutConstants sNpcBardTimeouts;
extern u8 data_0070D92C[];
extern u8 data_0070D938[];
extern u8 data_0070D944[];
extern u8 data_0070D950[];
extern u8 data_0070D968[];
extern u8 data_0070D974[];
extern TimeoutConstants sNpcStandardTimeouts;
extern u8 data_0070D9B4[];
extern u8 data_0070D9C0[];
extern u8 data_0070D9CC[];
extern TimeoutConstants sNpcHildaTimeouts;
extern u8 data_0070E104[];
extern u8 data_0070E110[];
extern u8 data_0070E11C[];
extern u8 data_0070E128[];
extern u8 data_0070E134[];
extern u8 data_0070E14C[];
extern u8 data_0070E158[];
extern u8 data_0070E164[];
extern u8 data_0070E170[];
extern u8 data_0070E17C[];
extern TimeoutConstants sNpcHinoxTimeouts;
extern u8 data_0070E1B4[];
extern u8 data_0070E1C0[];
extern u8 data_0070E1CC[];
extern u8 data_0070E1D8[];
extern u8 data_0070E1E4[];
extern u8 data_0070E1F0[];
extern u8 data_0070E1FC[];
extern u8 data_0070E208[];
extern u8 data_0070E214[];
extern u8 data_0070E220[];
extern TimeoutConstants sNpcInpaTimeouts;
extern u8 data_0070E2B4[];
extern u8 data_0070E2C0[];
extern u8 data_0070E2CC[];
extern TimeoutConstants sNpcMapleTimeouts;
extern u8 data_0070E384[];
extern u8 data_0070E390[];
extern u8 data_0070E39C[];
extern u8 data_0070E3A8[];
extern u8 data_0070E3B4[];
extern u8 data_0070E3C0[];
extern u8 data_0070E3CC[];
extern u8 data_0070E3D8[];
extern u8 data_0070E3F0[];
extern u8 data_0070E3FC[];
extern u8 data_0070E408[];
extern u8 data_0070E414[];
extern TimeoutConstants sNpcThiefTimeouts;
extern u8 data_0070EEC4[];
extern u8 data_0070EED0[];
extern u8 data_0070EEDC[];
extern u8 data_0070EEE8[];
extern u8 data_0070EEF4[];
extern u8 data_0070EF00[];
extern u8 data_0070EF0C[];
extern u8 data_0070EF18[];
extern u8 data_0070EF24[];
extern u8 data_0070EF30[];
extern TimeoutConstants sNpcZeldaTimeouts;
extern u8 data_0070F104[];
extern u8 data_0070F110[];
extern u8 data_0070F11C[];
extern u8 data_0070F128[];
extern u8 data_0070F134[];
extern u8 data_0070F140[];
extern u8 data_0070F14C[];
extern u8 data_0070F158[];
extern u8 data_0070F164[];
extern u8 data_0070F170[];
extern u8 data_0070F17C[];
extern u8 data_0070F188[];
extern u8 data_0070F194[];
extern u8 data_0070F1AC[];
extern u8 data_0070F1B8[];
extern u8 data_0070F1C4[];
extern u8 data_0070F1D0[];
extern u8 data_0070F1DC[];
extern u8 data_0070F1E8[];
extern TimeoutConstants sObjAppleTimeouts;
extern TimeoutConstants sObjRockTimeouts;
extern TimeoutConstants sSaveMgrTimeouts;
extern TimeoutConstants sErrTimeouts;
extern TimeoutConstants sTimeouts_007149C0;
extern TimeoutConstants sHidTimeouts;
extern TimeoutConstants sTimeouts_00714A00;
extern s32 data_00714A4C;
extern TimeoutConstants sDspTimeouts;
extern TimeoutConstants sTimeouts_00725820;
extern u8 data_0073536C[];
extern u8 data_00735374[];
extern u8 data_0073537C[];
extern u8 data_00735DEC[];
extern u8 data_00735DF4[];
extern u8 data_00735DFC[];
extern u8 data_00735E04[];
extern u8 data_00735E0C[];
extern u8 data_00735E14[];
extern u8 data_00735E1C[];
extern u8 data_00735E24[];
extern u8 data_00735E2C[];
extern u8 data_007369B4[];
extern u8 data_007369BC[];
extern u8 data_007369C4[];
extern u8 data_007369CC[];
extern u8 data_007369D4[];
extern u8 data_007369DC[];
extern u8 data_007369E4[];
extern u8 data_007369EC[];
extern u8 data_007369F4[];
extern u8 data_007369FC[];
extern u8 data_00736A04[];
extern u8 data_00736A0C[];
extern u8 data_00736A14[];
extern u8 data_00736A1C[];
extern u8 data_00736A24[];
extern u8 data_00736A2C[];
extern u8 data_00736A34[];
extern u8 data_00736A3C[];
extern u8 data_00736A44[];
extern u8 data_00736A4C[];
extern u8 data_00736A54[];
extern u8 data_00736A5C[];
extern u8 data_00736A64[];
extern u8 data_00736A6C[];
extern u8 data_00736A74[];
extern u8 data_00736A7C[];
extern u8 data_00736A84[];
extern u8 data_00736A8C[];
extern u8 data_00736A94[];
extern u8 data_00736A9C[];
extern u8 data_00736AA4[];
extern ActionSlotNames sEnemyBeeActionSlotNames;
extern u8 data_00736AB8[];
extern ActorProfile sEnemyBeeProfile;
extern u8 data_00736D1C[];
extern ActionSlotNames sEnemyGraveyardPoeActionSlotNames;
extern u8 data_00744424[];
extern ActorProfile sEnemyGraveyardPoeProfile;
extern ActionSlotNames sEnemyForestPoeActionSlotNames;
extern u8 data_0074468C[];
extern ActorProfile sEnemyForestPoeProfile;
extern ActionSlotNames sEnemyHyuActionSlotNames;
extern u8 data_007448F4[];
extern ActorProfile sEnemyHyuProfile;
extern ActionSlotNames sEnemyGhiniActionSlotNames;
extern u8 data_00744B5C[];
extern ActorProfile sEnemyGhiniProfile;
extern ActionSlotNames sEnemyLightGhiniActionSlotNames;
extern u8 data_00744DC4[];
extern ActorProfile sEnemyLightGhiniProfile;
extern u8 data_00745028[];
extern u8 data_00745030[];
extern u8 data_00745038[];
extern u8 data_00745048[];
extern u8 data_00745050[];
extern u8 data_00745058[];
extern u8 data_00745060[];
extern ActionSlotNames sMojCloudActionSlotNames;
extern u8 data_007526D4[];
extern ActorProfile sMojCloudProfile;
extern ActionSlotNames sMojDiaryActionSlotNames;
extern u8 data_00753344[];
extern ActorProfile sMojDiaryProfile;
extern u8 data_007535A8[];
extern u8 data_007535B0[];
extern u8 data_007535B8[];
extern u8 data_007535C8[];
extern ActionSlotNames sMojRaftActionSlotNames;
extern u8 data_0075C5E8[];
extern ActorProfile sMojRaftProfile;
extern ActionSlotNames sMojLargeRaftActionSlotNames;
extern u8 data_0075C850[];
extern ActorProfile sMojLargeRaftProfile;
extern u8 data_0075CAB4[];
extern ActionSlotNames sMojTombNormalActionSlotNames;
extern u8 data_00760D80[];
extern ActorProfile sMojTombNormalProfile;
extern ActionSlotNames sMojTombBoneAActionSlotNames;
extern u8 data_00760FE8[];
extern ActorProfile sMojTombBoneAProfile;
extern ActionSlotNames sMojTombStairsActionSlotNames;
extern u8 data_00761250[];
extern ActorProfile sMojTombStairsProfile;
extern ActionSlotNames sMojWindLActionSlotNames;
extern u8 data_00765D8C[];
extern ActorProfile sMojWindLProfile;
extern ActionSlotNames sMojWindSActionSlotNames;
extern u8 data_00765FF4[];
extern ActorProfile sMojWindSProfile;
extern u8 data_00766258[];
extern u8 data_00766260[];
extern u8 data_00766268[];
extern ActionSlotNames sMapBlockActionSlotNames;
extern u8 data_007664E4[];
extern ActorProfile sMapBlockProfile;
extern ActionSlotNames sMapFieldActionSlotNames;
extern u8 data_007669B4[];
extern ActorProfile sMapFieldProfile;
extern ActionSlotNames sMapFixedActionSlotNames;
extern u8 data_00766D1C[];
extern ActorProfile sMapFixedProfile;
extern ActionSlotNames sMapFloatRoomActionSlotNames;
extern u8 data_00766F84[];
extern ActorProfile sMapFloatRoomProfile;
extern ActionSlotNames sMapFloatFloorActionSlotNames;
extern u8 data_007671EC[];
extern ActorProfile sMapFloatFloorProfile;
extern ActionSlotNames sMapFloatAlwaysActionSlotNames;
extern u8 data_00767454[];
extern ActorProfile sMapFloatAlwaysProfile;
extern ActionSlotNames sMassFireActionSlotNames;
extern u8 data_007698AC[];
extern ActorProfile sMassFireProfile;
extern ActionSlotNames sMassPotLightActionSlotNames;
extern u8 data_0076B5BC[];
extern ActorProfile sMassPotLightProfile;
extern ActionSlotNames sMassPotSkullActionSlotNames;
extern u8 data_0076B824[];
extern ActorProfile sMassPotSkullProfile;
extern ActionSlotNames sMassRockActionSlotNames;
extern u8 data_0076BA8C[];
extern ActorProfile sMassRockProfile;
extern ActionSlotNames sMassRockLActionSlotNames;
extern u8 data_0076BCF4[];
extern ActorProfile sMassRockLProfile;
extern ActionSlotNames sMassRockSDarkActionSlotNames;
extern u8 data_0076BF5C[];
extern ActorProfile sMassRockSDarkProfile;
extern ActionSlotNames sMassRockLDarkActionSlotNames;
extern u8 data_0076C1C4[];
extern ActorProfile sMassRockLDarkProfile;
extern ActionSlotNames sMassTreeActionSlotNames;
extern u8 data_0076CC04[];
extern ActorProfile sMassTreeProfile;
extern ActionSlotNames sMassTreeDActionSlotNames;
extern u8 data_0076CE6C[];
extern ActorProfile sMassTreeDProfile;
extern ActionSlotNames sMassTreeLightYellowActionSlotNames;
extern u8 data_0076D0D4[];
extern ActorProfile sMassTreeLightYellowProfile;
extern ActionSlotNames sMassTreeDarkYellowActionSlotNames;
extern u8 data_0076D33C[];
extern ActorProfile sMassTreeDarkYellowProfile;
extern ActionSlotNames sMassTreeDarkRedActionSlotNames;
extern u8 data_0076D5A4[];
extern ActorProfile sMassTreeDarkRedProfile;
extern ActionSlotNames sMassTreeAppleActionSlotNames;
extern u8 data_0076D80C[];
extern ActorProfile sMassTreeAppleProfile;
extern ActionSlotNames sMassTreeSmallActionSlotNames;
extern u8 data_0076DA74[];
extern ActorProfile sMassTreeSmallProfile;
extern ActionSlotNames sMassTreeStumpActionSlotNames;
extern u8 data_0076DCDC[];
extern ActorProfile sMassTreeStumpProfile;
extern ActionSlotNames sMassTreeStumpDActionSlotNames;
extern u8 data_0076DF44[];
extern ActorProfile sMassTreeStumpDProfile;
extern ActionSlotNames sNpcBardActionSlotNames;
extern u8 data_007706A4[];
extern ActorProfile sNpcBardProfile;
extern ActionSlotNames sNpcBardLuteActionSlotNames;
extern u8 data_0077090C[];
extern ActorProfile sNpcBardLuteProfile;
extern u8 data_00770B70[];
extern u8 data_00770B78[];
extern u8 data_00770B80[];
extern u8 data_00770BE0[];
extern u8 data_00770BE8[];
extern u8 data_00770BF0[];
extern ActionSlotNames sNpcHildaActionSlotNames;
extern u8 data_00774CF0[];
extern ActorProfile sNpcHildaProfile;
extern u8 data_00774F54[];
extern u8 data_00774F5C[];
extern u8 data_00774F64[];
extern ActionSlotNames sNpcHinoxActionSlotNames;
extern u8 data_00774FA0[];
extern ActorProfile sNpcHinoxProfile;
extern u8 data_00775204[];
extern u8 data_0077520C[];
extern u8 data_00775214[];
extern ActionSlotNames sNpcInpaActionSlotNames;
extern u8 data_00775500[];
extern ActorProfile sNpcInpaProfile;
extern u8 data_00775764[];
extern u8 data_0077576C[];
extern u8 data_00775774[];
extern ActionSlotNames sNpcMapleActionSlotNames;
extern u8 data_00775D20[];
extern ActorProfile sNpcMapleProfile;
extern u8 data_00775F84[];
extern u8 data_00775F8C[];
extern u8 data_00775F94[];
extern ActionSlotNames sNpcThiefActionSlotNames;
extern u8 data_0077FFDC[];
extern ActorProfile sNpcThiefProfile;
extern u8 data_00780240[];
extern u8 data_00780248[];
extern u8 data_00780250[];
extern ActionSlotNames sNpcZeldaActionSlotNames;
extern u8 data_00780FBC[];
extern ActorProfile sNpcZeldaProfile;
extern ActionSlotNames sNpcZeldaDemoActionSlotNames;
extern u8 data_00781224[];
extern ActorProfile sNpcZeldaDemoProfile;
extern u8 data_00781488[];
extern u8 data_00781490[];
extern u8 data_00781498[];
extern u8 data_00781D58[];
extern u8 data_00781D60[];
extern u8 data_00781D68[];
extern u8 data_00781D70[];
extern u8 data_00781D78[];
extern u8 data_00781D80[];
extern u8 data_00781D88[];
extern u8 data_00781D90[];
extern u8 data_00781D98[];
extern u8 data_00781DA0[];
extern u8 data_00781DA8[];
extern u8 data_00781DB0[];
extern u8 data_00781DB8[];
extern u8 data_00781DC0[];
extern u8 data_00781DC8[];
extern u8 data_00781DD0[];
extern u8 data_00781DD8[];
extern u8 data_00781DE0[];
extern u8 data_00781DE8[];
extern u8 data_00781DF0[];
extern u8 data_00781DF8[];
extern u8 data_00781E00[];
extern u8 data_00781E08[];
extern u8 data_00781E10[];
extern u8 data_00781E18[];
extern u8 data_00781E20[];
extern u8 data_00781E28[];
extern u8 data_00781E30[];
extern u8 data_00781E38[];
extern u8 data_00781E40[];
extern u8 data_00781E48[];
extern ActionSlotNames sObjAppleRedActionSlotNames;
extern u8 data_00781E5C[];
extern ActorProfile sObjAppleRedProfile;
extern ActionSlotNames sObjAppleGreenActionSlotNames;
extern u8 data_007820C4[];
extern ActorProfile sObjAppleGreenProfile;
extern ActionSlotNames sObjRockActionSlotNames;
extern S_0078FE24* data_0078FE24;
extern u8 data_0078FE28[];
extern ActorProfile sObjRockProfile;
extern ActionSlotNames sObjRockLActionSlotNames;
extern S_0079008C* data_0079008C;
extern u8 data_00790090[];
extern ActorProfile sObjRockLProfile;
extern ActionSlotNames sObjRockSDarkActionSlotNames;
extern S_007902F4* data_007902F4;
extern u8 data_007902F8[];
extern ActorProfile sObjRockSDarkProfile;
extern ActionSlotNames sObjRockLDarkActionSlotNames;
extern S_0079055C* data_0079055C;
extern u8 data_00790560[];
extern ActorProfile sObjRockLDarkProfile;
extern u8 data_00796638[];
extern u8 data_00796640[];
extern u8 data_00796648[];
extern s32 data_0079D0B0;
extern s32 data_007A0334;

void initTimeouts_00598E08()
{
    sTimeouts_0070B820.mInfiniteLow = -1;
    sTimeouts_0070B820.mInfiniteHigh = -1;
    sTimeouts_0070B820.mZeroLow = 0;
    sTimeouts_0070B820.mZeroHigh = 0;
}

void initTimeouts_00598E34()
{
    sTimeouts_0070C480.mInfiniteLow = -1;
    sTimeouts_0070C480.mInfiniteHigh = -1;
    sTimeouts_0070C480.mZeroLow = 0;
    sTimeouts_0070C480.mZeroHigh = 0;
}

void initMassPotStatics()
{
    sMassPotTimeouts.mInfiniteLow = -1;
    sMassPotTimeouts.mInfiniteHigh = -1;
    sMassPotTimeouts.mZeroLow = 0;
    sMassPotTimeouts.mZeroHigh = 0;
    sMassPotShakeAngle = degToAngle(60.0f);
    sMassPotShakeDirectionSpeed = degToAngle(12.0f);
    sMassPotShakeSpeed = degToAngle(26.0f);
    sMassPotLightActionSlotNames.mPtrNumMax = 5;
    sMassPotLightActionSlotNames.mPtrs = (void**)data_0076B5BC;
    sMassPotLightActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassPotLightProfile) ActorProfile((s32)&createMassPot, cActorId_MassPotLight, "MassPotLight", (sead::PtrArrayImpl*)&sMassPotLightActionSlotNames, "\232\342\201\151\214\365:Mass\201\152" /* 壺（光:Mass） */, NULL);
    sMassPotSkullActionSlotNames.mPtrNumMax = 5;
    sMassPotSkullActionSlotNames.mPtrs = (void**)data_0076B824;
    sMassPotSkullActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassPotSkullProfile) ActorProfile((s32)&createMassPot, cActorId_MassPotSkull, "MassPotSkull", (sead::PtrArrayImpl*)&sMassPotSkullActionSlotNames, "\232\342\201\151\203\150\203\116\203\215:Mass\201\152" /* 壺（ドクロ:Mass） */, NULL);
}

void initMojRaftStatics()
{
    sMojRaftTimeouts.mInfiniteLow = -1;
    sMojRaftTimeouts.mInfiniteHigh = -1;
    sMojRaftTimeouts.mZeroLow = 0;
    sMojRaftTimeouts.mZeroHigh = 0;
    new ((void*)sMojRaftAnimNames) sead::SafeString("wait");
    new ((void*)data_0075CAB4) sead::SafeString("sink");
    sMojRaftActionSlotNames.mPtrNumMax = 5;
    sMojRaftActionSlotNames.mPtrs = (void**)data_0075C5E8;
    sMojRaftActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojRaftProfile) ActorProfile((s32)&createMojRaft, cActorId_MojRaft, "MojRaft", (sead::PtrArrayImpl*)&sMojRaftActionSlotNames, "\202\242\202\251\202\276" /* いかだ */, NULL);
    sMojLargeRaftActionSlotNames.mPtrNumMax = 5;
    sMojLargeRaftActionSlotNames.mPtrs = (void**)data_0075C850;
    sMojLargeRaftActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojLargeRaftProfile) ActorProfile((s32)&createMojRaft, cActorId_MojLargeRaft, "MojLargeRaft", (sead::PtrArrayImpl*)&sMojLargeRaftActionSlotNames, "\217\351\202\242\202\251\202\276" /* 城いかだ */, NULL);
}

void initMojTombStatics()
{
    sMojTombTimeouts.mInfiniteLow = -1;
    sMojTombTimeouts.mInfiniteHigh = -1;
    sMojTombTimeouts.mZeroLow = 0;
    sMojTombTimeouts.mZeroHigh = 0;
    sMojTombNormalActionSlotNames.mPtrNumMax = 5;
    sMojTombNormalActionSlotNames.mPtrs = (void**)data_00760D80;
    sMojTombNormalActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojTombNormalProfile) ActorProfile((s32)&createMojTombNormal, cActorId_MojTombNormal, "MojTombNormal", (sead::PtrArrayImpl*)&sMojTombNormalActionSlotNames, "\223\171\202\276\202\257\202\314\225\346" /* 土だけの墓 */, NULL);
    sMojTombBoneAActionSlotNames.mPtrNumMax = 5;
    sMojTombBoneAActionSlotNames.mPtrs = (void**)data_00760FE8;
    sMojTombBoneAActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojTombBoneAProfile) ActorProfile((s32)&createMojTombBoneA, cActorId_MojTombBoneA, "MojTombBoneA", (sead::PtrArrayImpl*)&sMojTombBoneAActionSlotNames, "\215\234\202\240\202\350\225\346" /* 骨あり墓 */, NULL);
    sMojTombStairsActionSlotNames.mPtrNumMax = 5;
    sMojTombStairsActionSlotNames.mPtrs = (void**)data_00761250;
    sMojTombStairsActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojTombStairsProfile) ActorProfile((s32)&createMojTombStairs, cActorId_MojTombStairs, "MojTombStairs", (sead::PtrArrayImpl*)&sMojTombStairsActionSlotNames, "\212\113\222\151\202\240\202\350\225\346" /* 階段あり墓 */, NULL);
    new ((void*)sMojTombAnimNames) sead::SafeString("TombOpen");
}

void initMojWindStatics()
{
    sMojWindTimeouts.mInfiniteLow = -1;
    sMojWindTimeouts.mInfiniteHigh = -1;
    sMojWindTimeouts.mZeroLow = 0;
    sMojWindTimeouts.mZeroHigh = 0;
    new ((void*)sMojWindLArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00766258) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00766260) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00766268) sead::SafeString("N_ArrowR_00");
    sMojWindLActionSlotNames.mPtrNumMax = 5;
    sMojWindLActionSlotNames.mPtrs = (void**)data_00765D8C;
    sMojWindLActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWindLProfile) ActorProfile((s32)&createMojWindL, cActorId_MojWindL, "MojWindL", (sead::PtrArrayImpl*)&sMojWindLActionSlotNames, "\220\356\225\227\213\100\202\314\225\227(\221\345)" /* 扇風機の風(大) */, NULL);
    sMojWindSActionSlotNames.mPtrNumMax = 5;
    sMojWindSActionSlotNames.mPtrs = (void**)data_00765FF4;
    sMojWindSActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWindSProfile) ActorProfile((s32)&createMojWindS, cActorId_MojWindS, "MojWindS", (sead::PtrArrayImpl*)&sMojWindSActionSlotNames, "\220\356\225\227\213\100\202\314\225\227(\217\254)" /* 扇風機の風(小) */, NULL);
}

void initNpcBardStatics()
{
    sNpcBardTimeouts.mInfiniteLow = -1;
    sNpcBardTimeouts.mInfiniteHigh = -1;
    sNpcBardTimeouts.mZeroLow = 0;
    sNpcBardTimeouts.mZeroHigh = 0;
    new ((void*)sNpcBardArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00770B70) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00770B78) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00770B80) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcBardAnimTable) sead::SafeString("wait");
    new ((void*)data_0070D92C) sead::SafeString("talk");
    new ((void*)data_0070D938) sead::SafeString("step");
    new ((void*)data_0070D944) sead::SafeString("play");
    new ((void*)data_0070D950) sead::SafeString("play_turn");
    new ((void*)sNpcBardLuteAnimTable) sead::SafeString("wait");
    new ((void*)data_0070D968) sead::SafeString("talk");
    new ((void*)data_0070D974) sead::SafeString("play");
    sNpcBardParam.mWalkSpeed = 0.02f;
    sNpcBardParam.mScale = 1.0f;
    sNpcBardParam.mLookTurnMin = 1.5f;
    sNpcBardParam.mLookTurnMax = 5.0f;
    sNpcBardParam.mLookDistance = 3.0f;
    sNpcBardParam.mInteractRadius = 0.7f;
    sNpcBardParam.mBlendFrames = 0xA;
    sNpcBardParam.mLookAngle = 0x5F;
    sNpcBardParam.mTalkAngle = 0xB4;
    sNpcBardParam.mCameraPitch = 0xEE;
    sNpcBardParam.mMinHeadPitch = 0xEC;
    sNpcBardParam.mMaxHeadPitch = 0xF;
    sNpcBardParam.mMaxHeadYaw = 1;
    sNpcBardParam.mMaxSpineYaw = 1;
    sNpcBardLuteParam.mWalkSpeed = 0.02f;
    sNpcBardLuteParam.mScale = 1.0f;
    sNpcBardLuteParam.mLookTurnMin = 1.5f;
    sNpcBardLuteParam.mLookTurnMax = 5.0f;
    sNpcBardLuteParam.mLookDistance = 3.0f;
    sNpcBardLuteParam.mInteractRadius = 0.8f;
    sNpcBardLuteParam.mBlendFrames = 0xC;
    sNpcBardLuteParam.mLookAngle = 0x5F;
    sNpcBardLuteParam.mTalkAngle = 0xB4;
    sNpcBardLuteParam.mCameraPitch = -0x14;
    sNpcBardLuteParam.mMinHeadPitch = -0x14;
    sNpcBardLuteParam.mMaxHeadPitch = 0xF;
    sNpcBardLuteParam.mMaxHeadYaw = 0x1E;
    sNpcBardLuteParam.mMaxSpineYaw = 5;
    sNpcBardActionSlotNames.mPtrNumMax = 5;
    sNpcBardActionSlotNames.mPtrs = (void**)data_007706A4;
    sNpcBardActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcBardProfile) ActorProfile((s32)&createNpcBard, cActorId_NpcBard, "NpcBard", (sead::PtrArrayImpl*)&sNpcBardActionSlotNames, "NPC\213\341\227\126\216\215\220\154(\217\143\223\112)" /* NPC吟遊詩人(縦笛) */, NULL);
    sNpcBardLuteActionSlotNames.mPtrs = (void**)data_0077090C;
    sNpcBardLuteActionSlotNames.mPtrNumMax = 5;
    sNpcBardLuteActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcBardLuteProfile) ActorProfile((s32)&createNpcBardLute, cActorId_NpcBardLute, "NpcBardLute", (sead::PtrArrayImpl*)&sNpcBardLuteActionSlotNames, "NPC\213\341\227\126\216\215\220\154(\203\212\203\205\201\133\203\147)" /* NPC吟遊詩人(リュート) */, NULL);
}

void initNpcStandardStatics()
{
    sNpcStandardTimeouts.mInfiniteLow = -1;
    sNpcStandardTimeouts.mInfiniteHigh = -1;
    sNpcStandardTimeouts.mZeroLow = 0;
    sNpcStandardTimeouts.mZeroHigh = 0;
    new ((void*)sNpcStandardDefaultArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00770BE0) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00770BE8) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00770BF0) sead::SafeString("N_ArrowR_00");
    sSageActorIds[0] = cActorId_NpcWoodGirl;
    sSageActorIds[1] = cActorId_NpcPriestGirl;
    sSageActorIds[2] = cActorId_NpcSahasGirl;
    sSageActorIds[3] = cActorId_NpcMaple;
    sSageActorIds[4] = cActorId_NpcInpa;
    sSageActorIds[5] = cActorId_NpcMountaineer;
    sSageActorIds[6] = cActorId_NpcZoraQueenSmall;
    new ((void*)sNpcStandardWalkAnimTable) sead::SafeString("wait");
    new ((void*)data_0070D9B4) sead::SafeString("talk");
    new ((void*)data_0070D9C0) sead::SafeString("step");
    new ((void*)data_0070D9CC) sead::SafeString("walk");
    __aeabi_atexit();
}

void initNpcInpaStatics()
{
    sNpcInpaTimeouts.mInfiniteLow = -1;
    sNpcInpaTimeouts.mInfiniteHigh = -1;
    sNpcInpaTimeouts.mZeroLow = 0;
    sNpcInpaTimeouts.mZeroHigh = 0;
    new ((void*)sNpcInpaArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00775764) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077576C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00775774) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcInpaAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E2B4) sead::SafeString("talk");
    new ((void*)data_0070E2C0) sead::SafeString("step");
    new ((void*)data_0070E2CC) sead::SafeString("walk");
    sNpcInpaParam.mWalkSpeed = 0.03f;
    sNpcInpaParam.mScale = 1.0f;
    sNpcInpaParam.mLookTurnMin = 1.5f;
    sNpcInpaParam.mLookTurnMax = 3.0f;
    sNpcInpaParam.mLookDistance = 3.0f;
    sNpcInpaParam.mInteractRadius = 1.2f;
    sNpcInpaParam.mBlendFrames = 0x19;
    sNpcInpaParam.mLookAngle = 0x5F;
    sNpcInpaParam.mTalkAngle = 0xB4;
    sNpcInpaParam.mCameraPitch = -0x12;
    sNpcInpaParam.mMinHeadPitch = -0x14;
    sNpcInpaParam.mMaxHeadPitch = 0xF;
    sNpcInpaParam.mMaxHeadYaw = 0x14;
    sNpcInpaParam.mMaxSpineYaw = 0x14;
    sNpcInpaActionSlotNames.mPtrNum = 0;
    sNpcInpaActionSlotNames.mPtrNumMax = 5;
    sNpcInpaActionSlotNames.mPtrs = (void**)data_00775500;
    new ((void*)&sNpcInpaProfile) ActorProfile((s32)&createNpcInpa, cActorId_NpcInpa, "NpcInpa", (sead::PtrArrayImpl*)&sNpcInpaActionSlotNames, "\203\103\203\223\203\160" /* インパ */, NULL);
}

void initObjRockStatics()
{
    sObjRockTimeouts.mInfiniteLow = -1;
    sObjRockTimeouts.mInfiniteHigh = -1;
    sObjRockTimeouts.mZeroLow = 0;
    sObjRockTimeouts.mZeroHigh = 0;
    sObjRockActionSlotNames.mPtrNumMax = 5;
    data_0078FE24 = (S_0078FE24*)data_0078FE28;
    sObjRockActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjRockProfile) ActorProfile((s32)&createObjRock, cActorId_ObjRock, "ObjRock", (sead::PtrArrayImpl*)&sObjRockActionSlotNames, "\212\342\201\151\216\235\202\277\217\343\202\260\217\254\201\152" /* 岩（持ち上げ小） */, NULL);
    const char* slotName = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("SinkSand"))->cstr();
    s32 ptrNum = sObjRockActionSlotNames.mPtrNum;
    const char* p2 = slotName;
    if (ptrNum < sObjRockActionSlotNames.mPtrNumMax) {
        S_0078FE24* s_0078FE24 = data_0078FE24;
        sObjRockActionSlotNames.mPtrNum = ptrNum + 1;
        s_0078FE24[ptrNum].unk0 = p2;
    }
    sObjRockLActionSlotNames.mPtrNumMax = 5;
    data_0079008C = (S_0079008C*)data_00790090;
    sObjRockLActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjRockLProfile) ActorProfile((s32)&createObjRock, cActorId_ObjRockL, "ObjRockL", (sead::PtrArrayImpl*)&sObjRockLActionSlotNames, "\212\342\201\151\216\235\202\277\217\343\202\260\221\345\201\152" /* 岩（持ち上げ大） */, NULL);
    const char* slotName2 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("SinkSand"))->cstr();
    s32 ptrNum2 = sObjRockLActionSlotNames.mPtrNum;
    const char* p4 = slotName2;
    if (ptrNum2 < sObjRockLActionSlotNames.mPtrNumMax) {
        S_0079008C* s_0079008C = data_0079008C;
        sObjRockLActionSlotNames.mPtrNum = ptrNum2 + 1;
        s_0079008C[ptrNum2].unk0 = p4;
    }
    sObjRockSDarkActionSlotNames.mPtrNumMax = 5;
    data_007902F4 = (S_007902F4*)data_007902F8;
    sObjRockSDarkActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjRockSDarkProfile) ActorProfile((s32)&createObjRock, cActorId_ObjRockSDark, "ObjRockSDark", (sead::PtrArrayImpl*)&sObjRockSDarkActionSlotNames, "\212\342\201\151\203\150\203\116\203\215\201\152" /* 岩（ドクロ） */, NULL);
    const char* slotName3 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("SinkSand"))->cstr();
    s32 ptrNum3 = sObjRockSDarkActionSlotNames.mPtrNum;
    const char* p6 = slotName3;
    if (ptrNum3 < sObjRockSDarkActionSlotNames.mPtrNumMax) {
        S_007902F4* s_007902F4 = data_007902F4;
        sObjRockSDarkActionSlotNames.mPtrNum = ptrNum3 + 1;
        s_007902F4[ptrNum3].unk0 = p6;
    }
    data_0079055C = (S_0079055C*)data_00790560;
    sObjRockLDarkActionSlotNames.mPtrNumMax = 5;
    sObjRockLDarkActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjRockLDarkProfile) ActorProfile((s32)&createObjRock, cActorId_ObjRockLDark, "ObjRockLDark", (sead::PtrArrayImpl*)&sObjRockLDarkActionSlotNames, "\212\342\221\345\201\151\210\305\201\152" /* 岩大（闇） */, NULL);
    const char* slotName4 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("SinkSand"))->cstr();
    s32 ptrNum4 = sObjRockLDarkActionSlotNames.mPtrNum;
    const char* p8 = slotName4;
    if (ptrNum4 < sObjRockLDarkActionSlotNames.mPtrNumMax) {
        S_0079055C* s_0079055C = data_0079055C;
        sObjRockLDarkActionSlotNames.mPtrNum = ptrNum4 + 1;
        s_0079055C[ptrNum4].unk0 = p8;
    }
}

void initSaveMgrStatics()
{
    sSaveMgrTimeouts.mInfiniteLow = -1;
    sSaveMgrTimeouts.mInfiniteHigh = -1;
    sSaveMgrTimeouts.mZeroLow = 0;
    sSaveMgrTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames32) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00796638) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00796640) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00796648) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

// The heap of StreetPass.
void initCecHeapStatics()
{
    sCecHeap.unk4 = 0;
    sCecHeap.unk8 = 0;
    sCecHeap.unkC = 0;
    sCecHeap.unk10 = 0;
    sCecHeap.unk14 = 0;
    sCecHeap.mHead.mSignature = 0;
    sCecHeap.mAllocationNum = 0;
    sCecHeap.mLock.mLock = 0;
    sCecHeap.mLock.mLockCount = -1;
    sCecHeap.unk0 = (s32)data_006EFCC8;
    sCecHeap.mLock.mOwner = 0;
    data_007A0334 = (s32)data_006EFCB0;
    data_007A0338 = 0;
    __aeabi_atexit();
}

void initCecSessionStatics()
{
    sCecSession = 0;
}

void initCfgEulaLockStatics()
{
    sCfgEulaLock.mLock = 0;
    sCfgEulaLock.initialize();
    __aeabi_atexit();
}

void initTimeouts_0059A24C()
{
    sTimeouts_00725820.mInfiniteLow = -1;
    sTimeouts_00725820.mInfiniteHigh = -1;
    sTimeouts_00725820.mZeroLow = 0;
    sTimeouts_00725820.mZeroHigh = 0;
}

void initDspStatics()
{
    sDspTimeouts.mInfiniteLow = -1;
    sDspTimeouts.mInfiniteHigh = -1;
    sDspTimeouts.mZeroLow = 0;
    sDspTimeouts.mZeroHigh = 0;
    sDspServiceHandle = 0;
    sDspSleepAcceptedCallback.mPrev = NULL;
    sDspSleepAcceptedCallback.mNext = NULL;
    sDspSleepAcceptedCallback.mFunction = (void*)&nn::dsp::sleep_003D2C98;
    sDspSleepAcceptedCallback.mArg = 0;
    sDspSleepAcceptedCallback.unk10 = 0x8000;
}

void initErrStatics()
{
    sErrTimeouts.mInfiniteLow = -1;
    sErrTimeouts.mInfiniteHigh = -1;
    sErrTimeouts.mZeroLow = 0;
    sErrTimeouts.mZeroHigh = 0;
    sErrSession = data_006A6D0C;
    sErrLock.mLock = 0;
    sErrLock.initialize();
    __aeabi_atexit();
}

void initTimeouts_0059A33C()
{
    sTimeouts_007149C0.mInfiniteLow = -1;
    sTimeouts_007149C0.mInfiniteHigh = -1;
    sTimeouts_007149C0.mZeroLow = 0;
    sTimeouts_007149C0.mZeroHigh = 0;
}

void initHidStatics()
{
    sHidTimeouts.mInfiniteLow = -1;
    sHidTimeouts.mInfiniteHigh = -1;
    sHidTimeouts.mZeroLow = 0;
    sHidTimeouts.mZeroHigh = 0;
    sHidDevices.mPadEvent = 0;
    sHidDevices.mTouchEvent = 0;
    sHidDevices.mAccelerometerEvent = 0;
    sHidDevices.mGyroscopeEvent = 0;
    data_0079D0B0 = (s32)data_006EFD34;
    sHidDevices.mDebugPadEvent = 0;
    sHidDevices.mSharedMemory.mPrev = NULL;
    sHidDevices.mSharedMemory.mNext = NULL;
    sHidDevices.mSharedMemory.mAddress = 0;
    sHidDevices.mSharedMemory.mSize = 0;
    sHidDevices.mSharedMemory.mIsReadOnly = false;
    sHidDevices.mSharedMemory.mHandle = 0;
    sHidDevices.mSharedMemory.mIsMapped = false;
    __aeabi_atexit();
}

void initTimeouts_0059A3E8()
{
    sTimeouts_00714A00.mInfiniteLow = -1;
    sTimeouts_00714A00.mInfiniteHigh = -1;
    sTimeouts_00714A00.mZeroLow = 0;
    sTimeouts_00714A00.mZeroHigh = 0;
}

void initSndWakeUpEventStatics()
{
    sSndWakeUpEvent.unk0 = 0;
    data_00714A4C = 0;
    __aeabi_atexit();
}

void initSrvStatics()
{
    sSrvLock.mLock = 0;
    sSrvLock.initialize();
    sNotificationSemaphore = 0;
    sNotificationThread.mHandle = 0;
    sNotificationThread.mIsJoined = true;
    sNotificationHandlers = NULL;
    sSrvHandlerLock.mLock = 0;
    sSrvHandlerLock.initialize();
    __aeabi_atexit();
}

void initActorMgrStatics()
{
    sActorMgrTimeouts.mInfiniteLow = -1;
    sActorMgrTimeouts.mInfiniteHigh = -1;
    sActorMgrTimeouts.mZeroLow = 0;
    sActorMgrTimeouts.mZeroHigh = 0;
}

void initTimeouts_0059A51C()
{
    sTimeouts_00709E60.mInfiniteLow = -1;
    sTimeouts_00709E60.mInfiniteHigh = -1;
    sTimeouts_00709E60.mZeroLow = 0;
    sTimeouts_00709E60.mZeroHigh = 0;
}

void initShadowLinkMgrStatics()
{
    sShadowLinkMgrTimeouts.mInfiniteLow = -1;
    sShadowLinkMgrTimeouts.mInfiniteHigh = -1;
    sShadowLinkMgrTimeouts.mZeroLow = 0;
    sShadowLinkMgrTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames2) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0073536C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00735374) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0073537C) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initEffectMgrStatics()
{
    sEffectMgrTimeouts.mInfiniteLow = -1;
    sEffectMgrTimeouts.mInfiniteHigh = -1;
    sEffectMgrTimeouts.mZeroLow = 0;
    sEffectMgrTimeouts.mZeroHigh = 0;
    new ((void*)sEffectOptionNames) sead::SafeString("Option_0");
    new ((void*)data_00735DEC) sead::SafeString("Option_1");
    new ((void*)data_00735DF4) sead::SafeString("Option_2");
    new ((void*)data_00735DFC) sead::SafeString("Option_3");
    new ((void*)data_00735E04) sead::SafeString("Option_4");
    new ((void*)data_00735E0C) sead::SafeString("Option_5");
    new ((void*)data_00735E14) sead::SafeString("Option_6");
    new ((void*)data_00735E1C) sead::SafeString("Option_7");
    new ((void*)data_00735E24) sead::SafeString("Option_8");
    new ((void*)data_00735E2C) sead::SafeString("Option_9");
    __aeabi_atexit();
}

void initEnemyBeeStatics()
{
    EnemyShapeIndices shapeIndices;
    sEnemyBeeTimeouts.mInfiniteLow = -1;
    sEnemyBeeTimeouts.mInfiniteHigh = -1;
    sEnemyBeeTimeouts.mZeroLow = 0;
    sEnemyBeeTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyBeeItemNames) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_007369B4) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_007369BC) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_007369C4) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_007369CC) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_007369D4) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_007369DC) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_007369E4) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_007369EC) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_007369F4) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_007369FC) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00736A04) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00736A0C) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00736A14) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00736A1C) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00736A24) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00736A2C) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00736A34) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00736A3C) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00736A44) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00736A4C) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00736A54) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00736A5C) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00736A64) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00736A6C) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00736A74) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00736A7C) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00736A84) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00736A8C) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00736A94) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00736A9C) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00736AA4) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    new ((void*)sEnemyBeeAnimNames) sead::SafeString("fly00");
    new ((void*)data_00736D1C) sead::SafeString("damage00");
    new ((void*)sEnemyBeeMaterialAnimNames) sead::SafeString("Bee");
    sEnemyBeeCircleTurnMin = degToAngle(0.1f);
    sEnemyBeeCircleTurnMax = degToAngle(3.5f);
    s32 fifteenDegrees = degToAngle(15.0f);
    sEnemyBeeSwarmTurnSpeed = fifteenDegrees;
    sEnemyBeeCircleStartAngle = degToAngle(110.0f);
    sEnemyBeeTurnSpeed = fifteenDegrees;
    sEnemyBeeFirePillarTurnSpeed = degToAngle(45.0f);
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mAttack2 = -1;
    shapeIndices.mBody2 = -1;
    new ((void*)&sEnemyBeeParam) EnemyParam(0, 1, 0, 0, &shapeIndices, 0xB);
    sEnemyBeeActionSlotNames.mPtrNumMax = 5;
    sEnemyBeeActionSlotNames.mPtrs = (void**)data_00736AB8;
    sEnemyBeeActionSlotNames.mPtrNum = 0;
    f32* sEnemyBeeBaseScale2 = sEnemyBeeBaseScale;
    if (!sEnemyBeeBaseScale2) sEnemyBeeBaseScale2 = &sEnemyBeeDefaultBaseScale;
    new ((void*)&sEnemyBeeProfile) ActorProfile((s32)&createEnemyBee, cActorId_EnemyBee, "EnemyBee", (sead::PtrArrayImpl*)&sEnemyBeeActionSlotNames, "\203\156\203\140" /* ハチ */, sEnemyBeeBaseScale2);
}

void initEnemyMgrStatics()
{
    sEnemyMgrTimeouts.mInfiniteLow = -1;
    sEnemyMgrTimeouts.mInfiniteHigh = -1;
    sEnemyMgrTimeouts.mZeroLow = 0;
    sEnemyMgrTimeouts.mZeroHigh = 0;
}

void initEnemyPoeStatics()
{
    EnemyShapeIndices shapeIndices;
    sEnemyPoeTimeouts.mInfiniteLow = -1;
    sEnemyPoeTimeouts.mInfiniteHigh = -1;
    sEnemyPoeTimeouts.mZeroLow = 0;
    sEnemyPoeTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyPoeArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00745028) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00745030) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00745038) sead::SafeString("N_ArrowR_00");
    new ((void*)sEnemyPoeAnimNames) sead::SafeString("move00");
    new ((void*)data_00745048) sead::SafeString("appeal00");
    new ((void*)data_00745050) sead::SafeString("piyopiyo00");
    new ((void*)data_00745058) sead::SafeString("damage00");
    new ((void*)data_00745060) sead::SafeString("dead00");
    sEnemyPoeSideAngle = degToAngle(60.0f);
    sEnemyPoeTurnSpeed = degToAngle(5.0f);
    sEnemyPoeEyeAngleMax = degToAngle(20.0f);
    sEnemyPoeEyeTurnSpeed = degToAngle(4.0f);
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mBody2 = -1;
    shapeIndices.mAttack2 = -1;
    new ((void*)&sEnemyPoeParam) EnemyParam(0, 0, 0, 0, &shapeIndices, 0xB);
    sEnemyGraveyardPoeActionSlotNames.mPtrNumMax = 5;
    sEnemyGraveyardPoeActionSlotNames.mPtrs = (void**)data_00744424;
    sEnemyGraveyardPoeActionSlotNames.mPtrNum = 0;
    f32* sEnemyGraveyardPoeBaseScale2 = sEnemyGraveyardPoeBaseScale;
    if (!sEnemyGraveyardPoeBaseScale2) sEnemyGraveyardPoeBaseScale2 = &sEnemyGraveyardPoeDefaultBaseScale;
    new ((void*)&sEnemyGraveyardPoeProfile) ActorProfile((s32)&createEnemyGraveyardPoe, cActorId_EnemyGraveyardPoe, "EnemyGraveyardPoe", (sead::PtrArrayImpl*)&sEnemyGraveyardPoeActionSlotNames, "\225\346\217\352\203\174\203\104" /* 墓場ポゥ */, sEnemyGraveyardPoeBaseScale2);
    sEnemyForestPoeActionSlotNames.mPtrNumMax = 5;
    sEnemyForestPoeActionSlotNames.mPtrs = (void**)data_0074468C;
    sEnemyForestPoeActionSlotNames.mPtrNum = 0;
    f32* sEnemyForestPoeBaseScale2 = sEnemyForestPoeBaseScale;
    if (!sEnemyForestPoeBaseScale2) sEnemyForestPoeBaseScale2 = &sEnemyForestPoeDefaultBaseScale;
    new ((void*)&sEnemyForestPoeProfile) ActorProfile((s32)&createEnemyForestPoe, cActorId_EnemyForestPoe, "EnemyForestPoe", (sead::PtrArrayImpl*)&sEnemyForestPoeActionSlotNames, "\226\300\202\242\202\314\220\130\203\174\203\104" /* 迷いの森ポゥ */, sEnemyForestPoeBaseScale2);
    sEnemyHyuActionSlotNames.mPtrNumMax = 5;
    sEnemyHyuActionSlotNames.mPtrs = (void**)data_007448F4;
    sEnemyHyuActionSlotNames.mPtrNum = 0;
    f32* sEnemyHyuBaseScale2 = sEnemyHyuBaseScale;
    if (!sEnemyHyuBaseScale2) sEnemyHyuBaseScale2 = &sEnemyHyuDefaultBaseScale;
    new ((void*)&sEnemyHyuProfile) ActorProfile((s32)&createEnemyHyu, cActorId_EnemyHyu, "EnemyHyu", (sead::PtrArrayImpl*)&sEnemyHyuActionSlotNames, "\203\161\203\205\201\133" /* ヒュー */, sEnemyHyuBaseScale2);
    sEnemyGhiniActionSlotNames.mPtrNumMax = 5;
    sEnemyGhiniActionSlotNames.mPtrs = (void**)data_00744B5C;
    sEnemyGhiniActionSlotNames.mPtrNum = 0;
    f32* sEnemyGhiniBaseScale2 = sEnemyGhiniBaseScale;
    if (!sEnemyGhiniBaseScale2) sEnemyGhiniBaseScale2 = &sEnemyGhiniDefaultBaseScale;
    new ((void*)&sEnemyGhiniProfile) ActorProfile((s32)&createEnemyGhini, cActorId_EnemyGhini, "EnemyGhini", (sead::PtrArrayImpl*)&sEnemyGhiniActionSlotNames, "\203\115\201\133\203\152" /* ギーニ */, sEnemyGhiniBaseScale2);
    sEnemyLightGhiniActionSlotNames.mPtrs = (void**)data_00744DC4;
    sEnemyLightGhiniActionSlotNames.mPtrNumMax = 5;
    sEnemyLightGhiniActionSlotNames.mPtrNum = 0;
    f32* sEnemyLightGhiniBaseScale2 = sEnemyLightGhiniBaseScale;
    if (!sEnemyLightGhiniBaseScale2) sEnemyLightGhiniBaseScale2 = &sEnemyLightGhiniDefaultBaseScale;
    new ((void*)&sEnemyLightGhiniProfile) ActorProfile((s32)&createEnemyLightGhini, cActorId_EnemyLightGhini, "EnemyLightGhini", (sead::PtrArrayImpl*)&sEnemyLightGhiniActionSlotNames, "\203\115\201\133\203\152\201\151\214\365\201\152" /* ギーニ（光） */, sEnemyLightGhiniBaseScale2);
}

void initEventMgrStatics()
{
    sEventMgrTimeouts.mInfiniteLow = -1;
    sEventMgrTimeouts.mInfiniteHigh = -1;
    sEventMgrTimeouts.mZeroLow = 0;
    sEventMgrTimeouts.mZeroHigh = 0;
}

void initTimeouts_0059B1A8()
{
    sTimeouts_0070BB70.mInfiniteLow = -1;
    sTimeouts_0070BB70.mInfiniteHigh = -1;
    sTimeouts_0070BB70.mZeroLow = 0;
    sTimeouts_0070BB70.mZeroHigh = 0;
}

void initMapBlockStatics()
{
    sMapBlockTimeouts.mInfiniteLow = -1;
    sMapBlockTimeouts.mInfiniteHigh = -1;
    sMapBlockTimeouts.mZeroLow = 0;
    sMapBlockTimeouts.mZeroHigh = 0;
    sMapBlockActionSlotNames.mPtrNum = 0;
    sMapBlockActionSlotNames.mPtrNumMax = 5;
    sMapBlockActionSlotNames.mPtrs = (void**)data_007664E4;
    new ((void*)&sMapBlockProfile) ActorProfile((s32)&createMapBlock, cActorId_MapBlock, "MapBlock", (sead::PtrArrayImpl*)&sMapBlockActionSlotNames, "\222\156\214\140\203\165\203\215\203\142\203\116" /* 地形ブロック */, NULL);
}

void initMapFieldStatics()
{
    sMapFieldTimeouts.mInfiniteLow = -1;
    sMapFieldTimeouts.mInfiniteHigh = -1;
    sMapFieldTimeouts.mZeroLow = 0;
    sMapFieldTimeouts.mZeroHigh = 0;
    sMapFieldActionSlotNames.mPtrNum = 0;
    sMapFieldActionSlotNames.mPtrNumMax = 5;
    sMapFieldActionSlotNames.mPtrs = (void**)data_007669B4;
    new ((void*)&sMapFieldProfile) ActorProfile((s32)&createMapField, cActorId_MapField, "MapField", (sead::PtrArrayImpl*)&sMapFieldActionSlotNames, "\203\164\203\102\201\133\203\213\203\150\222\156\214\140" /* フィールド地形 */, NULL);
}

void initMapFixedStatics()
{
    sMapFixedTimeouts.mInfiniteLow = -1;
    sMapFixedTimeouts.mInfiniteHigh = -1;
    sMapFixedTimeouts.mZeroLow = 0;
    sMapFixedTimeouts.mZeroHigh = 0;
    sMapFixedActionSlotNames.mPtrNum = 0;
    sMapFixedActionSlotNames.mPtrNumMax = 5;
    sMapFixedActionSlotNames.mPtrs = (void**)data_00766D1C;
    new ((void*)&sMapFixedProfile) ActorProfile((s32)&createMapFixed, cActorId_MapFixed, "MapFixed", (sead::PtrArrayImpl*)&sMapFixedActionSlotNames, "\214\305\222\350\222\156\214\140" /* 固定地形 */, NULL);
}

void initMapFloatStatics()
{
    sMapFloatTimeouts.mInfiniteLow = -1;
    sMapFloatTimeouts.mInfiniteHigh = -1;
    sMapFloatTimeouts.mZeroLow = 0;
    sMapFloatTimeouts.mZeroHigh = 0;
    sMapFloatRoomActionSlotNames.mPtrNumMax = 5;
    sMapFloatRoomActionSlotNames.mPtrs = (void**)data_00766F84;
    sMapFloatRoomActionSlotNames.mPtrNum = 0;
    new ((void*)&sMapFloatRoomProfile) ActorProfile((s32)&createMapFloatRoom, cActorId_MapFloatRoom, "MapFloatRoom", (sead::PtrArrayImpl*)&sMapFloatRoomActionSlotNames, "\211\302\223\256\222\156\214\140\201\151\203\213\201\133\203\200\201\152" /* 可動地形（ルーム） */, NULL);
    sMapFloatFloorActionSlotNames.mPtrNumMax = 5;
    sMapFloatFloorActionSlotNames.mPtrs = (void**)data_007671EC;
    sMapFloatFloorActionSlotNames.mPtrNum = 0;
    new ((void*)&sMapFloatFloorProfile) ActorProfile((s32)&createMapFloatFloor, cActorId_MapFloatFloor, "MapFloatFloor", (sead::PtrArrayImpl*)&sMapFloatFloorActionSlotNames, "\211\302\223\256\222\156\214\140\201\151\203\164\203\215\203\101\201\152" /* 可動地形（フロア） */, NULL);
    sMapFloatAlwaysActionSlotNames.mPtrNumMax = 5;
    sMapFloatAlwaysActionSlotNames.mPtrs = (void**)data_00767454;
    sMapFloatAlwaysActionSlotNames.mPtrNum = 0;
    new ((void*)&sMapFloatAlwaysProfile) ActorProfile((s32)&createMapFloatAlways, cActorId_MapFloatAlways, "MapFloatAlways", (sead::PtrArrayImpl*)&sMapFloatAlwaysActionSlotNames, "\211\302\223\256\222\156\214\140\201\151\217\355\222\223\201\152" /* 可動地形（常駐） */, NULL);
}

void initMassFireStatics()
{
    sMassFireTimeouts.mInfiniteLow = -1;
    sMassFireTimeouts.mInfiniteHigh = -1;
    sMassFireTimeouts.mZeroLow = 0;
    sMassFireTimeouts.mZeroHigh = 0;
    sMassFireActionSlotNames.mPtrNum = 0;
    sMassFireActionSlotNames.mPtrNumMax = 5;
    sMassFireActionSlotNames.mPtrs = (void**)data_007698AC;
    new ((void*)&sMassFireProfile) ActorProfile((s32)&createMassFire, cActorId_MassFire, "MassFire", (sead::PtrArrayImpl*)&sMassFireActionSlotNames, "\222\274\211\316" /* 直火 */, NULL);
}

void initMassRockStatics()
{
    sMassRockTimeouts.mInfiniteLow = -1;
    sMassRockTimeouts.mInfiniteHigh = -1;
    sMassRockTimeouts.mZeroLow = 0;
    sMassRockTimeouts.mZeroHigh = 0;
    sMassRockShakeAngle = degToAngle(60.0f);
    sMassRockShakeDirectionSpeed = degToAngle(12.0f);
    sMassRockShakeSpeed = degToAngle(26.0f);
    sMassRockActionSlotNames.mPtrNumMax = 5;
    sMassRockActionSlotNames.mPtrs = (void**)data_0076BA8C;
    sMassRockActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassRockProfile) ActorProfile((s32)&createMassRock, cActorId_MassRock, "MassRock", (sead::PtrArrayImpl*)&sMassRockActionSlotNames, "\212\342(\217\254)" /* 岩(小) */, NULL);
    sMassRockLActionSlotNames.mPtrNumMax = 5;
    sMassRockLActionSlotNames.mPtrs = (void**)data_0076BCF4;
    sMassRockLActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassRockLProfile) ActorProfile((s32)&createMassRock, cActorId_MassRockL, "MassRockL", (sead::PtrArrayImpl*)&sMassRockLActionSlotNames, "\212\342(\221\345)" /* 岩(大) */, NULL);
    sMassRockSDarkActionSlotNames.mPtrNumMax = 5;
    sMassRockSDarkActionSlotNames.mPtrs = (void**)data_0076BF5C;
    sMassRockSDarkActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassRockSDarkProfile) ActorProfile((s32)&createMassRock, cActorId_MassRockSDark, "MassRockSDark", (sead::PtrArrayImpl*)&sMassRockSDarkActionSlotNames, "\212\342(\203\150\203\116\203\215)" /* 岩(ドクロ) */, NULL);
    sMassRockLDarkActionSlotNames.mPtrs = (void**)data_0076C1C4;
    sMassRockLDarkActionSlotNames.mPtrNumMax = 5;
    sMassRockLDarkActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassRockLDarkProfile) ActorProfile((s32)&createMassRock, cActorId_MassRockLDark, "MassRockLDark", (sead::PtrArrayImpl*)&sMassRockLDarkActionSlotNames, "\212\342\221\345(\210\305)" /* 岩大(闇) */, NULL);
}

void initMassTreeStatics()
{
    sMassTreeTimeouts.mInfiniteLow = -1;
    sMassTreeTimeouts.mInfiniteHigh = -1;
    sMassTreeTimeouts.mZeroLow = 0;
    sMassTreeTimeouts.mZeroHigh = 0;
    sMassTreeActionSlotNames.mPtrNumMax = 5;
    sMassTreeActionSlotNames.mPtrs = (void**)data_0076CC04;
    sMassTreeActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassTreeProfile) ActorProfile((s32)&createMassTree, cActorId_MassTree, "MassTree", (sead::PtrArrayImpl*)&sMassTreeActionSlotNames, "\226\330\201\151\214\365\201\152" /* 木（光） */, NULL);
    sMassTreeDActionSlotNames.mPtrNumMax = 5;
    sMassTreeDActionSlotNames.mPtrs = (void**)data_0076CE6C;
    sMassTreeDActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassTreeDProfile) ActorProfile((s32)&createMassTree, cActorId_MassTreeD, "MassTreeD", (sead::PtrArrayImpl*)&sMassTreeDActionSlotNames, "\226\330\201\151\210\305\201\152" /* 木（闇） */, NULL);
    sMassTreeLightYellowActionSlotNames.mPtrs = (void**)data_0076D0D4;
    sMassTreeLightYellowActionSlotNames.mPtrNumMax = 5;
    sMassTreeLightYellowActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassTreeLightYellowProfile) ActorProfile((s32)&createMassTree, cActorId_MassTreeLightYellow, "MassTreeLightYellow", (sead::PtrArrayImpl*)&sMassTreeLightYellowActionSlotNames, "\226\330\201\151\214\365:\211\251\220\106\201\152" /* 木（光:黄色） */, NULL);
    sMassTreeDarkYellowActionSlotNames.mPtrs = (void**)data_0076D33C;
    sMassTreeDarkYellowActionSlotNames.mPtrNumMax = 5;
    sMassTreeDarkYellowActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassTreeDarkYellowProfile) ActorProfile((s32)&createMassTree, cActorId_MassTreeDarkYellow, "MassTreeDarkYellow", (sead::PtrArrayImpl*)&sMassTreeDarkYellowActionSlotNames, "\226\330\201\151\210\305:\211\251\220\106\201\152" /* 木（闇:黄色） */, NULL);
    sMassTreeDarkRedActionSlotNames.mPtrNumMax = 5;
    sMassTreeDarkRedActionSlotNames.mPtrs = (void**)data_0076D5A4;
    sMassTreeDarkRedActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassTreeDarkRedProfile) ActorProfile((s32)&createMassTree, cActorId_MassTreeDarkRed, "MassTreeDarkRed", (sead::PtrArrayImpl*)&sMassTreeDarkRedActionSlotNames, "\226\330\201\151\210\305:\220\324\220\106\201\152" /* 木（闇:赤色） */, NULL);
    sMassTreeAppleActionSlotNames.mPtrNumMax = 5;
    sMassTreeAppleActionSlotNames.mPtrs = (void**)data_0076D80C;
    sMassTreeAppleActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassTreeAppleProfile) ActorProfile((s32)&createMassTree, cActorId_MassTreeApple, "MassTreeApple", (sead::PtrArrayImpl*)&sMassTreeAppleActionSlotNames, "\203\212\203\223\203\123\202\314\226\330" /* リンゴの木 */, NULL);
    sMassTreeSmallActionSlotNames.mPtrs = (void**)data_0076DA74;
    sMassTreeSmallActionSlotNames.mPtrNumMax = 5;
    sMassTreeSmallActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassTreeSmallProfile) ActorProfile((s32)&createMassTree, cActorId_MassTreeSmall, "MassTreeSmall", (sead::PtrArrayImpl*)&sMassTreeSmallActionSlotNames, "\217\254\202\263\202\242\226\330" /* 小さい木 */, NULL);
    sMassTreeStumpActionSlotNames.mPtrNumMax = 5;
    sMassTreeStumpActionSlotNames.mPtrs = (void**)data_0076DCDC;
    sMassTreeStumpActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassTreeStumpProfile) ActorProfile((s32)&createMassTree, cActorId_MassTreeStump, "MassTreeStump", (sead::PtrArrayImpl*)&sMassTreeStumpActionSlotNames, "\220\330\212\224\201\151\214\365\201\152" /* 切株（光） */, NULL);
    sMassTreeStumpDActionSlotNames.mPtrNumMax = 5;
    sMassTreeStumpDActionSlotNames.mPtrs = (void**)data_0076DF44;
    sMassTreeStumpDActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassTreeStumpDProfile) ActorProfile((s32)&createMassTree, cActorId_MassTreeStumpD, "MassTreeStumpD", (sead::PtrArrayImpl*)&sMassTreeStumpDActionSlotNames, "\220\330\212\224\201\151\210\305\201\152" /* 切株（闇） */, NULL);
}

void initMojCloudStatics()
{
    sMojCloudTimeouts.mInfiniteLow = -1;
    sMojCloudTimeouts.mInfiniteHigh = -1;
    sMojCloudTimeouts.mZeroLow = 0;
    sMojCloudTimeouts.mZeroHigh = 0;
    sMojCloudActionSlotNames.mPtrNum = 0;
    sMojCloudActionSlotNames.mPtrNumMax = 5;
    sMojCloudActionSlotNames.mPtrs = (void**)data_007526D4;
    new ((void*)&sMojCloudProfile) ActorProfile((s32)&createMojCloud, cActorId_MojCloud, "MojCloud", (sead::PtrArrayImpl*)&sMojCloudActionSlotNames, "\211\137" /* 雲 */, NULL);
    new ((void*)sMojCloudMaterialAnimNames) sead::SafeString("Cloud");
    new ((void*)sMojCloudAnimNames) sead::SafeString("Cloud");
}

void initMojDiaryStatics()
{
    sMojDiaryTimeouts.mInfiniteLow = -1;
    sMojDiaryTimeouts.mInfiniteHigh = -1;
    sMojDiaryTimeouts.mZeroLow = 0;
    sMojDiaryTimeouts.mZeroHigh = 0;
    new ((void*)sMojDiaryArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_007535A8) sead::SafeString("N_ArrowB_00");
    new ((void*)data_007535B0) sead::SafeString("N_ArrowL_00");
    new ((void*)data_007535B8) sead::SafeString("N_ArrowR_00");
    new ((void*)sMojDiaryAnimNames) sead::SafeString("open");
    new ((void*)data_007535C8) sead::SafeString("close");
    sMojDiaryActionSlotNames.mPtrNum = 0;
    sMojDiaryActionSlotNames.mPtrNumMax = 5;
    sMojDiaryActionSlotNames.mPtrs = (void**)data_00753344;
    new ((void*)&sMojDiaryProfile) ActorProfile((s32)&createMojDiary, cActorId_MojDiary, "MojDiary", (sead::PtrArrayImpl*)&sMojDiaryActionSlotNames, "\203\211\203\224\203\102\203\111\202\314\223\372\213\114" /* ラヴィオの日記 */, NULL);
}

void initNpcHildaStatics()
{
    sNpcHildaTimeouts.mInfiniteLow = -1;
    sNpcHildaTimeouts.mInfiniteHigh = -1;
    sNpcHildaTimeouts.mZeroLow = 0;
    sNpcHildaTimeouts.mZeroHigh = 0;
    new ((void*)sNpcHildaArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00774F54) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00774F5C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00774F64) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcHildaAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E104) sead::SafeString("talk");
    new ((void*)data_0070E110) sead::SafeString("step");
    new ((void*)data_0070E11C) sead::SafeString("walk");
    new ((void*)data_0070E128) sead::SafeString("wait_down");
    new ((void*)data_0070E134) sead::SafeString("talk_down");
    new ((void*)sNpcHildaSubModelAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E14C) sead::SafeString("talk");
    new ((void*)data_0070E158) sead::SafeString("step");
    new ((void*)data_0070E164) sead::SafeString("walk");
    new ((void*)data_0070E170) sead::SafeString("wait_down");
    new ((void*)data_0070E17C) sead::SafeString("talk_down");
    sNpcHildaParam.mWalkSpeed = 0.04f;
    sNpcHildaParam.mScale = 1.0f;
    sNpcHildaParam.mLookTurnMin = 1.5f;
    sNpcHildaParam.mLookTurnMax = 5.0f;
    sNpcHildaParam.mLookDistance = 3.0f;
    sNpcHildaParam.mInteractRadius = 1.25f;
    sNpcHildaParam.mBlendFrames = 0x14;
    sNpcHildaParam.mLookAngle = 0x5F;
    sNpcHildaParam.mTalkAngle = 0xB4;
    sNpcHildaParam.mCameraPitch = 0xEE;
    sNpcHildaParam.mMinHeadPitch = 0xEC;
    sNpcHildaParam.mMaxHeadPitch = 0xF;
    sNpcHildaParam.mMaxHeadYaw = 0x1E;
    sNpcHildaParam.mMaxSpineYaw = 0xA;
    new ((void*)&sNpcHildaSubModelJointName) sead::SafeString("HandR");
    sNpcHildaActionSlotNames.mPtrNum = 0;
    sNpcHildaActionSlotNames.mPtrNumMax = 5;
    sNpcHildaActionSlotNames.mPtrs = (void**)data_00774CF0;
    new ((void*)&sNpcHildaProfile) ActorProfile((s32)&createNpcHilda, cActorId_NpcHilda, "NpcHilda", (sead::PtrArrayImpl*)&sNpcHildaActionSlotNames, "\203\161\203\213\203\137" /* ヒルダ */, NULL);
}

void initNpcHinoxStatics()
{
    sNpcHinoxTimeouts.mInfiniteLow = -1;
    sNpcHinoxTimeouts.mInfiniteHigh = -1;
    sNpcHinoxTimeouts.mZeroLow = 0;
    sNpcHinoxTimeouts.mZeroHigh = 0;
    new ((void*)sNpcHinoxArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00775204) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077520C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00775214) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcHinoxAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E1B4) sead::SafeString("talk");
    new ((void*)data_0070E1C0) sead::SafeString("step");
    new ((void*)data_0070E1CC) sead::SafeString("walk");
    new ((void*)data_0070E1D8) sead::SafeString("wait_fear");
    new ((void*)data_0070E1E4) sead::SafeString("talk_fear");
    new ((void*)data_0070E1F0) sead::SafeString("angry_st");
    new ((void*)data_0070E1FC) sead::SafeString("angry_loop");
    new ((void*)data_0070E208) sead::SafeString("jump_st");
    new ((void*)data_0070E214) sead::SafeString("jump_loop");
    new ((void*)data_0070E220) sead::SafeString("jump_ed");
    new ((void*)sNpcHinoxMaterialAnimNames) sead::SafeString("color_change");
    sNpcHinoxParam.mWalkSpeed = 0.04f;
    sNpcHinoxParam.mScale = 1.0f;
    sNpcHinoxParam.mLookTurnMin = 1.5f;
    sNpcHinoxParam.mLookTurnMax = 5.0f;
    sNpcHinoxParam.mLookDistance = 3.0f;
    sNpcHinoxParam.mInteractRadius = 1.2f;
    sNpcHinoxParam.mBlendFrames = 0xF;
    sNpcHinoxParam.mLookAngle = 0x5F;
    sNpcHinoxParam.mTalkAngle = 0xB4;
    sNpcHinoxParam.mCameraPitch = 0xEE;
    sNpcHinoxParam.mMinHeadPitch = 0xEC;
    sNpcHinoxParam.mMaxHeadPitch = 0xF;
    sNpcHinoxParam.mMaxHeadYaw = 0x28;
    sNpcHinoxParam.mMaxSpineYaw = 5;
    sEnemyHinoxChargeActorId = getActorIdFromIndex(0x11D);
    sNpcHinoxActionSlotNames.mPtrNum = 0;
    sNpcHinoxActionSlotNames.mPtrNumMax = 5;
    sNpcHinoxActionSlotNames.mPtrs = (void**)data_00774FA0;
    new ((void*)&sNpcHinoxProfile) ActorProfile((s32)&createNpcHinox, cActorId_NpcHinox, "NpcHinox", (sead::PtrArrayImpl*)&sNpcHinoxActionSlotNames, "NPC\203\161\203\155\203\142\203\116\203\130" /* NPCヒノックス */, NULL);
}

void initNpcMapleStatics()
{
    sNpcMapleTimeouts.mInfiniteLow = -1;
    sNpcMapleTimeouts.mInfiniteHigh = -1;
    sNpcMapleTimeouts.mZeroLow = 0;
    sNpcMapleTimeouts.mZeroHigh = 0;
    new ((void*)sNpcMapleArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00775F84) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00775F8C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00775F94) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcMapleSubModelAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E384) sead::SafeString("talk");
    new ((void*)data_0070E390) sead::SafeString("step");
    new ((void*)data_0070E39C) sead::SafeString("walk");
    new ((void*)data_0070E3A8) sead::SafeString("fly");
    new ((void*)data_0070E3B4) sead::SafeString("fly_wait");
    new ((void*)data_0070E3C0) sead::SafeString("fly_talk");
    new ((void*)data_0070E3CC) sead::SafeString("fly_search");
    new ((void*)data_0070E3D8) sead::SafeString("fly_call");
    new ((void*)sNpcMaplePotSubModelAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E3F0) sead::SafeString("talk");
    new ((void*)data_0070E3FC) sead::SafeString("step");
    new ((void*)data_0070E408) sead::SafeString("walk");
    new ((void*)data_0070E414) sead::SafeString("shake_pot");
    sNpcMapleParam.mWalkSpeed = 0.05f;
    sNpcMapleParam.mScale = 1.0f;
    sNpcMapleParam.mLookTurnMin = 1.5f;
    sNpcMapleParam.mLookTurnMax = 5.0f;
    sNpcMapleParam.mLookDistance = 3.0f;
    sNpcMapleParam.mInteractRadius = 1.25f;
    sNpcMapleParam.mBlendFrames = 0xE;
    sNpcMapleParam.mLookAngle = 0x5A;
    sNpcMapleParam.mTalkAngle = 0xB4;
    sNpcMapleParam.mCameraPitch = -0x14;
    sNpcMapleParam.mMinHeadPitch = -0x14;
    sNpcMapleParam.mMaxHeadPitch = 0xF;
    sNpcMapleParam.mMaxHeadYaw = 0x1E;
    sNpcMapleParam.mMaxSpineYaw = 1;
    sNpcMapleModelInfo.mType = 1;
    sNpcMapleModelInfo.mModelIndex = 0;
    sNpcMapleModelInfo.mIndex = 0;
    sNpcMapleModelInfo.mInteractShapeIndex = 0;
    sNpcMapleModelInfo.unkD = 1;
    sNpcMapleHidePosition.x = -4.0f;
    sNpcMapleHidePosition.y = 6.0f;
    sNpcMapleHidePosition.z = 45.0f;
    sNpcMapleActionSlotNames.mPtrNum = 0;
    sNpcMapleActionSlotNames.mPtrNumMax = 5;
    sNpcMapleActionSlotNames.mPtrs = (void**)data_00775D20;
    new ((void*)&sNpcMapleProfile) ActorProfile((s32)&createNpcMaple, cActorId_NpcMaple, "NpcMaple", (sead::PtrArrayImpl*)&sNpcMapleActionSlotNames, "\203\201\203\103\203\166\203\213" /* メイプル */, NULL);
}

void initNpcThiefStatics()
{
    sNpcThiefTimeouts.mInfiniteLow = -1;
    sNpcThiefTimeouts.mInfiniteHigh = -1;
    sNpcThiefTimeouts.mZeroLow = 0;
    sNpcThiefTimeouts.mZeroHigh = 0;
    new ((void*)sNpcThiefArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00780240) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00780248) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00780250) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcThiefAnimTable) sead::SafeString("wait");
    new ((void*)data_0070EEC4) sead::SafeString("talk");
    new ((void*)data_0070EED0) sead::SafeString("step");
    new ((void*)data_0070EEDC) sead::SafeString("walk");
    new ((void*)data_0070EEE8) sead::SafeString("surprise");
    new ((void*)data_0070EEF4) sead::SafeString("run");
    new ((void*)data_0070EF00) sead::SafeString("search");
    new ((void*)data_0070EF0C) sead::SafeString("knock_down");
    new ((void*)data_0070EF18) sead::SafeString("down_wait");
    new ((void*)data_0070EF24) sead::SafeString("standup");
    new ((void*)data_0070EF30) sead::SafeString("catch");
    sNpcThiefParam.mWalkSpeed = 0.045f;
    sNpcThiefParam.mScale = 1.0f;
    sNpcThiefParam.mLookTurnMin = 1.5f;
    sNpcThiefParam.mLookTurnMax = 4.0f;
    sNpcThiefParam.mLookDistance = 3.0f;
    sNpcThiefParam.mInteractRadius = 0.5f;
    sNpcThiefParam.mBlendFrames = 0xF;
    sNpcThiefParam.mLookAngle = 0x5F;
    sNpcThiefParam.mTalkAngle = 0xB4;
    sNpcThiefParam.mCameraPitch = 0xE7;
    sNpcThiefParam.mMinHeadPitch = 0xEC;
    sNpcThiefParam.mMaxHeadPitch = 0xF;
    sNpcThiefParam.mMaxHeadYaw = 0x1E;
    sNpcThiefParam.mMaxSpineYaw = 0x19;
    sNpcThiefActionSlotNames.mPtrNum = 0;
    sNpcThiefActionSlotNames.mPtrNumMax = 5;
    sNpcThiefActionSlotNames.mPtrs = (void**)data_0077FFDC;
    new ((void*)&sNpcThiefProfile) ActorProfile((s32)&createNpcThief, cActorId_NpcThief, "NpcThief", (sead::PtrArrayImpl*)&sNpcThiefActionSlotNames, "\223\220\221\257" /* 盗賊 */, NULL);
}

void initNpcZeldaStatics()
{
    sNpcZeldaTimeouts.mInfiniteLow = -1;
    sNpcZeldaTimeouts.mInfiniteHigh = -1;
    sNpcZeldaTimeouts.mZeroLow = 0;
    sNpcZeldaTimeouts.mZeroHigh = 0;
    new ((void*)sNpcZeldaArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00781488) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00781490) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00781498) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcZeldaAnimTable) sead::SafeString("wait");
    new ((void*)data_0070F104) sead::SafeString("talk");
    new ((void*)data_0070F110) sead::SafeString("step");
    new ((void*)data_0070F11C) sead::SafeString("walk");
    new ((void*)data_0070F128) sead::SafeString("pray");
    new ((void*)data_0070F134) sead::SafeString("wait_fear");
    new ((void*)data_0070F140) sead::SafeString("talk_fear");
    new ((void*)data_0070F14C) sead::SafeString("sad");
    new ((void*)data_0070F158) sead::SafeString("shock");
    new ((void*)data_0070F164) sead::SafeString("shock_wait");
    new ((void*)data_0070F170) sead::SafeString("wait_angry");
    new ((void*)data_0070F17C) sead::SafeString("talk_angry");
    new ((void*)data_0070F188) sead::SafeString("wake_up");
    new ((void*)data_0070F194) sead::SafeString("wake_up_loop");
    new ((void*)sNpcZeldaDemoAnimTable) sead::SafeString("wait");
    new ((void*)data_0070F1AC) sead::SafeString("talk");
    new ((void*)data_0070F1B8) sead::SafeString("step");
    new ((void*)data_0070F1C4) sead::SafeString("walk");
    new ((void*)data_0070F1D0) sead::SafeString("pray");
    new ((void*)data_0070F1DC) sead::SafeString("turn");
    new ((void*)data_0070F1E8) sead::SafeString("smile");
    sNpcZeldaParam.mWalkSpeed = 0.05f;
    sNpcZeldaParam.mScale = 1.0f;
    sNpcZeldaParam.mLookTurnMin = 1.5f;
    sNpcZeldaParam.mLookTurnMax = 6.0f;
    sNpcZeldaParam.mLookDistance = 3.0f;
    sNpcZeldaParam.mInteractRadius = 1.3f;
    sNpcZeldaParam.mBlendFrames = 0xF;
    sNpcZeldaParam.mLookAngle = 0x5F;
    sNpcZeldaParam.mTalkAngle = 0xB4;
    sNpcZeldaParam.mCameraPitch = 0xEE;
    sNpcZeldaParam.mMinHeadPitch = 0xEC;
    sNpcZeldaParam.mMaxHeadPitch = 0xF;
    sNpcZeldaParam.mMaxHeadYaw = 0x23;
    sNpcZeldaParam.mMaxSpineYaw = 0x1E;
    sNpcZeldaDemoParam.mWalkSpeed = 0.04f;
    sNpcZeldaDemoParam.mLookTurnMax = 5.0f;
    sNpcZeldaDemoParam.mScale = 1.0f;
    sNpcZeldaDemoParam.mLookTurnMin = 1.5f;
    sNpcZeldaDemoParam.mLookDistance = 3.0f;
    sNpcZeldaDemoParam.mInteractRadius = 1.3f;
    sNpcZeldaDemoParam.mBlendFrames = 0xA;
    sNpcZeldaDemoParam.mLookAngle = 0x5F;
    sNpcZeldaDemoParam.mTalkAngle = 0xB4;
    sNpcZeldaDemoParam.mCameraPitch = 0xEE;
    sNpcZeldaDemoParam.mMinHeadPitch = 0xEC;
    sNpcZeldaDemoParam.mMaxHeadPitch = 0xF;
    sNpcZeldaDemoParam.mMaxHeadYaw = 0x32;
    sNpcZeldaDemoParam.mMaxSpineYaw = 0x1E;
    s32 threeDegrees = degToAngle(3.0f);
    sNpcZeldaSlowLookTurnMax = threeDegrees;
    sNpcZeldaSlowLookTurnMin = degToAngle(1.0f);
    sNpcZeldaDemoCameraStartAngleX = degToAngle(10.0f);
    s32 zeroDegrees = degToAngle(0.0f);
    sNpcZeldaDemoCameraStartAngleY = zeroDegrees;
    sNpcZeldaDemoCameraStartOffset.x = 0.0f;
    sNpcZeldaDemoCameraStartOffset.y = 2.0f;
    sNpcZeldaDemoCameraStartOffset.z = 13.0f;
    sNpcZeldaDemoCameraEndAngleX = threeDegrees;
    sNpcZeldaDemoCameraEndAngleY = zeroDegrees;
    sNpcZeldaDemoCameraEndOffset.x = 0.0f;
    sNpcZeldaDemoCameraEndOffset.y = 1.2f;
    sNpcZeldaDemoCameraEndOffset.z = 0.0f;
    sNpcZeldaTriForceCameraAngleX = degToAngle(5.0f);
    sNpcZeldaTriForceCameraAngleY = zeroDegrees;
    sNpcZeldaTriForceCameraOffset.x = 0.0f;
    sNpcZeldaTriForceCameraOffset.y = -1.0f;
    sNpcZeldaTriForceCameraOffset.z = 0.0f;
    sNpcZeldaBowStartOffset.x = 0.0f;
    sNpcZeldaBowStartOffset.y = 3.0f;
    sNpcZeldaBowStartOffset.z = 0.0f;
    sNpcZeldaBowEndOffset.x = 0.0f;
    sNpcZeldaBowEndOffset.y = 1.3f;
    sNpcZeldaBowEndOffset.z = 0.0f;
    sNpcZeldaFlashCameraAngleX = threeDegrees;
    sNpcZeldaFlashCameraAngleY = zeroDegrees;
    sNpcZeldaFlashCameraOffset.x = 0.0f;
    sNpcZeldaFlashCameraOffset.y = 1.1f;
    sNpcZeldaFlashCameraOffset.z = 5.0f;
    sNpcZeldaBowCameraAngleX = zeroDegrees;
    sNpcZeldaBowCameraAngleY = zeroDegrees;
    sNpcZeldaBowCameraOffset.x = 0.0f;
    sNpcZeldaBowCameraOffset.y = 2.65f;
    sNpcZeldaBowCameraOffset.z = 1.8f;
    sNpcZeldaPictureCameraAngleX = degToAngle(30.0f);
    sNpcZeldaPictureCameraAngleY = zeroDegrees;
    sNpcZeldaPictureCameraOffset.x = 0.0f;
    sNpcZeldaPictureCameraOffset.y = 2.0f;
    sNpcZeldaPictureCameraOffset.z = 7.0f;
    sNpcZeldaActionSlotNames.mPtrNumMax = 5;
    sNpcZeldaActionSlotNames.mPtrs = (void**)data_00780FBC;
    sNpcZeldaActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcZeldaProfile) ActorProfile((s32)&createNpcZelda, cActorId_NpcZelda, "NpcZelda", (sead::PtrArrayImpl*)&sNpcZeldaActionSlotNames, "\203\133\203\213\203\137" /* ゼルダ */, NULL);
    sNpcZeldaDemoActionSlotNames.mPtrNumMax = 5;
    sNpcZeldaDemoActionSlotNames.mPtrs = (void**)data_00781224;
    sNpcZeldaDemoActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcZeldaDemoProfile) ActorProfile((s32)&createNpcZeldaDemo, cActorId_NpcZeldaDemo, "NpcZeldaDemo", (sead::PtrArrayImpl*)&sNpcZeldaDemoActionSlotNames, "\203\133\203\213\203\137\203\146\203\202" /* ゼルダデモ */, NULL);
}

void initObjAppleStatics()
{
    sObjAppleTimeouts.mInfiniteLow = -1;
    sObjAppleTimeouts.mInfiniteHigh = -1;
    sObjAppleTimeouts.mZeroLow = 0;
    sObjAppleTimeouts.mZeroHigh = 0;
    new ((void*)sObjAppleItemNames) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00781D58) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00781D60) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00781D68) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00781D70) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00781D78) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00781D80) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00781D88) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00781D90) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00781D98) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00781DA0) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00781DA8) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00781DB0) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00781DB8) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00781DC0) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00781DC8) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00781DD0) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00781DD8) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00781DE0) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00781DE8) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00781DF0) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00781DF8) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00781E00) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00781E08) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00781E10) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00781E18) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00781E20) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00781E28) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00781E30) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00781E38) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00781E40) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00781E48) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sObjAppleRedActionSlotNames.mPtrNumMax = 5;
    sObjAppleRedActionSlotNames.mPtrs = (void**)data_00781E5C;
    sObjAppleRedActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjAppleRedProfile) ActorProfile((s32)&createObjApple, cActorId_ObjAppleRed, "ObjAppleRed", (sead::PtrArrayImpl*)&sObjAppleRedActionSlotNames, "\203\212\203\223\203\123" /* リンゴ */, NULL);
    sObjAppleGreenActionSlotNames.mPtrNumMax = 5;
    sObjAppleGreenActionSlotNames.mPtrs = (void**)data_007820C4;
    sObjAppleGreenActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjAppleGreenProfile) ActorProfile((s32)&createObjApple, cActorId_ObjAppleGreen, "ObjAppleGreen", (sead::PtrArrayImpl*)&sObjAppleGreenActionSlotNames, "\220\302\203\212\203\223\203\123" /* 青リンゴ */, NULL);
}
