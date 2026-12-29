#include "System/StaticInitializersMojHyruleSoliderPaint.hpp"

#include "Actor/ActorFactories3.hpp"
#include "Actor/ActorFactories5.hpp"
#include "Actor/ActorFactories6.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonFireObjStates.hpp"
#include "Actor/Boss/ObjMediumGanonMagicDark.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Npc/NpcShopManItemBaseParts.hpp"
#include "Actor/Object/ObjRentalItem.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Hud/FloorNumberParts.hpp"
#include "Hud/GameCoinCounter.hpp"
#include "Hud/GameCoinCounterNumber.hpp"
#include "Layout/DemoAButton.hpp"
#include "Layout/PlayRecord.hpp"
#include "Layout/SRCRecordCompleteWindow.hpp"
#include "Library/GxCommands.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/KeyBoardGuideParts.hpp"
#include "Menu/PinMenuWindowParts.hpp"
#include "Menu/ShadowLinkSettingModel.hpp"
#include "Sound/AudioRenderer.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/Crc8Table.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays14.hpp"
#include "System/StaticArrays15.hpp"
#include "System/StaticArrays16.hpp"
#include "System/StaticArrays17.hpp"
#include "System/StaticArrays18.hpp"
#include "System/StaticArrays19.hpp"
#include "System/StaticArrays2.hpp"
#include "System/StaticArrays20.hpp"
#include "System/StaticArrays3.hpp"
#include "System/StaticArrays4.hpp"
#include "System/StaticArrays8.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern f32 sObjMediumGanonBallChildBaseScale;
extern f32 sObjMediumGanonFireObjBaseScale;
extern f32 sObjMediumGanonTridentBaseScale;
extern TimeoutConstants sTimeouts_00708758;
extern TimeoutConstants sTimeouts_00709EE8;
extern TimeoutConstants sShadowLinkFireRodTimeouts;
extern TimeoutConstants sShadowLinkHookShotTimeouts;
extern TimeoutConstants sShadowLinkWeaponTimeouts;
extern TimeoutConstants sTimeouts_0070B098;
extern TimeoutConstants sShadowLinkSandRodTimeouts;
extern TimeoutConstants sShadowLinkStateMgrTimeouts;
extern TimeoutConstants sMojDoorSwitchWindTimeouts;
extern TimeoutConstants sMojHyruleSoliderPaintTimeouts;
extern TimeoutConstants sTimeouts_0070D7C0;
extern TimeoutConstants sNpcShopManStallkeeperTimeouts;
extern sead::SafeString sItemShopShieldName;
extern sead::SafeString sDarkItemShopShieldName;
extern u8 data_0070EDD4[];
extern u8 data_0070EDE0[];
extern u8 data_0070EDEC[];
extern u8 data_0070EE04[];
extern u8 data_0070EE1C[];
extern u8 data_0070EE28[];
extern TimeoutConstants sObjMediumGanonBallChildTimeouts;
extern TimeoutConstants sObjMediumGanonFireObjTimeouts;
extern TimeoutConstants sObjMediumGanonMagicDarkTimeouts;
extern TimeoutConstants sObjMediumGanonTridentTimeouts;
extern TimeoutConstants sTimeouts_00710D98;
extern TimeoutConstants sPlayerStateStageChangeTimeouts;
extern TimeoutConstants sTimeouts_00712430;
extern TimeoutConstants sTagCrossLavaGeneratorTimeouts;
extern TimeoutConstants sTagDoorOpenCloseCheckerTimeouts;
extern TimeoutConstants sTagMiniGameTowerStartTimeouts;
extern TimeoutConstants sTimeouts_00712F08;
extern TimeoutConstants sTimeouts_00712F28;
extern TimeoutConstants sTimeouts_00713230;
extern TimeoutConstants sTimeouts_00713270;
extern TimeoutConstants sTimeouts_00713300;
extern TimeoutConstants sTimeouts_007133B0;
extern TimeoutConstants sGameCoinCounterTimeouts;
extern TimeoutConstants sSRCRecordCompleteWindowTimeouts;
extern TimeoutConstants sSRCStartTimeouts;
extern TimeoutConstants sSRCSettingBottomTimeouts;
extern TimeoutConstants sSRCSettingTopTimeouts;
extern TimeoutConstants sDemoAButtonTimeouts;
extern TimeoutConstants sFloorNumberTimeouts;
extern TimeoutConstants sPinMenuWindowTimeouts;
extern TimeoutConstants sItemSlideTutorialTimeouts;
extern TimeoutConstants sKeyBoardGuideTimeouts;
extern TimeoutConstants sPlayRecordTimeouts;
extern TimeoutConstants sSRCShadowLinkInfoTimeouts;
extern TimeoutConstants sTimeouts_007146F0;
extern TimeoutConstants sTimeouts_00714760;
extern TimeoutConstants sTimeouts_00714780;
extern TimeoutConstants sTimeouts_00714E28;
extern TimeoutConstants sTimeouts_00714F00;
extern TimeoutConstants sTimeouts_00714F70;
extern TimeoutConstants sTimeouts_00715088;
extern TimeoutConstants sPrimitiveRendererTimeouts;
extern TimeoutConstants sTimeouts_00715280;
extern TimeoutConstants sTimeouts_00715420;
extern TimeoutConstants sTimeouts_007159A8;
extern s32 data_00716140;
extern TimeoutConstants sWaveTableTimeouts;
extern TimeoutConstants sTimeouts_00716558;
extern sead::SafeString sSoundHeapName;
extern TimeoutConstants sTimeouts_007166F8;
extern TimeoutConstants sTimeouts_00725680;
extern TimeoutConstants sTimeouts_007256D0;
extern s32 data_0072596C;
extern u8 data_007472FC[];
extern u8 data_00747304[];
extern u8 data_0074730C[];
extern u8 data_00747314[];
extern u8 data_0074731C[];
extern u8 data_00747324[];
extern u8 data_0074732C[];
extern u8 data_00747334[];
extern u8 data_0074733C[];
extern u8 data_00747344[];
extern u8 data_0074734C[];
extern u8 data_00747354[];
extern u8 data_0074735C[];
extern u8 data_00747364[];
extern u8 data_0074736C[];
extern u8 data_00747374[];
extern u8 data_0074737C[];
extern u8 data_00747384[];
extern u8 data_0074738C[];
extern u8 data_00747394[];
extern u8 data_0074739C[];
extern u8 data_007473A4[];
extern u8 data_007473AC[];
extern u8 data_007473B4[];
extern u8 data_007473BC[];
extern u8 data_007473C4[];
extern u8 data_007473CC[];
extern u8 data_007473D4[];
extern u8 data_007473DC[];
extern u8 data_007473E4[];
extern u8 data_007473EC[];
extern sead::Vector3f sShadowLinkFireRodOffset;
extern sead::Vector3f sShadowLinkFireRodShift;
extern u8 data_0074772C[];
extern u8 data_00747734[];
extern u8 data_0074773C[];
extern u8 data_00747744[];
extern u8 data_0074774C[];
extern u8 data_00747754[];
extern u8 data_0074775C[];
extern u8 data_00747764[];
extern u8 data_0074776C[];
extern u8 data_00747774[];
extern u8 data_0074777C[];
extern u8 data_00747784[];
extern u8 data_0074778C[];
extern u8 data_00747794[];
extern u8 data_0074779C[];
extern u8 data_007477A4[];
extern u8 data_007477AC[];
extern u8 data_007477B4[];
extern u8 data_007477BC[];
extern u8 data_007477C4[];
extern u8 data_007477CC[];
extern u8 data_007477D4[];
extern u8 data_007477DC[];
extern u8 data_007477E4[];
extern u8 data_007477EC[];
extern u8 data_007477F4[];
extern u8 data_007477FC[];
extern u8 data_00747804[];
extern u8 data_0074780C[];
extern u8 data_00747814[];
extern u8 data_0074781C[];
extern sead::Vector3f sShadowLinkHookShotShift;
extern u8 data_00747A74[];
extern u8 data_00747A7C[];
extern u8 data_00747A84[];
extern u8 data_00747A8C[];
extern u8 data_00747A94[];
extern u8 data_00747A9C[];
extern u8 data_00747AA4[];
extern u8 data_00747AAC[];
extern u8 data_00747AB4[];
extern u8 data_00747ABC[];
extern u8 data_00747AC4[];
extern u8 data_00747ACC[];
extern u8 data_00747AD4[];
extern u8 data_00747ADC[];
extern u8 data_00747AE4[];
extern u8 data_00747AEC[];
extern u8 data_00747AF4[];
extern u8 data_00747AFC[];
extern u8 data_00747B04[];
extern u8 data_00747B0C[];
extern u8 data_00747B14[];
extern u8 data_00747B1C[];
extern u8 data_00747B24[];
extern u8 data_00747B2C[];
extern u8 data_00747B34[];
extern u8 data_00747B3C[];
extern u8 data_00747B44[];
extern u8 data_00747B4C[];
extern u8 data_00747B54[];
extern u8 data_00747B5C[];
extern u8 data_00747B64[];
extern u8 data_00747B74[];
extern u8 data_00747B7C[];
extern u8 data_00747B84[];
extern u8 data_00747B8C[];
extern u8 data_00747B94[];
extern u8 data_00747B9C[];
extern u8 data_00747BA4[];
extern u8 data_00747BAC[];
extern u8 data_00747BB4[];
extern u8 data_00747BBC[];
extern u8 data_00747BC4[];
extern u8 data_00747BCC[];
extern u8 data_00747BD4[];
extern u8 data_00747BDC[];
extern u8 data_00747BE4[];
extern u8 data_00747BEC[];
extern u8 data_00747BF4[];
extern u8 data_00747BFC[];
extern u8 data_00747C04[];
extern u8 data_00747C0C[];
extern u8 data_00747C14[];
extern u8 data_00747C1C[];
extern u8 data_00747C24[];
extern u8 data_00747C2C[];
extern u8 data_00747C34[];
extern u8 data_00747C3C[];
extern u8 data_00747C44[];
extern u8 data_00747C4C[];
extern u8 data_00747C54[];
extern u8 data_00747C5C[];
extern u8 data_00747C64[];
extern u8 data_00747F84[];
extern u8 data_00747F8C[];
extern u8 data_00747F94[];
extern u8 data_00747F9C[];
extern u8 data_00747FA4[];
extern u8 data_00747FAC[];
extern u8 data_00747FB4[];
extern u8 data_00747FBC[];
extern u8 data_00747FC4[];
extern u8 data_00747FCC[];
extern u8 data_00747FD4[];
extern u8 data_00747FDC[];
extern u8 data_00747FE4[];
extern u8 data_00747FEC[];
extern u8 data_00747FF4[];
extern u8 data_00747FFC[];
extern u8 data_00748004[];
extern u8 data_0074800C[];
extern u8 data_00748014[];
extern u8 data_0074801C[];
extern u8 data_00748024[];
extern u8 data_0074802C[];
extern u8 data_00748034[];
extern u8 data_0074803C[];
extern u8 data_00748044[];
extern u8 data_0074804C[];
extern u8 data_00748054[];
extern u8 data_0074805C[];
extern u8 data_00748064[];
extern u8 data_0074806C[];
extern u8 data_00748074[];
extern sead::Vector3f sShadowLinkSandRodOffset;
extern sead::Vector3f sShadowLinkSandRodShift;
extern u8 data_00748C9C[];
extern u8 data_00748CA4[];
extern u8 data_00748CAC[];
extern u8 data_00748CB4[];
extern u8 data_00748CBC[];
extern u8 data_00748CC4[];
extern u8 data_00748CCC[];
extern u8 data_00748CD4[];
extern u8 data_00748CDC[];
extern u8 data_00748CE4[];
extern u8 data_00748CEC[];
extern u8 data_00748CF4[];
extern u8 data_00748CFC[];
extern u8 data_00748D04[];
extern u8 data_00748D0C[];
extern u8 data_00748D14[];
extern u8 data_00748D1C[];
extern u8 data_00748D24[];
extern u8 data_00748D2C[];
extern u8 data_00748D34[];
extern u8 data_00748D3C[];
extern u8 data_00748D44[];
extern u8 data_00748D4C[];
extern u8 data_00748D54[];
extern u8 data_00748D5C[];
extern u8 data_00748D64[];
extern u8 data_00748D6C[];
extern u8 data_00748D74[];
extern u8 data_00748D7C[];
extern u8 data_00748D84[];
extern u8 data_00748D8C[];
extern ActionSlotNames sMojDoorSwitchWindActionSlotNames;
extern u8 data_00753AD4[];
extern ActorProfile sMojDoorSwitchWindProfile;
extern ActionSlotNames sMojDoorSwitchEastActionSlotNames;
extern u8 data_00753D3C[];
extern ActorProfile sMojDoorSwitchEastProfile;
extern ActionSlotNames sMojHyruleSoliderPaintActionSlotNames;
extern u8 data_0075862C[];
extern ActorProfile sMojHyruleSoliderPaintProfile;
extern u8 data_0076F0B8[];
extern u8 data_0076F0C0[];
extern u8 data_0076F0C8[];
extern ActionSlotNames sNpcShopManStallkeeperActionSlotNames;
extern u8 data_0077EF9C[];
extern ActorProfile sNpcShopManStallkeeperProfile;
extern ActionSlotNames sNpcShopManItemActionSlotNames;
extern u8 data_0077F204[];
extern ActorProfile sNpcShopManItemProfile;
extern ActionSlotNames sNpcShopManItemUraActionSlotNames;
extern u8 data_0077F46C[];
extern ActorProfile sNpcShopManItemUraProfile;
extern ActionSlotNames sNpcShopManItemLakeActionSlotNames;
extern u8 data_0077F6D4[];
extern ActorProfile sNpcShopManItemLakeProfile;
extern ActionSlotNames sNpcShopManItemLakeUraActionSlotNames;
extern u8 data_0077F93C[];
extern ActorProfile sNpcShopManItemLakeUraProfile;
extern u8 data_0077FBA0[];
extern u8 data_0077FBA8[];
extern u8 data_0077FBB0[];
extern u8 data_0077FC88[];
extern u8 data_0077FC90[];
extern u8 data_0077FC98[];
extern u8 data_0077FCA0[];
extern u8 data_0077FCA8[];
extern u8 data_0077FCB0[];
extern u8 data_0077FCB8[];
extern u8 data_0077FCC0[];
extern u8 data_0077FCC8[];
extern u8 data_0077FCD8[];
extern u8 data_0077FCE8[];
extern u8 data_0077FCF8[];
extern u8 data_0077FD08[];
extern ActionSlotNames sObjMediumGanonBallChildActionSlotNames;
extern u8 data_0078BAA0[];
extern ActorProfile sObjMediumGanonBallChildProfile;
extern ActionSlotNames sObjMediumGanonFireObjActionSlotNames;
extern u8 data_0078BD08[];
extern ActorProfile sObjMediumGanonFireObjProfile;
extern ActionSlotNames sObjMediumGanonMagicDarkActionSlotNames;
extern u8 data_0078BF70[];
extern ActorProfile sObjMediumGanonMagicDarkProfile;
extern ActionSlotNames sObjMediumGanonTridentActionSlotNames;
extern u8 data_0078C1D8[];
extern ActorProfile sObjMediumGanonTridentProfile;
extern u8 data_007965CC[];
extern u8 data_007965D4[];
extern u8 data_007965DC[];
extern ActionSlotNames sTagCrossLavaGeneratorActionSlotNames;
extern u8 data_007982B0[];
extern ActorProfile sTagCrossLavaGeneratorProfile;
extern ActionSlotNames sTagDoorOpenCloseCheckerActionSlotNames;
extern u8 data_00798780[];
extern ActorProfile sTagDoorOpenCloseCheckerProfile;
extern ActionSlotNames sTagMiniGameTowerStartActionSlotNames;
extern u8 data_00799FDC[];
extern ActorProfile sTagMiniGameTowerStartProfile;
extern u8 data_0079A240[];
extern u8 data_0079A248[];
extern u8 data_0079A250[];
extern u8 data_0079B9B8[];
extern u8 data_0079B9C0[];
extern u8 data_0079B9C8[];
extern u8 data_0079BA10[];
extern u8 data_0079BA18[];
extern u8 data_0079BA20[];
extern u8 data_0079BD84[];
extern u8 data_0079BD8C[];
extern u8 data_0079C074[];
extern u8 data_0079C07C[];
extern u8 data_0079C084[];
extern u8 data_0079C08C[];
extern u8 data_0079C094[];
extern u8 data_0079C0A4[];
extern u8 data_0079C0AC[];
extern u8 data_0079C0B4[];
extern u8 data_0079C0BC[];
extern u8 data_0079C0CC[];
extern u8 data_0079C0D4[];
extern u8 data_0079C0DC[];
extern u8 data_0079C0EC[];
extern u8 data_0079C0F4[];
extern u8 data_0079C104[];
extern u8 data_0079C10C[];
extern u8 data_0079C1A0[];
extern u8 data_0079C1A8[];
extern u8 data_0079C1B0[];
extern u8 data_0079C1C0[];
extern u8 data_0079C1C8[];
extern u8 data_0079C1D0[];
extern u8 data_0079C1D8[];
extern u8 data_0079C1E8[];
extern u8 data_0079C1F0[];
extern u8 data_0079C1F8[];
extern u8 data_0079C200[];
extern u8 data_0079C210[];
extern u8 data_0079C218[];
extern u8 data_0079C220[];
extern u8 data_0079C254[];
extern u8 data_0079C25C[];
extern u8 data_0079C264[];
extern u8 data_0079C274[];
extern u8 data_0079C27C[];
extern u8 data_0079C284[];
extern u8 data_0079C28C[];
extern u8 data_0079C294[];
extern u8 data_0079C29C[];
extern u8 data_0079C2A4[];
extern u8 data_0079C2B4[];
extern u8 data_0079C2BC[];
extern u8 data_0079C2CC[];
extern u8 data_0079C2DC[];
extern u8 data_0079C2EC[];
extern u8 data_0079C2F4[];
extern u8 data_0079C2FC[];
extern u8 data_0079C3AC[];
extern u8 data_0079C3B4[];
extern u8 data_0079C3BC[];
extern u8 data_0079C704[];
extern u8 data_0079C70C[];
extern u8 data_0079C714[];
extern u8 data_0079C7EC[];
extern u8 data_0079C7F4[];
extern u8 data_0079C7FC[];
extern u8 data_0079C80C[];
extern u8 data_0079C814[];
extern u8 data_0079C824[];
extern u8 data_0079C82C[];
extern u8 data_0079C834[];
extern Crc8Table sCrc8Table_007A8E58;

