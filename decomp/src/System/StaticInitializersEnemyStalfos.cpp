#include "System/StaticInitializersEnemyStalfos.hpp"

#include "Actor/ActorFactories1.hpp"
#include "Actor/ActorFactories1B.hpp"
#include "Actor/ActorFactories1C.hpp"
#include "Actor/ActorFactories2.hpp"
#include "Actor/ActorFactories3.hpp"
#include "Actor/ActorFactories4.hpp"
#include "Actor/ActorFactories5.hpp"
#include "Actor/ActorFactories6.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyGibdoStates.hpp"
#include "Actor/Enemy/EnemyStalfos.hpp"
#include "Actor/Enemy/EnemyStalfosBone2.hpp"
#include "Actor/Enemy/EnemyStalfosBoneParts.hpp"
#include "Actor/Enemy/EnemyWizrobe.hpp"
#include "Actor/Enemy/EnemyZazakkuParts.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MassYukaByun.hpp"
#include "Actor/Object/MojBoardFall.hpp"
#include "Actor/Object/MojIcePillar.hpp"
#include "Actor/Object/MojSignboard.hpp"
#include "Actor/Object/ObjArrow.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Object/ObjHookShot.hpp"
#include "Actor/Object/ObjStopGoroNeedle.hpp"
#include "Actor/Object/WallBreakBase.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/BellEventStates.hpp"
#include "Library/GxCommands.hpp"
#include "Math/Angle.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/S_00759010.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays14.hpp"
#include "System/StaticArrays19.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern f32 sEnemyStalfosDefaultBaseScale;
extern f32 sEnemyStalfosBoneDefaultBaseScale;
extern f32 sEnemyWizrobeFireDefaultBaseScale;
extern f32 sEnemyWizrobeIceDefaultBaseScale;
extern f32 sEnemyZazakkuDefaultBaseScale;
extern f32 sEnemyZazakkuRedDefaultBaseScale;
extern f32* sEnemyStalfosBaseScale;
extern f32* sEnemyStalfosBoneBaseScale;
extern s32 data_0070B46C;
extern s32 data_0070B470;
extern TimeoutConstants sEnemyStalfosTimeouts;
extern f32* sEnemyWizrobeFireBaseScale;
extern f32* sEnemyWizrobeIceBaseScale;
extern s32 data_0070B5F0;
extern TimeoutConstants sEnemyWizrobeTimeouts;
extern f32* sEnemyZazakkuBaseScale;
extern f32* sEnemyZazakkuRedBaseScale;
extern TimeoutConstants sEnemyZazakkuTimeouts;
extern TimeoutConstants sTimeouts_0070B6F8;
extern TimeoutConstants sGetItemModelTimeouts;
extern TimeoutConstants sTimeouts_0070B7E0;
extern TimeoutConstants sTimeouts_0070B9C0;
extern TimeoutConstants sGfxMemoryMgrTimeouts;
extern TimeoutConstants sMojArrowWallTimeouts;
extern TimeoutConstants sMojBoardFallTimeouts;
extern TimeoutConstants sMojBoardHookTimeouts;
extern TimeoutConstants sMojCubeBreakTimeouts;
extern TimeoutConstants sMojDoorChurchTimeouts;
extern TimeoutConstants sMojDoorHouseTimeouts;
extern s32 data_0070C064;
extern s32 data_0070C068;
extern s32 data_0070C06C;
extern TimeoutConstants sMojIcePillarTimeouts;
extern TimeoutConstants sMojJumpStandTimeouts;
extern TimeoutConstants sMojLightHoleTimeouts;
extern TimeoutConstants sMojQuicksandTimeouts;
extern TimeoutConstants sMojSignboardTimeouts;
extern TimeoutConstants sMojSwitchHitTimeouts;
extern TimeoutConstants sMojTelephoneTimeouts;
extern TimeoutConstants sMojTrapFloatTimeouts;
extern TimeoutConstants sMojWallBreakTimeouts;
extern TimeoutConstants sFieldAreaInfoTimeouts;
extern u8 data_0070C4CC[];
extern u8 data_0070C4D8[];
extern u8 data_0070C4E4[];
extern u8 data_0070C4F0[];
extern u8 data_0070C4FC[];
extern u8 data_0070C508[];
extern u8 data_0070C514[];
extern u8 data_0070C520[];
extern u8 data_0070C52C[];
extern u8 data_0070C538[];
extern u8 data_0070C544[];
extern u8 data_0070C550[];
extern u8 data_0070C55C[];
extern u8 data_0070C568[];
extern u8 data_0070C574[];
extern u8 data_0070C580[];
extern u8 data_0070C58C[];
extern u8 data_0070C598[];
extern u8 data_0070C5A4[];
extern u8 data_0070C5B0[];
extern u8 data_0070C5BC[];
extern u8 data_0070C5C8[];
extern u8 data_0070C5D4[];
extern u8 data_0070C5E0[];
extern u8 data_0070C5EC[];
extern u8 data_0070C5F8[];
extern u8 data_0070C604[];
extern u8 data_0070C610[];
extern u8 data_0070C61C[];
extern u8 data_0070C628[];
extern u8 data_0070C634[];
extern u8 data_0070C640[];
extern u8 data_0070C64C[];
extern u8 data_0070C658[];
extern u8 data_0070C664[];
extern u8 data_0070C670[];
extern u8 data_0070C67C[];
extern u8 data_0070C688[];
extern u8 data_0070C694[];
extern u8 data_0070C6A0[];
extern u8 data_0070C6AC[];
extern u8 data_0070C6B8[];
extern u8 data_0070C6C4[];
extern u8 data_0070C6D0[];
extern u8 data_0070C6DC[];
extern u8 data_0070C6E8[];
extern u8 data_0070C6F4[];
extern u8 data_0070C700[];
extern u8 data_0070C70C[];
extern u8 data_0070C718[];
extern u8 data_0070C724[];
extern u8 data_0070C730[];
extern u8 data_0070C73C[];
extern u8 data_0070C748[];
extern u8 data_0070C754[];
extern u8 data_0070C760[];
extern u8 data_0070C76C[];
extern u8 data_0070C778[];
extern u8 data_0070C784[];
extern u8 data_0070C790[];
extern u8 data_0070C79C[];
extern u8 data_0070C7A8[];
extern u8 data_0070C7B4[];
extern u8 data_0070C7C0[];
extern u8 data_0070C7CC[];
extern u8 data_0070C7D8[];
extern u8 data_0070C7E4[];
extern u8 data_0070C7F0[];
extern u8 data_0070C7FC[];
extern u8 data_0070C808[];
extern u8 data_0070C814[];
extern u8 data_0070C820[];
extern u8 data_0070C82C[];
extern u8 data_0070C838[];
extern u8 data_0070C844[];
extern u8 data_0070C850[];
extern u8 data_0070C85C[];
extern u8 data_0070C868[];
extern u8 data_0070C874[];
extern u8 data_0070C880[];
extern TimeoutConstants sTimeouts_0070C8C0;
extern TimeoutConstants sMapPartsMoveTimeouts;
extern TimeoutConstants sTimeouts_0070C938;
extern TimeoutConstants sMassIceBlockTimeouts;
extern TimeoutConstants sMassPillarUpTimeouts;
extern TimeoutConstants sMassYukaByunTimeouts;
extern TimeoutConstants sMassYukaPeraTimeouts;
extern ActionSlotNames sEnemyStalfosActionSlotNames;
extern u8 data_0074BD18[];
extern ActorProfile sEnemyStalfosProfile;
extern ActionSlotNames sEnemyStalfosBoneActionSlotNames;
extern u8 data_0074BF80[];
extern ActorProfile sEnemyStalfosBoneProfile;
extern u8 data_0074C1E4[];
extern u8 data_0074C1EC[];
extern u8 data_0074C1F4[];
extern u8 data_0074C1FC[];
extern u8 data_0074C204[];
extern u8 data_0074C20C[];
extern u8 data_0074C214[];
extern u8 data_0074C21C[];
extern u8 data_0074C224[];
extern u8 data_0074C22C[];
extern ActionSlotNames sEnemyWizrobeFireActionSlotNames;
extern u8 data_0074E018[];
extern ActorProfile sEnemyWizrobeFireProfile;
extern ActionSlotNames sEnemyWizrobeIceActionSlotNames;
extern u8 data_0074E280[];
extern ActorProfile sEnemyWizrobeIceProfile;
extern u8 data_0074E4E4[];
extern u8 data_0074E4EC[];
extern u8 data_0074E4F4[];
extern u8 data_0074E4FC[];
extern u8 data_0074E504[];
extern u8 data_0074E50C[];
extern u8 data_0074E514[];
extern ActionSlotNames sEnemyZazakkuActionSlotNames;
extern u8 data_0074E57C[];
extern ActorProfile sEnemyZazakkuProfile;
extern ActionSlotNames sEnemyZazakkuRedActionSlotNames;
extern u8 data_0074E7E4[];
extern ActorProfile sEnemyZazakkuRedProfile;
extern u8 data_0074EA48[];
extern u8 data_0074EA50[];
extern u8 data_0074EA58[];
extern u8 data_0074EA60[];
extern u8 data_0074EA68[];
extern u8 data_0074EA70[];
extern u8 data_0074EA78[];
extern u8 data_0074EA80[];
extern u8 data_0074EA88[];
extern u8 data_0074EA90[];
extern u8 data_0074EA98[];
extern u8 data_0074F1EC[];
extern u8 data_0074F1F4[];
extern u8 data_0074F1FC[];
extern u8 data_0074F204[];
extern u8 data_0074F20C[];
extern u8 data_0074F214[];
extern u8 data_0074F21C[];
extern u8 data_0074F224[];
extern u8 data_0074F22C[];
extern u8 data_0074F234[];
extern u8 data_0074F23C[];
extern u8 data_0074F244[];
extern u8 data_0074F24C[];
extern u8 data_0074F254[];
extern u8 data_0074F25C[];
extern u8 data_0074F264[];
extern u8 data_0074F26C[];
extern u8 data_0074F274[];
extern u8 data_0074F27C[];
extern u8 data_0074F284[];
extern u8 data_0074F28C[];
extern u8 data_0074F294[];
extern u8 data_0074F29C[];
extern u8 data_0074F2A4[];
extern u8 data_0074F2AC[];
extern u8 data_0074F2B4[];
extern u8 data_0074F2BC[];
extern u8 data_0074F2C4[];
extern u8 data_0074F2CC[];
extern u8 data_0074F2D4[];
extern u8 data_0074F2DC[];
extern u8 data_0074F2E4[];
extern u8 data_0074F2EC[];
extern u8 data_0074F2F4[];
extern u8 data_0074F2FC[];
extern u8 data_0074F304[];
extern u8 data_0074F30C[];
extern u8 data_0074F314[];
extern u8 data_0074F31C[];
extern u8 data_0074F324[];
extern u8 data_0074F32C[];
extern u8 data_0074F334[];
extern u8 data_0074F33C[];
extern u8 data_0074F344[];
extern u8 data_0074F34C[];
extern u8 data_0074F354[];
extern u8 data_0074F35C[];
extern u8 data_0074F364[];
extern u8 data_0074F36C[];
extern u8 data_0074F374[];
extern u8 data_0074F37C[];
extern u8 data_0074F384[];
extern u8 data_0074F38C[];
extern u8 data_0074F394[];
extern u8 data_0074F39C[];
extern u8 data_0074F3A4[];
extern u8 data_0074F3AC[];
extern u8 data_0074F3B4[];
extern u8 data_0074F3BC[];
extern u8 data_0074F3C4[];
extern u8 data_0074F3CC[];
extern u8 data_0074F3D4[];
extern u8 data_0074F3DC[];
extern u8 data_0074F3E4[];
extern u8 data_0074F3EC[];
extern u8 data_0074F3F4[];
extern u8 data_0074F3FC[];
extern u8 data_0074F404[];
extern u8 data_0074F40C[];
extern u8 data_0074F414[];
extern u8 data_0074F41C[];
extern u8 data_0074F424[];
extern u8 data_0074F42C[];
extern u8 data_0074F434[];
extern u8 data_0074F43C[];
extern u8 data_0074F444[];
extern u8 data_0074F44C[];
extern u8 data_0074F454[];
extern u8 data_0074F45C[];
extern u8 data_0074F464[];
extern u8 data_0074F46C[];
extern u8 data_0074F474[];
extern u8 data_0074F47C[];
extern u8 data_0074F484[];
extern u8 data_0074F48C[];
extern u8 data_0074F494[];
extern u8 data_0074F49C[];
extern u8 data_0074F4A4[];
extern u8 data_0074F4AC[];
extern u8 data_0074F4B4[];
extern u8 data_0074F4BC[];
extern u8 data_0074F4C4[];
extern u8 data_0074F4CC[];
extern u8 data_0074F4D4[];
extern u8 data_0074F4DC[];
extern u8 data_0074F4E4[];
extern ActionSlotNames sMojArrowWallActionSlotNames;
extern u8 data_0074FAEC[];
extern ActorProfile sMojArrowWallProfile;
extern ActionSlotNames sMojBoardFallActionSlotNames;
extern u8 data_00750994[];
extern ActorProfile sMojBoardFallProfile;
extern ActionSlotNames sMojBoardHookActionSlotNames;
extern u8 data_00750BFC[];
extern ActorProfile sMojBoardHookProfile;
extern ActionSlotNames sMojCubeBreakActionSlotNames;
extern u8 data_00752E4C[];
extern ActorProfile sMojCubeBreakProfile;
extern ActionSlotNames sMojDoorChurchActionSlotNames;
extern u8 data_00753FA4[];
extern ActorProfile sMojDoorChurchProfile;
extern ActionSlotNames sMojDoorHyruleActionSlotNames;
extern u8 data_0075420C[];
extern ActorProfile sMojDoorHyruleProfile;
extern ActionSlotNames sMojDoorGanonActionSlotNames;
extern u8 data_00754474[];
extern ActorProfile sMojDoorGanonProfile;
extern u8 data_007546D8[];
extern u8 data_007546E0[];
extern u8 data_007546E8[];
extern u8 data_007546F8[];
extern ActionSlotNames sMojDoorHouseActionSlotNames;
extern u8 data_00754994[];
extern ActorProfile sMojDoorHouseProfile;
extern ActionSlotNames sMojDoorHyruleSmallActionSlotNames;
extern u8 data_00754BFC[];
extern ActorProfile sMojDoorHyruleSmallProfile;
extern ActionSlotNames sMojDoorOreActionSlotNames;
extern u8 data_00754E64[];
extern ActorProfile sMojDoorOreProfile;
extern ActionSlotNames sMojDoorChurchSActionSlotNames;
extern u8 data_007550CC[];
extern ActorProfile sMojDoorChurchSProfile;
extern u8 data_00755330[];
extern u8 data_00755338[];
extern u8 data_00755340[];
extern u8 data_00755350[];
extern ActionSlotNames sMojIcePillarActionSlotNames;
extern u8 data_00758AFC[];
extern ActorProfile sMojIcePillarProfile;
extern f32 data_00758D58;
extern f32 data_00758D5C;
extern f32 data_00758D60;
extern f32 data_00758D64;
extern f32 data_00758D68;
extern f32 data_00758D6C;
extern f32 data_00758D70;
extern f32 data_00758D74;
extern f32 data_00758D78;
extern f32 data_00758D7C;
extern f32 data_00758D80;
extern f32 data_00758D84;
extern ActionSlotNames sMojJumpStandLActionSlotNames;
extern S_00759010* data_00759010;
extern u8 data_00759014[];
extern ActorProfile sMojJumpStandLProfile;
extern ActionSlotNames sMojJumpStandSActionSlotNames;
extern u8 data_0075927C[];
extern ActorProfile sMojJumpStandSProfile;
extern ActionSlotNames sMojLiftJumpStandLActionSlotNames;
extern u8 data_007594E4[];
extern ActorProfile sMojLiftJumpStandLProfile;
extern ActionSlotNames sMojLiftJumpStandCaveActionSlotNames;
extern u8 data_0075974C[];
extern ActorProfile sMojLiftJumpStandCaveProfile;
extern u8 data_007599B0[];
extern u8 data_007599B8[];
extern u8 data_007599C8[];
extern ActionSlotNames sMojLightHoleActionSlotNames;
extern u8 data_00759F04[];
extern ActorProfile sMojLightHoleProfile;
extern ActionSlotNames sMojQuicksandActionSlotNames;
extern u8 data_0075B76C[];
extern ActorProfile sMojQuicksandProfile;
extern ActionSlotNames sMojQuicksandFallActionSlotNames;
extern u8 data_0075B9D4[];
extern ActorProfile sMojQuicksandFallProfile;
extern ActionSlotNames sMojQuicksandFlowActionSlotNames;
extern u8 data_0075BC3C[];
extern ActorProfile sMojQuicksandFlowProfile;
extern ActionSlotNames sMojQuicksandF3SActionSlotNames;
extern u8 data_0075BEA4[];
extern ActorProfile sMojQuicksandF3SProfile;
extern ActionSlotNames sMojQuicksandF3WActionSlotNames;
extern u8 data_0075C10C[];
extern ActorProfile sMojQuicksandF3WProfile;
extern ActionSlotNames sMojQuicksandBossActionSlotNames;
extern u8 data_0075C374[];
extern ActorProfile sMojQuicksandBossProfile;
extern ActionSlotNames sMojSignboardActionSlotNames;
extern u8 data_0075D550[];
extern ActorProfile sMojSignboardProfile;
extern ActionSlotNames sMojSignboardRentalActionSlotNames;
extern u8 data_0075D7B8[];
extern ActorProfile sMojSignboardRentalProfile;
extern u8 data_0075DA1C[];
extern u8 data_0075DA24[];
extern u8 data_0075DA2C[];
extern u8 data_0075DA3C[];
extern ActionSlotNames sMojSwitchHitActionSlotNames;
extern u8 data_0075E8E0[];
extern ActorProfile sMojSwitchHitProfile;
extern ActionSlotNames sMojTelephoneActionSlotNames;
extern u8 data_007605F0[];
extern ActorProfile sMojTelephoneProfile;
extern ActionSlotNames sMojTelephoneDarkActionSlotNames;
extern u8 data_00760858[];
extern ActorProfile sMojTelephoneDarkProfile;
extern u8 data_00760ABC[];
extern u8 data_00760AC4[];
extern u8 data_00760ACC[];
extern u8 data_00760ADC[];
extern u8 data_00760AE4[];
extern u8 data_00760AEC[];
extern u8 data_00760AF4[];
extern u8 data_00760B04[];
extern ActionSlotNames sMojTrapFloatActionSlotNames;
extern u8 data_007614B8[];
extern ActorProfile sMojTrapFloatProfile;
extern ActionSlotNames sMojWallBreakDarkActionSlotNames;
extern u8 data_007620C0[];
extern ActorProfile sMojWallBreakDarkProfile;
extern ActionSlotNames sMojWallBreakHagureActionSlotNames;
extern u8 data_00762328[];
extern ActorProfile sMojWallBreakHagureProfile;
extern ActionSlotNames sMojWallBreakFieldLightActionSlotNames;
extern u8 data_00762590[];
extern ActorProfile sMojWallBreakFieldLightProfile;
extern ActionSlotNames sMojWallBreakFieldDarkActionSlotNames;
extern u8 data_007627F8[];
extern ActorProfile sMojWallBreakFieldDarkProfile;
extern ActionSlotNames sMojWallBreakBigMActionSlotNames;
extern u8 data_00762A60[];
extern ActorProfile sMojWallBreakBigMProfile;
extern ActionSlotNames sMojWallBreakBigLActionSlotNames;
extern u8 data_00762CC8[];
extern ActorProfile sMojWallBreakBigLProfile;
extern ActionSlotNames sMojWallBreakBigGanonActionSlotNames;
extern u8 data_00762F30[];
extern ActorProfile sMojWallBreakBigGanonProfile;
extern ActionSlotNames sMojWallBreakCaveActionSlotNames;
extern u8 data_00763198[];
extern ActorProfile sMojWallBreakCaveProfile;
extern ActionSlotNames sMojWallBreakO37ActionSlotNames;
extern u8 data_00763400[];
extern ActorProfile sMojWallBreakO37Profile;
extern ActionSlotNames sMojWallBreakO33AActionSlotNames;
extern u8 data_00763668[];
extern ActorProfile sMojWallBreakO33AProfile;
extern ActionSlotNames sMojWallBreakO33BActionSlotNames;
extern u8 data_007638D0[];
extern ActorProfile sMojWallBreakO33BProfile;
extern ActionSlotNames sMojWallBreakHouseDarkActionSlotNames;
extern u8 data_00763B38[];
extern ActorProfile sMojWallBreakHouseDarkProfile;
extern ActionSlotNames sMojWallBreakGateDarkActionSlotNames;
extern u8 data_00763DA0[];
extern ActorProfile sMojWallBreakGateDarkProfile;
extern u8 data_00764004[];
extern u8 data_0076400C[];
extern u8 data_00764014[];
extern u8 data_0076401C[];
extern ActionSlotNames sMapPartsMoveActionSlotNames;
extern u8 data_00767B8C[];
extern ActorProfile sMapPartsMoveProfile;
extern ActionSlotNames sMassIceBlockActionSlotNames;
extern u8 data_0076AE84[];
extern ActorProfile sMassIceBlockProfile;
extern ActionSlotNames sMassPillarUpActionSlotNames;
extern u8 data_0076B0EC[];
extern ActorProfile sMassPillarUpProfile;
extern ActionSlotNames sMassPillarUpLActionSlotNames;
extern u8 data_0076B354[];
extern ActorProfile sMassPillarUpLProfile;
extern ActionSlotNames sMassYukaByunHeraActionSlotNames;
extern u8 data_0076E1AC[];
extern ActorProfile sMassYukaByunHeraProfile;
extern ActionSlotNames sMassYukaByunGanonActionSlotNames;
extern u8 data_0076E414[];
extern ActorProfile sMassYukaByunGanonProfile;
extern ActionSlotNames sMassYukaByunSandActionSlotNames;
extern u8 data_0076E67C[];
extern ActorProfile sMassYukaByunSandProfile;
extern ActionSlotNames sMassYukaPeraWindActionSlotNames;
extern u8 data_0076E8E4[];
extern ActorProfile sMassYukaPeraWindProfile;
extern ActionSlotNames sMassYukaPeraDarkActionSlotNames;
extern u8 data_0076EB4C[];
extern ActorProfile sMassYukaPeraDarkProfile;

