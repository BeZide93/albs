#include "System/StaticInitializersMojBarrierIbara.hpp"

#include "Actor/ActorFactories3.hpp"
#include "Actor/ActorFactories4.hpp"
#include "Actor/ActorFactories5.hpp"
#include "Actor/ActorFactories6.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyJewelRockStates3.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcGameTreasureUra.hpp"
#include "Actor/Npc/NpcShopManMagicUra.hpp"
#include "Actor/Npc/NpcZelda.hpp"
#include "Actor/Object/MojBeltConveyor.hpp"
#include "Actor/Object/MojDoorWallHideBaseParts.hpp"
#include "Actor/Object/ObjPictureZelda.hpp"
#include "Actor/Object/ObjPictureZeldaEnter.hpp"
#include "Actor/Object/ObjVolcanicBomb.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateDemo.hpp"
#include "Gfx/Color4u8.hpp"
#include "Layout/FileFormatLayoutMgrConfirm.hpp"
#include "Layout/FileFormatLayoutMgrMessages.hpp"
#include "Layout/MaterialCommands.hpp"
#include "Library/GxCommands.hpp"
#include "Math/Angle.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Scene/TaskFileFormatCheck.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays11.hpp"
#include "System/StaticArrays16.hpp"
#include "System/StaticArrays18.hpp"
#include "System/StaticArrays2.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern u8 data_006F5948[];
extern TimeoutConstants sMojBarrierIbaraTimeouts;
extern TimeoutConstants sMojBeltConveyorTimeouts;
extern TimeoutConstants sMojDoorWallHideTimeouts;
extern TimeoutConstants sMojNeedleRollerTimeouts;
extern TimeoutConstants sMojSoliderPaintTimeouts;
extern TimeoutConstants sMojSwitchCandleTimeouts;
extern TimeoutConstants sMojSwitchTongueTimeouts;
extern TimeoutConstants sMojVolcanicRockTimeouts;
extern TimeoutConstants sTimeouts_0070D770;
extern s32 data_0070D820;
extern TimeoutConstants sTimeouts_0070D828;
extern TimeoutConstants sNpcGameGiriGiriTimeouts;
extern u8 data_0070DE04[];
extern u8 data_0070DE10[];
extern u8 data_0070DE1C[];
extern TimeoutConstants sNpcGameTreasureTimeouts;
extern u8 data_0070E024[];
extern u8 data_0070E030[];
extern TimeoutConstants sNpcShopManMagicTimeouts;
extern sead::SafeString sNpcShopManMagicHandJointName;
extern u8 data_0070ECBC[];
extern u8 data_0070ECD4[];
extern u8 data_0070ECE0[];
extern TimeoutConstants sNpcTurtleMotherTimeouts;
extern u8 data_0070EFFC[];
extern u8 data_0070F008[];
extern u8 data_0070F014[];
extern u8 data_0070F020[];
extern u8 data_0070F02C[];
extern TimeoutConstants sObjPictureZeldaTimeouts;
extern TimeoutConstants sObjVolcanicBombTimeouts;
extern TimeoutConstants sTimeouts_00710CB0;
extern TimeoutConstants sTimeouts_00710DE0;
extern TimeoutConstants sTimeouts_00710F60;
extern TimeoutConstants sPlayerFrescoTimeouts;
extern TimeoutConstants sTimeouts_00710F80;
extern u8 data_00710FC8;
extern u8 data_00710FC9;
extern u8 data_00710FCA;
extern u8 data_00710FCB;
extern s32 data_00710FCC;
extern TimeoutConstants sTimeouts_00710FD0;
extern TimeoutConstants sTimeouts_00710FE0;
extern TimeoutConstants sTimeouts_00711050;
extern s32 data_00711060;
extern TimeoutConstants sTimeouts_00711068;
extern TimeoutConstants sTimeouts_007110A0;
extern TimeoutConstants sPlayerStateDemoTimeouts;
extern TimeoutConstants sTimeouts_007110E8;
extern TimeoutConstants sPlayerStateDieTimeouts;
extern TimeoutConstants sTimeouts_00711188;
extern TimeoutConstants sTimeouts_00711D40;
extern TimeoutConstants sTimeouts_00711D70;
extern TimeoutConstants sTimeouts_00712410;
extern TimeoutConstants sSleepMgrTimeouts;
extern TimeoutConstants sTagCameraOffsetTimeouts;
extern TimeoutConstants sTimeouts_00713280;
extern TimeoutConstants sTimeouts_00713390;
extern TimeoutConstants sTimeouts_00713558;
extern TimeoutConstants sKMapTimeouts;
extern TimeoutConstants sTalkWindowTimeouts;
extern TimeoutConstants sRentalShopTutorialTimeouts;
extern u8 data_00713EAC[];
extern u8 data_00713EB8[];
extern u8 data_00713EC4[];
extern u8 data_00713ED0[];
extern u8 data_00713EDC[];
extern u8 data_00713EE8[];
extern u8 data_00713EF4[];
extern u8 data_00713F00[];
extern u8 data_00713F0C[];
extern u8 data_00713F18[];
extern u8 data_00713F24[];
extern u8 data_00713F30[];
extern u8 data_00713F3C[];
extern u8 data_00713F48[];
extern u8 data_00713F54[];
extern u8 data_00713F60[];
extern u8 data_00713F6C[];
extern u8 data_00713F78[];
extern u8 data_00713F84[];
extern u8 data_00713F90[];
extern u8 data_00713F9C[];
extern u8 data_00713FA8[];
extern TimeoutConstants sTimeouts_00714188;
extern TimeoutConstants sFileFormatLayoutMgrTimeouts;
extern sead::SafeString sFileFormatAsk0Label;
extern sead::SafeString sFileFormatAsk1Label;
extern sead::SafeString sFileFormatConfirm0Label;
extern sead::SafeString sFileFormatConfirm1Label;
extern TimeoutConstants sFileSelectLayoutMgrTimeouts;
extern TimeoutConstants sKimoSelectorTimeouts;
extern TimeoutConstants sArrowButtonTimeouts;
extern TimeoutConstants sShadowLinkSettingModelTimeouts;
extern s32 data_00714B28;
extern s32 data_00714B2C;
extern s32 data_00714B30;
extern s32 data_00714B34;
extern TimeoutConstants sTimeouts_007150E0;
extern TimeoutConstants sFrameBufferTimeouts;
extern TimeoutConstants sTimeouts_00715270;
extern TimeoutConstants sTimeouts_007152A0;
extern TimeoutConstants sTimeouts_00715358;
extern TimeoutConstants sTimeouts_00715958;
extern TimeoutConstants sTimeouts_00716190;
extern TimeoutConstants sTimeouts_007165B8;
extern s32 data_00716728;
extern TimeoutConstants sTimeouts_00716730;
extern TimeoutConstants sTimeouts_00722A40;
extern TimeoutConstants sTimeouts_00722AC0;
extern ActionSlotNames sMojBarrierIbaraActionSlotNames;
extern u8 data_0074FFE4[];
extern ActorProfile sMojBarrierIbaraProfile;
extern ActionSlotNames sMojBeltConveyorActionSlotNames;
extern u8 data_007504B4[];
extern ActorProfile sMojBeltConveyorProfile;
extern u8 data_00750718[];
extern ActionSlotNames sMojDoorWallHideWaterActionSlotNames;
extern u8 data_00755D24[];
extern ActorProfile sMojDoorWallHideWaterProfile;
extern ActionSlotNames sMojDoorWallHideDokuroActionSlotNames;
extern u8 data_00755F8C[];
extern ActorProfile sMojDoorWallHideDokuroProfile;
extern ActionSlotNames sMojDoorWallHideCastleActionSlotNames;
extern u8 data_007561F4[];
extern ActorProfile sMojDoorWallHideCastleProfile;
extern ActionSlotNames sMojNeedleRollerActionSlotNames;
extern u8 data_0075A684[];
extern ActorProfile sMojNeedleRollerProfile;
extern ActionSlotNames sMojSoliderPaintActionSlotNames;
extern u8 data_0075DCD8[];
extern ActorProfile sMojSoliderPaintProfile;
extern ActionSlotNames sMojSwitchCandleActionSlotNames;
extern u8 data_0075E410[];
extern ActorProfile sMojSwitchCandleProfile;
extern ActionSlotNames sMojSwitchTongueActionSlotNames;
extern u8 data_007600F0[];
extern ActorProfile sMojSwitchTongueProfile;
extern ActionSlotNames sMojVolcanicRockActionSlotNames;
extern u8 data_00761E58[];
extern ActorProfile sMojVolcanicRockProfile;
extern ActionSlotNames sNpcGameGiriGiriActionSlotNames;
extern u8 data_00772A80[];
extern ActorProfile sNpcGameGiriGiriProfile;
extern ActionSlotNames sNpcGameGiriGiriUraActionSlotNames;
extern u8 data_00772CE8[];
extern ActorProfile sNpcGameGiriGiriUraProfile;
extern u8 data_00772F4C[];
extern u8 data_00772F54[];
extern u8 data_00772F5C[];
extern ActionSlotNames sNpcGameTreasureActionSlotNames;
extern u8 data_00774250[];
extern ActorProfile sNpcGameTreasureProfile;
extern ActionSlotNames sNpcGameTreasureUraActionSlotNames;
extern u8 data_007744B8[];
extern ActorProfile sNpcGameTreasureUraProfile;
extern u8 data_0077471C[];
extern u8 data_00774724[];
extern u8 data_0077472C[];
extern ActionSlotNames sNpcShopManMagicActionSlotNames;
extern u8 data_0077E76C[];
extern ActorProfile sNpcShopManMagicProfile;
extern ActionSlotNames sNpcShopManMagicUraActionSlotNames;
extern u8 data_0077E9D4[];
extern ActorProfile sNpcShopManMagicUraProfile;
extern u8 data_0077EC38[];
extern u8 data_0077EC40[];
extern u8 data_0077EC48[];
extern ActionSlotNames sNpcTurtleMotherActionSlotNames;
extern u8 data_00780A5C[];
extern ActorProfile sNpcTurtleMotherProfile;
extern u8 data_00780CC0[];
extern u8 data_00780CC8[];
extern u8 data_00780CD0[];
extern ActionSlotNames sObjPictureZeldaActionSlotNames;
extern u8 data_0078EF24[];
extern ActorProfile sObjPictureZeldaProfile;
extern u8 data_0078F188[];
extern u8 data_0078F190[];
extern u8 data_0078F198[];
extern u8 data_0078F1A8[];
extern u8 data_0078F1B0[];
extern u8 data_0078F1B8[];
extern u8 data_0078F1C0[];
extern u8 data_0078F1C8[];
extern u8 data_0078F1D0[];
extern u8 data_0078F1D8[];
extern u8 data_0078F1E0[];
extern u8 data_0078F1E8[];
extern ActionSlotNames sObjVolcanicBombActionSlotNames;
extern u8 data_007956A8[];
extern ActorProfile sObjVolcanicBombProfile;
extern u8 data_00796080[];
extern u8 data_00796088[];
extern u8 data_00796090[];
extern f32 data_007960A8;
extern f32 data_007960AC;
extern f32 data_007960B0;
extern f32 data_007960B4;
extern f32 data_007960B8;
extern f32 data_007960BC;
extern f32 data_007960C0;
extern f32 data_007960C4;
extern f32 data_007960C8;
extern f32 data_007960CC;
extern f32 data_007960D0;
extern f32 data_007960D4;
extern f32 data_007960D8;
extern f32 data_007960DC;
extern f32 data_007960E0;
extern f32 data_007960E4;
extern f32 data_007960E8;
extern f32 data_007960EC;
extern f32 data_007960F0;
extern f32 data_007960F4;
extern u8 data_00796474[];
extern u8 data_0079647C[];
extern u8 data_00796484[];
extern u8 data_007964F4[];
extern u8 data_007964FC[];
extern u8 data_00796504[];
extern u8 data_007965F8[];
extern u8 data_00796600[];
extern u8 data_00796608[];
extern ActionSlotNames sTagCameraOffsetActionSlotNames;
extern u8 data_007976A8[];
extern ActorProfile sTagCameraOffsetProfile;
extern u8 data_0079C684[];
extern u8 data_0079C68C[];
extern u8 data_0079C694[];
extern u8 data_0079C96C[];
extern u8 data_0079C974[];
extern u8 data_0079C97C[];
extern u8 data_0079C984[];
extern u8 data_0079C98C[];
extern u8 data_0079C994[];
extern u8 data_0079C99C[];
extern u8 data_0079C9AC[];
extern u8 data_0079C9B4[];
extern u8 data_0079C9BC[];
extern f32 data_0079E09C;
extern f32 data_0079E0A0;
extern f32 data_0079E0A4;
extern f32 data_0079E0A8;
extern f32 data_0079E0AC;
extern f32 data_0079E0B0;
extern f32 data_0079E0B4;
extern f32 data_0079E0B8;
extern f32 data_0079E0BC;
extern f32 data_0079E0C0;
extern f32 data_0079E0C4;
extern f32 data_0079E0C8;
extern f32 data_0079E0CC;
extern f32 data_0079E0D0;
extern f32 data_0079E0D4;
extern f32 data_0079E0D8;