void initMojHyruleSoliderPaintStatics()
{
    sMojHyruleSoliderPaintTimeouts.mInfiniteLow = -1;
    sMojHyruleSoliderPaintTimeouts.mInfiniteHigh = -1;
    sMojHyruleSoliderPaintTimeouts.mZeroLow = 0;
    sMojHyruleSoliderPaintTimeouts.mZeroHigh = 0;
    sMojHyruleSoliderPaintActionSlotNames.mPtrNum = 0;
    sMojHyruleSoliderPaintActionSlotNames.mPtrNumMax = 5;
    sMojHyruleSoliderPaintActionSlotNames.mPtrs = (void**)data_0075862C;
    new ((void*)&sMojHyruleSoliderPaintProfile) ActorProfile((s32)&createMojHyruleSoliderPaint, cActorId_MojHyruleSoliderPaint, "MojHyruleSoliderPaint", (sead::PtrArrayImpl*)&sMojHyruleSoliderPaintActionSlotNames, "\227\216\217\221\202\253\203\156\203\103\203\211\203\213\225\272\216\155" /* 落書きハイラル兵士 */, NULL);
    new ((void*)sMojHyruleSoliderPaintMaterialAnimNames) sead::SafeString("SoliderPaintHyrule");
}

void initNpcShopManStallkeeperStatics()
{
    sNpcShopManStallkeeperTimeouts.mInfiniteLow = -1;
    sNpcShopManStallkeeperTimeouts.mInfiniteHigh = -1;
    sNpcShopManStallkeeperTimeouts.mZeroLow = 0;
    sNpcShopManStallkeeperTimeouts.mZeroHigh = 0;
    new ((void*)sNpcShopManItemArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0077FBA0) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077FBA8) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0077FBB0) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcShopManItemWalkAnimTable) sead::SafeString("wait");
    new ((void*)data_0070EDD4) sead::SafeString("talk");
    new ((void*)data_0070EDE0) sead::SafeString("step");
    new ((void*)data_0070EDEC) sead::SafeString("walk");
    new ((void*)sNpcShopManItemTalkAnimTable) sead::SafeString("wait");
    new ((void*)data_0070EE04) sead::SafeString("talk");
    new ((void*)sNpcShopManItemStepAnimTable) sead::SafeString("wait");
    new ((void*)data_0070EE1C) sead::SafeString("talk");
    new ((void*)data_0070EE28) sead::SafeString("step");
    sNpcShopManStallkeeperParam.mWalkSpeed = 0.04f;
    sNpcShopManStallkeeperParam.mScale = 1.0f;
    sNpcShopManStallkeeperParam.mLookTurnMin = 2.5f;
    sNpcShopManStallkeeperParam.mLookTurnMax = 5.0f;
    sNpcShopManStallkeeperParam.mLookDistance = 3.0f;
    sNpcShopManStallkeeperParam.mInteractRadius = 0.8f;
    sNpcShopManStallkeeperParam.mBlendFrames = 0xA;
    sNpcShopManStallkeeperParam.mLookAngle = 0x5A;
    sNpcShopManStallkeeperParam.mTalkAngle = 0xB4;
    sNpcShopManStallkeeperParam.mCameraPitch = -0x14;
    sNpcShopManStallkeeperParam.mMinHeadPitch = -0x14;
    sNpcShopManStallkeeperParam.mMaxHeadPitch = 0xF;
    sNpcShopManStallkeeperParam.mMaxHeadYaw = 0x28;
    sNpcShopManStallkeeperParam.mMaxSpineYaw = 1;
    sNpcShopManItemParam.mWalkSpeed = 0.04f;
    sNpcShopManItemParam.mScale = 1.0f;
    sNpcShopManItemParam.mLookTurnMin = 1.5f;
    sNpcShopManItemParam.mLookTurnMax = 5.0f;
    sNpcShopManItemParam.mLookDistance = 3.0f;
    sNpcShopManItemParam.mInteractRadius = 0.8f;
    sNpcShopManItemParam.mBlendFrames = 0xF;
    sNpcShopManItemParam.mLookAngle = 0x5F;
    sNpcShopManItemParam.mTalkAngle = 0xB4;
    sNpcShopManItemParam.mCameraPitch = 0xEE;
    sNpcShopManItemParam.mMinHeadPitch = 0xEC;
    sNpcShopManItemParam.mMaxHeadPitch = 0xF;
    sNpcShopManItemParam.mMaxHeadYaw = 0x1E;
    sNpcShopManItemParam.mMaxSpineYaw = 0xA;
    sNpcShopManItemUraParam.mWalkSpeed = 0.04f;
    sNpcShopManItemUraParam.mScale = 1.0f;
    sNpcShopManItemUraParam.mLookTurnMin = 1.5f;
    sNpcShopManItemUraParam.mLookTurnMax = 5.0f;
    sNpcShopManItemUraParam.mLookDistance = 3.0f;
    sNpcShopManItemUraParam.mInteractRadius = 1.0f;
    sNpcShopManItemUraParam.mBlendFrames = 0xE;
    sNpcShopManItemUraParam.mLookAngle = 0x5F;
    sNpcShopManItemUraParam.mTalkAngle = 0xB4;
    sNpcShopManItemUraParam.mCameraPitch = 0xEE;
    sNpcShopManItemUraParam.mMinHeadPitch = 0xEC;
    sNpcShopManItemUraParam.mMaxHeadPitch = 0xF;
    sNpcShopManItemUraParam.mMaxHeadYaw = 0x1E;
    sNpcShopManItemUraParam.mMaxSpineYaw = 1;
    sNpcShopManItemLakeParam.mWalkSpeed = 0.04f;
    sNpcShopManItemLakeParam.mScale = 1.0f;
    sNpcShopManItemLakeParam.mLookTurnMin = 1.5f;
    sNpcShopManItemLakeParam.mLookTurnMax = 5.0f;
    sNpcShopManItemLakeParam.mLookDistance = 3.0f;
    sNpcShopManItemLakeParam.mInteractRadius = 1.0f;
    sNpcShopManItemLakeParam.mBlendFrames = 0xF;
    sNpcShopManItemLakeParam.mLookAngle = 0x5F;
    sNpcShopManItemLakeParam.mTalkAngle = 0xB4;
    sNpcShopManItemLakeParam.mCameraPitch = 0xEE;
    sNpcShopManItemLakeParam.mMinHeadPitch = 0xEC;
    sNpcShopManItemLakeParam.mMaxHeadPitch = 0xF;
    sNpcShopManItemLakeParam.mMaxHeadYaw = 0x14;
    sNpcShopManItemLakeParam.mMaxSpineYaw = 0xA;
    sNpcShopManItemLakeUraParam.mWalkSpeed = 0.04f;
    sNpcShopManItemLakeUraParam.mScale = 1.0f;
    sNpcShopManItemLakeUraParam.mLookTurnMin = 1.5f;
    sNpcShopManItemLakeUraParam.mLookTurnMax = 5.0f;
    sNpcShopManItemLakeUraParam.mLookDistance = 3.0f;
    sNpcShopManItemLakeUraParam.mInteractRadius = 1.0f;
    sNpcShopManItemLakeUraParam.mBlendFrames = 0xE;
    sNpcShopManItemLakeUraParam.mLookAngle = 0x5F;
    sNpcShopManItemLakeUraParam.mTalkAngle = 0xB4;
    sNpcShopManItemLakeUraParam.mCameraPitch = 0xEE;
    sNpcShopManItemLakeUraParam.mMinHeadPitch = 0xEC;
    sNpcShopManItemLakeUraParam.mMaxHeadPitch = 0xF;
    sNpcShopManItemLakeUraParam.mMaxHeadYaw = 0x1E;
    sNpcShopManItemLakeUraParam.mMaxSpineYaw = 0xA;
    new ((void*)&sItemShopShieldName) sead::SafeString("ItemShop_Shield");
    new ((void*)&sDarkItemShopShieldName) sead::SafeString("Dark_ItemShop_Shield");
    new ((void*)sNpcShopManStallkeeperMessageLabels) sead::SafeString("Stand_BottleEmpty");
    new ((void*)data_0077FC88) sead::SafeString("Stand_BottleEmpty");
    new ((void*)data_0077FC90) sead::SafeString("Stand_Item");
    new ((void*)data_0077FC98) sead::SafeString("Stand_ZoraTreasure");
    new ((void*)data_0077FCA0) sead::SafeString("Stand_Shield");
    new ((void*)data_0077FCA8) sead::SafeString("ItemShop_Fruits_00");
    new ((void*)data_0077FCB0) sead::SafeString("ItemShop_Fruits_00");
    new ((void*)data_0077FCB8) sead::SafeString("ItemShop_BottleItems");
    new ((void*)data_0077FCC0) sead::SafeString("ItemShop_BottleItems");
    new ((void*)data_0077FCC8) sead::SafeString("ItemShop_BottleItems");
    new ((void*)sNpcShopManItemMessageLabels) sead::SafeString("ItemShop_Shield_L18");
    new ((void*)data_0077FCD8) sead::SafeString("ItemShop_Fruits_L18");
    new ((void*)sNpcShopManItemLakeMessageLabels) sead::SafeString("ItemShop_Shield_L35");
    new ((void*)data_0077FCE8) sead::SafeString("ItemShop_Fruits_L35");
    new ((void*)sNpcShopManItemUraMessageLabels) sead::SafeString("Dark_ItemShop__Shield_D18");
    new ((void*)data_0077FCF8) sead::SafeString("ItemShop_BottleItems_D18");
    new ((void*)sNpcShopManItemLakeUraMessageLabels) sead::SafeString("Dark_ItemShop__Shield_D35");
    new ((void*)data_0077FD08) sead::SafeString("ItemShop_BottleItems_D35");
    sNpcShopManStallkeeperActionSlotNames.mPtrNumMax = 5;
    sNpcShopManStallkeeperActionSlotNames.mPtrs = (void**)data_0077EF9C;
    sNpcShopManStallkeeperActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcShopManStallkeeperProfile) ActorProfile((s32)&createNpcShopManStallkeeper, cActorId_NpcShopManStallkeeper, "NpcShopManStallkeeper", (sead::PtrArrayImpl*)&sNpcShopManStallkeeperActionSlotNames, "\230\111\223\130\217\244" /* 露店商 */, NULL);
    sNpcShopManItemActionSlotNames.mPtrNumMax = 5;
    sNpcShopManItemActionSlotNames.mPtrs = (void**)data_0077F204;
    sNpcShopManItemActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcShopManItemProfile) ActorProfile((s32)&createNpcShopManItem, cActorId_NpcShopManItem, "NpcShopManItem", (sead::PtrArrayImpl*)&sNpcShopManItemActionSlotNames, "\223\271\213\357\211\256\201\151\214\365\201\152" /* 道具屋（光） */, NULL);
    sNpcShopManItemUraActionSlotNames.mPtrNumMax = 5;
    sNpcShopManItemUraActionSlotNames.mPtrs = (void**)data_0077F46C;
    sNpcShopManItemUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcShopManItemUraProfile) ActorProfile((s32)&createNpcShopManItemUra, cActorId_NpcShopManItemUra, "NpcShopManItemUra", (sead::PtrArrayImpl*)&sNpcShopManItemUraActionSlotNames, "\223\271\213\357\211\256\201\151\210\305\201\152" /* 道具屋（闇） */, NULL);
    sNpcShopManItemLakeActionSlotNames.mPtrNumMax = 5;
    sNpcShopManItemLakeActionSlotNames.mPtrs = (void**)data_0077F6D4;
    sNpcShopManItemLakeActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcShopManItemLakeProfile) ActorProfile((s32)&createNpcShopManItemLake, cActorId_NpcShopManItemLake, "NpcShopManItemLake", (sead::PtrArrayImpl*)&sNpcShopManItemLakeActionSlotNames, "\223\271\213\357\211\256:\214\316\201\151\214\365\201\152" /* 道具屋:湖（光） */, NULL);
    sNpcShopManItemLakeUraActionSlotNames.mPtrNumMax = 5;
    sNpcShopManItemLakeUraActionSlotNames.mPtrs = (void**)data_0077F93C;
    sNpcShopManItemLakeUraActionSlotNames.mPtrNum = 0;
    new ((void*)&sNpcShopManItemLakeUraProfile) ActorProfile((s32)&createNpcShopManItemLakeUra, cActorId_NpcShopManItemLakeUra, "NpcShopManItemLakeUra", (sead::PtrArrayImpl*)&sNpcShopManItemLakeUraActionSlotNames, "\223\271\213\357\211\256:\214\316\201\151\210\305\201\152" /* 道具屋:湖（闇） */, NULL);
}