void initEnemyStalfosStatics()
{
    s32 shapes[4];
    sEnemyStalfosTimeouts.mInfiniteLow = -1;
    sEnemyStalfosTimeouts.mInfiniteHigh = -1;
    sEnemyStalfosTimeouts.mZeroLow = 0;
    sEnemyStalfosTimeouts.mZeroHigh = 0;
    sEnemyStalfosActionSlotNames.mPtrs = (void**)data_0074BD18;
    sEnemyStalfosActionSlotNames.mPtrNumMax = 5;
    sEnemyStalfosActionSlotNames.mPtrNum = 0;
    f32* stalfosBaseScale = sEnemyStalfosBaseScale;
    if (!stalfosBaseScale) stalfosBaseScale = &sEnemyStalfosDefaultBaseScale;
    new ((void*)&sEnemyStalfosProfile) ActorProfile((s32)&createEnemyStalfos, cActorId_EnemyStalfos, "EnemyStalfos", (sead::PtrArrayImpl*)&sEnemyStalfosActionSlotNames, "\203\130\203\136\203\213\203\164\203\110\203\130" /* スタルフォス */, stalfosBaseScale);
    sEnemyStalfosBoneActionSlotNames.mPtrs = (void**)data_0074BF80;
    sEnemyStalfosBoneActionSlotNames.mPtrNumMax = 5;
    sEnemyStalfosBoneActionSlotNames.mPtrNum = 0;
    f32* stalfosBoneBaseScale = sEnemyStalfosBoneBaseScale;
    if (!stalfosBoneBaseScale) stalfosBoneBaseScale = &sEnemyStalfosBoneDefaultBaseScale;
    new ((void*)&sEnemyStalfosBoneProfile) ActorProfile((s32)&createEnemyStalfosBone, cActorId_EnemyStalfosBone, "EnemyStalfosBone", (sead::PtrArrayImpl*)&sEnemyStalfosBoneActionSlotNames, "\203\130\203\136\203\213\203\164\203\110\203\130\215\234" /* スタルフォス骨 */, stalfosBoneBaseScale);
    new ((void*)sEnemyStalfosAnimNames) sead::SafeString("wait");
    new ((void*)data_0074C1E4) sead::SafeString("walk");
    new ((void*)data_0074C1EC) sead::SafeString("run");
    new ((void*)data_0074C1F4) sead::SafeString("jump_st");
    new ((void*)data_0074C1FC) sead::SafeString("jump_ed");
    new ((void*)data_0074C204) sead::SafeString("damage");
    new ((void*)data_0074C20C) sead::SafeString("throw");
    new ((void*)data_0074C214) sead::SafeString("jitabata");
    new ((void*)data_0074C21C) sead::SafeString("piyopiyo");
    new ((void*)data_0074C224) sead::SafeString("revival");
    new ((void*)data_0074C22C) sead::SafeString("asunder");
    sEnemyStalfosSightAngle = degToAngle(135.0f);
    sEnemyStalfosLookTurnSpeed = degToAngle(3.0f);
    sEnemyStalfosExtraSphereOffset.x = 0.0f;
    sEnemyStalfosExtraSphereOffset.y = 1.5f;
    sEnemyStalfosExtraSphereOffset.z = -0.8f;
    sEnemyStalfosWalkTurnSpeed = degToAngle(2.2f);
    sEnemyStalfosThrowOffset.x = -0.3f;
    sEnemyStalfosThrowOffset.y = 0.0f;
    sEnemyStalfosThrowOffset.z = 0.7f;
    data_0070B46C = degToAngle(15.0f);
    data_0070B470 = degToAngle(45.0f);
    field<u8>(shapes, 0x0) = 0;
    field<u8>(shapes, 0x1) = 0;
    field<u8>(shapes, 0x2) = 0;
    field<u8>(shapes, 0x4) = -1;
    field<u8>(shapes, 0x3) = -1;
    new ((void*)&sEnemyStalfosParam) EnemyParam(1, 0, 0, 0, (EnemyShapeIndices*)shapes, 0xB);
    sEnemyStalfosBoneOffset.x = 0.0f;
    sEnemyStalfosBoneOffset.y = 0.8f;
    sEnemyStalfosBoneOffset.z = 0.2f;
    sEnemyStalfosBoneMoveAngleSpeed = degToAngle(23.0f);
    sEnemyStalfosBoneFreeAngleSpeedMax = degToAngle(30.0f);
    field<u8>(shapes, 0x8) = 0;
    field<u8>(shapes, 0x9) = 0;
    field<u8>(shapes, 0xA) = 0;
    field<u8>(shapes, 0xB) = -1;
    field<u8>(shapes, 0xC) = -1;
    new ((void*)&sEnemyStalfosBoneParam) EnemyParam(1, 0, 0, 1, (EnemyShapeIndices*)((s32)shapes + 8), 0xB);
}