void initMojBarrierIbaraStatics()
{
    sMojBarrierIbaraTimeouts.mInfiniteLow = -1;
    sMojBarrierIbaraTimeouts.mInfiniteHigh = -1;
    sMojBarrierIbaraTimeouts.mZeroLow = 0;
    sMojBarrierIbaraTimeouts.mZeroHigh = 0;
    sMojBarrierIbaraActionSlotNames.mPtrNum = 0;
    sMojBarrierIbaraActionSlotNames.mPtrNumMax = 5;
    sMojBarrierIbaraActionSlotNames.mPtrs = (void**)data_0074FFE4;
    new ((void*)&sMojBarrierIbaraProfile) ActorProfile((s32)&createMojBarrierIbara, cActorId_MojBarrierIbara, "MojBarrierIbara", (sead::PtrArrayImpl*)&sMojBarrierIbaraActionSlotNames, "\203\161\203\213\203\137\203\103\203\157\203\211\203\157\203\212\203\101" /* ヒルダイバラバリア */, NULL);
}

void initMojBeltConveyorStatics()
{
    sMojBeltConveyorTimeouts.mInfiniteLow = -1;
    sMojBeltConveyorTimeouts.mInfiniteHigh = -1;
    sMojBeltConveyorTimeouts.mZeroLow = 0;
    sMojBeltConveyorTimeouts.mZeroHigh = 0;
    new ((void*)sMojBeltConveyorMaterialAnimNames) sead::SafeString("play");
    new ((void*)data_00750718) sead::SafeString("playback");
    sMojBeltConveyorActionSlotNames.mPtrNum = 0;
    sMojBeltConveyorActionSlotNames.mPtrNumMax = 5;
    sMojBeltConveyorActionSlotNames.mPtrs = (void**)data_007504B4;
    new ((void*)&sMojBeltConveyorProfile) ActorProfile((s32)&createMojBeltConveyor, cActorId_MojBeltConveyor, "MojBeltConveyor", (sead::PtrArrayImpl*)&sMojBeltConveyorActionSlotNames, "\203\170\203\213\203\147\203\122\203\223\203\170\203\101" /* ベルトコンベア */, NULL);
}