void initObjMediumGanonFireObjStatics()
{
    sObjMediumGanonFireObjTimeouts.mInfiniteLow = -1;
    sObjMediumGanonFireObjTimeouts.mInfiniteHigh = -1;
    sObjMediumGanonFireObjTimeouts.mZeroLow = 0;
    sObjMediumGanonFireObjTimeouts.mZeroHigh = 0;
    sFireObjTurnSpeed = degToAngle(5.0f);
    sObjMediumGanonFireObjActionSlotNames.mPtrNum = 0;
    sObjMediumGanonFireObjActionSlotNames.mPtrNumMax = 5;
    sObjMediumGanonFireObjActionSlotNames.mPtrs = (void**)data_0078BD08;
    new ((void*)&sObjMediumGanonFireObjProfile) ActorProfile((s32)&createObjMediumGanonFireObj, cActorId_ObjMediumGanonFireObj, "ObjMediumGanonFireObj", (sead::PtrArrayImpl*)&sObjMediumGanonFireObjActionSlotNames, "\203\113\203\155\203\223\211\212\203\111\203\165\203\127\203\106" /* ガノン炎オブジェ */, &sObjMediumGanonFireObjBaseScale);
}

void initObjMediumGanonTridentStatics()
{
    sObjMediumGanonTridentTimeouts.mInfiniteLow = -1;
    sObjMediumGanonTridentTimeouts.mInfiniteHigh = -1;
    sObjMediumGanonTridentTimeouts.mZeroLow = 0;
    sObjMediumGanonTridentTimeouts.mZeroHigh = 0;
    sTridentThrowTip.x = 0.0f;
    sTridentThrowTip.y = 0.0f;
    sTridentThrowTip.z = 3.5f;
    sTridentThrowEnd.x = 0.0f;
    sTridentThrowEnd.y = 0.0f;
    sTridentThrowEnd.z = -1.5f;
    sTridentSwingTip.x = 0.0f;
    sTridentSwingTip.y = 0.0f;
    sTridentSwingTip.z = 4.2f;
    sTridentSwingEnd.x = 0.0f;
    sTridentSwingEnd.y = 0.0f;
    sTridentSwingEnd.z = -2.0f;
    sTridentHeldTip.x = 0.0f;
    sTridentHeldTip.y = 0.0f;
    sTridentHeldTip.z = 3.5f;
    sTridentHeldEnd.x = 0.0f;
    sTridentHeldEnd.y = 0.0f;
    sTridentHeldEnd.z = -0.5f;
    sTridentTip.x = 0.0f;
    sTridentTip.y = 0.0f;
    sTridentTip.z = 5.0f;
    sTridentEnd.x = 0.0f;
    sTridentEnd.y = 0.0f;
    sTridentEnd.z = -2.0f;
    sTridentSpin = degToAngle(13.0f);
    sObjMediumGanonTridentActionSlotNames.mPtrNum = 0;
    sObjMediumGanonTridentActionSlotNames.mPtrNumMax = 5;
    sObjMediumGanonTridentActionSlotNames.mPtrs = (void**)data_0078C1D8;
    new ((void*)&sObjMediumGanonTridentProfile) ActorProfile((s32)&createObjMediumGanonTrident, cActorId_ObjMediumGanonTrident, "ObjMediumGanonTrident", (sead::PtrArrayImpl*)&sObjMediumGanonTridentActionSlotNames, "\203\113\203\155\203\223\202\314\202\263\202\267\202\334\202\275" /* ガノンのさすまた */, &sObjMediumGanonTridentBaseScale);
}