void initEnemyWizrobeStatics()
{
    EnemyShapeIndices shapes;
    sEnemyWizrobeTimeouts.mInfiniteLow = -1;
    sEnemyWizrobeTimeouts.mInfiniteHigh = -1;
    sEnemyWizrobeTimeouts.mZeroLow = 0;
    sEnemyWizrobeTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyWizrobeFireAnimNames) sead::SafeString("appear");
    new ((void*)data_0074E4E4) sead::SafeString("attack");
    new ((void*)data_0074E4EC) sead::SafeString("damage");
    new ((void*)data_0074E4F4) sead::SafeString("dead");
    new ((void*)data_0074E4FC) sead::SafeString("disappear");
    new ((void*)data_0074E504) sead::SafeString("jitabata");
    new ((void*)data_0074E50C) sead::SafeString("piyopiyo");
    new ((void*)data_0074E514) sead::SafeString("wait");
    data_0070B5F0 = degToAngle(5.0f);
    sEnemyWizrobeShotOffset.x = 0.0f;
    sEnemyWizrobeShotOffset.y = 0.5f;
    sEnemyWizrobeShotOffset.z = 0.3f;
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyWizrobeParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
    sEnemyWizrobeFireActionSlotNames.mPtrNumMax = 5;
    sEnemyWizrobeFireActionSlotNames.mPtrs = (void**)data_0074E018;
    sEnemyWizrobeFireActionSlotNames.mPtrNum = 0;
    f32* wizrobeFireBaseScale = sEnemyWizrobeFireBaseScale;
    if (!wizrobeFireBaseScale) wizrobeFireBaseScale = &sEnemyWizrobeFireDefaultBaseScale;
    new ((void*)&sEnemyWizrobeFireProfile) ActorProfile((s32)&createEnemyWizrobeFire, cActorId_EnemyWizrobeFire, "EnemyWizrobeFire", (sead::PtrArrayImpl*)&sEnemyWizrobeFireActionSlotNames, "\203\105\203\102\203\131\203\215\201\133\203\165(\211\212)" /* ウィズローブ(炎) */, wizrobeFireBaseScale);
    sEnemyWizrobeIceActionSlotNames.mPtrNumMax = 5;
    sEnemyWizrobeIceActionSlotNames.mPtrs = (void**)data_0074E280;
    sEnemyWizrobeIceActionSlotNames.mPtrNum = 0;
    f32* wizrobeIceBaseScale = sEnemyWizrobeIceBaseScale;
    if (!wizrobeIceBaseScale) wizrobeIceBaseScale = &sEnemyWizrobeIceDefaultBaseScale;
    new ((void*)&sEnemyWizrobeIceProfile) ActorProfile((s32)&createEnemyWizrobeIce, cActorId_EnemyWizrobeIce, "EnemyWizrobeIce", (sead::PtrArrayImpl*)&sEnemyWizrobeIceActionSlotNames, "\203\105\203\102\203\131\203\215\201\133\203\165(\225\130)" /* ウィズローブ(氷) */, wizrobeIceBaseScale);
}

void initEnemyZazakkuStatics()
{
    EnemyShapeIndices shapes;
    sEnemyZazakkuTimeouts.mInfiniteLow = -1;
    sEnemyZazakkuTimeouts.mInfiniteHigh = -1;
    sEnemyZazakkuTimeouts.mZeroLow = 0;
    sEnemyZazakkuTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyZazakkuAnimNames) sead::SafeString("wait0");
    new ((void*)data_0074EA48) sead::SafeString("wait1");
    new ((void*)data_0074EA50) sead::SafeString("walk0");
    new ((void*)data_0074EA58) sead::SafeString("walk1");
    new ((void*)data_0074EA60) sead::SafeString("find");
    new ((void*)data_0074EA68) sead::SafeString("fall");
    new ((void*)data_0074EA70) sead::SafeString("piyopiyo");
    new ((void*)data_0074EA78) sead::SafeString("damage");
    new ((void*)data_0074EA80) sead::SafeString("dead_st");
    new ((void*)data_0074EA88) sead::SafeString("dead_ed");
    new ((void*)data_0074EA90) sead::SafeString("appear");
    new ((void*)data_0074EA98) sead::SafeString("catch");
    new ((void*)sEnemyZazakkuMaterialAnimNames) sead::SafeString("Zazakku");
    sEnemyZazakkuSightAngle = degToAngle(80.0f);
    sEnemyZazakkuHeadAngleMax = degToAngle(45.0f);
    sEnemyZazakkuExtraOffset.x = 0.0f;
    sEnemyZazakkuExtraOffset.y = 0.4f;
    sEnemyZazakkuExtraOffset.z = -0.4f;
    shapes.mAttack = 0;
    shapes.mBody = 0;
    shapes.mCollision = 0;
    shapes.mBody2 = -1;
    shapes.mAttack2 = -1;
    new ((void*)&sEnemyZazakkuParam) EnemyParam(0, 1, 0, 0, &shapes, 0xB);
    sEnemyZazakkuActionSlotNames.mPtrNumMax = 5;
    sEnemyZazakkuActionSlotNames.mPtrs = (void**)data_0074E57C;
    sEnemyZazakkuActionSlotNames.mPtrNum = 0;
    f32* zazakkuBaseScale = sEnemyZazakkuBaseScale;
    if (!zazakkuBaseScale) zazakkuBaseScale = &sEnemyZazakkuDefaultBaseScale;
    new ((void*)&sEnemyZazakkuProfile) ActorProfile((s32)&createEnemyZazakku, cActorId_EnemyZazakku, "EnemyZazakku", (sead::PtrArrayImpl*)&sEnemyZazakkuActionSlotNames, "\203\125\201\133\203\125\203\142\203\116(\220\302)" /* ザーザック(青) */, zazakkuBaseScale);
    sEnemyZazakkuRedActionSlotNames.mPtrNumMax = 5;
    sEnemyZazakkuRedActionSlotNames.mPtrs = (void**)data_0074E7E4;
    sEnemyZazakkuRedActionSlotNames.mPtrNum = 0;
    f32* zazakkuRedBaseScale = sEnemyZazakkuRedBaseScale;
    if (!zazakkuRedBaseScale) zazakkuRedBaseScale = &sEnemyZazakkuRedDefaultBaseScale;
    new ((void*)&sEnemyZazakkuRedProfile) ActorProfile((s32)&createEnemyZazakku, cActorId_EnemyZazakkuRed, "EnemyZazakkuRed", (sead::PtrArrayImpl*)&sEnemyZazakkuRedActionSlotNames, "\203\125\201\133\203\125\203\142\203\116(\220\324)" /* ザーザック(赤) */, zazakkuRedBaseScale);
}

void initTimeouts_005B238C()
{
    sTimeouts_0070B6F8.mInfiniteLow = -1;
    sTimeouts_0070B6F8.mInfiniteHigh = -1;
    sTimeouts_0070B6F8.mZeroLow = 0;
    sTimeouts_0070B6F8.mZeroHigh = 0;
}