void initMojDoorWallHideStatics()
{
    sMojDoorWallHideTimeouts.mInfiniteLow = -1;
    sMojDoorWallHideTimeouts.mInfiniteHigh = -1;
    sMojDoorWallHideTimeouts.mZeroLow = 0;
    sMojDoorWallHideTimeouts.mZeroHigh = 0;
    new ((void*)sMojDoorWallHideAnimNames) sead::SafeString("open");
    sMojDoorWallHideWaterActionSlotNames.mPtrNumMax = 5;
    sMojDoorWallHideWaterActionSlotNames.mPtrs = (void**)data_00755D24;
    sMojDoorWallHideWaterActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojDoorWallHideWaterProfile) ActorProfile((s32)&createMojDoorWallHideWater, cActorId_MojDoorWallHideWater, "MojDoorWallHideWater", (sead::PtrArrayImpl*)&sMojDoorWallHideWaterActionSlotNames, "\211\102\202\265\224\340\201\151\220\205\202\314\342\113\201\152" /* 隠し扉（水の祠） */, NULL);
    sMojDoorWallHideDokuroActionSlotNames.mPtrNumMax = 5;
    sMojDoorWallHideDokuroActionSlotNames.mPtrs = (void**)data_00755F8C;
    sMojDoorWallHideDokuroActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojDoorWallHideDokuroProfile) ActorProfile((s32)&createMojDoorWallHideDokuro, cActorId_MojDoorWallHideDokuro, "MojDoorWallHideDokuro", (sead::PtrArrayImpl*)&sMojDoorWallHideDokuroActionSlotNames, "\211\102\202\265\224\340\201\151\203\150\203\116\203\215\202\314\220\130\201\152" /* 隠し扉（ドクロの森） */, NULL);
    sMojDoorWallHideCastleActionSlotNames.mPtrNumMax = 5;
    sMojDoorWallHideCastleActionSlotNames.mPtrs = (void**)data_007561F4;
    sMojDoorWallHideCastleActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojDoorWallHideCastleProfile) ActorProfile((s32)&createMojDoorWallHideCastle, cActorId_MojDoorWallHideCastle, "MojDoorWallHideCastle", (sead::PtrArrayImpl*)&sMojDoorWallHideCastleActionSlotNames, "\211\102\202\265\224\340\201\151\203\156\203\103\203\211\203\213\217\351\201\152" /* 隠し扉（ハイラル城） */, NULL);
}

void initMojNeedleRollerStatics()
{
    sMojNeedleRollerTimeouts.mInfiniteLow = -1;
    sMojNeedleRollerTimeouts.mInfiniteHigh = -1;
    sMojNeedleRollerTimeouts.mZeroLow = 0;
    sMojNeedleRollerTimeouts.mZeroHigh = 0;
    sMojNeedleRollerActionSlotNames.mPtrNum = 0;
    sMojNeedleRollerActionSlotNames.mPtrNumMax = 5;
    sMojNeedleRollerActionSlotNames.mPtrs = (void**)data_0075A684;
    new ((void*)&sMojNeedleRollerProfile) ActorProfile((s32)&createMojNeedleRoller, cActorId_MojNeedleRoller, "MojNeedleRoller", (sead::PtrArrayImpl*)&sMojNeedleRollerActionSlotNames, "\203\147\203\121\236\236\226\137" /* トゲ棍棒 */, NULL);
}

void initMojSoliderPaintStatics()
{
    sMojSoliderPaintTimeouts.mInfiniteLow = -1;
    sMojSoliderPaintTimeouts.mInfiniteHigh = -1;
    sMojSoliderPaintTimeouts.mZeroLow = 0;
    sMojSoliderPaintTimeouts.mZeroHigh = 0;
    sMojSoliderPaintActionSlotNames.mPtrNum = 0;
    sMojSoliderPaintActionSlotNames.mPtrNumMax = 5;
    sMojSoliderPaintActionSlotNames.mPtrs = (void**)data_0075DCD8;
    new ((void*)&sMojSoliderPaintProfile) ActorProfile((s32)&createMojSoliderPaint, cActorId_MojSoliderPaint, "MojSoliderPaint", (sead::PtrArrayImpl*)&sMojSoliderPaintActionSlotNames, "\227\216\217\221\202\253\225\272\216\155" /* 落書き兵士 */, NULL);
    new ((void*)sMojSoliderPaintMaterialAnimNames) sead::SafeString("SoliderPaint");
}

void initMojSwitchCandleStatics()
{
    sMojSwitchCandleTimeouts.mInfiniteLow = -1;
    sMojSwitchCandleTimeouts.mInfiniteHigh = -1;
    sMojSwitchCandleTimeouts.mZeroLow = 0;
    sMojSwitchCandleTimeouts.mZeroHigh = 0;
    sMojSwitchCandleActionSlotNames.mPtrNum = 0;
    sMojSwitchCandleActionSlotNames.mPtrNumMax = 5;
    sMojSwitchCandleActionSlotNames.mPtrs = (void**)data_0075E410;
    new ((void*)&sMojSwitchCandleProfile) ActorProfile((s32)&createMojSwitchCandle, cActorId_MojSwitchCandle, "MojSwitchCandle", (sead::PtrArrayImpl*)&sMojSwitchCandleActionSlotNames, "\223\224\202\353\202\244\203\130\203\103\203\142\203\140" /* 灯ろうスイッチ */, NULL);
}

void initMojSwitchTongueStatics()
{
    sMojSwitchTongueTimeouts.mInfiniteLow = -1;
    sMojSwitchTongueTimeouts.mInfiniteHigh = -1;
    sMojSwitchTongueTimeouts.mZeroLow = 0;
    sMojSwitchTongueTimeouts.mZeroHigh = 0;
    new ((void*)sMojSwitchTongueAnimNames) sead::SafeString("SwitchTongue");
    sMojSwitchTongueActionSlotNames.mPtrNum = 0;
    sMojSwitchTongueActionSlotNames.mPtrNumMax = 5;
    sMojSwitchTongueActionSlotNames.mPtrs = (void**)data_007600F0;
    new ((void*)&sMojSwitchTongueProfile) ActorProfile((s32)&createMojSwitchTongue, cActorId_MojSwitchTongue, "MojSwitchTongue", (sead::PtrArrayImpl*)&sMojSwitchTongueActionSlotNames, "\203\170\203\215\210\370\202\253\203\130\203\103\203\142\203\140" /* ベロ引きスイッチ */, NULL);
}

void initMojVolcanicRockStatics()
{
    sMojVolcanicRockTimeouts.mInfiniteLow = -1;
    sMojVolcanicRockTimeouts.mInfiniteHigh = -1;
    sMojVolcanicRockTimeouts.mZeroLow = 0;
    sMojVolcanicRockTimeouts.mZeroHigh = 0;
    sMojVolcanicRockActionSlotNames.mPtrNum = 0;
    sMojVolcanicRockActionSlotNames.mPtrNumMax = 5;
    sMojVolcanicRockActionSlotNames.mPtrs = (void**)data_00761E58;
    new ((void*)&sMojVolcanicRockProfile) ActorProfile((s32)&createMojVolcanicRock, cActorId_MojVolcanicRock, "MojVolcanicRock", (sead::PtrArrayImpl*)&sMojVolcanicRockActionSlotNames, "\211\316\216\122\212\342" /* 火山岩 */, NULL);
}

void initTimeouts_005CE918()
{
    sTimeouts_0070D770.mInfiniteLow = -1;
    sTimeouts_0070D770.mInfiniteHigh = -1;
    sTimeouts_0070D770.mZeroLow = 0;
    sTimeouts_0070D770.mZeroHigh = 0;
}

void initTimeouts_005CE944()
{
    sTimeouts_0070D828.mInfiniteLow = -1;
    sTimeouts_0070D828.mInfiniteHigh = -1;
    sTimeouts_0070D828.mZeroLow = 0;
    sTimeouts_0070D828.mZeroHigh = 0;
    data_0070D820 = (s32)&data_00725970;
}