void initTimeouts_005F5944()
{
    sTimeouts_00710D98.mInfiniteLow = -1;
    sTimeouts_00710D98.mInfiniteHigh = -1;
    sTimeouts_00710D98.mZeroLow = 0;
    sTimeouts_00710D98.mZeroHigh = 0;
}

void initTagCrossLavaGeneratorStatics()
{
    sTagCrossLavaGeneratorTimeouts.mInfiniteLow = -1;
    sTagCrossLavaGeneratorTimeouts.mInfiniteHigh = -1;
    sTagCrossLavaGeneratorTimeouts.mZeroLow = 0;
    sTagCrossLavaGeneratorTimeouts.mZeroHigh = 0;
    sTagCrossLavaGeneratorActionSlotNames.mPtrNum = 0;
    sTagCrossLavaGeneratorActionSlotNames.mPtrNumMax = 5;
    sTagCrossLavaGeneratorActionSlotNames.mPtrs = (void**)data_007982B0;
    new ((void*)&sTagCrossLavaGeneratorProfile) ActorProfile((s32)&createTagCrossLavaGenerator, cActorId_TagCrossLavaGenerator, "TagCrossLavaGenerator", (sead::PtrArrayImpl*)&sTagCrossLavaGeneratorActionSlotNames, "\202\267\202\352\210\341\202\242\227\160\203\175\203\117\203\175\220\266\220\254\203\136\203\117" /* すれ違い用マグマ生成タグ */, NULL);
}