void initGetItemModelStatics()
{
    sGetItemModelTimeouts.mInfiniteLow = -1;
    sGetItemModelTimeouts.mInfiniteHigh = -1;
    sGetItemModelTimeouts.mZeroLow = 0;
    sGetItemModelTimeouts.mZeroHigh = 0;
    new ((void*)sGetItemModelNames) sead::SafeString("none");
    new ((void*)data_0074F1EC) sead::SafeString("keysmall");
    new ((void*)data_0074F1F4) sead::SafeString("keyboss");
    new ((void*)data_0074F1FC) sead::SafeString("compass");
    new ((void*)data_0074F204) sead::SafeString("heartcontioner");
    new ((void*)data_0074F20C) sead::SafeString("rupee_red");
    new ((void*)data_0074F214) sead::SafeString("rupee_green");
    new ((void*)data_0074F21C) sead::SafeString("rupee_blue");
    new ((void*)data_0074F224) sead::SafeString("heartparts");
    new ((void*)data_0074F22C) sead::SafeString("item_icerod");
    new ((void*)data_0074F234) sead::SafeString("item_sandrod");
    new ((void*)data_0074F23C) sead::SafeString("item_tornaderod");
    new ((void*)data_0074F244) sead::SafeString("item_bomb");
    new ((void*)data_0074F24C) sead::SafeString("item_firerod");
    new ((void*)data_0074F254) sead::SafeString("item_hookshot");
    new ((void*)data_0074F25C) sead::SafeString("item_boomerang");
    new ((void*)data_0074F264) sead::SafeString("item_hammer");
    new ((void*)data_0074F26C) sead::SafeString("item_bow");
    new ((void*)data_0074F274) sead::SafeString("item_shield");
    new ((void*)data_0074F27C) sead::SafeString("item_bottle");
    new ((void*)data_0074F284) sead::SafeString("item_potshop_red");
    new ((void*)data_0074F28C) sead::SafeString("item_potshop_blue");
    new ((void*)data_0074F294) sead::SafeString("item_stonebeauty");
    new ((void*)data_0074F29C) sead::SafeString("item_pendant_power");
    new ((void*)data_0074F2A4) sead::SafeString("item_pendant_wisdom");
    new ((void*)data_0074F2AC) sead::SafeString("item_pendant_courage");
    new ((void*)data_0074F2B4) sead::SafeString("kandelaar");
    new ((void*)data_0074F2BC) sead::SafeString("item_sword_lv1");
    new ((void*)data_0074F2C4) sead::SafeString("item_sword_lv2");
    new ((void*)data_0074F2CC) sead::SafeString("item_sword_lv3");
    new ((void*)data_0074F2D4) sead::SafeString("item_sword_lv4");
    new ((void*)data_0074F2DC) sead::SafeString("item_mizukaki");
    new ((void*)data_0074F2E4) sead::SafeString("item_rental_icerod");
    new ((void*)data_0074F2EC) sead::SafeString("item_rental_sandrod");
    new ((void*)data_0074F2F4) sead::SafeString("item_rental_tornaderod");
    new ((void*)data_0074F2FC) sead::SafeString("item_rental_bomb");
    new ((void*)data_0074F304) sead::SafeString("item_rental_firerod");
    new ((void*)data_0074F30C) sead::SafeString("item_rental_hookshot");
    new ((void*)data_0074F314) sead::SafeString("item_rental_boomerang");
    new ((void*)data_0074F31C) sead::SafeString("item_rental_hammer");
    new ((void*)data_0074F324) sead::SafeString("item_rental_bow");
    new ((void*)data_0074F32C) sead::SafeString("item_shield");
    new ((void*)data_0074F334) sead::SafeString("ring_rental");
    new ((void*)data_0074F33C) sead::SafeString("ring_hekiga");
    new ((void*)data_0074F344) sead::SafeString("item_bell");
    new ((void*)data_0074F34C) sead::SafeString("rupee_gold");
    new ((void*)data_0074F354) sead::SafeString("rupee_silver");
    new ((void*)data_0074F35C) sead::SafeString("power_glove");
    new ((void*)data_0074F364) sead::SafeString("item_insectNet");
    new ((void*)data_0074F36C) sead::SafeString("powerful_glove");
    new ((void*)data_0074F374) sead::SafeString("kinsta");
    new ((void*)data_0074F37C) sead::SafeString("badge_bee");
    new ((void*)data_0074F384) sead::SafeString("golden_bee");
    new ((void*)data_0074F38C) sead::SafeString("hint_glasses");
    new ((void*)data_0074F394) sead::SafeString("escape_fruit");
    new ((void*)data_0074F39C) sead::SafeString("stop_fruit");
    new ((void*)data_0074F3A4) sead::SafeString("bee");
    new ((void*)data_0074F3AC) sead::SafeString("fairy");
    new ((void*)data_0074F3B4) sead::SafeString("liver_blue");
    new ((void*)data_0074F3BC) sead::SafeString("liver_purple");
    new ((void*)data_0074F3C4) sead::SafeString("liver_yellow");
    new ((void*)data_0074F3CC) sead::SafeString("package_sword");
    new ((void*)data_0074F3D4) sead::SafeString("zelda_amulet");
    new ((void*)data_0074F3DC) sead::SafeString("clothes_blue");
    new ((void*)data_0074F3E4) sead::SafeString("clothes_red");
    new ((void*)data_0074F3EC) sead::SafeString("hyrule_shield");
    new ((void*)data_0074F3F4) sead::SafeString("ore_yellow");
    new ((void*)data_0074F3FC) sead::SafeString("ore_green");
    new ((void*)data_0074F404) sead::SafeString("ore_blue");
    new ((void*)data_0074F40C) sead::SafeString("ganbari_power_up");
    new ((void*)data_0074F414) sead::SafeString("pouch");
    new ((void*)data_0074F41C) sead::SafeString("dash_boots");
    new ((void*)data_0074F424) sead::SafeString("ore_red");
    new ((void*)data_0074F42C) sead::SafeString("message_bottle");
    new ((void*)data_0074F434) sead::SafeString("milk_matured");
    new ((void*)data_0074F43C) sead::SafeString("item_potshop_purple");
    new ((void*)data_0074F444) sead::SafeString("item_potshop_yellow");
    new ((void*)data_0074F44C) sead::SafeString("item_icerod_lv2");
    new ((void*)data_0074F454) sead::SafeString("item_sandrod_lv2");
    new ((void*)data_0074F45C) sead::SafeString("item_tornaderod_lv2");
    new ((void*)data_0074F464) sead::SafeString("item_bomb_lv2");
    new ((void*)data_0074F46C) sead::SafeString("item_firerod_lv2");
    new ((void*)data_0074F474) sead::SafeString("item_hookshot_lv2");
    new ((void*)data_0074F47C) sead::SafeString("item_boomerang_lv2");
    new ((void*)data_0074F484) sead::SafeString("item_hammer_lv2");
    new ((void*)data_0074F48C) sead::SafeString("item_bow_lv2");
    new ((void*)data_0074F494) sead::SafeString("special_move");
    new ((void*)data_0074F49C) sead::SafeString("milk");
    new ((void*)data_0074F4A4) sead::SafeString("kandelaar_lv2");
    new ((void*)data_0074F4AC) sead::SafeString("item_insectNet_lv2");
    new ((void*)data_0074F4B4) sead::SafeString("ganbaritubo");
    new ((void*)data_0074F4BC) sead::SafeString("rupee_purple");
    new ((void*)data_0074F4C4) sead::SafeString("item_bow_light");
    new ((void*)data_0074F4CC) sead::SafeString("triforce_courage");
    new ((void*)data_0074F4D4) sead::SafeString("heart");
    new ((void*)data_0074F4DC) sead::SafeString("item_rental_sandrod_first");
    new ((void*)data_0074F4E4) sead::SafeString("golden_bee");
    __aeabi_atexit();
}

void initTimeouts_005B2E40()
{
    sTimeouts_0070B7E0.mInfiniteLow = -1;
    sTimeouts_0070B7E0.mInfiniteHigh = -1;
    sTimeouts_0070B7E0.mZeroLow = 0;
    sTimeouts_0070B7E0.mZeroHigh = 0;
}

void initTimeouts_005B2E6C()
{
    sTimeouts_0070B9C0.mInfiniteLow = -1;
    sTimeouts_0070B9C0.mInfiniteHigh = -1;
    sTimeouts_0070B9C0.mZeroLow = 0;
    sTimeouts_0070B9C0.mZeroHigh = 0;
}

void initGfxMemoryMgrStatics()
{
    sGfxMemoryMgrTimeouts.mInfiniteLow = -1;
    sGfxMemoryMgrTimeouts.mInfiniteHigh = -1;
    sGfxMemoryMgrTimeouts.mZeroLow = 0;
    sGfxMemoryMgrTimeouts.mZeroHigh = 0;
}