void initNpcGameGiriGiriStatics()
{
    sNpcGameGiriGiriTimeouts.mInfiniteLow = -1;
    sNpcGameGiriGiriTimeouts.mInfiniteHigh = -1;
    sNpcGameGiriGiriTimeouts.mZeroLow = 0;
    sNpcGameGiriGiriTimeouts.mZeroHigh = 0;
    new ((void*)sNpcGameGiriGiriArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00772F4C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00772F54) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00772F5C) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcGameGiriGiriAnimTable) sead::SafeString("wait");
    new ((void*)data_0070DE04) sead::SafeString("talk");
    new ((void*)data_0070DE10) sead::SafeString("step");
    new ((void*)data_0070DE1C) sead::SafeString("random");
    sNpcGameGiriGiriParam.mWalkSpeed = 0.04f;
    sNpcGameGiriGiriParam.mScale = 1.0f;
    sNpcGameGiriGiriParam.mLookTurnMin = 1.5f;
    sNpcGameGiriGiriParam.mLookTurnMax = 5.0f;
    sNpcGameGiriGiriParam.mLookDistance = 2.4f;
    sNpcGameGiriGiriParam.mInteractRadius = 1.3f;
    sNpcGameGiriGiriParam.mBlendFrames = 0xA;
    sNpcGameGiriGiriParam.mLookAngle = 0x5A;
    sNpcGameGiriGiriParam.mTalkAngle = 0xB4;
    sNpcGameGiriGiriParam.mCameraPitch = 0xE7;
    sNpcGameGiriGiriParam.mMinHeadPitch = 0xF1;
    sNpcGameGiriGiriParam.mMaxHeadPitch = 0x14;
    sNpcGameGiriGiriParam.mMaxHeadYaw = 0xF;
    sNpcGameGiriGiriParam.mMaxSpineYaw = 0xA;
    sNpcGameGiriGiriUraParam.mWalkSpeed = 0.04f;
    sNpcGameGiriGiriUraParam.mScale = 1.0f;
    sNpcGameGiriGiriUraParam.mLookTurnMin = 1.5f;
    sNpcGameGiriGiriUraParam.mLookTurnMax = 5.0f;
    sNpcGameGiriGiriUraParam.mLookDistance = 2.4f;
    sNpcGameGiriGiriUraParam.mInteractRadius = 1.3f;
    sNpcGameGiriGiriUraParam.mBlendFrames = 0xD;
    sNpcGameGiriGiriUraParam.mLookAngle = 0x5A;
    sNpcGameGiriGiriUraParam.mTalkAngle = 0xB4;
    sNpcGameGiriGiriUraParam.mCameraPitch = 0xE7;
    sNpcGameGiriGiriUraParam.mMinHeadPitch = 0xF1;
    sNpcGameGiriGiriUraParam.mMaxHeadPitch = 0x1E;
    sNpcGameGiriGiriUraParam.mMaxHeadYaw = 0xF;
    sNpcGameGiriGiriUraParam.mMaxSpineYaw = 0xA;
    sNpcGameGiriGiriActionSlotNames.mPtrs = (void**)data_00772A80;
    sNpcGameGiriGiriActionSlotNames.mPtrNumMax = 5;
    sNpcGameGiriGiriActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcGameGiriGiriProfile) ActorProfile((s32)&createNpcGameGiriGiri, cActorId_NpcGameGiriGiri, "NpcGameGiriGiri", (sead::PtrArrayImpl*)&sNpcGameGiriGiriActionSlotNames, "\203\115\203\212\203\115\203\212\211\256\201\151\214\365\201\152" /* ギリギリ屋（光） */, NULL);
    sNpcGameGiriGiriUraActionSlotNames.mPtrs = (void**)data_00772CE8;
    sNpcGameGiriGiriUraActionSlotNames.mPtrNumMax = 5;
    sNpcGameGiriGiriUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcGameGiriGiriUraProfile) ActorProfile((s32)&createNpcGameGiriGiriUra, cActorId_NpcGameGiriGiriUra, "NpcGameGiriGiriUra", (sead::PtrArrayImpl*)&sNpcGameGiriGiriUraActionSlotNames, "\203\115\203\212\203\115\203\212\211\256\201\151\210\305\201\152" /* ギリギリ屋（闇） */, NULL);
}

void initNpcGameTreasureStatics()
{
    sNpcGameTreasureTimeouts.mInfiniteLow = -1;
    sNpcGameTreasureTimeouts.mInfiniteHigh = -1;
    sNpcGameTreasureTimeouts.mZeroLow = 0;
    sNpcGameTreasureTimeouts.mZeroHigh = 0;
    new ((void*)sNpcGameTreasureArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0077471C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00774724) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0077472C) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcGameTreasureAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E024) sead::SafeString("talk");
    new ((void*)data_0070E030) sead::SafeString("step");
    sNpcGameTreasureParam.mWalkSpeed = 0.04f;
    sNpcGameTreasureParam.mScale = 1.0f;
    sNpcGameTreasureParam.mLookTurnMin = 1.5f;
    sNpcGameTreasureParam.mLookTurnMax = 5.0f;
    sNpcGameTreasureParam.mLookDistance = 2.4f;
    sNpcGameTreasureParam.mInteractRadius = 1.3f;
    sNpcGameTreasureParam.mBlendFrames = 0xC;
    sNpcGameTreasureParam.mLookAngle = 0x5A;
    sNpcGameTreasureParam.mTalkAngle = 0xB4;
    sNpcGameTreasureParam.mCameraPitch = 0xF6;
    sNpcGameTreasureParam.mMinHeadPitch = 0xF1;
    sNpcGameTreasureParam.mMaxHeadPitch = 0x14;
    sNpcGameTreasureParam.mMaxHeadYaw = 0xF;
    sNpcGameTreasureParam.mMaxSpineYaw = 0xA;
    sNpcGameTreasureUraParam.mWalkSpeed = 0.04f;
    sNpcGameTreasureUraParam.mScale = 1.0f;
    sNpcGameTreasureUraParam.mLookTurnMin = 1.5f;
    sNpcGameTreasureUraParam.mLookTurnMax = 5.0f;
    sNpcGameTreasureUraParam.mLookDistance = 2.4f;
    sNpcGameTreasureUraParam.mInteractRadius = 1.3f;
    sNpcGameTreasureUraParam.mBlendFrames = 0xD;
    sNpcGameTreasureUraParam.mLookAngle = 0x5A;
    sNpcGameTreasureUraParam.mTalkAngle = 0xB4;
    sNpcGameTreasureUraParam.mCameraPitch = 0xF6;
    sNpcGameTreasureUraParam.mMinHeadPitch = 0xF1;
    sNpcGameTreasureUraParam.mMaxHeadPitch = 0x14;
    sNpcGameTreasureUraParam.mMaxHeadYaw = 0xF;
    sNpcGameTreasureUraParam.mMaxSpineYaw = 0xA;
    new ((void*)&sNpcGameTreasureEndTalkLabel) sead::SafeString("FieldLight_18_BoxMan_Ending");
    new ((void*)&sNpcGameTreasureUraEndTalkLabel) sead::SafeString("FieldDark_18_BoxManDark_Ending");
    sNpcGameTreasureActionSlotNames.mPtrNumMax = 5;
    sNpcGameTreasureActionSlotNames.mPtrs = (void**)data_00774250;
    sNpcGameTreasureActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcGameTreasureProfile) ActorProfile((s32)&createNpcGameTreasure, cActorId_NpcGameTreasure, "NpcGameTreasure", (sead::PtrArrayImpl*)&sNpcGameTreasureActionSlotNames, "\225\363\224\240\211\256\201\151\214\365\201\152" /* 宝箱屋（光） */, NULL);
    sNpcGameTreasureUraActionSlotNames.mPtrs = (void**)data_007744B8;
    sNpcGameTreasureUraActionSlotNames.mPtrNumMax = 5;
    sNpcGameTreasureUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcGameTreasureUraProfile) ActorProfile((s32)&createNpcGameTreasureUra, cActorId_NpcGameTreasureUra, "NpcGameTreasureUra", (sead::PtrArrayImpl*)&sNpcGameTreasureUraActionSlotNames, "\225\363\224\240\211\256\201\151\210\305\201\152" /* 宝箱屋（闇） */, NULL);
}