void initTagMiniGameTowerStartStatics()
{
    sTagMiniGameTowerStartTimeouts.mInfiniteLow = -1;
    sTagMiniGameTowerStartTimeouts.mInfiniteHigh = -1;
    sTagMiniGameTowerStartTimeouts.mZeroLow = 0;
    sTagMiniGameTowerStartTimeouts.mZeroHigh = 0;
    new ((void*)sTagMiniGameTowerStartArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079A240) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079A248) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079A250) sead::SafeString("N_ArrowR_00");
    sTagMiniGameTowerStartActionSlotNames.mPtrNum = 0;
    sTagMiniGameTowerStartActionSlotNames.mPtrNumMax = 5;
    sTagMiniGameTowerStartActionSlotNames.mPtrs = (void**)data_00799FDC;
    new ((void*)&sTagMiniGameTowerStartProfile) ActorProfile((s32)&createTagMiniGameTowerStart, cActorId_TagMiniGameTowerStart, "TagMiniGameTowerStart", (sead::PtrArrayImpl*)&sTagMiniGameTowerStartActionSlotNames, "\203\215\203\105\203\211\203\213\203\122\203\215\203\126\203\101\203\200\203\130\203\136\201\133\203\147" /* ロウラルコロシアムスタート */, NULL);
}

void initTimeouts_005F5BCC()
{
    sTimeouts_00712F28.mInfiniteLow = -1;
    sTimeouts_00712F28.mInfiniteHigh = -1;
    sTimeouts_00712F28.mZeroLow = 0;
    sTimeouts_00712F28.mZeroHigh = 0;
}

void initTimeouts_005F5BF8()
{
    sTimeouts_00713300.mInfiniteLow = -1;
    sTimeouts_00713300.mInfiniteHigh = -1;
    sTimeouts_00713300.mZeroLow = 0;
    sTimeouts_00713300.mZeroHigh = 0;
}

void initTimeouts_005F5C24()
{
    sTimeouts_007133B0.mInfiniteLow = -1;
    sTimeouts_007133B0.mInfiniteHigh = -1;
    sTimeouts_007133B0.mZeroLow = 0;
    sTimeouts_007133B0.mZeroHigh = 0;
}

void initGameCoinCounterStatics()
{
    sGameCoinCounterTimeouts.mInfiniteLow = -1;
    sGameCoinCounterTimeouts.mInfiniteHigh = -1;
    sGameCoinCounterTimeouts.mZeroLow = 0;
    sGameCoinCounterTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames51) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079BA10) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079BA18) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079BA20) sead::SafeString("N_ArrowR_00");
    new ((void*)&sGameCoinCounterNumberPaneName) sead::SafeString("L_NumGameCoin_00");
    new ((void*)&sGameCoinCounterWindowPaneName) sead::SafeString("N_GameCoin_00");
    new ((void*)&sGameCoinCounterSoundName) sead::SafeString("SE_S_GAME_COIN_COUNT");
    __aeabi_atexit();
}

void initSRCSettingBottomStatics()
{
    sSRCSettingBottomTimeouts.mInfiniteLow = -1;
    sSRCSettingBottomTimeouts.mInfiniteHigh = -1;
    sSRCSettingBottomTimeouts.mZeroLow = 0;
    sSRCSettingBottomTimeouts.mZeroHigh = 0;
    new ((void*)sSRCSettingBArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C1A0) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C1A8) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C1B0) sead::SafeString("N_ArrowR_00");
    new ((void*)&sSRCSettingBLayoutName) sead::SafeString("Gm_SRCSettingB");
    new ((void*)sSRCSettingBPowerUpPaneNames) sead::SafeString("P_Bee_00");
    new ((void*)data_00713790) sead::SafeString("P_Boots_00");
    new ((void*)data_00713798) sead::SafeString("P_Torisetsu_00");
    new ((void*)sSRCSettingBPowerUpPlaceNames) sead::SafeString("N_Item_00");
    new ((void*)data_007137A8) sead::SafeString("N_Item_01");
    new ((void*)data_007137B0) sead::SafeString("N_Item_02");
    new ((void*)sSRCSettingBAnimNames) sead::SafeString("Loop");
    new ((void*)data_0079C1C0) sead::SafeString("In");
    new ((void*)data_0079C1C8) sead::SafeString("In");
    new ((void*)data_0079C1D0) sead::SafeString("Heart1Line");
    new ((void*)data_0079C1D8) sead::SafeString("Heart2Line");
    new ((void*)sSRCSettingBPartsNames) sead::SafeString("L_Sword_00");
    new ((void*)data_0079C1E8) sead::SafeString("L_Shield_00");
    new ((void*)data_0079C1F0) sead::SafeString("L_Clothes_00");
    new ((void*)data_0079C1F8) sead::SafeString("L_ItemY_00");
    new ((void*)data_0079C200) sead::SafeString("L_ItemX_00");
    new ((void*)sSRCSettingBLevelAnimNames) sead::SafeString("Lv1");
    new ((void*)data_0079C210) sead::SafeString("Lv2");
    new ((void*)data_0079C218) sead::SafeString("Lv3");
    new ((void*)data_0079C220) sead::SafeString("Lv4");
    sSRCSettingBCameraPosition.x = 0.0f;
    sSRCSettingBCameraPosition.y = 1.0f;
    sSRCSettingBCameraPosition.z = 4.2f;
    sSRCSettingBCameraAt.x = 1.46f;
    sSRCSettingBCameraAt.y = 0.85f;
    sSRCSettingBCameraAt.z = 0.0f;
    sSRCSettingBCameraUp.x = 0.0f;
    sSRCSettingBCameraUp.y = 1.0f;
    sSRCSettingBCameraUp.z = 0.0f;
}

void initSRCSettingTopStatics()
{
    sSRCSettingTopTimeouts.mInfiniteLow = -1;
    sSRCSettingTopTimeouts.mInfiniteHigh = -1;
    sSRCSettingTopTimeouts.mZeroLow = 0;
    sSRCSettingTopTimeouts.mZeroHigh = 0;
    new ((void*)sSRCSettingTArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C254) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C25C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C264) sead::SafeString("N_ArrowR_00");
    new ((void*)&sSRCSettingTLayoutName) sead::SafeString("Gm_SRCSettingT");
    new ((void*)sSRCSettingTPowerUpPaneNames) sead::SafeString("P_Bee_00");
    new ((void*)data_007137D8) sead::SafeString("P_Boots_00");
    new ((void*)data_007137E0) sead::SafeString("P_Torisetsu_00");
    new ((void*)sSRCSettingTPowerUpPlaceNames) sead::SafeString("N_Item_00");
    new ((void*)data_007137F0) sead::SafeString("N_Item_01");
    new ((void*)data_007137F8) sead::SafeString("N_Item_02");
    new ((void*)sSRCSettingTAnimNames) sead::SafeString("Loop");
    new ((void*)data_0079C274) sead::SafeString("In");
    new ((void*)data_0079C27C) sead::SafeString("Out");
    new ((void*)data_0079C284) sead::SafeString("Heart1Line");
    new ((void*)data_0079C28C) sead::SafeString("Heart2Line");
    new ((void*)data_0079C294) sead::SafeString("Change");
    new ((void*)data_0079C29C) sead::SafeString("InBtn");
    new ((void*)data_0079C2A4) sead::SafeString("OutBtn");
    new ((void*)sSRCSettingTPartsNames) sead::SafeString("L_Sword_00");
    new ((void*)data_0079C2B4) sead::SafeString("L_Shield_00");
    new ((void*)data_0079C2BC) sead::SafeString("L_Clothes_00");
    new ((void*)sSRCSettingTItemButtonNames) sead::SafeString("L_ItemYBtn_00");
    new ((void*)data_0079C2CC) sead::SafeString("L_ItemXBtn_00");
    new ((void*)sSRCSettingTShoulderButtonNames) sead::SafeString("L_BtnL_00");
    new ((void*)data_0079C2DC) sead::SafeString("L_BtnR_00");
    new ((void*)sSRCSettingTLevelAnimNames) sead::SafeString("Lv1");
    new ((void*)data_0079C2EC) sead::SafeString("Lv2");
    new ((void*)data_0079C2F4) sead::SafeString("Lv3");
    new ((void*)data_0079C2FC) sead::SafeString("Lv4");
    sSRCSettingTCameraPosition.x = 0.0f;
    sSRCSettingTCameraPosition.y = 0.9f;
    sSRCSettingTCameraPosition.z = 6.5f;
    sSRCSettingTCameraAt.x = 1.4f;
    sSRCSettingTCameraAt.y = 0.7f;
    sSRCSettingTCameraAt.z = 0.0f;
    sSRCSettingTCameraUp.x = 0.0f;
    sSRCSettingTCameraUp.y = 1.0f;
    sSRCSettingTCameraUp.z = 0.0f;
}