void initFieldAreaInfoStatics()
{
    sFieldAreaInfoTimeouts.mInfiniteLow = -1;
    sFieldAreaInfoTimeouts.mInfiniteHigh = -1;
    sFieldAreaInfoTimeouts.mZeroLow = 0;
    sFieldAreaInfoTimeouts.mZeroHigh = 0;
    new ((void*)data_0070C4CC) sead::SafeString("00");
    new ((void*)data_0070C4D8) sead::SafeString("00\201\106\220\130\203\164\203\102\201\133\203\213\203\150\201\151\221\345\201\152" /* 00：森フィールド（大） */);
    new ((void*)data_0070C4E4) sead::SafeString("02");
    new ((void*)data_0070C4F0) sead::SafeString("02\201\106\203\114\203\122\203\212\202\263\202\361\202\314\211\306" /* 02：キコリさんの家 */);
    new ((void*)data_0070C4FC) sead::SafeString("03");
    new ((void*)data_0070C508) sead::SafeString("03\201\106\203\167\203\211\202\314\223\203\203\164\203\102\201\133\203\213\203\150\201\151\221\345\201\152" /* 03：ヘラの塔フィールド（大） */);
    new ((void*)data_0070C514) sead::SafeString("05");
    new ((void*)data_0070C520) sead::SafeString("05\201\106\202\326\203\165\203\211\216\122\203\164\203\102\201\133\203\213\203\150\201\151\221\345\201\152" /* 05：へブラ山フィールド（大） */);
    new ((void*)data_0070C52C) sead::SafeString("07");
    new ((void*)data_0070C538) sead::SafeString("07\201\106\203\112\203\201\203\103\203\217\223\374\214\373" /* 07：カメイワ入口 */);
    new ((void*)data_0070C544) sead::SafeString("0A");
    new ((void*)data_0070C550) sead::SafeString("0A\201\106\216\122\202\326\202\314\223\374\202\350\214\373" /* 0A：山への入り口 */);
    new ((void*)data_0070C55C) sead::SafeString("0F");
    new ((void*)data_0070C568) sead::SafeString("0F\201\106\212\350\202\242\202\314\221\352\221\117" /* 0F：願いの滝前 */);
    new ((void*)data_0070C574) sead::SafeString("10");
    new ((void*)data_0070C580) sead::SafeString("10\201\106\220\130\202\326\202\314\223\271" /* 10：森への道 */);
    new ((void*)data_0070C58C) sead::SafeString("11");
    new ((void*)data_0070C598) sead::SafeString("11\201\106\220\130\202\314\220\350\202\242\211\256\221\117" /* 11：森の占い屋前 */);
    new ((void*)data_0070C5A4) sead::SafeString("12");
    new ((void*)data_0070C5B0) sead::SafeString("12\201\106\220\130\202\314\222\162" /* 12：森の池 */);
    new ((void*)data_0070C5BC) sead::SafeString("13");
    new ((void*)data_0070C5C8) sead::SafeString("13\201\106\213\263\211\357\221\117" /* 13：教会前 */);
    new ((void*)data_0070C5D4) sead::SafeString("14");
    new ((void*)data_0070C5E0) sead::SafeString("14\201\106\225\346\217\352" /* 14：墓場 */);
    new ((void*)data_0070C5EC) sead::SafeString("15");
    new ((void*)data_0070C5F8) sead::SafeString("15\201\106\220\354\202\314\213\310\202\252\202\350\212\160" /* 15：川の曲がり角 */);
    new ((void*)data_0070C604) sead::SafeString("16");
    new ((void*)data_0070C610) sead::SafeString("16\201\106\226\202\226\100\202\250\202\316\202\316\202\314\211\306\221\117" /* 16：魔法おばばの家前 */);
    new ((void*)data_0070C61C) sead::SafeString("17");
    new ((void*)data_0070C628) sead::SafeString("17\201\106\220\354\202\314\217\343\227\254\216\350\221\117" /* 17：川の上流手前 */);
    new ((void*)data_0070C634) sead::SafeString("18");
    new ((void*)data_0070C640) sead::SafeString("18\201\106\212\130\203\164\203\102\201\133\203\213\203\150\201\151\221\345\201\152" /* 18：街フィールド（大） */);
    new ((void*)data_0070C64C) sead::SafeString("1A");
    new ((void*)data_0070C658) sead::SafeString("1A\201\106\227\321\212\324" /* 1A：林間 */);
    new ((void*)data_0070C664) sead::SafeString("1B");
    new ((void*)data_0070C670) sead::SafeString("1B\201\106\217\351\203\164\203\102\201\133\203\213\203\150\201\151\221\345\201\152" /* 1B：城フィールド（大） */);
    new ((void*)data_0070C67C) sead::SafeString("1D");
    new ((void*)data_0070C688) sead::SafeString("1D\201\106\217\343\227\254\202\314\211\241\213\264" /* 1D：上流の横橋 */);
    new ((void*)data_0070C694) sead::SafeString("1E");
    new ((void*)data_0070C6A0) sead::SafeString("1E\201\106\223\214\202\314\220\137\223\141\221\117\201\151\221\345\201\152" /* 1E：東の神殿前（大） */);
    new ((void*)data_0070C6AC) sead::SafeString("22");
    new ((void*)data_0070C6B8) sead::SafeString("22\201\106\222\142\226\350\211\256\202\263\202\361\202\314\211\306\221\117" /* 22：鍛冶屋さんの家前 */);
    new ((void*)data_0070C6C4) sead::SafeString("25");
    new ((void*)data_0070C6D0) sead::SafeString("25\201\106\212\342\214\121" /* 25：岩群 */);
    new ((void*)data_0070C6DC) sead::SafeString("28");
    new ((void*)data_0070C6E8) sead::SafeString("28\201\106\203\121\201\133\203\200" /* 28：ゲーム */);
    new ((void*)data_0070C6F4) sead::SafeString("29");
    new ((void*)data_0070C700) sead::SafeString("29\201\106\220\175\217\221\212\331" /* 29：図書館 */);
    new ((void*)data_0070C70C) sead::SafeString("2A");
    new ((void*)data_0070C718) sead::SafeString("2A\201\106\223\256\225\250\202\314\220\130" /* 2A：動物の森 */);
    new ((void*)data_0070C724) sead::SafeString("2B");
    new ((void*)data_0070C730) sead::SafeString("2B\201\106\203\212\203\223\203\116\202\314\211\306\202\314\220\274" /* 2B：リンクの家の西 */);
    new ((void*)data_0070C73C) sead::SafeString("2C");
    new ((void*)data_0070C748) sead::SafeString("2C\201\106\203\212\203\223\203\116\202\314\211\306\221\117" /* 2C：リンクの家前 */);
    new ((void*)data_0070C754) sead::SafeString("2D");
    new ((void*)data_0070C760) sead::SafeString("2D\201\106\203\212\203\223\203\116\202\314\211\306\202\314\223\214\213\264" /* 2D：リンクの家の東橋 */);
    new ((void*)data_0070C76C) sead::SafeString("2E");
    new ((void*)data_0070C778) sead::SafeString("2E\201\106\203\156\203\103\203\212\203\101\214\316\217\343\227\254" /* 2E：ハイリア湖上流 */);
    new ((void*)data_0070C784) sead::SafeString("2F");
    new ((void*)data_0070C790) sead::SafeString("2F\201\106\223\214\202\314\220\137\223\141\202\314\223\354\223\214" /* 2F：東の神殿の南東 */);
    new ((void*)data_0070C79C) sead::SafeString("30");
    new ((void*)data_0070C7A8) sead::SafeString("30\201\106\215\273\224\231\203\164\203\102\201\133\203\213\203\150\201\151\221\345\201\152" /* 30：砂漠フィールド（大） */);
    new ((void*)data_0070C7B4) sead::SafeString("32");
    new ((void*)data_0070C7C0) sead::SafeString("32\201\106\223\256\225\250\202\314\220\130\202\314\223\354" /* 32：動物の森の南 */);
    new ((void*)data_0070C7CC) sead::SafeString("33");
    new ((void*)data_0070C7D8) sead::SafeString("33\201\106\216\274\222\156\221\321\201\151\221\345\201\152" /* 33：湿地帯（大） */);
    new ((void*)data_0070C7E4) sead::SafeString("SD");
    new ((void*)data_0070C7F0) sead::SafeString("SD\201\106\214\225\202\314\220\130" /* SD：剣の森 */);
    new ((void*)data_0070C7FC) sead::SafeString("35");
    new ((void*)data_0070C808) sead::SafeString("35\201\106\214\316\203\164\203\102\201\133\203\213\203\150\201\151\221\345\201\152" /* 35：湖フィールド（大） */);
    new ((void*)data_0070C814) sead::SafeString("37");
    new ((void*)data_0070C820) sead::SafeString("37\201\106\203\156\203\103\203\212\203\101\214\316\202\314\226\153\223\214" /* 37：ハイリア湖の北東 */);
    new ((void*)data_0070C82C) sead::SafeString("3A");
    new ((void*)data_0070C838) sead::SafeString("3A\201\106\215\273\224\231\202\326\202\314\214\153\222\112" /* 3A：砂漠への渓谷 */);
    new ((void*)data_0070C844) sead::SafeString("ZR");
    new ((void*)data_0070C850) sead::SafeString("ZR\201\106\203\135\201\133\203\211\202\314\227\242" /* ZR：ゾーラの里 */);
    new ((void*)data_0070C85C) sead::SafeString("");
    new ((void*)data_0070C868) sead::SafeString("\215\355\217\234\215\317\202\335" /* 削除済み */);
    new ((void*)data_0070C874) sead::SafeString("3F");
    new ((void*)data_0070C880) sead::SafeString("3F\201\106\203\156\203\103\203\212\203\101\214\316\202\314\223\354\223\214\212\160" /* 3F：ハイリア湖の南東角 */);
    sFieldAreaInfoNum = 0;
    sFieldAreaInfos = NULL;
}

void initTimeouts_005B3694()
{
    sTimeouts_0070C8C0.mInfiniteLow = -1;
    sTimeouts_0070C8C0.mInfiniteHigh = -1;
    sTimeouts_0070C8C0.mZeroLow = 0;
    sTimeouts_0070C8C0.mZeroHigh = 0;
}

void initMapPartsMoveStatics()
{
    sMapPartsMoveTimeouts.mInfiniteLow = -1;
    sMapPartsMoveTimeouts.mInfiniteHigh = -1;
    sMapPartsMoveTimeouts.mZeroLow = 0;
    sMapPartsMoveTimeouts.mZeroHigh = 0;
    sMapPartsMoveActionSlotNames.mPtrNum = 0;
    sMapPartsMoveActionSlotNames.mPtrNumMax = 5;
    sMapPartsMoveActionSlotNames.mPtrs = (void**)data_00767B8C;
    new ((void*)&sMapPartsMoveProfile) ActorProfile((s32)&createMapPartsMove, cActorId_MapPartsMove, "MapPartsMove", (sead::PtrArrayImpl*)&sMapPartsMoveActionSlotNames, "\211\302\223\256\203\175\203\142\203\166\203\160\201\133\203\143" /* 可動マップパーツ */, NULL);
}

void initTimeouts_005B379C()
{
    sTimeouts_0070C938.mInfiniteLow = -1;
    sTimeouts_0070C938.mInfiniteHigh = -1;
    sTimeouts_0070C938.mZeroLow = 0;
    sTimeouts_0070C938.mZeroHigh = 0;
}

void initMassIceBlockStatics()
{
    sMassIceBlockTimeouts.mInfiniteLow = -1;
    sMassIceBlockTimeouts.mInfiniteHigh = -1;
    sMassIceBlockTimeouts.mZeroLow = 0;
    sMassIceBlockTimeouts.mZeroHigh = 0;
    sMassIceBlockActionSlotNames.mPtrNum = 0;
    sMassIceBlockActionSlotNames.mPtrNumMax = 5;
    sMassIceBlockActionSlotNames.mPtrs = (void**)data_0076AE84;
    new ((void*)&sMassIceBlockProfile) ActorProfile((s32)&createMassIceBlock, cActorId_MassIceBlock, "MassIceBlock", (sead::PtrArrayImpl*)&sMassIceBlockActionSlotNames, "\225\130\203\165\203\215\203\142\203\116(\217\254)" /* 氷ブロック(小) */, NULL);
}

void initMassPillarUpStatics()
{
    sMassPillarUpTimeouts.mInfiniteLow = -1;
    sMassPillarUpTimeouts.mInfiniteHigh = -1;
    sMassPillarUpTimeouts.mZeroLow = 0;
    sMassPillarUpTimeouts.mZeroHigh = 0;
    sMassPillarUpActionSlotNames.mPtrNumMax = 5;
    sMassPillarUpActionSlotNames.mPtrs = (void**)data_0076B0EC;
    sMassPillarUpActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassPillarUpProfile) ActorProfile((s32)&createMassPillarUp, cActorId_MassPillarUp, "MassPillarUp", (sead::PtrArrayImpl*)&sMassPillarUpActionSlotNames, "\213\337\225\164\202\255\202\306\217\157\202\351\222\214(Mass)" /* 近付くと出る柱(Mass) */, NULL);
    sMassPillarUpLActionSlotNames.mPtrNumMax = 5;
    sMassPillarUpLActionSlotNames.mPtrs = (void**)data_0076B354;
    sMassPillarUpLActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassPillarUpLProfile) ActorProfile((s32)&createMassPillarUp, cActorId_MassPillarUpL, "MassPillarUpL", (sead::PtrArrayImpl*)&sMassPillarUpLActionSlotNames, "\213\337\225\164\202\255\202\306\217\157\202\351\222\214\201\1512x2\201\152(Mass)" /* 近付くと出る柱（2x2）(Mass) */, NULL);
}

void initMassYukaByunStatics()
{
    sMassYukaByunTimeouts.mInfiniteLow = -1;
    sMassYukaByunTimeouts.mInfiniteHigh = -1;
    sMassYukaByunTimeouts.mZeroLow = 0;
    sMassYukaByunTimeouts.mZeroHigh = 0;
    sMassYukaByunTurnSpeed = degToAngle(15.0f);
    sMassYukaByunHeraActionSlotNames.mPtrNumMax = 5;
    sMassYukaByunHeraActionSlotNames.mPtrs = (void**)data_0076E1AC;
    sMassYukaByunHeraActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassYukaByunHeraProfile) ActorProfile((s32)&createMassYukaByunHera, cActorId_MassYukaByunHera, "MassYukaByunHera", (sead::PtrArrayImpl*)&sMassYukaByunHeraActionSlotNames, "\217\260\203\162\203\205\203\223(\203\167\203\211\202\314\223\203)" /* 床ビュン(ヘラの塔) */, NULL);
    sMassYukaByunGanonActionSlotNames.mPtrNumMax = 5;
    sMassYukaByunGanonActionSlotNames.mPtrs = (void**)data_0076E414;
    sMassYukaByunGanonActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassYukaByunGanonProfile) ActorProfile((s32)&createMassYukaByunGanon, cActorId_MassYukaByunGanon, "MassYukaByunGanon", (sead::PtrArrayImpl*)&sMassYukaByunGanonActionSlotNames, "\217\260\203\162\203\205\203\223(\203\215\203\105\203\211\203\213\217\351)" /* 床ビュン(ロウラル城) */, NULL);
    sMassYukaByunSandActionSlotNames.mPtrNumMax = 5;
    sMassYukaByunSandActionSlotNames.mPtrs = (void**)data_0076E67C;
    sMassYukaByunSandActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassYukaByunSandProfile) ActorProfile((s32)&createMassYukaByunSand, cActorId_MassYukaByunSand, "MassYukaByunSand", (sead::PtrArrayImpl*)&sMassYukaByunSandActionSlotNames, "\217\260\203\162\203\205\203\223(\215\273\224\231\202\314\220\137\223\141)" /* 床ビュン(砂漠の神殿) */, NULL);
}