void initNpcShopManMagicStatics()
{
    sNpcShopManMagicTimeouts.mInfiniteLow = -1;
    sNpcShopManMagicTimeouts.mInfiniteHigh = -1;
    sNpcShopManMagicTimeouts.mZeroLow = 0;
    sNpcShopManMagicTimeouts.mZeroHigh = 0;
    new ((void*)sNpcShopManMagicArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0077EC38) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077EC40) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0077EC48) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcShopManMagicSubModelAnimTable) sead::SafeString("wait");
    new ((void*)data_0070ECBC) sead::SafeString("talk");
    new ((void*)sNpcShopManMagicAnimTable) sead::SafeString("wait");
    new ((void*)data_0070ECD4) sead::SafeString("talk");
    new ((void*)data_0070ECE0) sead::SafeString("step");
    sNpcShopManMagicParam.mWalkSpeed = 0.04f;
    sNpcShopManMagicParam.mScale = 1.0f;
    sNpcShopManMagicParam.mLookTurnMin = 1.5f;
    sNpcShopManMagicParam.mLookTurnMax = 1.5f;
    sNpcShopManMagicParam.mLookDistance = 3.0f;
    sNpcShopManMagicParam.mInteractRadius = 1.5f;
    sNpcShopManMagicParam.mBlendFrames = 0xF;
    sNpcShopManMagicParam.mLookAngle = 0x5F;
    sNpcShopManMagicParam.mTalkAngle = 0xB4;
    sNpcShopManMagicParam.mCameraPitch = 0xEE;
    sNpcShopManMagicParam.mMinHeadPitch = 0xEC;
    sNpcShopManMagicParam.mMaxHeadPitch = 0xF;
    sNpcShopManMagicParam.mMaxHeadYaw = 0x28;
    sNpcShopManMagicParam.mMaxSpineYaw = 1;
    sNpcShopManMagicUraParam.mWalkSpeed = 0.04f;
    sNpcShopManMagicUraParam.mScale = 1.0f;
    sNpcShopManMagicUraParam.mLookTurnMin = 1.0f;
    sNpcShopManMagicUraParam.mLookTurnMax = 1.5f;
    sNpcShopManMagicUraParam.mLookDistance = 3.0f;
    sNpcShopManMagicUraParam.mInteractRadius = 0.9f;
    sNpcShopManMagicUraParam.mBlendFrames = 0xA;
    sNpcShopManMagicUraParam.mLookAngle = 0x5F;
    sNpcShopManMagicUraParam.mTalkAngle = 0xB4;
    sNpcShopManMagicUraParam.mCameraPitch = -0x14;
    sNpcShopManMagicUraParam.mMinHeadPitch = -0x14;
    sNpcShopManMagicUraParam.mMaxHeadPitch = 0xF;
    sNpcShopManMagicUraParam.mMaxHeadYaw = 0x1E;
    sNpcShopManMagicUraParam.mMaxSpineYaw = 1;
    new ((void*)&sNpcShopManMagicHandJointName) sead::SafeString("HandR");
    new ((void*)&sPotShopLabel) sead::SafeString("PotShop");
    sNpcShopManMagicActionSlotNames.mPtrs = (void**)data_0077E76C;
    sNpcShopManMagicActionSlotNames.mPtrNumMax = 5;
    sNpcShopManMagicActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcShopManMagicProfile) ActorProfile((s32)&createNpcShopManMagic, cActorId_NpcShopManMagic, "NpcShopManMagic", (sead::PtrArrayImpl*)&sNpcShopManMagicActionSlotNames, "\226\202\226\100\202\250\202\316\202\316\201\151\214\365\201\152" /* 魔法おばば（光） */, NULL);
    sNpcShopManMagicUraActionSlotNames.mPtrNumMax = 5;
    sNpcShopManMagicUraActionSlotNames.mPtrs = (void**)data_0077E9D4;
    sNpcShopManMagicUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcShopManMagicUraProfile) ActorProfile((s32)&createNpcShopManMagicUra, cActorId_NpcShopManMagicUra, "NpcShopManMagicUra", (sead::PtrArrayImpl*)&sNpcShopManMagicUraActionSlotNames, "\226\202\226\100\202\250\202\316\202\316\201\151\210\305\201\152" /* 魔法おばば（闇） */, NULL);
}

void initNpcTurtleMotherStatics()
{
    sNpcTurtleMotherTimeouts.mInfiniteLow = -1;
    sNpcTurtleMotherTimeouts.mInfiniteHigh = -1;
    sNpcTurtleMotherTimeouts.mZeroLow = 0;
    sNpcTurtleMotherTimeouts.mZeroHigh = 0;
    new ((void*)sNpcTurtleMotherArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00780CC0) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00780CC8) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00780CD0) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcTurtleMotherAnimTable) sead::SafeString("wait");
    new ((void*)data_0070EFFC) sead::SafeString("talk");
    new ((void*)data_0070F008) sead::SafeString("step");
    new ((void*)data_0070F014) sead::SafeString("walk");
    new ((void*)data_0070F020) sead::SafeString("swim_start");
    new ((void*)data_0070F02C) sead::SafeString("swim_talk");
    sNpcTurtleMotherParam.mWalkSpeed = 0.03f;
    sNpcTurtleMotherParam.mScale = 1.0f;
    sNpcTurtleMotherParam.mLookTurnMin = 1.5f;
    sNpcTurtleMotherParam.mLookTurnMax = 5.0f;
    sNpcTurtleMotherParam.mLookDistance = 5.0f;
    sNpcTurtleMotherParam.mInteractRadius = 5.5f;
    sNpcTurtleMotherParam.mBlendFrames = 0xA;
    sNpcTurtleMotherParam.mLookAngle = 0x5F;
    sNpcTurtleMotherParam.mTalkAngle = 0xB4;
    sNpcTurtleMotherParam.mCameraPitch = 0;
    sNpcTurtleMotherParam.mMinHeadPitch = -1;
    sNpcTurtleMotherParam.mMaxHeadPitch = 0xF;
    sNpcTurtleMotherParam.mMaxHeadYaw = 1;
    sNpcTurtleMotherParam.mMaxSpineYaw = 0x1E;
    new ((void*)&sNpcTurtleMotherFamilyTalkLabel) sead::SafeString("FieldDark_35_KameFamiry");
    sNpcTurtleMotherActionSlotNames.mPtrNum = 0;
    sNpcTurtleMotherActionSlotNames.mPtrNumMax = 5;
    sNpcTurtleMotherActionSlotNames.mPtrs = (void**)data_00780A5C;
    new ((void*)&sNpcTurtleMotherProfile) ActorProfile((s32)&createNpcTurtleMother, cActorId_NpcTurtleMother, "NpcTurtleMother", (sead::PtrArrayImpl*)&sNpcTurtleMotherActionSlotNames, "\203\136\201\133\203\147\203\213\203\175\203\125\201\133" /* タートルマザー */, NULL);
}

void initObjPictureZeldaStatics()
{
    sObjPictureZeldaTimeouts.mInfiniteLow = -1;
    sObjPictureZeldaTimeouts.mInfiniteHigh = -1;
    sObjPictureZeldaTimeouts.mZeroLow = 0;
    sObjPictureZeldaTimeouts.mZeroHigh = 0;
    new ((void*)sObjPictureZeldaArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0078F188) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0078F190) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0078F198) sead::SafeString("N_ArrowR_00");
    new ((void*)sObjPictureZeldaAnimNames) sead::SafeString("wait");
    new ((void*)data_0078F1A8) sead::SafeString("carry");
    new ((void*)data_0078F1B0) sead::SafeString("carry_wait");
    new ((void*)data_0078F1B8) sead::SafeString("appear");
    new ((void*)data_0078F1C0) sead::SafeString("catch");
    new ((void*)data_0078F1C8) sead::SafeString("magic_hold");
    new ((void*)data_0078F1D0) sead::SafeString("magic_hold_loop");
    new ((void*)data_0078F1D8) sead::SafeString("wait_hold");
    new ((void*)data_0078F1E0) sead::SafeString("talk_hold");
    new ((void*)data_0078F1E8) sead::SafeString("step_carry");
    new ((void*)sObjPictureZeldaMaterialAnimNames) sead::SafeString("off");
    sObjPictureZeldaHandOffset.x = 0.5f;
    sObjPictureZeldaHandOffset.y = 0.8f;
    sObjPictureZeldaHandOffset.z = -1.2f;
    sObjPictureZeldaFloatPhaseSpeed = degToAngle(2.0f);
    sObjPictureZeldaCameraStartAngleX = degToAngle(10.0f);
    s32 degrees0 = degToAngle(0.0f);
    sObjPictureZeldaCameraStartAngleY = degrees0;
    sObjPictureZeldaCameraStartOffset.x = 0.0f;
    sObjPictureZeldaCameraStartOffset.y = 1.4f;
    sObjPictureZeldaCameraStartOffset.z = 0.0f;
    sObjPictureZeldaCameraEndAngleX = degToAngle(-2.0f);
    sObjPictureZeldaCameraEndAngleY = degrees0;
    sObjPictureZeldaCameraEndOffset.x = 0.0f;
    sObjPictureZeldaCameraEndOffset.y = 0.0f;
    sObjPictureZeldaCameraEndOffset.z = 3.0f;
    sObjPictureZeldaActionSlotNames.mPtrNum = 0;
    sObjPictureZeldaActionSlotNames.mPtrNumMax = 5;
    sObjPictureZeldaActionSlotNames.mPtrs = (void**)data_0078EF24;
    new ((void*)&sObjPictureZeldaProfile) ActorProfile((s32)&createObjPictureZelda, cActorId_ObjPictureZelda, "ObjPictureZelda", (sead::PtrArrayImpl*)&sObjPictureZeldaActionSlotNames, "\203\133\203\213\203\137\202\314\212\107" /* ゼルダの絵 */, NULL);
}