void initDemoAButtonStatics()
{
    sDemoAButtonTimeouts.mInfiniteLow = -1;
    sDemoAButtonTimeouts.mInfiniteHigh = -1;
    sDemoAButtonTimeouts.mZeroLow = 0;
    sDemoAButtonTimeouts.mZeroHigh = 0;
    new ((void*)&sDemoAButtonLayoutName) sead::SafeString("Gm_DemoAButton");
    new ((void*)&sDemoAButtonActionPaneName) sead::SafeString("T_Action_00");
    __aeabi_atexit();
}

void initPinMenuWindowStatics()
{
    sPinMenuWindowTimeouts.mInfiniteLow = -1;
    sPinMenuWindowTimeouts.mInfiniteHigh = -1;
    sPinMenuWindowTimeouts.mZeroLow = 0;
    sPinMenuWindowTimeouts.mZeroHigh = 0;
    new ((void*)sPinMenuWindowArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C3AC) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C3B4) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C3BC) sead::SafeString("N_ArrowR_00");
    new ((void*)&sPinMenuWindowLayoutName) sead::SafeString("Gm_PinMenuWindow");
    __aeabi_atexit();
}

void initItemSlideTutorialStatics()
{
    sItemSlideTutorialTimeouts.mInfiniteLow = -1;
    sItemSlideTutorialTimeouts.mInfiniteHigh = -1;
    sItemSlideTutorialTimeouts.mZeroLow = 0;
    sItemSlideTutorialTimeouts.mZeroHigh = 0;
}

void initPlayRecordStatics()
{
    sPlayRecordTimeouts.mInfiniteLow = -1;
    sPlayRecordTimeouts.mInfiniteHigh = -1;
    sPlayRecordTimeouts.mZeroLow = 0;
    sPlayRecordTimeouts.mZeroHigh = 0;
    new ((void*)&sPlayRecordTLayoutName) sead::SafeString("Ed_PlayRecordT");
    new ((void*)sPlayRecordTAnimNames) sead::SafeString("InNormal");
    new ((void*)data_0079C704) sead::SafeString("OutNormal");
    new ((void*)data_0079C70C) sead::SafeString("InHard");
    new ((void*)data_0079C714) sead::SafeString("OutHard");
    __aeabi_atexit();
}

void initTimeouts_005F6870()
{
    sTimeouts_00714780.mInfiniteLow = -1;
    sTimeouts_00714780.mInfiniteHigh = -1;
    sTimeouts_00714780.mZeroLow = 0;
    sTimeouts_00714780.mZeroHigh = 0;
}

void func_005F689C()
{
    data_0072596C = 0;
    data_00725970 = 0;
}

void initCrc8Table_005F68BC()
{
    sCrc8Table_007A8E58.initialize();
}

void initTimeouts_005F68C8()
{
    sTimeouts_007159A8.mInfiniteLow = -1;
    sTimeouts_007159A8.mInfiniteHigh = -1;
    sTimeouts_007159A8.mZeroLow = 0;
    sTimeouts_007159A8.mZeroHigh = 0;
}

void initTimeouts_005F68F4()
{
    sTimeouts_007256D0.mInfiniteLow = -1;
    sTimeouts_007256D0.mInfiniteHigh = -1;
    sTimeouts_007256D0.mZeroLow = 0;
    sTimeouts_007256D0.mZeroHigh = 0;
}

void func_005F6920()
{
    data_00716140 = 0;
}

void initTimeouts_005F6934()
{
    sTimeouts_00714F70.mInfiniteLow = -1;
    sTimeouts_00714F70.mInfiniteHigh = -1;
    sTimeouts_00714F70.mZeroLow = 0;
    sTimeouts_00714F70.mZeroHigh = 0;
}

void initTimeouts_005F6960()
{
    sTimeouts_00714E28.mInfiniteLow = -1;
    sTimeouts_00714E28.mInfiniteHigh = -1;
    sTimeouts_00714E28.mZeroLow = 0;
    sTimeouts_00714E28.mZeroHigh = 0;
}

void initSoundHeapName()
{
    sTimeouts_00716558.mInfiniteLow = -1;
    sTimeouts_00716558.mInfiniteHigh = -1;
    sTimeouts_00716558.mZeroLow = 0;
    sTimeouts_00716558.mZeroHigh = 0;
    new ((void*)&sSoundHeapName) sead::SafeString("SoundHeap");
    __aeabi_atexit();
}

void initTimeouts_005F69EC()
{
    sTimeouts_00714F00.mInfiniteLow = -1;
    sTimeouts_00714F00.mInfiniteHigh = -1;
    sTimeouts_00714F00.mZeroLow = 0;
    sTimeouts_00714F00.mZeroHigh = 0;
}

void initTimeouts_005F6A18()
{
    sTimeouts_00715280.mInfiniteLow = -1;
    sTimeouts_00715280.mInfiniteHigh = -1;
    sTimeouts_00715280.mZeroLow = 0;
    sTimeouts_00715280.mZeroHigh = 0;
}

void initPrimitiveRendererStatics()
{
    sPrimitiveRendererTimeouts.mInfiniteLow = -1;
    sPrimitiveRendererTimeouts.mInfiniteHigh = -1;
    sPrimitiveRendererTimeouts.mZeroLow = 0;
    sPrimitiveRendererTimeouts.mZeroHigh = 0;
}

void initTimeouts_005F6A70()
{
    sTimeouts_00715088.mInfiniteLow = -1;
    sTimeouts_00715088.mInfiniteHigh = -1;
    sTimeouts_00715088.mZeroLow = 0;
    sTimeouts_00715088.mZeroHigh = 0;
}

void initDspMasterSettings()
{
    sDspMasterSettings.mIsInitialized = false;
    sDspMasterSettings.mLock.mLock = 0;
    sDspMasterSettings.mLock.mOwner = 0;
    sDspMasterSettings.mLock.mLockCount = -1;
    __aeabi_atexit();
}

void initTimeouts_005F6AD4()
{
    sTimeouts_00709EE8.mInfiniteLow = -1;
    sTimeouts_00709EE8.mInfiniteHigh = -1;
    sTimeouts_00709EE8.mZeroLow = 0;
    sTimeouts_00709EE8.mZeroHigh = 0;
}

void initShadowLinkFireRodStatics()
{
    sShadowLinkFireRodTimeouts.mInfiniteLow = -1;
    sShadowLinkFireRodTimeouts.mInfiniteHigh = -1;
    sShadowLinkFireRodTimeouts.mZeroLow = 0;
    sShadowLinkFireRodTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames19) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_007472FC) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00747304) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_0074730C) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00747314) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_0074731C) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00747324) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_0074732C) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00747334) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_0074733C) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00747344) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_0074734C) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00747354) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_0074735C) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00747364) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074736C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00747374) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_0074737C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00747384) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0074738C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00747394) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0074739C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_007473A4) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_007473AC) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_007473B4) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_007473BC) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_007473C4) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_007473CC) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_007473D4) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_007473DC) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_007473E4) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_007473EC) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sShadowLinkFireRodOffset.x = 0.0f;
    sShadowLinkFireRodOffset.y = 0.6f;
    sShadowLinkFireRodOffset.z = 0.5f;
    sShadowLinkFireRodShift.x = 0.0f;
    sShadowLinkFireRodShift.y = 0.0f;
    sShadowLinkFireRodShift.z = -0.3f;
}

void initItemNames38()
{
    sTimeouts_0070B098.mInfiniteLow = -1;
    sTimeouts_0070B098.mInfiniteHigh = -1;
    sTimeouts_0070B098.mZeroLow = 0;
    sTimeouts_0070B098.mZeroHigh = 0;
    new ((void*)sItemNames38) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00747B74) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00747B7C) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00747B84) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00747B8C) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00747B94) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00747B9C) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00747BA4) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00747BAC) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00747BB4) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00747BBC) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00747BC4) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00747BCC) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00747BD4) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00747BDC) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00747BE4) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00747BEC) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00747BF4) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00747BFC) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00747C04) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00747C0C) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00747C14) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00747C1C) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00747C24) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00747C2C) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00747C34) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00747C3C) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00747C44) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00747C4C) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00747C54) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00747C5C) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00747C64) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initShadowLinkSandRodStatics()
{
    sShadowLinkSandRodTimeouts.mInfiniteLow = -1;
    sShadowLinkSandRodTimeouts.mInfiniteHigh = -1;
    sShadowLinkSandRodTimeouts.mZeroLow = 0;
    sShadowLinkSandRodTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames23) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00747F84) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00747F8C) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00747F94) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00747F9C) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00747FA4) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00747FAC) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00747FB4) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00747FBC) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00747FC4) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00747FCC) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00747FD4) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00747FDC) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00747FE4) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00747FEC) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00747FF4) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00747FFC) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00748004) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_0074800C) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00748014) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_0074801C) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00748024) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_0074802C) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00748034) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_0074803C) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00748044) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_0074804C) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00748054) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_0074805C) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00748064) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_0074806C) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00748074) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sShadowLinkSandRodOffset.x = 0.0f;
    sShadowLinkSandRodOffset.y = 0.6f;
    sShadowLinkSandRodOffset.z = 0.5f;
    sShadowLinkSandRodShift.x = 0.0f;
    sShadowLinkSandRodShift.y = 0.0f;
    sShadowLinkSandRodShift.z = -0.3f;
}