void initMassYukaPeraStatics()
{
    sMassYukaPeraTimeouts.mInfiniteLow = -1;
    sMassYukaPeraTimeouts.mInfiniteHigh = -1;
    sMassYukaPeraTimeouts.mZeroLow = 0;
    sMassYukaPeraTimeouts.mZeroHigh = 0;
    sMassYukaPeraWindActionSlotNames.mPtrNumMax = 5;
    sMassYukaPeraWindActionSlotNames.mPtrs = (void**)data_0076E8E4;
    sMassYukaPeraWindActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassYukaPeraWindProfile) ActorProfile((s32)&createMassYukaPeraWind, cActorId_MassYukaPeraWind, "MassYukaPeraWind", (sead::PtrArrayImpl*)&sMassYukaPeraWindActionSlotNames, "\217\260\203\171\203\211\201\151\225\227\202\314\212\331\201\152" /* 床ペラ（風の館） */, NULL);
    sMassYukaPeraDarkActionSlotNames.mPtrNumMax = 5;
    sMassYukaPeraDarkActionSlotNames.mPtrs = (void**)data_0076EB4C;
    sMassYukaPeraDarkActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassYukaPeraDarkProfile) ActorProfile((s32)&createMassYukaPeraDark, cActorId_MassYukaPeraDark, "MassYukaPeraDark", (sead::PtrArrayImpl*)&sMassYukaPeraDarkActionSlotNames, "\217\260\203\171\203\211\201\151\210\305\202\314\220\137\223\141\201\152" /* 床ペラ（闇の神殿） */, NULL);
}

void initMojArrowWallStatics()
{
    sMojArrowWallTimeouts.mInfiniteLow = -1;
    sMojArrowWallTimeouts.mInfiniteHigh = -1;
    sMojArrowWallTimeouts.mZeroLow = 0;
    sMojArrowWallTimeouts.mZeroHigh = 0;
    sMojArrowWallActionSlotNames.mPtrNum = 0;
    sMojArrowWallActionSlotNames.mPtrNumMax = 5;
    sMojArrowWallActionSlotNames.mPtrs = (void**)data_0074FAEC;
    new ((void*)&sMojArrowWallProfile) ActorProfile((s32)&createMojArrowWall, cActorId_MojArrowWall, "MojArrowWall", (sead::PtrArrayImpl*)&sMojArrowWallActionSlotNames, "\225\307\202\251\202\347\226\356" /* 壁から矢 */, NULL);
}

void initMojBoardFallStatics()
{
    sMojBoardFallTimeouts.mInfiniteLow = -1;
    sMojBoardFallTimeouts.mInfiniteHigh = -1;
    sMojBoardFallTimeouts.mZeroLow = 0;
    sMojBoardFallTimeouts.mZeroHigh = 0;
    new ((void*)sMojBoardFallAnimNames) sead::SafeString("BoardFall");
    sMojBoardFallAcceleration = degToAngle(0.035f);
    sMojBoardFallMaxSpeed = degToAngle(3.0f);
    sMojBoardFallActionSlotNames.mPtrNum = 0;
    sMojBoardFallActionSlotNames.mPtrNumMax = 5;
    sMojBoardFallActionSlotNames.mPtrs = (void**)data_00750994;
    new ((void*)&sMojBoardFallProfile) ActorProfile((s32)&createMojBoardFall, cActorId_MojBoardFall, "MojBoardFall", (sead::PtrArrayImpl*)&sMojBoardFallActionSlotNames, "\227\247\202\304\224\302" /* 立て板 */, NULL);
}

void initMojBoardHookStatics()
{
    sMojBoardHookTimeouts.mInfiniteLow = -1;
    sMojBoardHookTimeouts.mInfiniteHigh = -1;
    sMojBoardHookTimeouts.mZeroLow = 0;
    sMojBoardHookTimeouts.mZeroHigh = 0;
    sMojBoardHookActionSlotNames.mPtrNum = 0;
    sMojBoardHookActionSlotNames.mPtrNumMax = 5;
    sMojBoardHookActionSlotNames.mPtrs = (void**)data_00750BFC;
    new ((void*)&sMojBoardHookProfile) ActorProfile((s32)&createMojBoardHook, cActorId_MojBoardHook, "MojBoardHook", (sead::PtrArrayImpl*)&sMojBoardHookActionSlotNames, "\203\164\203\142\203\116\203\173\201\133\203\150" /* フックボード */, NULL);
}

void initMojCubeBreakStatics()
{
    sMojCubeBreakTimeouts.mInfiniteLow = -1;
    sMojCubeBreakTimeouts.mInfiniteHigh = -1;
    sMojCubeBreakTimeouts.mZeroLow = 0;
    sMojCubeBreakTimeouts.mZeroHigh = 0;
    sMojCubeBreakActionSlotNames.mPtrNum = 0;
    sMojCubeBreakActionSlotNames.mPtrNumMax = 5;
    sMojCubeBreakActionSlotNames.mPtrs = (void**)data_00752E4C;
    new ((void*)&sMojCubeBreakProfile) ActorProfile((s32)&createMojCubeBreak, cActorId_MojCubeBreak, "MojCubeBreak", (sead::PtrArrayImpl*)&sMojCubeBreakActionSlotNames, "\224\152\211\363\203\165\203\215\203\142\203\116" /* 破壊ブロック */, NULL);
}

void initMojDoorChurchStatics()
{
    sMojDoorChurchTimeouts.mInfiniteLow = -1;
    sMojDoorChurchTimeouts.mInfiniteHigh = -1;
    sMojDoorChurchTimeouts.mZeroLow = 0;
    sMojDoorChurchTimeouts.mZeroHigh = 0;
    new ((void*)sMojDoorChurchArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_007546D8) sead::SafeString("N_ArrowB_00");
    new ((void*)data_007546E0) sead::SafeString("N_ArrowL_00");
    new ((void*)data_007546E8) sead::SafeString("N_ArrowR_00");
    new ((void*)sMojDoorChurchAnimNames) sead::SafeString("open");
    new ((void*)data_007546F8) sead::SafeString("close");
    sMojDoorChurchActionSlotNames.mPtrNumMax = 5;
    sMojDoorChurchActionSlotNames.mPtrs = (void**)data_00753FA4;
    sMojDoorChurchActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojDoorChurchProfile) ActorProfile((s32)&createMojDoorChurch, cActorId_MojDoorChurch, "MojDoorChurch", (sead::PtrArrayImpl*)&sMojDoorChurchActionSlotNames, "\213\263\211\357\202\314\224\340" /* 教会の扉 */, NULL);
    sMojDoorHyruleActionSlotNames.mPtrNumMax = 5;
    sMojDoorHyruleActionSlotNames.mPtrs = (void**)data_0075420C;
    sMojDoorHyruleActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojDoorHyruleProfile) ActorProfile((s32)&createMojDoorHyrule, cActorId_MojDoorHyrule, "MojDoorHyrule", (sead::PtrArrayImpl*)&sMojDoorHyruleActionSlotNames, "\203\156\203\103\203\211\203\213\217\351\224\340\201\151\221\345\201\152" /* ハイラル城扉（大） */, NULL);
    sMojDoorGanonActionSlotNames.mPtrNumMax = 5;
    sMojDoorGanonActionSlotNames.mPtrs = (void**)data_00754474;
    sMojDoorGanonActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojDoorGanonProfile) ActorProfile((s32)&createMojDoorGanon, cActorId_MojDoorGanon, "MojDoorGanon", (sead::PtrArrayImpl*)&sMojDoorGanonActionSlotNames, "\203\215\203\105\203\211\203\213\217\351\220\263\226\312\224\340" /* ロウラル城正面扉 */, NULL);
}

void initMojDoorHouseStatics()
{
    sMojDoorHouseTimeouts.mInfiniteLow = -1;
    sMojDoorHouseTimeouts.mInfiniteHigh = -1;
    sMojDoorHouseTimeouts.mZeroLow = 0;
    sMojDoorHouseTimeouts.mZeroHigh = 0;
    new ((void*)sMojDoorHouseArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00755330) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00755338) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00755340) sead::SafeString("N_ArrowR_00");
    new ((void*)sMojDoorHouseAnimNames) sead::SafeString("open");
    new ((void*)data_00755350) sead::SafeString("close");
    sMojDoorHouseActionSlotNames.mPtrNumMax = 5;
    sMojDoorHouseActionSlotNames.mPtrs = (void**)data_00754994;
    sMojDoorHouseActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojDoorHouseProfile) ActorProfile((s32)&createMojDoorHouse, cActorId_MojDoorHouse, "MojDoorHouse", (sead::PtrArrayImpl*)&sMojDoorHouseActionSlotNames, "\211\306\202\314\224\340" /* 家の扉 */, NULL);
    sMojDoorHyruleSmallActionSlotNames.mPtrNumMax = 5;
    sMojDoorHyruleSmallActionSlotNames.mPtrs = (void**)data_00754BFC;
    sMojDoorHyruleSmallActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojDoorHyruleSmallProfile) ActorProfile((s32)&createMojDoorHyruleSmall, cActorId_MojDoorHyruleSmall, "MojDoorHyruleSmall", (sead::PtrArrayImpl*)&sMojDoorHyruleSmallActionSlotNames, "\203\156\203\103\203\211\203\213\217\351\202\314\224\340\201\151\217\254\201\152" /* ハイラル城の扉（小） */, NULL);
    sMojDoorOreActionSlotNames.mPtrNumMax = 5;
    sMojDoorOreActionSlotNames.mPtrs = (void**)data_00754E64;
    sMojDoorOreActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojDoorOreProfile) ActorProfile((s32)&createMojDoorOre, cActorId_MojDoorOre, "MojDoorOre", (sead::PtrArrayImpl*)&sMojDoorOreActionSlotNames, "\215\172\220\316\211\256\202\314\224\340" /* 鉱石屋の扉 */, NULL);
    sMojDoorChurchSActionSlotNames.mPtrNumMax = 5;
    sMojDoorChurchSActionSlotNames.mPtrs = (void**)data_007550CC;
    sMojDoorChurchSActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojDoorChurchSProfile) ActorProfile((s32)&createMojDoorChurchS, cActorId_MojDoorChurchS, "MojDoorChurchS", (sead::PtrArrayImpl*)&sMojDoorChurchSActionSlotNames, "\213\263\211\357\202\314\224\340\201\151\217\254\201\152" /* 教会の扉（小） */, NULL);
}

void initMojIcePillarStatics()
{
    sMojIcePillarTimeouts.mInfiniteLow = -1;
    sMojIcePillarTimeouts.mInfiniteHigh = -1;
    sMojIcePillarTimeouts.mZeroLow = 0;
    sMojIcePillarTimeouts.mZeroHigh = 0;
    sMojIcePillarModelTilt = degToAngle(-10.0f);
    data_0070C064 = degToAngle(90.0f);
    data_00758D58 = 0.0f;
    data_00758D5C = 0.0f;
    data_00758D60 = 0.0f;
    data_00758D64 = 1.0f;
    data_00758D68 = 1.0f;
    data_00758D6C = 1.0f;
    data_0070C068 = degToAngle(180.0f);
    data_0070C06C = degToAngle(2.0f);
    data_00758D78 = 0.0f;
    data_00758D70 = 0.08f;
    data_00758D74 = -0.1f;
    data_00758D7C = 1.7f;
    data_00758D80 = 4.4f;
    data_00758D84 = 0.1f;
    sMojIcePillarActionSlotNames.mPtrNum = 0;
    sMojIcePillarActionSlotNames.mPtrNumMax = 5;
    sMojIcePillarActionSlotNames.mPtrs = (void**)data_00758AFC;
    new ((void*)&sMojIcePillarProfile) ActorProfile((s32)&createMojIcePillar, cActorId_MojIcePillar, "MojIcePillar", (sead::PtrArrayImpl*)&sMojIcePillarActionSlotNames, "\225\130\222\214" /* 氷柱 */, NULL);
}