void initObjVolcanicBombStatics()
{
    sObjVolcanicBombTimeouts.mInfiniteLow = -1;
    sObjVolcanicBombTimeouts.mInfiniteHigh = -1;
    sObjVolcanicBombTimeouts.mZeroLow = 0;
    sObjVolcanicBombTimeouts.mZeroHigh = 0;
    sVolcanicBombFallAngle = degToAngle(30.0f);
    sObjVolcanicBombActionSlotNames.mPtrNum = 0;
    sObjVolcanicBombActionSlotNames.mPtrNumMax = 5;
    sObjVolcanicBombActionSlotNames.mPtrs = (void**)data_007956A8;
    new ((void*)&sObjVolcanicBombProfile) ActorProfile((s32)&createObjVolcanicBomb, cActorId_ObjVolcanicBomb, "ObjVolcanicBomb", (sead::PtrArrayImpl*)&sObjVolcanicBombActionSlotNames, "\211\316\216\122\222\145" /* 火山弾 */, NULL);
}

void initTimeouts_005CFAF4()
{
    sTimeouts_00710CB0.mInfiniteLow = -1;
    sTimeouts_00710CB0.mInfiniteHigh = -1;
    sTimeouts_00710CB0.mZeroLow = 0;
    sTimeouts_00710CB0.mZeroHigh = 0;
}

void initTimeouts_005CFB20()
{
    sTimeouts_00710DE0.mInfiniteLow = -1;
    sTimeouts_00710DE0.mInfiniteHigh = -1;
    sTimeouts_00710DE0.mZeroLow = 0;
    sTimeouts_00710DE0.mZeroHigh = 0;
}

void initTimeouts_005CFB4C()
{
    sTimeouts_00710F60.mInfiniteLow = -1;
    sTimeouts_00710F60.mInfiniteHigh = -1;
    sTimeouts_00710F60.mZeroLow = 0;
    sTimeouts_00710F60.mZeroHigh = 0;
}

void initPlayerFrescoStatics()
{
    sPlayerFrescoTimeouts.mInfiniteLow = -1;
    sPlayerFrescoTimeouts.mInfiniteHigh = -1;
    sPlayerFrescoTimeouts.mZeroLow = 0;
    sPlayerFrescoTimeouts.mZeroHigh = 0;
    new ((void*)sFlatLinkModelPaths) sead::SafeString("PlayerItem/FlatLinkLv1.bch");
    new ((void*)data_00796080) sead::SafeString("PlayerItem/FlatLinkLv2.bch");
    new ((void*)data_00796088) sead::SafeString("PlayerItem/FlatLinkLv3.bch");
    new ((void*)data_00796090) sead::SafeString("PlayerItem/FlatLinkLv4.bch");
    sPlayerFrescoClearColor.r = 0.87f;
    sPlayerFrescoClearColor.g = 0.85f;
    sPlayerFrescoClearColor.b = 0.847f;
    sPlayerFrescoClearColor.a = 255.0f;
}

void initTimeouts_005CFC9C()
{
    sTimeouts_00710F80.mInfiniteLow = -1;
    sTimeouts_00710F80.mInfiniteHigh = -1;
    sTimeouts_00710F80.mZeroLow = 0;
    sTimeouts_00710F80.mZeroHigh = 0;
    data_007960A8 = 0.3f;
    data_007960AC = 0.9f;
    data_007960B0 = 1.0f;
    data_007960B4 = 1.0f;
    data_007960B8 = 1.0f;
    data_007960BC = 1.0f;
    data_007960C0 = 0.0f;
    data_007960C4 = 1.0f;
    data_007960C8 = 1.0f;
    data_007960CC = 0.0f;
    data_007960D0 = 0.0f;
    data_007960D4 = 1.0f;
    data_007960D8 = 0.0f;
    data_007960DC = 1.0f;
    data_007960E0 = 0.0f;
    data_007960E4 = 1.0f;
    data_007960E8 = 1.0f;
    data_007960EC = 0.5f;
    data_007960F0 = 0.0f;
    data_007960F4 = 1.0f;
}

void initTimeouts_005CFD54()
{
    sTimeouts_00710FD0.mInfiniteLow = -1;
    sTimeouts_00710FD0.mInfiniteHigh = -1;
    sTimeouts_00710FD0.mZeroLow = 0;
    sTimeouts_00710FD0.mZeroHigh = 0;
    data_00710FC8 = 0xFF;
    data_00710FC9 = 0x48;
    data_00710FCA = 0xFF;
    data_00710FCB = 0xFF;
    data_00710FCC = degToAngle(0.0f);
}

void initTimeouts_005CFDB0()
{
    sTimeouts_00710FE0.mInfiniteLow = -1;
    sTimeouts_00710FE0.mInfiniteHigh = -1;
    sTimeouts_00710FE0.mZeroLow = 0;
    sTimeouts_00710FE0.mZeroHigh = 0;
}

void initTimeouts_005CFDDC()
{
    sTimeouts_00711050.mInfiniteLow = -1;
    sTimeouts_00711050.mInfiniteHigh = -1;
    sTimeouts_00711050.mZeroLow = 0;
    sTimeouts_00711050.mZeroHigh = 0;
}

void initTimeouts_005CFE08()
{
    sTimeouts_00711068.mInfiniteLow = -1;
    sTimeouts_00711068.mInfiniteHigh = -1;
    sTimeouts_00711068.mZeroLow = 0;
    sTimeouts_00711068.mZeroHigh = 0;
    data_00711060 = 0x10000000;
}

void initTimeouts_005CFE40()
{
    sTimeouts_007110A0.mInfiniteLow = -1;
    sTimeouts_007110A0.mInfiniteHigh = -1;
    sTimeouts_007110A0.mZeroLow = 0;
    sTimeouts_007110A0.mZeroHigh = 0;
}

void initPlayerStateDemoStatics()
{
    sPlayerStateDemoTimeouts.mInfiniteLow = -1;
    sPlayerStateDemoTimeouts.mInfiniteHigh = -1;
    sPlayerStateDemoTimeouts.mZeroLow = 0;
    sPlayerStateDemoTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames18) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00796474) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079647C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00796484) sead::SafeString("N_ArrowR_00");
    sWarpHoleColor.r = 0x8C;
    sWarpHoleColor.g = 0xD8;
    sWarpHoleColor.b = 0x7F;
    sWarpHoleColor.a = 0xFF;
    sWarpHoleEndColor.r = 0xD8;
    sWarpHoleEndColor.g = 0xFF;
    sWarpHoleEndColor.b = 0xCC;
    sWarpHoleEndColor.a = 0xFF;
    sSageWarpColor.r = 0xD8;
    sSageWarpColor.g = 0xFF;
    sSageWarpColor.b = 0xCC;
    sSageWarpColor.a = 0xFF;
    sWarpFloorColor.r = 0xE5;
    sWarpFloorColor.g = 0x99;
    sWarpFloorColor.b = 0xB2;
    sWarpFloorColor.a = 0xFF;
}