void initMojDoorSwitchWindStatics()
{
    sMojDoorSwitchWindTimeouts.mInfiniteLow = -1;
    sMojDoorSwitchWindTimeouts.mInfiniteHigh = -1;
    sMojDoorSwitchWindTimeouts.mZeroLow = 0;
    sMojDoorSwitchWindTimeouts.mZeroHigh = 0;
    new ((void*)sMojDoorSwitchWindAnimNames) sead::SafeString("open");
    new ((void*)sMojDoorSwitchWindMaterialAnimNames) sead::SafeString("open");
    sMojDoorSwitchWindActionSlotNames.mPtrNumMax = 5;
    sMojDoorSwitchWindActionSlotNames.mPtrs = (void**)data_00753AD4;
    sMojDoorSwitchWindActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojDoorSwitchWindProfile) ActorProfile((s32)&createMojDoorSwitchWind, cActorId_MojDoorSwitchWind, "MojDoorSwitchWind", (sead::PtrArrayImpl*)&sMojDoorSwitchWindActionSlotNames, "\203\130\203\103\203\142\203\140\224\340\201\151\225\227\202\314\212\331\223\374\214\373\201\152" /* スイッチ扉（風の館入口） */, NULL);
    sMojDoorSwitchEastActionSlotNames.mPtrs = (void**)data_00753D3C;
    sMojDoorSwitchEastActionSlotNames.mPtrNumMax = 5;
    sMojDoorSwitchEastActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojDoorSwitchEastProfile) ActorProfile((s32)&createMojDoorSwitchEast, cActorId_MojDoorSwitchEast, "MojDoorSwitchEast", (sead::PtrArrayImpl*)&sMojDoorSwitchEastActionSlotNames, "\203\130\203\103\203\142\203\140\224\340\201\151\223\214\202\314\220\137\223\141\223\374\214\373\201\152" /* スイッチ扉（東の神殿入口） */, NULL);
}

void initArrowPaneNames6()
{
    sTimeouts_0070D7C0.mInfiniteLow = -1;
    sTimeouts_0070D7C0.mInfiniteHigh = -1;
    sTimeouts_0070D7C0.mZeroLow = 0;
    sTimeouts_0070D7C0.mZeroHigh = 0;
    new ((void*)sArrowPaneNames6) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0076F0B8) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0076F0C0) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0076F0C8) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initPlayerStateStageChangeStatics()
{
    sPlayerStateStageChangeTimeouts.mInfiniteLow = -1;
    sPlayerStateStageChangeTimeouts.mInfiniteHigh = -1;
    sPlayerStateStageChangeTimeouts.mZeroLow = 0;
    sPlayerStateStageChangeTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames22) sead::SafeString("N_ArrowT_00");
    new ((void*)data_007965CC) sead::SafeString("N_ArrowB_00");
    new ((void*)data_007965D4) sead::SafeString("N_ArrowL_00");
    new ((void*)data_007965DC) sead::SafeString("N_ArrowR_00");
    sStageChangeWallOffset.x = 0.0f;
    sStageChangeWallOffset.y = 0.0f;
    sStageChangeWallOffset.z = -5.0f;
    sStairsTurnSpeed = degToAngle(1.0f);
}

void initArrowPaneNames44()
{
    sTimeouts_00712F08.mInfiniteLow = -1;
    sTimeouts_00712F08.mInfiniteHigh = -1;
    sTimeouts_00712F08.mZeroLow = 0;
    sTimeouts_00712F08.mZeroHigh = 0;
    new ((void*)sArrowPaneNames44) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079B9B8) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079B9C0) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079B9C8) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initTimeouts_005F798C()
{
    sTimeouts_00713270.mInfiniteLow = -1;
    sTimeouts_00713270.mInfiniteHigh = -1;
    sTimeouts_00713270.mZeroLow = 0;
    sTimeouts_00713270.mZeroHigh = 0;
}

void initFloorNumberStatics()
{
    sFloorNumberTimeouts.mInfiniteLow = -1;
    sFloorNumberTimeouts.mInfiniteHigh = -1;
    sFloorNumberTimeouts.mZeroLow = 0;
    sFloorNumberTimeouts.mZeroHigh = 0;
    new ((void*)&sFloorNumberTLayoutName) sead::SafeString("Gm_FloorNumberT");
    new ((void*)&sFloorNumberTextPaneName) sead::SafeString("T_DungeonName_00");
    __aeabi_atexit();
}

void initKeyBoardGuideStatics()
{
    sKeyBoardGuideTimeouts.mInfiniteLow = -1;
    sKeyBoardGuideTimeouts.mInfiniteHigh = -1;
    sKeyBoardGuideTimeouts.mZeroLow = 0;
    sKeyBoardGuideTimeouts.mZeroHigh = 0;
    new ((void*)&sKeyBoardGuideName) sead::SafeString("Mn_KeyBoardGuideT");
    new ((void*)&sKeyBoardGuideTextPaneName) sead::SafeString("T_Message_00");
    __aeabi_atexit();
}

void initTimeouts_005F7AF8()
{
    sTimeouts_00714760.mInfiniteLow = -1;
    sTimeouts_00714760.mInfiniteHigh = -1;
    sTimeouts_00714760.mZeroLow = 0;
    sTimeouts_00714760.mZeroHigh = 0;
}

void initWaveTable()
{
    sWaveTableTimeouts.mInfiniteLow = -1;
    sWaveTableTimeouts.mInfiniteHigh = -1;
    sWaveTableTimeouts.mZeroLow = 0;
    sWaveTableTimeouts.mZeroHigh = 0;
}

void initTimeouts_005F7B50()
{
    sTimeouts_00725680.mInfiniteLow = -1;
    sTimeouts_00725680.mInfiniteHigh = -1;
    sTimeouts_00725680.mZeroLow = 0;
    sTimeouts_00725680.mZeroHigh = 0;
}

void initTimeouts_005F7B7C()
{
    sTimeouts_007166F8.mInfiniteLow = -1;
    sTimeouts_007166F8.mInfiniteHigh = -1;
    sTimeouts_007166F8.mZeroLow = 0;
    sTimeouts_007166F8.mZeroHigh = 0;
}

void initTimeouts_005F7BA8()
{
    sTimeouts_00715420.mInfiniteLow = -1;
    sTimeouts_00715420.mInfiniteHigh = -1;
    sTimeouts_00715420.mZeroLow = 0;
    sTimeouts_00715420.mZeroHigh = 0;
}

void initTimeouts_005F7BD4()
{
    sTimeouts_00708758.mInfiniteLow = -1;
    sTimeouts_00708758.mInfiniteHigh = -1;
    sTimeouts_00708758.mZeroLow = 0;
    sTimeouts_00708758.mZeroHigh = 0;
}

void initShadowLinkHookShotStatics()
{
    sShadowLinkHookShotTimeouts.mInfiniteLow = -1;
    sShadowLinkHookShotTimeouts.mInfiniteHigh = -1;
    sShadowLinkHookShotTimeouts.mZeroLow = 0;
    sShadowLinkHookShotTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames20) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0074772C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00747734) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_0074773C) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00747744) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_0074774C) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00747754) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_0074775C) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00747764) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_0074776C) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00747774) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_0074777C) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00747784) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_0074778C) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00747794) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_0074779C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_007477A4) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_007477AC) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_007477B4) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_007477BC) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_007477C4) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_007477CC) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_007477D4) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_007477DC) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_007477E4) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_007477EC) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_007477F4) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_007477FC) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00747804) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0074780C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00747814) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0074781C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sShadowLinkHookShotOffset.x = 0.0f;
    sShadowLinkHookShotOffset.y = 0.7f;
    sShadowLinkHookShotOffset.z = 0.5f;
    sShadowLinkHookShotShift.x = 0.0f;
    sShadowLinkHookShotShift.y = 0.0f;
    sShadowLinkHookShotShift.z = -0.3f;
}

void initShadowLinkWeaponStatics()
{
    sShadowLinkWeaponTimeouts.mInfiniteLow = -1;
    sShadowLinkWeaponTimeouts.mInfiniteHigh = -1;
    sShadowLinkWeaponTimeouts.mZeroLow = 0;
    sShadowLinkWeaponTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames28) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00747A74) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00747A7C) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00747A84) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00747A8C) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00747A94) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00747A9C) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00747AA4) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00747AAC) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00747AB4) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00747ABC) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00747AC4) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00747ACC) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00747AD4) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00747ADC) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00747AE4) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00747AEC) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00747AF4) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00747AFC) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00747B04) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00747B0C) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00747B14) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00747B1C) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00747B24) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00747B2C) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00747B34) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00747B3C) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00747B44) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00747B4C) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00747B54) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00747B5C) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00747B64) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sShadowLinkWeaponColor[0] = 0x8C;
    sShadowLinkWeaponColor[1] = 0x28;
    sShadowLinkWeaponColor[2] = 0;
    sShadowLinkWeaponColor[3] = 0x32;
}