void initMojJumpStandStatics()
{
    sMojJumpStandTimeouts.mInfiniteLow = -1;
    sMojJumpStandTimeouts.mInfiniteHigh = -1;
    sMojJumpStandTimeouts.mZeroLow = 0;
    sMojJumpStandTimeouts.mZeroHigh = 0;
    sMojJumpStandLActionSlotNames.mPtrNumMax = 5;
    data_00759010 = (S_00759010*)data_00759014;
    sMojJumpStandLActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojJumpStandLProfile) ActorProfile((s32)&createMojJumpStandL, cActorId_MojJumpStandL, "MojJumpStandL", (sead::PtrArrayImpl*)&sMojJumpStandLActionSlotNames, "\203\127\203\203\203\223\203\166\221\344(\221\345)" /* ジャンプ台(大) */, NULL);
    sMojJumpStandSActionSlotNames.mPtrNumMax = 5;
    sMojJumpStandSActionSlotNames.mPtrs = (void**)data_0075927C;
    sMojJumpStandSActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojJumpStandSProfile) ActorProfile((s32)&createMojJumpStandS, cActorId_MojJumpStandS, "MojJumpStandS", (sead::PtrArrayImpl*)&sMojJumpStandSActionSlotNames, "\203\127\203\203\203\223\203\166\221\344(\217\254)" /* ジャンプ台(小) */, NULL);
    sMojLiftJumpStandLActionSlotNames.mPtrNumMax = 5;
    sMojLiftJumpStandLActionSlotNames.mPtrs = (void**)data_007594E4;
    sMojLiftJumpStandLActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojLiftJumpStandLProfile) ActorProfile((s32)&createMojLiftJumpStandL, cActorId_MojLiftJumpStandL, "MojLiftJumpStandL", (sead::PtrArrayImpl*)&sMojLiftJumpStandLActionSlotNames, "\210\332\223\256\203\127\203\203\203\223\203\166\221\344" /* 移動ジャンプ台 */, NULL);
    sMojLiftJumpStandCaveActionSlotNames.mPtrs = (void**)data_0075974C;
    sMojLiftJumpStandCaveActionSlotNames.mPtrNumMax = 5;
    sMojLiftJumpStandCaveActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojLiftJumpStandCaveProfile) ActorProfile((s32)&createMojLiftJumpStandCave, cActorId_MojLiftJumpStandCave, "MojLiftJumpStandCave", (sead::PtrArrayImpl*)&sMojLiftJumpStandCaveActionSlotNames, "\223\264\214\101\227\160\210\332\223\256\203\127\203\203\203\223\203\166\221\344" /* 洞窟用移動ジャンプ台 */, NULL);
    const char* jumpString = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("JUMP"))->cstr();
    s32 nameNum = sMojJumpStandLActionSlotNames.mPtrNum;
    const char* jumpName = jumpString;
    if (nameNum < sMojJumpStandLActionSlotNames.mPtrNumMax) {
        S_00759010* names = data_00759010;
        sMojJumpStandLActionSlotNames.mPtrNum = nameNum + 1;
        names[nameNum].unk0 = jumpName;
    }
    const char* breakString = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("BREAK"))->cstr();
    s32 nameNum2 = sMojJumpStandLActionSlotNames.mPtrNum;
    const char* breakName = breakString;
    if (nameNum2 < sMojJumpStandLActionSlotNames.mPtrNumMax) {
        S_00759010* names2 = data_00759010;
        sMojJumpStandLActionSlotNames.mPtrNum = nameNum2 + 1;
        names2[nameNum2].unk0 = breakName;
    }
    new ((void*)sMojJumpStandAnimNames) sead::SafeString("out");
    new ((void*)data_007599B0) sead::SafeString("in");
    new ((void*)data_007599B8) sead::SafeString("wait");
    new ((void*)sMojJumpStandMaterialAnimNames) sead::SafeString("face");
    new ((void*)data_007599C8) sead::SafeString("in");
}

void initMojLightHoleStatics()
{
    sMojLightHoleTimeouts.mInfiniteLow = -1;
    sMojLightHoleTimeouts.mInfiniteHigh = -1;
    sMojLightHoleTimeouts.mZeroLow = 0;
    sMojLightHoleTimeouts.mZeroHigh = 0;
    sMojLightHoleActionSlotNames.mPtrNum = 0;
    sMojLightHoleActionSlotNames.mPtrNumMax = 5;
    sMojLightHoleActionSlotNames.mPtrs = (void**)data_00759F04;
    new ((void*)&sMojLightHoleProfile) ActorProfile((s32)&createMojLightHole, cActorId_MojLightHole, "MojLightHole", (sead::PtrArrayImpl*)&sMojLightHoleActionSlotNames, "\214\212\202\251\202\347\202\314\214\365" /* 穴からの光 */, NULL);
}

void initMojQuicksandStatics()
{
    sMojQuicksandTimeouts.mInfiniteLow = -1;
    sMojQuicksandTimeouts.mInfiniteHigh = -1;
    sMojQuicksandTimeouts.mZeroLow = 0;
    sMojQuicksandTimeouts.mZeroHigh = 0;
    sMojQuicksandActionSlotNames.mPtrNumMax = 5;
    sMojQuicksandActionSlotNames.mPtrs = (void**)data_0075B76C;
    sMojQuicksandActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojQuicksandProfile) ActorProfile((s32)&createMojQuicksand, cActorId_MojQuicksand, "MojQuicksand", (sead::PtrArrayImpl*)&sMojQuicksandActionSlotNames, "\227\254\215\273" /* 流砂 */, NULL);
    sMojQuicksandFallActionSlotNames.mPtrNumMax = 5;
    sMojQuicksandFallActionSlotNames.mPtrs = (void**)data_0075B9D4;
    sMojQuicksandFallActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojQuicksandFallProfile) ActorProfile((s32)&createMojQuicksand_00608C5C, cActorId_MojQuicksandFall, "MojQuicksandFall", (sead::PtrArrayImpl*)&sMojQuicksandFallActionSlotNames, "\227\254\215\273\221\352" /* 流砂滝 */, NULL);
    sMojQuicksandFlowActionSlotNames.mPtrNumMax = 5;
    sMojQuicksandFlowActionSlotNames.mPtrs = (void**)data_0075BC3C;
    sMojQuicksandFlowActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojQuicksandFlowProfile) ActorProfile((s32)&createMojQuicksand_00608C5C, cActorId_MojQuicksandFlow, "MojQuicksandFlow", (sead::PtrArrayImpl*)&sMojQuicksandFlowActionSlotNames, "\227\254\215\273\220\354" /* 流砂川 */, NULL);
    sMojQuicksandF3SActionSlotNames.mPtrNumMax = 5;
    sMojQuicksandF3SActionSlotNames.mPtrs = (void**)data_0075BEA4;
    sMojQuicksandF3SActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojQuicksandF3SProfile) ActorProfile((s32)&createMojQuicksand, cActorId_MojQuicksandF3S, "MojQuicksandF3S", (sead::PtrArrayImpl*)&sMojQuicksandF3SActionSlotNames, "F3\227\254\215\273\223\354" /* F3流砂南 */, NULL);
    sMojQuicksandF3WActionSlotNames.mPtrNumMax = 5;
    sMojQuicksandF3WActionSlotNames.mPtrs = (void**)data_0075C10C;
    sMojQuicksandF3WActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojQuicksandF3WProfile) ActorProfile((s32)&createMojQuicksand_00608C5C, cActorId_MojQuicksandF3W, "MojQuicksandF3W", (sead::PtrArrayImpl*)&sMojQuicksandF3WActionSlotNames, "F3\227\254\215\273\220\274" /* F3流砂西 */, NULL);
    sMojQuicksandBossActionSlotNames.mPtrNumMax = 5;
    sMojQuicksandBossActionSlotNames.mPtrs = (void**)data_0075C374;
    sMojQuicksandBossActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojQuicksandBossProfile) ActorProfile((s32)&createMojQuicksand, cActorId_MojQuicksandBoss, "MojQuicksandBoss", (sead::PtrArrayImpl*)&sMojQuicksandBossActionSlotNames, "\203\173\203\130\203\164\203\102\201\133\203\213\203\150\227\254\215\273" /* ボスフィールド流砂 */, NULL);
}

void initMojSignboardStatics()
{
    sMojSignboardTimeouts.mInfiniteLow = -1;
    sMojSignboardTimeouts.mInfiniteHigh = -1;
    sMojSignboardTimeouts.mZeroLow = 0;
    sMojSignboardTimeouts.mZeroHigh = 0;
    new ((void*)sMojSignboardArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0075DA1C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0075DA24) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0075DA2C) sead::SafeString("N_ArrowR_00");
    new ((void*)sMojSignboardModelNames) sead::SafeString("Signboard_Lower");
    new ((void*)data_0075DA3C) sead::SafeString("Signboard_Upper");
    new ((void*)&sMojSignboardBackLabel) sead::SafeString("MessageBoad_Back");
    new ((void*)&sMojSignboardDarkLabel) sead::SafeString("MessageBoad_Dark");
    sMojSignboardActionSlotNames.mPtrNumMax = 5;
    sMojSignboardActionSlotNames.mPtrs = (void**)data_0075D550;
    sMojSignboardActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojSignboardProfile) ActorProfile((s32)&createMojSignboard, cActorId_MojSignboard, "MojSignboard", (sead::PtrArrayImpl*)&sMojSignboardActionSlotNames, "\212\305\224\302" /* 看板 */, NULL);
    sMojSignboardRentalActionSlotNames.mPtrNumMax = 5;
    sMojSignboardRentalActionSlotNames.mPtrs = (void**)data_0075D7B8;
    sMojSignboardRentalActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojSignboardRentalProfile) ActorProfile((s32)&createMojSignboard, cActorId_MojSignboardRental, "MojSignboardRental", (sead::PtrArrayImpl*)&sMojSignboardRentalActionSlotNames, "\203\211\203\224\203\102\203\111\212\305\224\302" /* ラヴィオ看板 */, NULL);
}

void initMojSwitchHitStatics()
{
    sMojSwitchHitTimeouts.mInfiniteLow = -1;
    sMojSwitchHitTimeouts.mInfiniteHigh = -1;
    sMojSwitchHitTimeouts.mZeroLow = 0;
    sMojSwitchHitTimeouts.mZeroHigh = 0;
    new ((void*)sMojSwitchHitMaterialAnimNames) sead::SafeString("SwitchHit");
    sMojSwitchHitActionSlotNames.mPtrNum = 0;
    sMojSwitchHitActionSlotNames.mPtrNumMax = 5;
    sMojSwitchHitActionSlotNames.mPtrs = (void**)data_0075E8E0;
    new ((void*)&sMojSwitchHitProfile) ActorProfile((s32)&createMojSwitchHit, cActorId_MojSwitchHit, "MojSwitchHit", (sead::PtrArrayImpl*)&sMojSwitchHitActionSlotNames, "\217\325\214\202\224\275\211\236\203\130\203\103\203\142\203\140" /* 衝撃反応スイッチ */, NULL);
}