void initTimeouts_005CFF94()
{
    sTimeouts_007110E8.mInfiniteLow = -1;
    sTimeouts_007110E8.mInfiniteHigh = -1;
    sTimeouts_007110E8.mZeroLow = 0;
    sTimeouts_007110E8.mZeroHigh = 0;
}

void initPlayerStateDieStatics()
{
    sPlayerStateDieTimeouts.mInfiniteLow = -1;
    sPlayerStateDieTimeouts.mInfiniteHigh = -1;
    sPlayerStateDieTimeouts.mZeroLow = 0;
    sPlayerStateDieTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames33) sead::SafeString("N_ArrowT_00");
    new ((void*)data_007964F4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_007964FC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00796504) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initTimeouts_005D0070()
{
    sTimeouts_00711188.mInfiniteLow = -1;
    sTimeouts_00711188.mInfiniteHigh = -1;
    sTimeouts_00711188.mZeroLow = 0;
    sTimeouts_00711188.mZeroHigh = 0;
}

void initTimeouts_005D009C()
{
    sTimeouts_00711D40.mInfiniteLow = -1;
    sTimeouts_00711D40.mInfiniteHigh = -1;
    sTimeouts_00711D40.mZeroLow = 0;
    sTimeouts_00711D40.mZeroHigh = 0;
}

void initTimeouts_005D00C8()
{
    sTimeouts_00711D70.mInfiniteLow = -1;
    sTimeouts_00711D70.mInfiniteHigh = -1;
    sTimeouts_00711D70.mZeroLow = 0;
    sTimeouts_00711D70.mZeroHigh = 0;
    new ((void*)sArrowPaneNames1) sead::SafeString("N_ArrowT_00");
    new ((void*)data_007965F8) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00796600) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00796608) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initTimeouts_005D0178()
{
    sTimeouts_00712410.mInfiniteLow = -1;
    sTimeouts_00712410.mInfiniteHigh = -1;
    sTimeouts_00712410.mZeroLow = 0;
    sTimeouts_00712410.mZeroHigh = 0;
}

void initSleepMgrStatics()
{
    sSleepMgrTimeouts.mInfiniteLow = -1;
    sSleepMgrTimeouts.mInfiniteHigh = -1;
    sSleepMgrTimeouts.mZeroLow = 0;
    sSleepMgrTimeouts.mZeroHigh = 0;
}

void initTagCameraOffsetStatics()
{
    sTagCameraOffsetTimeouts.mInfiniteLow = -1;
    sTagCameraOffsetTimeouts.mInfiniteHigh = -1;
    sTagCameraOffsetTimeouts.mZeroLow = 0;
    sTagCameraOffsetTimeouts.mZeroHigh = 0;
    sTagCameraOffsetActionSlotNames.mPtrNum = 0;
    sTagCameraOffsetActionSlotNames.mPtrNumMax = 5;
    sTagCameraOffsetActionSlotNames.mPtrs = (void**)data_007976A8;
    new ((void*)&sTagCameraOffsetProfile) ActorProfile((s32)&createTagCameraOffset, cActorId_TagCameraOffset, "TagCameraOffset", (sead::PtrArrayImpl*)&sTagCameraOffsetActionSlotNames, "\203\112\203\201\203\211\203\111\203\164\203\132\203\142\203\147\203\136\203\117" /* カメラオフセットタグ */, NULL);
}

void initTimeouts_005D02B0()
{
    sTimeouts_00713280.mInfiniteLow = -1;
    sTimeouts_00713280.mInfiniteHigh = -1;
    sTimeouts_00713280.mZeroLow = 0;
    sTimeouts_00713280.mZeroHigh = 0;
}

void initTimeouts_005D02DC()
{
    sTimeouts_00713390.mInfiniteLow = -1;
    sTimeouts_00713390.mInfiniteHigh = -1;
    sTimeouts_00713390.mZeroLow = 0;
    sTimeouts_00713390.mZeroHigh = 0;
}

void initTimeouts_005D0308()
{
    sTimeouts_00713558.mInfiniteLow = -1;
    sTimeouts_00713558.mInfiniteHigh = -1;
    sTimeouts_00713558.mZeroLow = 0;
    sTimeouts_00713558.mZeroHigh = 0;
}

void initKMapStatics()
{
    sKMapTimeouts.mInfiniteLow = -1;
    sKMapTimeouts.mInfiniteHigh = -1;
    sKMapTimeouts.mZeroLow = 0;
    sKMapTimeouts.mZeroHigh = 0;
    new ((void*)&sKMapLightLayoutName) sead::SafeString("Gm_KMapLight");
    new ((void*)&sKMapDarkLayoutName) sead::SafeString("Gm_KMapDark");
    __aeabi_atexit();
}

void initTalkWindowStatics()
{
    sTalkWindowTimeouts.mInfiniteLow = -1;
    sTalkWindowTimeouts.mInfiniteHigh = -1;
    sTalkWindowTimeouts.mZeroLow = 0;
    sTalkWindowTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames7) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C684) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C68C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C694) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initRentalShopTutorialStatics()
{
    sRentalShopTutorialTimeouts.mInfiniteLow = -1;
    sRentalShopTutorialTimeouts.mInfiniteHigh = -1;
    sRentalShopTutorialTimeouts.mZeroLow = 0;
    sRentalShopTutorialTimeouts.mZeroHigh = 0;
    new ((void*)&sRentalShopTutorialTextPaneName) sead::SafeString("T_Txt_00");
    new ((void*)sTutorialItemsA) sead::SafeString("itt_tutorial_icerod");
    new ((void*)data_00713EAC) sead::SafeString("itt_tutorial_sandrod");
    new ((void*)data_00713EB8) sead::SafeString("itt_tutorial_tornaderod");
    new ((void*)data_00713EC4) sead::SafeString("itt_tutorial_bomb");
    new ((void*)data_00713ED0) sead::SafeString("itt_tutorial_firerod");
    new ((void*)data_00713EDC) sead::SafeString("itt_tutorial_hookshot");
    new ((void*)data_00713EE8) sead::SafeString("itt_tutorial_boomerang");
    new ((void*)data_00713EF4) sead::SafeString("itt_tutorial_hammer");
    new ((void*)data_00713F00) sead::SafeString("itt_tutorial_bow");
    new ((void*)data_00713F0C) sead::SafeString("");
    new ((void*)data_00713F18) sead::SafeString("");
    new ((void*)data_00713F24) sead::SafeString("");
    new ((void*)data_00713F30) sead::SafeString("");
    new ((void*)data_00713F3C) sead::SafeString("");
    new ((void*)data_00713F48) sead::SafeString("");
    new ((void*)data_00713F54) sead::SafeString("");
    new ((void*)data_00713F60) sead::SafeString("");
    new ((void*)data_00713F6C) sead::SafeString("");
    new ((void*)data_00713F78) sead::SafeString("");
    new ((void*)data_00713F84) sead::SafeString("");
    new ((void*)data_00713F90) sead::SafeString("");
    new ((void*)data_00713F9C) sead::SafeString("");
    new ((void*)data_00713FA8) sead::SafeString("");
    __aeabi_atexit();
}

void initTimeouts_005D06DC()
{
    sTimeouts_00714188.mInfiniteLow = -1;
    sTimeouts_00714188.mInfiniteHigh = -1;
    sTimeouts_00714188.mZeroLow = 0;
    sTimeouts_00714188.mZeroHigh = 0;
}