void initShadowLinkStateMgrStatics()
{
    sShadowLinkStateMgrTimeouts.mInfiniteLow = -1;
    sShadowLinkStateMgrTimeouts.mInfiniteHigh = -1;
    sShadowLinkStateMgrTimeouts.mZeroLow = 0;
    sShadowLinkStateMgrTimeouts.mZeroHigh = 0;
    new ((void*)sItemNames12) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00748C9C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00748CA4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00748CAC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00748CB4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00748CBC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00748CC4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00748CCC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00748CD4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00748CDC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00748CE4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00748CEC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00748CF4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00748CFC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00748D04) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00748D0C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00748D14) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00748D1C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00748D24) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00748D2C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00748D34) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00748D3C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00748D44) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00748D4C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00748D54) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00748D5C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00748D64) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00748D6C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00748D74) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00748D7C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00748D84) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00748D8C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    __aeabi_atexit();
}

void initObjMediumGanonBallChildStatics()
{
    sObjMediumGanonBallChildTimeouts.mInfiniteLow = -1;
    sObjMediumGanonBallChildTimeouts.mInfiniteHigh = -1;
    sObjMediumGanonBallChildTimeouts.mZeroLow = 0;
    sObjMediumGanonBallChildTimeouts.mZeroHigh = 0;
    sObjMediumGanonBallChildActionSlotNames.mPtrNum = 0;
    sObjMediumGanonBallChildActionSlotNames.mPtrNumMax = 5;
    sObjMediumGanonBallChildActionSlotNames.mPtrs = (void**)data_0078BAA0;
    new ((void*)&sObjMediumGanonBallChildProfile) ActorProfile((s32)&createObjMediumGanonBallChild, cActorId_ObjMediumGanonBallChild, "ObjMediumGanonBallChild", (sead::PtrArrayImpl*)&sObjMediumGanonBallChildActionSlotNames, "\203\113\203\155\203\223\213\312\224\152\225\320" /* ガノン玉破片 */, &sObjMediumGanonBallChildBaseScale);
}

void initObjMediumGanonMagicDarkStatics()
{
    sObjMediumGanonMagicDarkTimeouts.mInfiniteLow = -1;
    sObjMediumGanonMagicDarkTimeouts.mInfiniteHigh = -1;
    sObjMediumGanonMagicDarkTimeouts.mZeroLow = 0;
    sObjMediumGanonMagicDarkTimeouts.mZeroHigh = 0;
    sObjMediumGanonMagicDarkActionSlotNames.mPtrNum = 0;
    sObjMediumGanonMagicDarkActionSlotNames.mPtrNumMax = 5;
    sObjMediumGanonMagicDarkActionSlotNames.mPtrs = (void**)data_0078BF70;
    new ((void*)&sObjMediumGanonMagicDarkProfile) ActorProfile((s32)&createObjMediumGanonMagicDark, cActorId_ObjMediumGanonMagicDark, "ObjMediumGanonMagicDark", (sead::PtrArrayImpl*)&sObjMediumGanonMagicDarkActionSlotNames, "\203\113\203\155\203\223\226\202\226\100\215\125\214\202" /* ガノン魔法攻撃 */, NULL);
}

void initTimeouts_005F8800()
{
    sTimeouts_00712430.mInfiniteLow = -1;
    sTimeouts_00712430.mInfiniteHigh = -1;
    sTimeouts_00712430.mZeroLow = 0;
    sTimeouts_00712430.mZeroHigh = 0;
}

void initTagDoorOpenCloseCheckerStatics()
{
    sTagDoorOpenCloseCheckerTimeouts.mInfiniteLow = -1;
    sTagDoorOpenCloseCheckerTimeouts.mInfiniteHigh = -1;
    sTagDoorOpenCloseCheckerTimeouts.mZeroLow = 0;
    sTagDoorOpenCloseCheckerTimeouts.mZeroHigh = 0;
    sTagDoorOpenCloseCheckerActionSlotNames.mPtrNum = 0;
    sTagDoorOpenCloseCheckerActionSlotNames.mPtrNumMax = 5;
    sTagDoorOpenCloseCheckerActionSlotNames.mPtrs = (void**)data_00798780;
    new ((void*)&sTagDoorOpenCloseCheckerProfile) ActorProfile((s32)&createTagDoorOpenCloseChecker, cActorId_TagDoorOpenCloseChecker, "TagDoorOpenCloseChecker", (sead::PtrArrayImpl*)&sTagDoorOpenCloseCheckerActionSlotNames, "\224\340\212\112\202\257\225\302\202\337\203\140\203\106\203\142\203\112" /* 扉開け閉めチェッカ */, NULL);
}

void initTimeouts_005F8910()
{
    sTimeouts_00713230.mInfiniteLow = -1;
    sTimeouts_00713230.mInfiniteHigh = -1;
    sTimeouts_00713230.mZeroLow = 0;
    sTimeouts_00713230.mZeroHigh = 0;
}

void initSRCRecordCompleteWindowStatics()
{
    sSRCRecordCompleteWindowTimeouts.mInfiniteLow = -1;
    sSRCRecordCompleteWindowTimeouts.mInfiniteHigh = -1;
    sSRCRecordCompleteWindowTimeouts.mZeroLow = 0;
    sSRCRecordCompleteWindowTimeouts.mZeroHigh = 0;
    new ((void*)&sSRCRecordCompleteWindowLayoutName) sead::SafeString("Gm_CongratulationWindowT");
    new ((void*)sCongratulationWindowTAnimNames) sead::SafeString("InOut");
    new ((void*)data_0079BD84) sead::SafeString("InOut");
    new ((void*)data_0079BD8C) sead::SafeString("Loop");
    __aeabi_atexit();
}

void initSRCStartStatics()
{
    sSRCStartTimeouts.mInfiniteLow = -1;
    sSRCStartTimeouts.mInfiniteHigh = -1;
    sSRCStartTimeouts.mZeroLow = 0;
    sSRCStartTimeouts.mZeroHigh = 0;
    new ((void*)&sSRCStartTLayoutName) sead::SafeString("Gm_SRCStartT");
    new ((void*)sSRCStartTAnimNames) sead::SafeString("In");
    new ((void*)data_0079C074) sead::SafeString("Out");
    new ((void*)data_0079C07C) sead::SafeString("InInfo");
    new ((void*)data_0079C084) sead::SafeString("Loop");
    new ((void*)data_0079C08C) sead::SafeString("Heart1Line");
    new ((void*)data_0079C094) sead::SafeString("Heart2Line");
    new ((void*)sSRCStartTPartsNames) sead::SafeString("L_Sword_00");
    new ((void*)data_0079C0A4) sead::SafeString("L_Shield_00");
    new ((void*)data_0079C0AC) sead::SafeString("L_Clothes_00");
    new ((void*)data_0079C0B4) sead::SafeString("L_ItemY_00");
    new ((void*)data_0079C0BC) sead::SafeString("L_ItemX_00");
    new ((void*)sSRCStartTLevelAnimNames) sead::SafeString("Lv1");
    new ((void*)data_0079C0CC) sead::SafeString("Lv2");
    new ((void*)data_0079C0D4) sead::SafeString("Lv3");
    new ((void*)data_0079C0DC) sead::SafeString("Lv4");
    new ((void*)sSRCStartTPicturePaneNames) sead::SafeString("P_Bee_00");
    new ((void*)data_0079C0EC) sead::SafeString("P_Boots_00");
    new ((void*)data_0079C0F4) sead::SafeString("P_Torisetsu_00");
    new ((void*)sSRCStartTPaneNames) sead::SafeString("N_Item_00");
    new ((void*)data_0079C104) sead::SafeString("N_Item_01");
    new ((void*)data_0079C10C) sead::SafeString("N_Item_02");
    __aeabi_atexit();
}

void initSRCShadowLinkInfoStatics()
{
    sSRCShadowLinkInfoTimeouts.mInfiniteLow = -1;
    sSRCShadowLinkInfoTimeouts.mInfiniteHigh = -1;
    sSRCShadowLinkInfoTimeouts.mZeroLow = 0;
    sSRCShadowLinkInfoTimeouts.mZeroHigh = 0;
    new ((void*)sSRCShadowLinkInfoBArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C7EC) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C7F4) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C7FC) sead::SafeString("N_ArrowR_00");
    new ((void*)&sSRCShadowLinkInfoBLayoutName) sead::SafeString("Gm_SRCShadowLinkInfoB");
    new ((void*)sSRCShadowLinkInfoBAnimNames) sead::SafeString("In");
    new ((void*)data_0079C80C) sead::SafeString("Out");
    new ((void*)data_0079C814) sead::SafeString("Loop");
    new ((void*)sSRCShadowLinkInfoBLevelAnimNames) sead::SafeString("Lv1");
    new ((void*)data_0079C824) sead::SafeString("Lv2");
    new ((void*)data_0079C82C) sead::SafeString("Lv3");
    new ((void*)data_0079C834) sead::SafeString("Lv4");
    __aeabi_atexit();
}

void initTimeouts_005F8E70()
{
    sTimeouts_007146F0.mInfiniteLow = -1;
    sTimeouts_007146F0.mInfiniteHigh = -1;
    sTimeouts_007146F0.mZeroLow = 0;
    sTimeouts_007146F0.mZeroHigh = 0;
}