void initMojTelephoneStatics()
{
    sMojTelephoneTimeouts.mInfiniteLow = -1;
    sMojTelephoneTimeouts.mInfiniteHigh = -1;
    sMojTelephoneTimeouts.mZeroLow = 0;
    sMojTelephoneTimeouts.mZeroHigh = 0;
    new ((void*)sMojTelephoneArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00760ABC) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00760AC4) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00760ACC) sead::SafeString("N_ArrowR_00");
    new ((void*)sMojTelephoneAnimNames) sead::SafeString("start");
    new ((void*)data_00760ADC) sead::SafeString("save");
    new ((void*)data_00760AE4) sead::SafeString("wait");
    new ((void*)data_00760AEC) sead::SafeString("tornade");
    new ((void*)data_00760AF4) sead::SafeString("appeal");
    new ((void*)sMojTelephoneMaterialAnimNames) sead::SafeString("start");
    new ((void*)data_00760B04) sead::SafeString("save");
    sMojTelephoneActionSlotNames.mPtrNumMax = 5;
    sMojTelephoneActionSlotNames.mPtrs = (void**)data_007605F0;
    sMojTelephoneActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojTelephoneProfile) ActorProfile((s32)&createMojTelephone, cActorId_MojTelephone, "MojTelephone", (sead::PtrArrayImpl*)&sMojTelephoneActionSlotNames, "\223\144\230\142\203\173\203\142\203\116\203\130\201\151\214\365\201\152" /* 電話ボックス（光） */, NULL);
    sMojTelephoneDarkActionSlotNames.mPtrNumMax = 5;
    sMojTelephoneDarkActionSlotNames.mPtrs = (void**)data_00760858;
    sMojTelephoneDarkActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojTelephoneDarkProfile) ActorProfile((s32)&createMojTelephone, cActorId_MojTelephoneDark, "MojTelephoneDark", (sead::PtrArrayImpl*)&sMojTelephoneDarkActionSlotNames, "\223\144\230\142\203\173\203\142\203\116\203\130\201\151\210\305\201\152" /* 電話ボックス（闇） */, NULL);
}

void initMojTrapFloatStatics()
{
    sMojTrapFloatTimeouts.mInfiniteLow = -1;
    sMojTrapFloatTimeouts.mInfiniteHigh = -1;
    sMojTrapFloatTimeouts.mZeroLow = 0;
    sMojTrapFloatTimeouts.mZeroHigh = 0;
    sMojTrapFloatSpin = degToAngle(6.0f);
    sMojTrapFloatShakeStep = degToAngle(75.0f);
    sMojTrapFloatActionSlotNames.mPtrNum = 0;
    sMojTrapFloatActionSlotNames.mPtrNumMax = 5;
    sMojTrapFloatActionSlotNames.mPtrs = (void**)data_007614B8;
    new ((void*)&sMojTrapFloatProfile) ActorProfile((s32)&createMojTrapFloat, cActorId_MojTrapFloat, "MojTrapFloat", (sead::PtrArrayImpl*)&sMojTrapFloatActionSlotNames, "\225\202\227\126\203\147\203\211\203\142\203\166" /* 浮遊トラップ */, NULL);
}

void initMojWallBreakStatics()
{
    sMojWallBreakTimeouts.mInfiniteLow = -1;
    sMojWallBreakTimeouts.mInfiniteHigh = -1;
    sMojWallBreakTimeouts.mZeroLow = 0;
    sMojWallBreakTimeouts.mZeroHigh = 0;
    new ((void*)sWallBreakBaseCollisionPaths) sead::SafeString("Actor/WallBreakBigM.kcl");
    new ((void*)data_00764004) sead::SafeString("Actor/WallBreakBigL.kcl");
    new ((void*)data_0076400C) sead::SafeString("Actor/WallBreakO37.kcl");
    new ((void*)data_00764014) sead::SafeString("Actor/WallBreakO33A.kcl");
    new ((void*)data_0076401C) sead::SafeString("Actor/WallBreakO33B.kcl");
    sWallBreakReactOffset0.x = 0.5f;
    sWallBreakReactOffset0.y = 0.5f;
    sWallBreakReactOffset0.z = 0.2f;
    sWallBreakReactOffset1.x = 0.5f;
    sWallBreakReactOffset1.y = 0.5f;
    sWallBreakReactOffset1.z = -0.2f;
    sWallBreakReactOffset2.x = 0.5f;
    sWallBreakReactOffset2.y = 0.5f;
    sWallBreakReactOffset2.z = 0.2f;
    sWallBreakReactOffset3.x = 0.9f;
    sWallBreakReactOffset3.y = 0.5f;
    sWallBreakReactOffset3.z = -0.1f;
    sMojWallBreakDarkActionSlotNames.mPtrs = (void**)data_007620C0;
    sMojWallBreakDarkActionSlotNames.mPtrNumMax = 5;
    sMojWallBreakDarkActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWallBreakDarkProfile) ActorProfile((s32)&createMojWallBreakDark, cActorId_MojWallBreakDark, "MojWallBreakDark", (sead::PtrArrayImpl*)&sMojWallBreakDarkActionSlotNames, "\224\152\211\363\225\307(\210\305\202\314\220\137\223\141)" /* 破壊壁(闇の神殿) */, NULL);
    sMojWallBreakHagureActionSlotNames.mPtrNumMax = 5;
    sMojWallBreakHagureActionSlotNames.mPtrs = (void**)data_00762328;
    sMojWallBreakHagureActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWallBreakHagureProfile) ActorProfile((s32)&createMojWallBreakHagure, cActorId_MojWallBreakHagure, "MojWallBreakHagure", (sead::PtrArrayImpl*)&sMojWallBreakHagureActionSlotNames, "\224\152\211\363\225\307(\202\315\202\256\202\352\216\322\202\314\221\272)" /* 破壊壁(はぐれ者の村) */, NULL);
    sMojWallBreakFieldLightActionSlotNames.mPtrs = (void**)data_00762590;
    sMojWallBreakFieldLightActionSlotNames.mPtrNumMax = 5;
    sMojWallBreakFieldLightActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWallBreakFieldLightProfile) ActorProfile((s32)&createMojWallBreakFieldLight, cActorId_MojWallBreakFieldLight, "MojWallBreakFieldLight", (sead::PtrArrayImpl*)&sMojWallBreakFieldLightActionSlotNames, "\224\152\211\363\225\307(\203\164\203\102\201\133\203\213\203\150\225\134)" /* 破壊壁(フィールド表) */, NULL);
    sMojWallBreakFieldDarkActionSlotNames.mPtrNumMax = 5;
    sMojWallBreakFieldDarkActionSlotNames.mPtrs = (void**)data_007627F8;
    sMojWallBreakFieldDarkActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWallBreakFieldDarkProfile) ActorProfile((s32)&createMojWallBreakFieldDark, cActorId_MojWallBreakFieldDark, "MojWallBreakFieldDark", (sead::PtrArrayImpl*)&sMojWallBreakFieldDarkActionSlotNames, "\224\152\211\363\225\307(\203\164\203\102\201\133\203\213\203\150\227\240)" /* 破壊壁(フィールド裏) */, NULL);
    sMojWallBreakBigMActionSlotNames.mPtrNumMax = 5;
    sMojWallBreakBigMActionSlotNames.mPtrs = (void**)data_00762A60;
    sMojWallBreakBigMActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWallBreakBigMProfile) ActorProfile((s32)&createMojWallBreakBigM, cActorId_MojWallBreakBigM, "MojWallBreakBigM", (sead::PtrArrayImpl*)&sMojWallBreakBigMActionSlotNames, "\221\345\203\157\203\116\203\137\203\223\224\152\211\363\225\307M" /* 大バクダン破壊壁M */, NULL);
    sMojWallBreakBigLActionSlotNames.mPtrNumMax = 5;
    sMojWallBreakBigLActionSlotNames.mPtrs = (void**)data_00762CC8;
    sMojWallBreakBigLActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWallBreakBigLProfile) ActorProfile((s32)&createMojWallBreakBigL, cActorId_MojWallBreakBigL, "MojWallBreakBigL", (sead::PtrArrayImpl*)&sMojWallBreakBigLActionSlotNames, "\221\345\203\157\203\116\203\137\203\223\224\152\211\363\225\307L" /* 大バクダン破壊壁L */, NULL);
    sMojWallBreakBigGanonActionSlotNames.mPtrNumMax = 5;
    sMojWallBreakBigGanonActionSlotNames.mPtrs = (void**)data_00762F30;
    sMojWallBreakBigGanonActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWallBreakBigGanonProfile) ActorProfile((s32)&createMojWallBreakBigGanon, cActorId_MojWallBreakBigGanon, "MojWallBreakBigGanon", (sead::PtrArrayImpl*)&sMojWallBreakBigGanonActionSlotNames, "\221\345\203\157\203\116\203\137\203\223\224\152\211\363\225\307\203\215\203\105\203\211\203\213\217\351\227\160" /* 大バクダン破壊壁ロウラル城用 */, NULL);
    sMojWallBreakCaveActionSlotNames.mPtrNumMax = 5;
    sMojWallBreakCaveActionSlotNames.mPtrs = (void**)data_00763198;
    sMojWallBreakCaveActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWallBreakCaveProfile) ActorProfile((s32)&createMojWallBreakCave, cActorId_MojWallBreakCave, "MojWallBreakCave", (sead::PtrArrayImpl*)&sMojWallBreakCaveActionSlotNames, "\223\264\214\101\227\160\203\157\203\116\203\137\203\223\224\152\211\363\225\307" /* 洞窟用バクダン破壊壁 */, NULL);
    sMojWallBreakO37ActionSlotNames.mPtrNumMax = 5;
    sMojWallBreakO37ActionSlotNames.mPtrs = (void**)data_00763400;
    sMojWallBreakO37ActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWallBreakO37Profile) ActorProfile((s32)&createMojWallBreakO37, cActorId_MojWallBreakO37, "MojWallBreakO37", (sead::PtrArrayImpl*)&sMojWallBreakO37ActionSlotNames, "\203\112\203\202\203\164\203\211\201\133\203\127\203\205\224\152\211\363\225\307O37" /* カモフラージュ破壊壁O37 */, NULL);
    sMojWallBreakO33AActionSlotNames.mPtrNumMax = 5;
    sMojWallBreakO33AActionSlotNames.mPtrs = (void**)data_00763668;
    sMojWallBreakO33AActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWallBreakO33AProfile) ActorProfile((s32)&createMojWallBreakO33A, cActorId_MojWallBreakO33A, "MojWallBreakO33A", (sead::PtrArrayImpl*)&sMojWallBreakO33AActionSlotNames, "\203\112\203\202\203\164\203\211\201\133\203\127\203\205\224\152\211\363\225\307O33A" /* カモフラージュ破壊壁O33A */, NULL);
    sMojWallBreakO33BActionSlotNames.mPtrs = (void**)data_007638D0;
    sMojWallBreakO33BActionSlotNames.mPtrNumMax = 5;
    sMojWallBreakO33BActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWallBreakO33BProfile) ActorProfile((s32)&createMojWallBreakO33B, cActorId_MojWallBreakO33B, "MojWallBreakO33B", (sead::PtrArrayImpl*)&sMojWallBreakO33BActionSlotNames, "\203\112\203\202\203\164\203\211\201\133\203\127\203\205\224\152\211\363\225\307O33B" /* カモフラージュ破壊壁O33B */, NULL);
    sMojWallBreakHouseDarkActionSlotNames.mPtrNumMax = 5;
    sMojWallBreakHouseDarkActionSlotNames.mPtrs = (void**)data_00763B38;
    sMojWallBreakHouseDarkActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWallBreakHouseDarkProfile) ActorProfile((s32)&createMojWallBreakHouseDark, cActorId_MojWallBreakHouseDark, "MojWallBreakHouseDark", (sead::PtrArrayImpl*)&sMojWallBreakHouseDarkActionSlotNames, "\210\305\202\314\211\306\227\160\224\152\211\363\225\307" /* 闇の家用破壊壁 */, NULL);
    sMojWallBreakGateDarkActionSlotNames.mPtrNumMax = 5;
    sMojWallBreakGateDarkActionSlotNames.mPtrs = (void**)data_00763DA0;
    sMojWallBreakGateDarkActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojWallBreakGateDarkProfile) ActorProfile((s32)&createMojWallBreakGateDark, cActorId_MojWallBreakGateDark, "MojWallBreakGateDark", (sead::PtrArrayImpl*)&sMojWallBreakGateDarkActionSlotNames, "\210\305\202\314\220\137\223\141\212\117\212\317\227\160\224\152\211\363\225\307" /* 闇の神殿外観用破壊壁 */, NULL);
}