void initFileFormatLayoutMgrStatics()
{
    sFileFormatLayoutMgrTimeouts.mInfiniteLow = -1;
    sFileFormatLayoutMgrTimeouts.mInfiniteHigh = -1;
    sFileFormatLayoutMgrTimeouts.mZeroLow = 0;
    sFileFormatLayoutMgrTimeouts.mZeroHigh = 0;
    new ((void*)&sFileFormatPreparingLabel) sead::SafeString("cmn_fileselect_preparing");
    new ((void*)&sFileFormatPreparedLabel) sead::SafeString("cmn_fileselect_initialized");
    new ((void*)&sFileFormatAskLabel) sead::SafeString("cmn_fileformat_ask");
    new ((void*)&sFileFormatAsk0Label) sead::SafeString("cmn_fileformat_ask_00");
    new ((void*)&sFileFormatAsk1Label) sead::SafeString("cmn_fileformat_ask_01");
    new ((void*)&sFileFormatConfirmLabel) sead::SafeString("cmn_fileformat_confirm");
    new ((void*)&sFileFormatConfirm0Label) sead::SafeString("cmn_fileformat_confirm_00");
    new ((void*)&sFileFormatConfirm1Label) sead::SafeString("cmn_fileformat_confirm_01");
    new ((void*)&sFileFormatFormattingLabel) sead::SafeString("cmn_fileformat_formatting");
    new ((void*)&sFileFormatFormattedLabel) sead::SafeString("cmn_fileformat_formatted");
    __aeabi_atexit();
}

void initFileSelectLayoutMgrStatics()
{
    sFileSelectLayoutMgrTimeouts.mInfiniteLow = -1;
    sFileSelectLayoutMgrTimeouts.mInfiniteHigh = -1;
    sFileSelectLayoutMgrTimeouts.mZeroLow = 0;
    sFileSelectLayoutMgrTimeouts.mZeroHigh = 0;
}

void initKimoSelectorStatics()
{
    sKimoSelectorTimeouts.mInfiniteLow = -1;
    sKimoSelectorTimeouts.mInfiniteHigh = -1;
    sKimoSelectorTimeouts.mZeroLow = 0;
    sKimoSelectorTimeouts.mZeroHigh = 0;
    new ((void*)&sKimoSelectorNumberName) sead::SafeString("L_Kimo_00");
    new ((void*)sKimoSelectorAnimNames) sead::SafeString("OnOff");
    new ((void*)data_0079C96C) sead::SafeString("Loop");
    new ((void*)data_0079C974) sead::SafeString("Decide");
    new ((void*)data_0079C97C) sead::SafeString("ScrollOn");
    new ((void*)data_0079C984) sead::SafeString("ScrollOn");
    new ((void*)data_0079C98C) sead::SafeString("ScrollDecide");
    new ((void*)data_0079C994) sead::SafeString("ScrollDecide");
    new ((void*)data_0079C99C) sead::SafeString("Select");
    __aeabi_atexit();
}

void initArrowButtonStatics()
{
    sArrowButtonTimeouts.mInfiniteLow = -1;
    sArrowButtonTimeouts.mInfiniteHigh = -1;
    sArrowButtonTimeouts.mZeroLow = 0;
    sArrowButtonTimeouts.mZeroHigh = 0;
    new ((void*)sArrowButtonAnimNames) sead::SafeString("InOut");
    new ((void*)data_0079C9AC) sead::SafeString("InOut");
    new ((void*)data_0079C9B4) sead::SafeString("On");
    new ((void*)data_0079C9BC) sead::SafeString("Decide");
    __aeabi_atexit();
}

void initShadowLinkSettingModelStatics()
{
    sShadowLinkSettingModelTimeouts.mInfiniteLow = -1;
    sShadowLinkSettingModelTimeouts.mInfiniteHigh = -1;
    sShadowLinkSettingModelTimeouts.mZeroLow = 0;
    sShadowLinkSettingModelTimeouts.mZeroHigh = 0;
    new ((void*)&sShadowLinkSettingModelLeftHandJointName) sead::SafeString("cl_LhandA");
    new ((void*)&sShadowLinkSettingModelRightHandJointName) sead::SafeString("cl_RhandA");
    __aeabi_atexit();
}

void initTimeouts_005D0BFC()
{
    sTimeouts_00716190.mInfiniteLow = -1;
    sTimeouts_00716190.mInfiniteHigh = -1;
    sTimeouts_00716190.mZeroLow = 0;
    sTimeouts_00716190.mZeroHigh = 0;
}

// Fills in the commands that several of the tables' entries share.
void initGameDrawerStatics()
{
    sStringMaterialCommands[3].mCommands = (u32*)data_00714B28;
    sStringMaterialCommands[6].mCommands = (u32*)data_00714B30;
    sStringColorMaterialCommands[2].mCommands = (u32*)data_00714B2C;
    sStringColorMaterialCommands[3].mCommands = (u32*)data_00714B34;
}

void initTimeouts_005D0C5C()
{
    sTimeouts_00722A40.mInfiniteLow = -1;
    sTimeouts_00722A40.mInfiniteHigh = -1;
    sTimeouts_00722A40.mZeroLow = 0;
    sTimeouts_00722A40.mZeroHigh = 0;
}

void initTimeouts_005D0C88()
{
    sTimeouts_00715958.mInfiniteLow = -1;
    sTimeouts_00715958.mInfiniteHigh = -1;
    sTimeouts_00715958.mZeroLow = 0;
    sTimeouts_00715958.mZeroHigh = 0;
}

void initNdmLockStatics()
{
    sNdmLock.mLock = 0;
    sNdmLock.initialize();
    __aeabi_atexit();
}

void initTimeouts_005D0CEC()
{
    sTimeouts_00722AC0.mInfiniteLow = -1;
    sTimeouts_00722AC0.mInfiniteHigh = -1;
    sTimeouts_00722AC0.mZeroLow = 0;
    sTimeouts_00722AC0.mZeroHigh = 0;
}

void initTimeouts_005D0D18()
{
    sTimeouts_007165B8.mInfiniteLow = -1;
    sTimeouts_007165B8.mInfiniteHigh = -1;
    sTimeouts_007165B8.mZeroLow = 0;
    sTimeouts_007165B8.mZeroHigh = 0;
}

void initTimeouts_005D0D44()
{
    sTimeouts_00715358.mInfiniteLow = -1;
    sTimeouts_00715358.mInfiniteHigh = -1;
    sTimeouts_00715358.mZeroLow = 0;
    sTimeouts_00715358.mZeroHigh = 0;
}

void initFrameBufferStatics()
{
    sFrameBufferTimeouts.mInfiniteLow = -1;
    sFrameBufferTimeouts.mInfiniteHigh = -1;
    sFrameBufferTimeouts.mZeroLow = 0;
    sFrameBufferTimeouts.mZeroHigh = 0;
}

void initTimeouts_005D0D9C()
{
    sTimeouts_007150E0.mInfiniteLow = -1;
    sTimeouts_007150E0.mInfiniteHigh = -1;
    sTimeouts_007150E0.mZeroLow = 0;
    sTimeouts_007150E0.mZeroHigh = 0;
}

void initTimeouts_005D0DC8()
{
    sTimeouts_00715270.mInfiniteLow = -1;
    sTimeouts_00715270.mInfiniteHigh = -1;
    sTimeouts_00715270.mZeroLow = 0;
    sTimeouts_00715270.mZeroHigh = 0;
    data_0079E09C = 2.0f;
    data_0079E0A0 = -2.0f;
    data_0079E0A4 = 1.0f;
    data_0079E0A8 = 1.0f;
    data_0079E0B4 = -2.0f;
    data_0079E0B8 = -1.0f;
    data_0079E0BC = 0.0f;
    data_0079E0C0 = 0.0f;
    data_0079E0C4 = 1.0f;
    data_0079E0C8 = 0.0f;
    data_0079E0CC = 1.0f;
    data_0079E0D0 = 0.0f;
    data_0079E0D4 = 0.0f;
    data_0079E0D8 = 0.0f;
    data_0079E0AC = -3.0f;
    data_0079E0B0 = 3.0f;
}

void initTimeouts_005D0E74()
{
    sTimeouts_00716730.mInfiniteLow = -1;
    sTimeouts_00716730.mInfiniteHigh = -1;
    sTimeouts_00716730.mZeroLow = 0;
    sTimeouts_00716730.mZeroHigh = 0;
    data_00716728 = (s32)data_006F5948;
}

void initTimeouts_005D0EB0()
{
    sTimeouts_007152A0.mInfiniteLow = -1;
    sTimeouts_007152A0.mInfiniteHigh = -1;
    sTimeouts_007152A0.mZeroLow = 0;
    sTimeouts_007152A0.mZeroHigh = 0;
}
