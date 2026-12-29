#include "System/StaticInitializersMojBeamos.hpp"

#include "Actor/ActorFactories1.hpp"
#include "Actor/ActorFactories1C.hpp"
#include "Actor/ActorFactories2.hpp"
#include "Actor/ActorFactories3.hpp"
#include "Actor/ActorFactories4.hpp"
#include "Actor/ActorFactories5.hpp"
#include "Actor/ActorFactories7.hpp"
#include "Actor/ActorFactories8.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyCoppi.hpp"
#include "Actor/Enemy/EnemyGibdoParts.hpp"
#include "Actor/Enemy/EnemyGibdoStates.hpp"
#include "Actor/Enemy/EnemyGiiboParts.hpp"
#include "Actor/Enemy/EnemyGoozeBase.hpp"
#include "Actor/Enemy/EnemyGoozeBaseStates.hpp"
#include "Actor/Enemy/EnemyHinoxBase.hpp"
#include "Actor/Enemy/EnemyHinoxBaseStates.hpp"
#include "Actor/Enemy/EnemyHover.hpp"
#include "Actor/Enemy/EnemyJellyGiiboParts.hpp"
#include "Actor/Enemy/EnemyKeeseParts.hpp"
#include "Actor/Enemy/EnemyKeeseStates.hpp"
#include "Actor/Enemy/EnemyLynelParts.hpp"
#include "Actor/Enemy/EnemyLynelStates.hpp"
#include "Actor/Enemy/EnemyPametParts.hpp"
#include "Actor/Enemy/EnemyPeaceBase.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/EnemyStalfos.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Npc/NpcDanpei.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcKinSta.hpp"
#include "Actor/Npc/NpcMedium.hpp"
#include "Actor/Npc/NpcMobman.hpp"
#include "Actor/Object/IcicleOffset.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MojBeamos.hpp"
#include "Actor/Object/MojLavaUp.hpp"
#include "Actor/Object/MojPebble.hpp"
#include "Actor/Object/MojSeesaw.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjMedusa.hpp"
#include "Actor/Object/ObjMedusaRecover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraMgr.hpp"
#include "Cutscene/DemoStartFadeCommand.hpp"
#include "Effect/Emitter.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRendererTilt.hpp"
#include "Heap/Arena.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/DuplicateHandle.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/GxCommands.hpp"
#include "Library/GxLowVram.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/PaneVisitor.hpp"
#include "Math/Angle.hpp"
#include "Menu/StringIterator.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/PackedColor.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays1.hpp"
#include "System/StaticArrays10.hpp"
#include "System/StaticArrays14.hpp"
#include "System/StaticArrays16.hpp"
#include "System/StaticArrays18.hpp"
#include "System/StaticArrays19.hpp"
#include "System/StaticArrays2.hpp"
#include "System/StaticArrays6.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "System/StaticInitializersObjIceBlock.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern f32 sEnemyCoppiDefaultBaseScale;
extern f32 sEnemyGibdoDefaultBaseScale;
extern f32 sEnemyGiiboDefaultBaseScale;
extern f32 sEnemyGoozeDefaultBaseScale;
extern f32 sEnemyGeezeDefaultBaseScale;
extern f32 sEnemyHinoxDefaultBaseScale;
extern f32 sEnemyIceHinoxDefaultBaseScale;
extern f32 sEnemyHoverDefaultBaseScale;
extern f32 sEnemyKeeseDefaultBaseScale;
extern f32 sEnemyChasupaDefaultBaseScale;
extern f32 sEnemyLynelDefaultBaseScale;
extern f32 sEnemyPametDefaultBaseScale;
extern f32 sEnemyPeaceDefaultBaseScale;
extern f32 sEnemyGooDefaultBaseScale;
extern s32 data_006B4958;
extern TimeoutConstants sAreaSwitchTimeouts;
extern TimeoutConstants sTimeouts_00708900;
extern s32 data_0070894C;
extern s32 data_00708950;
extern s32 data_00708954;
extern s32 data_00708958;
extern TimeoutConstants sMainCameraTimeouts;
extern TimeoutConstants sTimeouts_00709E20;
extern TimeoutConstants sTimeouts_0070A1F0;
extern f32* sEnemyCoppiBaseScale;
extern TimeoutConstants sEnemyCoppiTimeouts;
extern f32* sEnemyGibdoBaseScale;
extern TimeoutConstants sEnemyGibdoTimeouts;
extern f32* sEnemyGiiboBaseScale;
extern TimeoutConstants sEnemyGiiboTimeouts;
extern f32* sEnemyGoozeBaseScale;
extern f32* sEnemyGeezeBaseScale;
extern EnemyShapeIndices sEnemyGoozeShapeIndices;
extern TimeoutConstants sEnemyGoozeTimeouts;
extern f32* sEnemyHinoxBaseScale;
extern f32* sEnemyIceHinoxBaseScale;
extern TimeoutConstants sEnemyHinoxTimeouts;
extern f32* sEnemyHoverBaseScale;
extern TimeoutConstants sEnemyHoverTimeouts;
extern f32* sEnemyKeeseBaseScale;
extern f32* sEnemyChasupaBaseScale;
extern TimeoutConstants sEnemyKeeseTimeouts;
extern s32 data_0070ACD4;
extern s32 data_0070ACD8;
extern s32 data_0070ACDC;
extern TimeoutConstants sEnemyLynelTimeouts;
extern f32* sEnemyPametBaseScale;
extern TimeoutConstants sEnemyPametTimeouts;
extern f32* sEnemyPeaceBaseScale;
extern f32* sEnemyGooBaseScale;
extern TimeoutConstants sEnemyPeaceTimeouts;
extern TimeoutConstants sTimeouts_0070B6D8;
extern TimeoutConstants sTimeouts_0070B7B0;
extern TimeoutConstants sTimeouts_0070B7C0;
extern TimeoutConstants sLayoutMgrTimeouts;
extern s32 data_0070B96C;
extern TimeoutConstants sWorldRendererTimeouts;
extern TimeoutConstants sTimeouts_0070BC10;
extern u8 data_0070BCF0;
extern TimeoutConstants sTimeouts_0070BCF8;
extern TimeoutConstants sMojBeamosTimeouts;
extern TimeoutConstants sMojLavaUpTimeouts;
extern TimeoutConstants sMojPebbleTimeouts;
extern TimeoutConstants sMojSeesawTimeouts;
extern TimeoutConstants sMapDungeonTimeouts;
extern TimeoutConstants sMapSurfaceTimeouts;
extern TimeoutConstants sTimeouts_0070D810;
extern TimeoutConstants sNpcDanpeiTimeouts;
extern u8 data_0070DC0C[];
extern u8 data_0070DC18[];
extern u8 data_0070DC24[];
extern u8 data_0070DC30[];
extern u8 data_0070DC3C[];
extern u8 data_0070DC48[];
extern u8 data_0070DC54[];
extern TimeoutConstants sNpcKinStaTimeouts;
extern u8 data_0070E2F4[];
extern u8 data_0070E300[];
extern u8 data_0070E30C[];
extern TimeoutConstants sNpcMediumTimeouts;
extern u8 data_0070E444[];
extern u8 data_0070E450[];
extern u8 data_0070E45C[];
extern u8 data_0070E468[];
extern u8 data_0070E474[];
extern u8 data_0070E480[];
extern u8 data_0070E48C[];
extern u8 data_0070E498[];
extern u8 data_0070E4A4[];
extern u8 data_0070E4B0[];
extern u8 data_0070E4BC[];
extern u8 data_0070E4C8[];
extern TimeoutConstants sNpcMobmanTimeouts;
extern u8 data_0070E52C[];
extern u8 data_0070E538[];
extern u8 data_0070E544[];
extern u8 data_0070E550[];
extern u8 data_0070E55C[];
extern u8 data_0070E568[];
extern TimeoutConstants sObjIceRodTimeouts;
extern TimeoutConstants sObjIcicleTimeouts;
extern TimeoutConstants sObjKinStaTimeouts;
extern TimeoutConstants sObjMedusaTimeouts;
extern TimeoutConstants sObjWinderTimeouts;
extern TimeoutConstants sPlayerObjectMgrTimeouts;
extern TimeoutConstants sTimeouts_00713170;
extern TimeoutConstants sTimeouts_00713310;
extern TimeoutConstants sTimeouts_00713330;
extern TimeoutConstants sTimeouts_007138C0;
extern TimeoutConstants sTimeouts_007142D0;
extern TimeoutConstants sTimeouts_00714700;
extern TimeoutConstants sTimeouts_00714750;
extern s32 data_00714A60;
extern s32 data_00714A64;
extern PackedColor sBlackU8;
extern PackedColor sGrayU8;
extern PackedColor sWhiteU8;
extern PackedColor sRedU8;
extern PackedColor sGreenU8;
extern PackedColor sBlueU8;
extern PackedColor sYellowU8;
extern PackedColor sMagentaU8;
extern PackedColor sCyanU8;
extern TimeoutConstants sColorTimeouts;
extern TimeoutConstants sTimeouts_00715970;
extern u8 data_00716129;
extern TimeoutConstants sTimeouts_007161B8;
extern TimeoutConstants sTimeouts_00716518;
extern s32 data_007258E4;
extern ActionSlotNames sAreaSwitchCubeActionSlotNames;
extern u8 data_0072F5C4[];
extern ActorProfile sAreaSwitchCubeProfile;
extern ActionSlotNames sAreaSwitchSphereActionSlotNames;
extern u8 data_0072F82C[];
extern ActorProfile sAreaSwitchSphereProfile;
extern ActionSlotNames sAreaSwitchCylinderActionSlotNames;
extern u8 data_0072FA94[];
extern ActorProfile sAreaSwitchCylinderProfile;
extern ActionSlotNames sAreaSwitchCheckActionSlotNames;
extern u8 data_0072FCFC[];
extern ActorProfile sAreaSwitchCheckProfile;
extern ActionSlotNames sEnemyCoppiActionSlotNames;
extern u8 data_00738D78[];
extern ActorProfile sEnemyCoppiProfile;
extern u8 data_00738FDC[];
extern u8 data_00738FE4[];
extern u8 data_00738FEC[];
extern u8 data_00738FF4[];
extern u8 data_00738FFC[];
extern u8 data_00739004[];
extern u8 data_0073900C[];
extern ActionSlotNames sEnemyGibdoActionSlotNames;
extern u8 data_0073BD90[];
extern ActorProfile sEnemyGibdoProfile;
extern u8 data_0073BFF4[];
extern u8 data_0073BFFC[];
extern u8 data_0073C004[];
extern u8 data_0073C00C[];
extern u8 data_0073C014[];
extern u8 data_0073C01C[];
extern u8 data_0073C024[];
extern u8 data_0073C02C[];
extern ActionSlotNames sEnemyGiiboActionSlotNames;
extern u8 data_0073C094[];
extern ActorProfile sEnemyGiiboProfile;
extern u8 data_0073C2F8[];
extern u8 data_0073C300[];
extern u8 data_0073C308[];
extern u8 data_0073C310[];
extern u8 data_0073C318[];
extern u8 data_0073C320[];
extern u8 data_0073C328[];
extern u8 data_0073C330[];
extern ActionSlotNames sEnemyGoozeActionSlotNames;
extern u8 data_0073C38C[];
extern ActorProfile sEnemyGoozeProfile;
extern ActionSlotNames sEnemyGeezeActionSlotNames;
extern u8 data_0073C5F4[];
extern ActorProfile sEnemyGeezeProfile;
extern u8 data_0073C858[];
extern u8 data_0073C860[];
extern u8 data_0073C868[];
extern u8 data_0073C870[];
extern u8 data_0073C878[];
extern u8 data_0073C880[];
extern u8 data_0073C888[];
extern u8 data_0073C890[];
extern ActionSlotNames sEnemyHinoxActionSlotNames;
extern u8 data_0073D650[];
extern ActorProfile sEnemyHinoxProfile;
extern ActionSlotNames sEnemyIceHinoxActionSlotNames;
extern u8 data_0073D8B8[];
extern ActorProfile sEnemyIceHinoxProfile;
extern u8 data_0073DB1C[];
extern u8 data_0073DB24[];
extern u8 data_0073DB2C[];
extern u8 data_0073DB34[];
extern u8 data_0073DB3C[];
extern u8 data_0073DB44[];
extern u8 data_0073DB4C[];
extern u8 data_0073DB54[];
extern u8 data_0073DB5C[];
extern u8 data_0073DB64[];
extern u8 data_0073DB6C[];
extern u8 data_0073DB74[];
extern u8 data_0073DB7C[];
extern u8 data_0073DB84[];
extern ActionSlotNames sEnemyHoverActionSlotNames;
extern u8 data_0073E7B4[];
extern ActorProfile sEnemyHoverProfile;
extern u8 data_0073EA18[];
extern u8 data_0073EA20[];
extern u8 data_0073EA28[];
extern u8 data_0073EA30[];
extern ActionSlotNames sEnemyKeeseActionSlotNames;
extern u8 data_00740128[];
extern ActorProfile sEnemyKeeseProfile;
extern ActionSlotNames sEnemyChasupaActionSlotNames;
extern u8 data_00740390[];
extern ActorProfile sEnemyChasupaProfile;
extern u8 data_007405F4[];
extern u8 data_007405FC[];
extern u8 data_00740604[];
extern u8 data_0074060C[];
extern ActionSlotNames sEnemyLynelActionSlotNames;
extern u8 data_00741AF4[];
extern ActorProfile sEnemyLynelProfile;
extern u8 data_00741D58[];
extern u8 data_00741D60[];
extern u8 data_00741D68[];
extern u8 data_00741D70[];
extern u8 data_00741D78[];
extern u8 data_00741D80[];
extern u8 data_00741D88[];
extern u8 data_00741D90[];
extern u8 data_00741D98[];
extern u8 data_00741DA0[];
extern u8 data_00741DA8[];
extern u8 data_00741DB0[];
extern u8 data_00741DB8[];
extern ActionSlotNames sEnemyPametActionSlotNames;
extern u8 data_00743904[];
extern ActorProfile sEnemyPametProfile;
extern u8 data_00743B68[];
extern u8 data_00743B70[];
extern u8 data_00743B78[];
extern u8 data_00743B80[];
extern u8 data_00743B88[];
extern u8 data_00743B90[];
extern u8 data_00743B98[];
extern u8 data_00743BA0[];
extern ActionSlotNames sEnemyPeaceActionSlotNames;
extern u8 data_00743ED4[];
extern ActorProfile sEnemyPeaceProfile;
extern ActionSlotNames sEnemyGooActionSlotNames;
extern u8 data_0074413C[];
extern ActorProfile sEnemyGooProfile;
extern u8 data_007443A0[];
extern u8 data_007443A8[];
extern u8 data_007443B0[];
extern u8 data_007443B8[];
extern u8 data_007443C0[];
extern u8 data_007443C8[];
extern ActionSlotNames sMojBeamosActionSlotNames;
extern u8 data_0075024C[];
extern ActorProfile sMojBeamosProfile;
extern ActionSlotNames sMojLavaUpActionSlotNames;
extern u8 data_007599DC[];
extern ActorProfile sMojLavaUpProfile;
extern u8 data_00759C40[];
extern u8 data_00759C50[];
extern u8 data_00759C58[];
extern ActionSlotNames sMojPebbleLightActionSlotNames;
extern u8 data_0075A8EC[];
extern ActorProfile sMojPebbleLightProfile;
extern ActionSlotNames sMojPebbleDarkActionSlotNames;
extern u8 data_0075AB54[];
extern ActorProfile sMojPebbleDarkProfile;
extern ActionSlotNames sMojSeesawActionSlotNames;
extern u8 data_0075D2A8[];
extern ActorProfile sMojSeesawProfile;
extern u8 data_0075D50C[];
extern ActionSlotNames sMapDungeonActionSlotNames;
extern u8 data_0076674C[];
extern ActorProfile sMapDungeonProfile;
extern ActionSlotNames sMapSurfaceRoomActionSlotNames;
extern u8 data_0076807C[];
extern ActorProfile sMapSurfaceRoomProfile;
extern ActionSlotNames sMapSurfaceFloorActionSlotNames;
extern u8 data_007682E4[];
extern ActorProfile sMapSurfaceFloorProfile;
extern ActionSlotNames sMapSurfaceFixedActionSlotNames;
extern u8 data_0076854C[];
extern ActorProfile sMapSurfaceFixedProfile;
extern ActionSlotNames sNpcDanpeiActionSlotNames;
extern u8 data_00771A40[];
extern ActorProfile sNpcDanpeiProfile;
extern u8 data_00771CA4[];
extern u8 data_00771CAC[];
extern u8 data_00771CB4[];
extern ActionSlotNames sNpcKinStaActionSlotNames;
extern u8 data_007757B0[];
extern ActorProfile sNpcKinStaProfile;
extern u8 data_00775A14[];
extern u8 data_00775A1C[];
extern u8 data_00775A24[];
extern ActionSlotNames sNpcMediumActionSlotNames;
extern u8 data_00775FEC[];
extern ActorProfile sNpcMediumProfile;
extern u8 data_00776250[];
extern u8 data_00776258[];
extern u8 data_00776260[];
extern ActionSlotNames sNpcMobmanActionSlotNames;
extern u8 data_007767E8[];
extern ActorProfile sNpcMobmanProfile;
extern u8 data_00776A4C[];
extern u8 data_00776A54[];
extern u8 data_00776A5C[];
extern u8 data_007889C4[];
extern u8 data_007889CC[];
extern u8 data_007889D4[];
extern u8 data_007889DC[];
extern u8 data_007889E4[];
extern u8 data_007889EC[];
extern u8 data_007889F4[];
extern u8 data_007889FC[];
extern u8 data_00788A04[];
extern u8 data_00788A0C[];
extern u8 data_00788A14[];
extern u8 data_00788A1C[];
extern u8 data_00788A24[];
extern u8 data_00788A2C[];
extern u8 data_00788A34[];
extern u8 data_00788A3C[];
extern u8 data_00788A44[];
extern u8 data_00788A4C[];
extern u8 data_00788A54[];
extern u8 data_00788A5C[];
extern u8 data_00788A64[];
extern u8 data_00788A6C[];
extern u8 data_00788A74[];
extern u8 data_00788A7C[];
extern u8 data_00788A84[];
extern u8 data_00788A8C[];
extern u8 data_00788A94[];
extern u8 data_00788A9C[];
extern u8 data_00788AA4[];
extern u8 data_00788AAC[];
extern u8 data_00788AB4[];
extern ActionSlotNames sObjIceRodActionSlotNames;
extern u8 data_00788AC8[];
extern ActorProfile sObjIceRodProfile;
extern ActionSlotNames sObjIcicleActionSlotNames;
extern u8 data_00788D30[];
extern ActorProfile sObjIcicleProfile;
extern ActionSlotNames sObjKinStaActionSlotNames;
extern u8 data_00789960[];
extern ActorProfile sObjKinStaProfile;
extern u8 data_00789BC4[];
extern u8 data_00789BCC[];
extern u8 data_00789BD4[];
extern u8 data_00789BE4[];
extern u8 data_00789BEC[];
extern u8 data_00789BF4[];
extern u8 data_00789BFC[];
extern u8 data_00789C04[];
extern u8 data_00789C0C[];
extern u8 data_00789C14[];
extern u8 data_00789C1C[];
extern u8 data_00789C24[];
extern u8 data_00789C2C[];
extern u8 data_00789C3C[];
extern ActionSlotNames sObjMedusaActionSlotNames;
extern u8 data_0078C9C0[];
extern ActorProfile sObjMedusaProfile;
extern ActionSlotNames sObjWinderActionSlotNames;
extern u8 data_00795910[];
extern ActorProfile sObjWinderProfile;
extern u8 data_0079C30C[];
extern u8 data_0079C314[];
extern u8 data_0079C31C[];
extern u8 data_0079C8C4[];
extern u8 data_0079C8CC[];
extern u8 data_0079C8D4[];
extern sead::Color4f sGray;
extern sead::Color4f sRed;
extern sead::Color4f sGreen;
extern sead::Color4f sBlue;
extern sead::Color4f sYellow;
extern sead::Color4f sMagenta;
extern sead::Color4f sCyan;

void initMojBeamosStatics()
{
    sMojBeamosTimeouts.mInfiniteLow = -1;
    sMojBeamosTimeouts.mInfiniteHigh = -1;
    sMojBeamosTimeouts.mZeroLow = 0;
    sMojBeamosTimeouts.mZeroHigh = 0;
    sMojBeamosActionSlotNames.mPtrNum = 0;
    sMojBeamosActionSlotNames.mPtrNumMax = 5;
    sMojBeamosActionSlotNames.mPtrs = (void**)data_0075024C;
    new ((void*)&sMojBeamosProfile) ActorProfile((s32)&createMojBeamos, cActorId_MojBeamos, "MojBeamos", (sead::PtrArrayImpl*)&sMojBeamosActionSlotNames, "\203\162\203\200" /* ビム */, NULL);
    new ((void*)sMojBeamosAnimNames) sead::SafeString("EfBeam");
    new ((void*)sMojBeamosMaterialAnimNames) sead::SafeString("EfBeam");
    sMojBeamosBeamAngle = degToAngle(10.0f);
    sMojBeamosBeamLag = degToAngle(30.0f);
}

void initMojLavaUpStatics()
{
    sMojLavaUpTimeouts.mInfiniteLow = -1;
    sMojLavaUpTimeouts.mInfiniteHigh = -1;
    sMojLavaUpTimeouts.mZeroLow = 0;
    sMojLavaUpTimeouts.mZeroHigh = 0;
    new ((void*)sMojLavaUpAnimNames) sead::SafeString("up");
    new ((void*)data_00759C40) sead::SafeString("down");
    new ((void*)sMojLavaUpMaterialAnimNames) sead::SafeString("lava");
    new ((void*)data_00759C50) sead::SafeString("solid_on");
    new ((void*)data_00759C58) sead::SafeString("solid_off");
    sMojLavaUpSize.x = 2.0f;
    sMojLavaUpSize.y = 5.5f;
    sMojLavaUpSize.z = 2.0f;
    sMojLavaUpHitSize.x = 1.9f;
    sMojLavaUpHitSize.y = 5.5f;
    sMojLavaUpHitSize.z = 1.9f;
    sMojLavaUpTallSize.x = 2.0f;
    sMojLavaUpTallSize.y = 8.6f;
    sMojLavaUpTallSize.z = 2.0f;
    sMojLavaUpShapeOffset.x = 0.0f;
    sMojLavaUpShapeOffset.y = -0.5f;
    sMojLavaUpShapeOffset.z = 0.0f;
    sMojLavaUpActionSlotNames.mPtrNum = 0;
    sMojLavaUpActionSlotNames.mPtrNumMax = 5;
    sMojLavaUpActionSlotNames.mPtrs = (void**)data_007599DC;
    new ((void*)&sMojLavaUpProfile) ActorProfile((s32)&createMojLavaUp, cActorId_MojLavaUp, "MojLavaUp", (sead::PtrArrayImpl*)&sMojLavaUpActionSlotNames, "\225\254\202\253\217\343\202\252\202\351\203\175\203\117\203\175" /* 噴き上がるマグマ */, NULL);
}

void initMojPebbleStatics()
{
    sMojPebbleTimeouts.mInfiniteLow = -1;
    sMojPebbleTimeouts.mInfiniteHigh = -1;
    sMojPebbleTimeouts.mZeroLow = 0;
    sMojPebbleTimeouts.mZeroHigh = 0;
    new ((void*)sMojPebbleLightMaterialAnimNames) sead::SafeString("Water_Field");
    sMojPebbleLightActionSlotNames.mPtrNumMax = 5;
    sMojPebbleLightActionSlotNames.mPtrs = (void**)data_0075A8EC;
    sMojPebbleLightActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojPebbleLightProfile) ActorProfile((s32)&createMojPebble, cActorId_MojPebbleLight, "MojPebbleLight", (sead::PtrArrayImpl*)&sMojPebbleLightActionSlotNames, "\217\254\220\316\201\151\214\365) " /* 小石（光)  */, NULL);
    sMojPebbleDarkActionSlotNames.mPtrNumMax = 5;
    sMojPebbleDarkActionSlotNames.mPtrs = (void**)data_0075AB54;
    sMojPebbleDarkActionSlotNames.mPtrNum = 0;
    new ((void*)&sMojPebbleDarkProfile) ActorProfile((s32)&createMojPebble, cActorId_MojPebbleDark, "MojPebbleDark", (sead::PtrArrayImpl*)&sMojPebbleDarkActionSlotNames, "\217\254\220\316\201\151\210\305) " /* 小石（闇)  */, NULL);
}

void initMojSeesawStatics()
{
    sMojSeesawTimeouts.mInfiniteLow = -1;
    sMojSeesawTimeouts.mInfiniteHigh = -1;
    sMojSeesawTimeouts.mZeroLow = 0;
    sMojSeesawTimeouts.mZeroHigh = 0;
    new ((void*)sMojSeesawMaterialAnimNames) sead::SafeString("fire");
    new ((void*)data_0075D50C) sead::SafeString("ice");
    sMojSeesawShapeOffset.x = 0.0f;
    sMojSeesawShapeOffset.y = 2.0f;
    sMojSeesawShapeOffset.z = 0.0f;
    data_0075D528 = 2.0f;
    sMojSeesawShapeSize.x = 10.0f;
    (f32&)data_0075D524 = 1.0f;
    sMojSeesawHitShapeOffset.x = 0.0f;
    sMojSeesawHitShapeOffset.y = 2.8f;
    sMojSeesawHitShapeOffset.z = 0.0f;
    sMojSeesawHitShapeSize.x = 10.0f;
    (f32&)data_0075D53C = 0.8f;
    data_0075D540 = 2.0f;
    sMojSeesawTiltAngle = degToAngle(30.8f);
    s32 tenthDegree = degToAngle(0.1f);
    sMojSeesawTiltSpeedMax = tenthDegree;
    sMojSeesawTiltSpeedMin = degToAngle(1.5f);
    sMojSeesawBounceAngle = degToAngle(25.0f);
    sMojSeesawBounceSpeedMax = tenthDegree;
    sMojSeesawBounceSpeedMin = degToAngle(1.0f);
    sMojSeesawShakeSpeed = degToAngle(75.0f);
    sMojSeesawActionSlotNames.mPtrNum = 0;
    sMojSeesawActionSlotNames.mPtrNumMax = 5;
    sMojSeesawActionSlotNames.mPtrs = (void**)data_0075D2A8;
    new ((void*)&sMojSeesawProfile) ActorProfile((s32)&createMojSeesaw, cActorId_MojSeesaw, "MojSeesaw", (sead::PtrArrayImpl*)&sMojSeesawActionSlotNames, "\203\126\201\133\203\134\201\133\203\212\203\164\203\147" /* シーソーリフト */, NULL);
}

void initTimeouts_005A21D8()
{
    sTimeouts_0070D810.mInfiniteLow = -1;
    sTimeouts_0070D810.mInfiniteHigh = -1;
    sTimeouts_0070D810.mZeroLow = 0;
    sTimeouts_0070D810.mZeroHigh = 0;
}

void initNpcDanpeiStatics()
{
    sNpcDanpeiTimeouts.mInfiniteLow = -1;
    sNpcDanpeiTimeouts.mInfiniteHigh = -1;
    sNpcDanpeiTimeouts.mZeroLow = 0;
    sNpcDanpeiTimeouts.mZeroHigh = 0;
    new ((void*)sNpcDanpeiArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00771CA4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00771CAC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00771CB4) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcDanpeiAnimTable) sead::SafeString("wait");
    new ((void*)data_0070DC0C) sead::SafeString("talk");
    new ((void*)data_0070DC18) sead::SafeString("step");
    new ((void*)data_0070DC24) sead::SafeString("walk");
    new ((void*)data_0070DC30) sead::SafeString("run");
    new ((void*)data_0070DC3C) sead::SafeString("open");
    new ((void*)data_0070DC48) sead::SafeString("fear_wait");
    new ((void*)data_0070DC54) sead::SafeString("fear_talk");
    sNpcDanpeiParam.mWalkSpeed = 0.026f;
    sNpcDanpeiParam.mScale = 1.0f;
    sNpcDanpeiParam.mLookTurnMin = 1.5f;
    sNpcDanpeiParam.mLookTurnMax = 5.0f;
    sNpcDanpeiParam.mLookDistance = 3.0f;
    sNpcDanpeiParam.mInteractRadius = 0.8f;
    sNpcDanpeiParam.mBlendFrames = 0xF;
    sNpcDanpeiParam.mLookAngle = 0x5F;
    sNpcDanpeiParam.mTalkAngle = 0xB4;
    sNpcDanpeiParam.mCameraPitch = 0xEE;
    sNpcDanpeiParam.mMinHeadPitch = 0xEC;
    sNpcDanpeiParam.mMaxHeadPitch = 0xF;
    sNpcDanpeiParam.mMaxHeadYaw = 0x28;
    sNpcDanpeiParam.mMaxSpineYaw = 0x14;
    sNpcDanpeiActionSlotNames.mPtrNum = 0;
    sNpcDanpeiActionSlotNames.mPtrNumMax = 5;
    sNpcDanpeiActionSlotNames.mPtrs = (void**)data_00771A40;
    new ((void*)&sNpcDanpeiProfile) ActorProfile((s32)&createNpcDanpei, cActorId_NpcDanpei, "NpcDanpei", (sead::PtrArrayImpl*)&sNpcDanpeiActionSlotNames, "\203\137\203\223\203\171\203\103\201\151\214\365\201\152" /* ダンペイ（光） */, NULL);
}

void initNpcKinStaStatics()
{
    sNpcKinStaTimeouts.mInfiniteLow = -1;
    sNpcKinStaTimeouts.mInfiniteHigh = -1;
    sNpcKinStaTimeouts.mZeroLow = 0;
    sNpcKinStaTimeouts.mZeroHigh = 0;
    new ((void*)sNpcKinStaArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00775A14) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00775A1C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00775A24) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcKinStaAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E2F4) sead::SafeString("talk");
    new ((void*)data_0070E300) sead::SafeString("step");
    new ((void*)data_0070E30C) sead::SafeString("walk");
    sNpcKinStaParam.mWalkSpeed = 0.02f;
    sNpcKinStaParam.mScale = 1.0f;
    sNpcKinStaParam.mLookTurnMin = 1.5f;
    sNpcKinStaParam.mLookTurnMax = 5.0f;
    sNpcKinStaParam.mLookDistance = 3.0f;
    sNpcKinStaParam.mInteractRadius = 2.5f;
    sNpcKinStaParam.mBlendFrames = 0xA;
    sNpcKinStaParam.mLookAngle = 0x5F;
    sNpcKinStaParam.mTalkAngle = 0xB4;
    sNpcKinStaParam.mCameraPitch = 0xEE;
    sNpcKinStaParam.mMinHeadPitch = 0xEC;
    sNpcKinStaParam.mMaxHeadPitch = 0xF;
    sNpcKinStaParam.mMaxHeadYaw = 1;
    sNpcKinStaParam.mMaxSpineYaw = 1;
    sNpcKinStaActionSlotNames.mPtrNum = 0;
    sNpcKinStaActionSlotNames.mPtrNumMax = 5;
    sNpcKinStaActionSlotNames.mPtrs = (void**)data_007757B0;
    new ((void*)&sNpcKinStaProfile) ActorProfile((s32)&createNpcKinSta, cActorId_NpcKinSta, "NpcKinSta", (sead::PtrArrayImpl*)&sNpcKinStaActionSlotNames, "NPC\203\114\203\223\203\130\203\136" /* NPCキンスタ */, NULL);
}

void initNpcMediumStatics()
{
    sNpcMediumTimeouts.mInfiniteLow = -1;
    sNpcMediumTimeouts.mInfiniteHigh = -1;
    sNpcMediumTimeouts.mZeroLow = 0;
    sNpcMediumTimeouts.mZeroHigh = 0;
    new ((void*)sNpcMediumArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00776250) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00776258) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00776260) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcMediumSubModelAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E444) sead::SafeString("talk");
    new ((void*)data_0070E450) sead::SafeString("step");
    new ((void*)data_0070E45C) sead::SafeString("walk");
    new ((void*)data_0070E468) sead::SafeString("wait_angry");
    new ((void*)data_0070E474) sead::SafeString("attack");
    new ((void*)data_0070E480) sead::SafeString("attack_wait");
    new ((void*)data_0070E48C) sead::SafeString("carry");
    new ((void*)data_0070E498) sead::SafeString("carry_wait");
    new ((void*)data_0070E4A4) sead::SafeString("catch");
    new ((void*)data_0070E4B0) sead::SafeString("down");
    new ((void*)data_0070E4BC) sead::SafeString("stand_up");
    new ((void*)data_0070E4C8) sead::SafeString("talk_angry");
    new ((void*)&sNpcMediumHandJointName) sead::SafeString("wrist_r");
    sNpcMediumParam.mWalkSpeed = 0.15f;
    sNpcMediumParam.mScale = 1.0f;
    sNpcMediumParam.mLookTurnMin = 1.5f;
    sNpcMediumParam.mLookTurnMax = 5.0f;
    sNpcMediumParam.mLookDistance = 3.0f;
    sNpcMediumParam.mInteractRadius = 1.5f;
    sNpcMediumParam.mBlendFrames = 0x12;
    sNpcMediumParam.mLookAngle = 0x5F;
    sNpcMediumParam.mTalkAngle = 0xB4;
    sNpcMediumParam.mCameraPitch = -0x16;
    sNpcMediumParam.mMinHeadPitch = -0x2D;
    sNpcMediumParam.mMaxHeadPitch = 0xF;
    sNpcMediumParam.mMaxHeadYaw = 0x1E;
    sNpcMediumParam.mMaxSpineYaw = 0x14;
    sNpcMediumCameraTarget.x = 0.0f;
    sNpcMediumCameraTarget.y = 0.0f;
    sNpcMediumCameraTarget.z = -29.0f;
    sNpcMediumActionSlotNames.mPtrNum = 0;
    sNpcMediumActionSlotNames.mPtrNumMax = 5;
    sNpcMediumActionSlotNames.mPtrs = (void**)data_00775FEC;
    new ((void*)&sNpcMediumProfile) ActorProfile((s32)&createNpcMedium, cActorId_NpcMedium, "NpcMedium", (sead::PtrArrayImpl*)&sNpcMediumActionSlotNames, "NPC\203\201\203\146\203\102\203\105\203\200" /* NPCメディウム */, NULL);
}

void initNpcMobmanStatics()
{
    sNpcMobmanTimeouts.mInfiniteLow = -1;
    sNpcMobmanTimeouts.mInfiniteHigh = -1;
    sNpcMobmanTimeouts.mZeroLow = 0;
    sNpcMobmanTimeouts.mZeroHigh = 0;
    new ((void*)sNpcMobmanArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00776A4C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00776A54) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00776A5C) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcMobmanAnimTable) sead::SafeString("wait");
    new ((void*)data_0070E52C) sead::SafeString("talk");
    new ((void*)data_0070E538) sead::SafeString("step");
    new ((void*)data_0070E544) sead::SafeString("walk");
    new ((void*)data_0070E550) sead::SafeString("surpriseA");
    new ((void*)data_0070E55C) sead::SafeString("wind");
    new ((void*)data_0070E568) sead::SafeString("run");
    sNpcMobmanParam.mWalkSpeed = 0.04f;
    sNpcMobmanParam.mScale = 1.0f;
    sNpcMobmanParam.mLookTurnMin = 1.5f;
    sNpcMobmanParam.mLookTurnMax = 5.0f;
    sNpcMobmanParam.mLookDistance = 3.0f;
    sNpcMobmanParam.mInteractRadius = 1.2f;
    sNpcMobmanParam.mBlendFrames = 0xA;
    sNpcMobmanParam.mLookAngle = 0x5F;
    sNpcMobmanParam.mTalkAngle = 0xB4;
    sNpcMobmanParam.mCameraPitch = 0xEE;
    sNpcMobmanParam.mMinHeadPitch = 0xEC;
    sNpcMobmanParam.mMaxHeadPitch = 0xF;
    sNpcMobmanParam.mMaxHeadYaw = 0x32;
    sNpcMobmanParam.mMaxSpineYaw = 0x1E;
    sNpcMobmanActionSlotNames.mPtrNum = 0;
    sNpcMobmanActionSlotNames.mPtrNumMax = 5;
    sNpcMobmanActionSlotNames.mPtrs = (void**)data_007767E8;
    new ((void*)&sNpcMobmanProfile) ActorProfile((s32)&createNpcMobman, cActorId_NpcMobman, "NpcMobman", (sead::PtrArrayImpl*)&sNpcMobmanActionSlotNames, "\224\304\227\160\222\152\220\253" /* 汎用男性 */, NULL);
}

void initObjIceRodStatics()
{
    sObjIceRodTimeouts.mInfiniteLow = -1;
    sObjIceRodTimeouts.mInfiniteHigh = -1;
    sObjIceRodTimeouts.mZeroLow = 0;
    sObjIceRodTimeouts.mZeroHigh = 0;
    new ((void*)sObjIceRodItemNames) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_007889C4) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_007889CC) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_007889D4) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_007889DC) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_007889E4) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_007889EC) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_007889F4) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_007889FC) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00788A04) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00788A0C) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00788A14) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00788A1C) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00788A24) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00788A2C) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00788A34) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00788A3C) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00788A44) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00788A4C) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00788A54) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00788A5C) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00788A64) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00788A6C) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00788A74) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00788A7C) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00788A84) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00788A8C) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00788A94) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00788A9C) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00788AA4) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00788AAC) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00788AB4) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sIcicleOffsetsStraight[0].mSide = -1.0f;
    sIcicleOffsetsStraight[0].mFront = 0.0f;
    sIcicleOffsetsStraight[1].mSide = 1.0f;
    sIcicleOffsetsStraight[1].mFront = 0.0f;
    sIcicleOffsetsStraight[2].mSide = -1.0f;
    sIcicleOffsetsStraight[2].mFront = 2.0f;
    sIcicleOffsetsStraight[3].mSide = 1.0f;
    sIcicleOffsetsStraight[3].mFront = 2.0f;
    sIcicleOffsetsDiagonal[0].mSide = 0.0f;
    sIcicleOffsetsDiagonal[0].mFront = 0.0f;
    sIcicleOffsetsDiagonal[1].mSide = 0.0f;
    sIcicleOffsetsDiagonal[1].mFront = 2.0f;
    sIcicleOffsetsDiagonal[2].mSide = 2.0f;
    sIcicleOffsetsDiagonal[2].mFront = 0.0f;
    sIcicleOffsetsDiagonal[3].mSide = 2.0f;
    sIcicleOffsetsDiagonal[3].mFront = 2.0f;
    sObjIceRodActionSlotNames.mPtrNum = 0;
    sObjIceRodActionSlotNames.mPtrNumMax = 5;
    sObjIceRodActionSlotNames.mPtrs = (void**)data_00788AC8;
    new ((void*)&sObjIceRodProfile) ActorProfile((s32)&createObjIceRod, cActorId_ObjIceRod, "ObjIceRod", (sead::PtrArrayImpl*)&sObjIceRodActionSlotNames, "\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */, NULL);
}

void initObjIcicleStatics()
{
    sObjIcicleTimeouts.mInfiniteLow = -1;
    sObjIcicleTimeouts.mInfiniteHigh = -1;
    sObjIcicleTimeouts.mZeroLow = 0;
    sObjIcicleTimeouts.mZeroHigh = 0;
    sObjIcicleActionSlotNames.mPtrNum = 0;
    sObjIcicleActionSlotNames.mPtrNumMax = 5;
    sObjIcicleActionSlotNames.mPtrs = (void**)data_00788D30;
    new ((void*)&sObjIcicleProfile) ActorProfile((s32)&createObjIcicle, cActorId_ObjIcicle, "ObjIcicle", (sead::PtrArrayImpl*)&sObjIcicleActionSlotNames, "\202\302\202\347\202\347" /* つらら */, NULL);
}

void initObjKinStaStatics()
{
    sObjKinStaTimeouts.mInfiniteLow = -1;
    sObjKinStaTimeouts.mInfiniteHigh = -1;
    sObjKinStaTimeouts.mZeroLow = 0;
    sObjKinStaTimeouts.mZeroHigh = 0;
    new ((void*)sObjKinStaArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00789BC4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00789BCC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00789BD4) sead::SafeString("N_ArrowR_00");
    new ((void*)sObjKinStaAnimNames) sead::SafeString("wait");
    new ((void*)data_00789BE4) sead::SafeString("bound");
    new ((void*)data_00789BEC) sead::SafeString("struggle");
    new ((void*)data_00789BF4) sead::SafeString("guard");
    new ((void*)data_00789BFC) sead::SafeString("guard_hand");
    new ((void*)data_00789C04) sead::SafeString("bound_tornado");
    new ((void*)data_00789C0C) sead::SafeString("bound_struggle");
    new ((void*)data_00789C14) sead::SafeString("absorb");
    new ((void*)data_00789C1C) sead::SafeString("absorb_player");
    new ((void*)data_00789C24) sead::SafeString("walk");
    new ((void*)data_00789C2C) sead::SafeString("walk_jump");
    new ((void*)sObjKinStaMaterialAnimNames) sead::SafeString("absorb");
    new ((void*)data_00789C3C) sead::SafeString("absorb_player");
    new ((void*)sObjKinStaWaterAnimNames) sead::SafeString("KinStaWater");
    new ((void*)sObjKinStaWaterMaterialAnimNames) sead::SafeString("KinStaWater");
    sObjKinStaActionSlotNames.mPtrNum = 0;
    sObjKinStaActionSlotNames.mPtrNumMax = 5;
    sObjKinStaActionSlotNames.mPtrs = (void**)data_00789960;
    new ((void*)&sObjKinStaProfile) ActorProfile((s32)&createObjKinSta, cActorId_ObjKinSta, "ObjKinSta", (sead::PtrArrayImpl*)&sObjKinStaActionSlotNames, "\203\114\203\223\203\130\203\136" /* キンスタ */, NULL);
}

void initObjMedusaStatics()
{
    sObjMedusaTimeouts.mInfiniteLow = -1;
    sObjMedusaTimeouts.mInfiniteHigh = -1;
    sObjMedusaTimeouts.mZeroLow = 0;
    sObjMedusaTimeouts.mZeroHigh = 0;
    sObjMedusaShotOffset.x = 0.0f;
    sObjMedusaShotOffset.y = 1.5f;
    sObjMedusaShotOffset.z = 0.0f;
    sObjMedusaShakeSpeed = degToAngle(75.0f);
    sObjMedusaActionSlotNames.mPtrNum = 0;
    sObjMedusaActionSlotNames.mPtrNumMax = 5;
    sObjMedusaActionSlotNames.mPtrs = (void**)data_0078C9C0;
    new ((void*)&sObjMedusaProfile) ActorProfile((s32)&createObjMedusa, cActorId_ObjMedusa, "ObjMedusa", (sead::PtrArrayImpl*)&sObjMedusaActionSlotNames, "\203\201\203\146\203\205\201\133\203\124\212\342" /* メデューサ岩 */, NULL);
}

void initObjWinderStatics()
{
    sObjWinderTimeouts.mInfiniteLow = -1;
    sObjWinderTimeouts.mInfiniteHigh = -1;
    sObjWinderTimeouts.mZeroLow = 0;
    sObjWinderTimeouts.mZeroHigh = 0;
    sObjWinderActionSlotNames.mPtrNum = 0;
    sObjWinderActionSlotNames.mPtrNumMax = 5;
    sObjWinderActionSlotNames.mPtrs = (void**)data_00795910;
    new ((void*)&sObjWinderProfile) ActorProfile((s32)&createObjWinder, cActorId_ObjWinder, "ObjWinder", (sead::PtrArrayImpl*)&sObjWinderActionSlotNames, "\203\217\203\103\203\223\203\137\201\133" /* ワインダー */, NULL);
}

void initPlayerObjectMgrStatics()
{
    sPlayerObjectMgrTimeouts.mInfiniteLow = -1;
    sPlayerObjectMgrTimeouts.mInfiniteHigh = -1;
    sPlayerObjectMgrTimeouts.mZeroLow = 0;
    sPlayerObjectMgrTimeouts.mZeroHigh = 0;
}

void initTimeouts_005A36D0()
{
    sTimeouts_00713170.mInfiniteLow = -1;
    sTimeouts_00713170.mInfiniteHigh = -1;
    sTimeouts_00713170.mZeroLow = 0;
    sTimeouts_00713170.mZeroHigh = 0;
}

void initTimeouts_005A36FC()
{
    sTimeouts_00713310.mInfiniteLow = -1;
    sTimeouts_00713310.mInfiniteHigh = -1;
    sTimeouts_00713310.mZeroLow = 0;
    sTimeouts_00713310.mZeroHigh = 0;
}

void initTimeouts_005A3728()
{
    sTimeouts_00713330.mInfiniteLow = -1;
    sTimeouts_00713330.mInfiniteHigh = -1;
    sTimeouts_00713330.mZeroLow = 0;
    sTimeouts_00713330.mZeroHigh = 0;
}

void initArrowPaneNames34()
{
    sTimeouts_007138C0.mInfiniteLow = -1;
    sTimeouts_007138C0.mInfiniteHigh = -1;
    sTimeouts_007138C0.mZeroLow = 0;
    sTimeouts_007138C0.mZeroHigh = 0;
    new ((void*)sArrowPaneNames34) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C30C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C314) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C31C) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initArrowPaneNames26()
{
    sTimeouts_007142D0.mInfiniteLow = -1;
    sTimeouts_007142D0.mInfiniteHigh = -1;
    sTimeouts_007142D0.mZeroLow = 0;
    sTimeouts_007142D0.mZeroHigh = 0;
    new ((void*)sArrowPaneNames26) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C8C4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C8CC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C8D4) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initTimeouts_005A38B4()
{
    sTimeouts_00714700.mInfiniteLow = -1;
    sTimeouts_00714700.mInfiniteHigh = -1;
    sTimeouts_00714700.mZeroLow = 0;
    sTimeouts_00714700.mZeroHigh = 0;
}

void initTimeouts_005A38E0()
{
    sTimeouts_00714750.mInfiniteLow = -1;
    sTimeouts_00714750.mInfiniteHigh = -1;
    sTimeouts_00714750.mZeroLow = 0;
    sTimeouts_00714750.mZeroHigh = 0;
}

void initTimeouts_005A390C()
{
    sTimeouts_007161B8.mInfiniteLow = -1;
    sTimeouts_007161B8.mInfiniteHigh = -1;
    sTimeouts_007161B8.mZeroLow = 0;
    sTimeouts_007161B8.mZeroHigh = 0;
}

void func_005A3938()
{
    sTypeInfo_00716480 = 0;
}

void func_005A394C()
{
    data_007258E4 = -1;
}

// Where the video memory begins, for the graphics chip: in units of 8 bytes, as its registers take the addresses of vertices.
void initVramBaseStatics()
{
    sVramStartAddress8 = (u32)nngxGetPhysicalAddr((void*)nn::gxlow::getVramStartAddress(0x20000)) >> 3;
}

void initPartsTypeInfoStatics()
{
    sPartsTypeInfo = (s32)&sPaneTypeInfo;
}

void initTimeouts_005A399C()
{
    sTimeouts_00715970.mInfiniteLow = -1;
    sTimeouts_00715970.mInfiniteHigh = -1;
    sTimeouts_00715970.mZeroLow = 0;
    sTimeouts_00715970.mZeroHigh = 0;
}

void initMainThreadStatics()
{
    u32 threadHandle;
    sMainThread.mHandle = 0;
    threadHandle = 0;
    s32 result = svcDuplicateHandle(&threadHandle, data_006B4958);
    if ((s32)((u32)result >> 0x1F) != 0) nn::err::handleFailure(result);
    sMainThread.mHandle = threadHandle;
    sMainThread.mIsJoined = false;
    data_00716129 = 0;
    __aeabi_atexit();
}

// The library's colors, once as four floats and once as a number.
void initColorStatics()
{
    sColorTimeouts.mInfiniteLow = -1;
    sColorTimeouts.mInfiniteHigh = -1;
    sColorTimeouts.mZeroLow = 0;
    sColorTimeouts.mZeroHigh = 0;
    (s32&)sBlackU8 = 0xFF;
    (s32&)sGrayU8 = (s32)(s32)0x808080FF;
    (s32&)sWhiteU8 = -1;
    (s32&)sRedU8 = (s32)(s32)0xFF0000FF;
    (s32&)sGreenU8 = (s32)0xFF0000FF ^ (s32)0xFF0000FF >> 8;
    (s32&)sBlueU8 = 0xFFFF;
    (s32&)sYellowU8 = -0xFF01;
    (s32&)sMagentaU8 = (s32)(s32)0xFF00FFFF;
    (s32&)sCyanU8 = 0xFFFFFF;
    sBlack.r = 0.0f;
    sBlack.g = 0.0f;
    sBlack.b = 0.0f;
    sBlack.a = 1.0f;
    sGray.r = 0.5f;
    sGray.g = 0.5f;
    sGray.b = 0.5f;
    sGray.a = 1.0f;
    sWhite.r = 1.0f;
    (f32&)data_0079DFD0 = 1.0f;
    data_0079DFD4 = 1.0f;
    data_0079DFD8 = 1.0f;
    sRed.r = 1.0f;
    sRed.g = 0.0f;
    sRed.b = 0.0f;
    sRed.a = 1.0f;
    sGreen.r = 0.0f;
    sGreen.g = 1.0f;
    sGreen.b = 0.0f;
    sGreen.a = 1.0f;
    sBlue.r = 0.0f;
    sBlue.g = 0.0f;
    sBlue.b = 1.0f;
    sBlue.a = 1.0f;
    sYellow.r = 1.0f;
    sYellow.g = 1.0f;
    sYellow.b = 0.0f;
    sYellow.a = 1.0f;
    sMagenta.r = 1.0f;
    sMagenta.g = 0.0f;
    sMagenta.b = 1.0f;
    sMagenta.a = 1.0f;
    sCyan.r = 0.0f;
    sCyan.g = 1.0f;
    sCyan.b = 1.0f;
    sCyan.a = 1.0f;
}

void initTimeouts_005A3B94()
{
    sTimeouts_00716518.mInfiniteLow = -1;
    sTimeouts_00716518.mInfiniteHigh = -1;
    sTimeouts_00716518.mZeroLow = 0;
    sTimeouts_00716518.mZeroHigh = 0;
}

void initKeyboardStatics()
{
    sKeyboardTimeoutLow = -1;
    sKeyboardTimeoutHigh = -1;
    data_00714A60 = 0;
    data_00714A64 = 0;
    sKeyboardMemory.mPrev = NULL;
    sKeyboardMemory.mNext = NULL;
    sKeyboardMemory.mAddress = 0;
    sKeyboardMemory.mSize = 0;
    sKeyboardMemory.mIsReadOnly = false;
    sKeyboardMemory.mHandle = 0;
    sKeyboardMemory.mIsMapped = false;
    __aeabi_atexit();
}

void initAreaSwitchStatics()
{
    sAreaSwitchTimeouts.mInfiniteLow = -1;
    sAreaSwitchTimeouts.mInfiniteHigh = -1;
    sAreaSwitchTimeouts.mZeroLow = 0;
    sAreaSwitchTimeouts.mZeroHigh = 0;
    sAreaSwitchCubeActionSlotNames.mPtrNumMax = 5;
    sAreaSwitchCubeActionSlotNames.mPtrs = (void**)data_0072F5C4;
    sAreaSwitchCubeActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaSwitchCubeProfile) ActorProfile((s32)&createAreaSwitchCube, cActorId_AreaSwitchCube, "AreaSwitchCube", (sead::PtrArrayImpl*)&sAreaSwitchCubeActionSlotNames, "\203\130\203\103\203\142\203\140\203\107\203\212\203\101(\224\240)" /* スイッチエリア(箱) */, NULL);
    sAreaSwitchSphereActionSlotNames.mPtrNumMax = 5;
    sAreaSwitchSphereActionSlotNames.mPtrs = (void**)data_0072F82C;
    sAreaSwitchSphereActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaSwitchSphereProfile) ActorProfile((s32)&createAreaSwitchSphere, cActorId_AreaSwitchSphere, "AreaSwitchSphere", (sead::PtrArrayImpl*)&sAreaSwitchSphereActionSlotNames, "\203\130\203\103\203\142\203\140\203\107\203\212\203\101(\213\205)" /* スイッチエリア(球) */, NULL);
    sAreaSwitchCylinderActionSlotNames.mPtrNumMax = 5;
    sAreaSwitchCylinderActionSlotNames.mPtrs = (void**)data_0072FA94;
    sAreaSwitchCylinderActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaSwitchCylinderProfile) ActorProfile((s32)&createAreaSwitchCylinder, cActorId_AreaSwitchCylinder, "AreaSwitchCylinder", (sead::PtrArrayImpl*)&sAreaSwitchCylinderActionSlotNames, "\203\130\203\103\203\142\203\140\203\107\203\212\203\101(\211\176\222\214)" /* スイッチエリア(円柱) */, NULL);
    sAreaSwitchCheckActionSlotNames.mPtrNumMax = 5;
    sAreaSwitchCheckActionSlotNames.mPtrs = (void**)data_0072FCFC;
    sAreaSwitchCheckActionSlotNames.mPtrNum = 0;
    new ((void*)&sAreaSwitchCheckProfile) ActorProfile((s32)&createAreaSwitchCheck, cActorId_AreaSwitchCheck, "AreaSwitchCheck", (sead::PtrArrayImpl*)&sAreaSwitchCheckActionSlotNames, "\212\304\216\213\203\130\203\103\203\142\203\140\203\107\203\212\203\101" /* 監視スイッチエリア */, NULL);
}

void initTimeouts_005A3EE8()
{
    sTimeouts_00708900.mInfiniteLow = -1;
    sTimeouts_00708900.mInfiniteHigh = -1;
    sTimeouts_00708900.mZeroLow = 0;
    sTimeouts_00708900.mZeroHigh = 0;
}

void initMainCameraStatics()
{
    sMainCameraTimeouts.mInfiniteLow = -1;
    sMainCameraTimeouts.mInfiniteHigh = -1;
    sMainCameraTimeouts.mZeroLow = 0;
    sMainCameraTimeouts.mZeroHigh = 0;
    sMainCameraFovy = 0.43633232f;
    s32 fiveDegrees = degToAngle(5.0f);
    data_0070894C = fiveDegrees;
    data_00708950 = fiveDegrees;
    s32 zeroDegrees = degToAngle(0.0f);
    data_00708954 = zeroDegrees;
    data_00708958 = zeroDegrees;
}

void initTimeouts_005A3F80()
{
    sTimeouts_00709E20.mInfiniteLow = -1;
    sTimeouts_00709E20.mInfiniteHigh = -1;
    sTimeouts_00709E20.mZeroLow = 0;
    sTimeouts_00709E20.mZeroHigh = 0;
}

void initTimeouts_005A3FAC()
{
    sTimeouts_0070A1F0.mInfiniteLow = -1;
    sTimeouts_0070A1F0.mInfiniteHigh = -1;
    sTimeouts_0070A1F0.mZeroLow = 0;
    sTimeouts_0070A1F0.mZeroHigh = 0;
}

void initEnemyCoppiStatics()
{
    EnemyShapeIndices shapeIndices;
    sEnemyCoppiTimeouts.mInfiniteLow = -1;
    sEnemyCoppiTimeouts.mInfiniteHigh = -1;
    sEnemyCoppiTimeouts.mZeroLow = 0;
    sEnemyCoppiTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyCoppiAnimNames) sead::SafeString("wait");
    new ((void*)data_00738FDC) sead::SafeString("walk");
    new ((void*)data_00738FE4) sead::SafeString("guard");
    new ((void*)data_00738FEC) sead::SafeString("damage");
    new ((void*)data_00738FF4) sead::SafeString("dead_st");
    new ((void*)data_00738FFC) sead::SafeString("dead_ed");
    new ((void*)data_00739004) sead::SafeString("piyopiyo");
    new ((void*)data_0073900C) sead::SafeString("jitabata");
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mBody2 = -1;
    shapeIndices.mAttack2 = -1;
    new ((void*)&sEnemyCoppiParam) EnemyParam(0, 1, 0, 0, &shapeIndices, 0xB);
    sEnemyCoppiActionSlotNames.mPtrs = (void**)data_00738D78;
    sEnemyCoppiActionSlotNames.mPtrNumMax = 5;
    sEnemyCoppiActionSlotNames.mPtrNum = 0;
    f32* sEnemyCoppiBaseScale2 = sEnemyCoppiBaseScale;
    if (!sEnemyCoppiBaseScale2) sEnemyCoppiBaseScale2 = &sEnemyCoppiDefaultBaseScale;
    new ((void*)&sEnemyCoppiProfile) ActorProfile((s32)&createEnemyCoppi, cActorId_EnemyCoppi, "EnemyCoppi", (sead::PtrArrayImpl*)&sEnemyCoppiActionSlotNames, "\203\122\203\142\203\163" /* コッピ */, sEnemyCoppiBaseScale2);
}

void initEnemyGibdoStatics()
{
    EnemyShapeIndices shapeIndices;
    sEnemyGibdoTimeouts.mInfiniteLow = -1;
    sEnemyGibdoTimeouts.mInfiniteHigh = -1;
    sEnemyGibdoTimeouts.mZeroLow = 0;
    sEnemyGibdoTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyGibdoAnimNames) sead::SafeString("walk");
    new ((void*)data_0073BFF4) sead::SafeString("damage");
    new ((void*)data_0073BFFC) sead::SafeString("change");
    new ((void*)data_0073C004) sead::SafeString("dead_front_st");
    new ((void*)data_0073C00C) sead::SafeString("dead_front_ed");
    new ((void*)data_0073C014) sead::SafeString("dead_back_st");
    new ((void*)data_0073C01C) sead::SafeString("dead_back_ed");
    new ((void*)data_0073C024) sead::SafeString("jitabata");
    new ((void*)data_0073C02C) sead::SafeString("piyopiyo");
    sEnemyGibdoTurnStep = degToAngle(4.0f);
    sEnemyGibdoExtraOffset.x = 0.0f;
    sEnemyGibdoExtraOffset.y = 1.5f;
    sEnemyGibdoExtraOffset.z = -0.5f;
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mBody2 = -1;
    shapeIndices.mAttack2 = -1;
    new ((void*)&sEnemyGibdoParam) EnemyParam(0, 1, 0, 0, &shapeIndices, 0xB);
    sEnemyGibdoActionSlotNames.mPtrNumMax = 5;
    sEnemyGibdoActionSlotNames.mPtrs = (void**)data_0073BD90;
    sEnemyGibdoActionSlotNames.mPtrNum = 0;
    f32* sEnemyGibdoBaseScale2 = sEnemyGibdoBaseScale;
    if (!sEnemyGibdoBaseScale2) sEnemyGibdoBaseScale2 = &sEnemyGibdoDefaultBaseScale;
    new ((void*)&sEnemyGibdoProfile) ActorProfile((s32)&createEnemyGibdo, cActorId_EnemyGibdo, "EnemyGibdo", (sead::PtrArrayImpl*)&sEnemyGibdoActionSlotNames, "\203\115\203\165\203\150" /* ギブド */, sEnemyGibdoBaseScale2);
}

void initEnemyGiiboStatics()
{
    EnemyShapeIndices shapeIndices;
    sEnemyGiiboTimeouts.mInfiniteLow = -1;
    sEnemyGiiboTimeouts.mInfiniteHigh = -1;
    sEnemyGiiboTimeouts.mZeroLow = 0;
    sEnemyGiiboTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyGiiboAnimNames) sead::SafeString("wait_nucleus");
    new ((void*)data_0073C2F8) sead::SafeString("wait_inside_nucleus");
    new ((void*)data_0073C300) sead::SafeString("division_nucleus");
    new ((void*)data_0073C308) sead::SafeString("union_nucleus");
    new ((void*)data_0073C310) sead::SafeString("rebound_nucleus");
    new ((void*)data_0073C318) sead::SafeString("damage_nucleus");
    new ((void*)data_0073C320) sead::SafeString("jitabata_nucleus");
    new ((void*)data_0073C328) sead::SafeString("piyopiyo_nucleus");
    new ((void*)data_0073C330) sead::SafeString("dead_nucleus");
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mBody2 = -1;
    shapeIndices.mAttack2 = -1;
    new ((void*)&sEnemyGiiboParam) EnemyParam("Giibo_nucleus", 0, 1, 0, &shapeIndices, 0xB);
    sEnemyGiiboActionSlotNames.mPtrNumMax = 5;
    sEnemyGiiboActionSlotNames.mPtrs = (void**)data_0073C094;
    sEnemyGiiboActionSlotNames.mPtrNum = 0;
    f32* sEnemyGiiboBaseScale2 = sEnemyGiiboBaseScale;
    if (!sEnemyGiiboBaseScale2) sEnemyGiiboBaseScale2 = &sEnemyGiiboDefaultBaseScale;
    new ((void*)&sEnemyGiiboProfile) ActorProfile((s32)&createEnemyGiibo, cActorId_EnemyGiibo, "EnemyGiibo", (sead::PtrArrayImpl*)&sEnemyGiiboActionSlotNames, "\203\115\201\133\203\173(\212\152)" /* ギーボ(核) */, sEnemyGiiboBaseScale2);
}

void initEnemyGoozeStatics()
{
    sEnemyGoozeTimeouts.mInfiniteLow = -1;
    sEnemyGoozeTimeouts.mInfiniteHigh = -1;
    sEnemyGoozeTimeouts.mZeroLow = 0;
    sEnemyGoozeTimeouts.mZeroHigh = 0;
    sEnemyGoozeActionSlotNames.mPtrNumMax = 5;
    sEnemyGoozeActionSlotNames.mPtrs = (void**)data_0073C38C;
    sEnemyGoozeActionSlotNames.mPtrNum = 0;
    f32* sEnemyGoozeBaseScale2 = sEnemyGoozeBaseScale;
    if (!sEnemyGoozeBaseScale2) sEnemyGoozeBaseScale2 = &sEnemyGoozeDefaultBaseScale;
    new ((void*)&sEnemyGoozeProfile) ActorProfile((s32)&createEnemyGooze, cActorId_EnemyGooze, "EnemyGooze", (sead::PtrArrayImpl*)&sEnemyGoozeActionSlotNames, "\203\117\201\133\203\131" /* グーズ */, sEnemyGoozeBaseScale2);
    sEnemyGeezeActionSlotNames.mPtrNumMax = 5;
    sEnemyGeezeActionSlotNames.mPtrs = (void**)data_0073C5F4;
    sEnemyGeezeActionSlotNames.mPtrNum = 0;
    f32* sEnemyGeezeBaseScale2 = sEnemyGeezeBaseScale;
    if (!sEnemyGeezeBaseScale2) sEnemyGeezeBaseScale2 = &sEnemyGeezeDefaultBaseScale;
    new ((void*)&sEnemyGeezeProfile) ActorProfile((s32)&createEnemyGeeze, cActorId_EnemyGeeze, "EnemyGeeze", (sead::PtrArrayImpl*)&sEnemyGeezeActionSlotNames, "\203\115\201\133\203\131" /* ギーズ */, sEnemyGeezeBaseScale2);
    new ((void*)sEnemyGoozeAnimNames) sead::SafeString("wait");
    new ((void*)data_0073C858) sead::SafeString("run");
    new ((void*)data_0073C860) sead::SafeString("damage");
    new ((void*)data_0073C868) sead::SafeString("jitabata");
    new ((void*)data_0073C870) sead::SafeString("piyopiyo");
    new ((void*)data_0073C878) sead::SafeString("dead");
    new ((void*)data_0073C880) sead::SafeString("dead_st");
    new ((void*)data_0073C888) sead::SafeString("dead_ed");
    new ((void*)data_0073C890) sead::SafeString("jitabata_sand");
    sEnemyGoozeReactionSphereOffset.x = 0.0f;
    sEnemyGoozeReactionSphereOffset.y = 0.5f;
    sEnemyGoozeReactionSphereOffset.z = 0.0f;
    sEnemyGoozeShapeIndices.mAttack = 0;
    sEnemyGoozeShapeIndices.mBody = 0;
    sEnemyGoozeShapeIndices.mCollision = 1;
    sEnemyGoozeShapeIndices.mAttack2 = -1;
    sEnemyGoozeShapeIndices.mBody2 = -1;
    new ((void*)&sEnemyGoozeParam) EnemyParam(0, 1, 0, 0, &sEnemyGoozeShapeIndices, 0xB);
}

void initEnemyHinoxStatics()
{
    EnemyShapeIndices shapeIndices;
    sEnemyHinoxTimeouts.mInfiniteLow = -1;
    sEnemyHinoxTimeouts.mInfiniteHigh = -1;
    sEnemyHinoxTimeouts.mZeroLow = 0;
    sEnemyHinoxTimeouts.mZeroHigh = 0;
    sEnemyHinoxActionSlotNames.mPtrs = (void**)data_0073D650;
    sEnemyHinoxActionSlotNames.mPtrNumMax = 5;
    sEnemyHinoxActionSlotNames.mPtrNum = 0;
    f32* sEnemyHinoxBaseScale2 = sEnemyHinoxBaseScale;
    if (!sEnemyHinoxBaseScale2) sEnemyHinoxBaseScale2 = &sEnemyHinoxDefaultBaseScale;
    new ((void*)&sEnemyHinoxProfile) ActorProfile((s32)&createEnemyHinox, cActorId_EnemyHinox, "EnemyHinox", (sead::PtrArrayImpl*)&sEnemyHinoxActionSlotNames, "\203\161\203\155\203\142\203\116\203\130" /* ヒノックス */, sEnemyHinoxBaseScale2);
    sEnemyIceHinoxActionSlotNames.mPtrNumMax = 5;
    sEnemyIceHinoxActionSlotNames.mPtrs = (void**)data_0073D8B8;
    sEnemyIceHinoxActionSlotNames.mPtrNum = 0;
    f32* sEnemyIceHinoxBaseScale2 = sEnemyIceHinoxBaseScale;
    if (!sEnemyIceHinoxBaseScale2) sEnemyIceHinoxBaseScale2 = &sEnemyIceHinoxDefaultBaseScale;
    new ((void*)&sEnemyIceHinoxProfile) ActorProfile((s32)&createEnemyIceHinox, cActorId_EnemyIceHinox, "EnemyIceHinox", (sead::PtrArrayImpl*)&sEnemyIceHinoxActionSlotNames, "\203\101\203\103\203\130\203\161\203\155\203\142\203\116\203\130" /* アイスヒノックス */, sEnemyIceHinoxBaseScale2);
    new ((void*)sEnemyHinoxAnimNames) sead::SafeString("wait");
    new ((void*)data_0073DB1C) sead::SafeString("walk");
    new ((void*)data_0073DB24) sead::SafeString("run_st");
    new ((void*)data_0073DB2C) sead::SafeString("run");
    new ((void*)data_0073DB34) sead::SafeString("run_ed");
    new ((void*)data_0073DB3C) sead::SafeString("turn_l");
    new ((void*)data_0073DB44) sead::SafeString("turn_r");
    new ((void*)data_0073DB4C) sead::SafeString("throw");
    new ((void*)data_0073DB54) sead::SafeString("damage");
    new ((void*)data_0073DB5C) sead::SafeString("dead_back_st");
    new ((void*)data_0073DB64) sead::SafeString("dead_back_ed");
    new ((void*)data_0073DB6C) sead::SafeString("dead_front_st");
    new ((void*)data_0073DB74) sead::SafeString("dead_front_ed");
    new ((void*)data_0073DB7C) sead::SafeString("jitabata");
    new ((void*)data_0073DB84) sead::SafeString("piyopiyo");
    new ((void*)&sEnemyHinoxBombJointName) sead::SafeString("bomb");
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mBody2 = -1;
    shapeIndices.mAttack2 = -1;
    new ((void*)&sEnemyIceHinoxParam) EnemyParam(0, 1, 0, 0, &shapeIndices, 0xB);
}

void initEnemyHoverStatics()
{
    EnemyShapeIndices shapeIndices;
    sEnemyHoverTimeouts.mInfiniteLow = -1;
    sEnemyHoverTimeouts.mInfiniteHigh = -1;
    sEnemyHoverTimeouts.mZeroLow = 0;
    sEnemyHoverTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyHoverAnimNames) sead::SafeString("wait00");
    new ((void*)data_0073EA18) sead::SafeString("walk00");
    new ((void*)data_0073EA20) sead::SafeString("damage00");
    new ((void*)data_0073EA28) sead::SafeString("turn00");
    new ((void*)data_0073EA30) sead::SafeString("piyopiyo00");
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mBody2 = -1;
    shapeIndices.mAttack2 = -1;
    new ((void*)&sEnemyHoverParam) EnemyParam(0, 1, 0, 0, &shapeIndices, 0xB);
    sEnemyHoverActionSlotNames.mPtrNumMax = 5;
    sEnemyHoverActionSlotNames.mPtrs = (void**)data_0073E7B4;
    sEnemyHoverActionSlotNames.mPtrNum = 0;
    f32* sEnemyHoverBaseScale2 = sEnemyHoverBaseScale;
    if (!sEnemyHoverBaseScale2) sEnemyHoverBaseScale2 = &sEnemyHoverDefaultBaseScale;
    new ((void*)&sEnemyHoverProfile) ActorProfile((s32)&createEnemyHover, cActorId_EnemyHover, "EnemyHover", (sead::PtrArrayImpl*)&sEnemyHoverActionSlotNames, "\203\172\201\133\203\157\201\133" /* ホーバー */, sEnemyHoverBaseScale2);
}

void initEnemyKeeseStatics()
{
    EnemyShapeIndices shapeIndices;
    sEnemyKeeseTimeouts.mInfiniteLow = -1;
    sEnemyKeeseTimeouts.mInfiniteHigh = -1;
    sEnemyKeeseTimeouts.mZeroLow = 0;
    sEnemyKeeseTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyKeeseAnimNames) sead::SafeString("fly00");
    new ((void*)data_007405F4) sead::SafeString("damage00");
    new ((void*)data_007405FC) sead::SafeString("wait00");
    new ((void*)data_00740604) sead::SafeString("piyopiyo00");
    new ((void*)data_0074060C) sead::SafeString("dead00");
    sEnemyKeeseExtraOffset.x = 0.0f;
    sEnemyKeeseExtraOffset.y = 0.5f;
    sEnemyKeeseExtraOffset.z = -0.5f;
    sEnemyKeeseTurnMax = degToAngle(15.0f);
    sEnemyKeeseStartAngle = degToAngle(120.0f);
    sEnemyKeeseFlyTurnMin = degToAngle(0.1f);
    sEnemyKeeseFlyTurnMax = degToAngle(4.0f);
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mBody2 = -1;
    shapeIndices.mAttack2 = -1;
    new ((void*)&sEnemyKeeseParam) EnemyParam(0, 1, 0, 0, &shapeIndices, 0xB);
    sEnemyKeeseActionSlotNames.mPtrs = (void**)data_00740128;
    sEnemyKeeseActionSlotNames.mPtrNumMax = 5;
    sEnemyKeeseActionSlotNames.mPtrNum = 0;
    f32* sEnemyKeeseBaseScale2 = sEnemyKeeseBaseScale;
    if (!sEnemyKeeseBaseScale2) sEnemyKeeseBaseScale2 = &sEnemyKeeseDefaultBaseScale;
    new ((void*)&sEnemyKeeseProfile) ActorProfile((s32)&createEnemyKeese, cActorId_EnemyKeese, "EnemyKeese", (sead::PtrArrayImpl*)&sEnemyKeeseActionSlotNames, "\203\114\201\133\203\130" /* キース */, sEnemyKeeseBaseScale2);
    sEnemyChasupaActionSlotNames.mPtrs = (void**)data_00740390;
    sEnemyChasupaActionSlotNames.mPtrNumMax = 5;
    sEnemyChasupaActionSlotNames.mPtrNum = 0;
    f32* sEnemyChasupaBaseScale2 = sEnemyChasupaBaseScale;
    if (!sEnemyChasupaBaseScale2) sEnemyChasupaBaseScale2 = &sEnemyChasupaDefaultBaseScale;
    new ((void*)&sEnemyChasupaProfile) ActorProfile((s32)&createEnemyKeese, cActorId_EnemyChasupa, "EnemyChasupa", (sead::PtrArrayImpl*)&sEnemyChasupaActionSlotNames, "\203\140\203\203\203\130\203\160" /* チャスパ */, sEnemyChasupaBaseScale2);
}

void initEnemyLynelStatics()
{
    EnemyShapeIndices shapeIndices;
    sEnemyLynelTimeouts.mInfiniteLow = -1;
    sEnemyLynelTimeouts.mInfiniteHigh = -1;
    sEnemyLynelTimeouts.mZeroLow = 0;
    sEnemyLynelTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyLynelAnimNames) sead::SafeString("wait");
    new ((void*)data_00741D58) sead::SafeString("walk0");
    new ((void*)data_00741D60) sead::SafeString("walk1");
    new ((void*)data_00741D68) sead::SafeString("find");
    new ((void*)data_00741D70) sead::SafeString("fire");
    new ((void*)data_00741D78) sead::SafeString("burn_st");
    new ((void*)data_00741D80) sead::SafeString("burn");
    new ((void*)data_00741D88) sead::SafeString("burn_turn");
    new ((void*)data_00741D90) sead::SafeString("burn_ed");
    new ((void*)data_00741D98) sead::SafeString("jitabata");
    new ((void*)data_00741DA0) sead::SafeString("piyopiyo");
    new ((void*)data_00741DA8) sead::SafeString("damage");
    new ((void*)data_00741DB0) sead::SafeString("nondamage");
    new ((void*)data_00741DB8) sead::SafeString("dead");
    sEnemyLynelSightAngle = degToAngle(45.0f);
    s32 oneDegree = degToAngle(1.0f);
    sEnemyLynelTurnMin = oneDegree;
    s32 threeDegrees = degToAngle(3.0f);
    sEnemyLynelTurnMax = threeDegrees;
    sEnemyLynelHeadAngleMax = degToAngle(26.0f);
    s32 twoDegrees = degToAngle(2.0f);
    sEnemyLynelFastTurnMin = twoDegrees;
    sEnemyLynelFastTurnMax = degToAngle(8.0f);
    sEnemyLynelBlazeTurnMin = degToAngle(0.0f);
    sEnemyLynelBlazeTurnMax = degToAngle(1.5f);
    data_0070ACD4 = oneDegree;
    data_0070ACD8 = threeDegrees;
    data_0070ACDC = degToAngle(-10.0f);
    sEnemyLynelMouthAngleMax = oneDegree;
    sEnemyLynelHeadLimitMargin = twoDegrees;
    sEnemyLynelFireOffset.x = 0.0f;
    sEnemyLynelFireOffset.y = 0.0f;
    sEnemyLynelFireOffset.z = 0.1f;
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mAttack2 = -1;
    shapeIndices.mBody2 = -1;
    new ((void*)&sEnemyLynelParam) EnemyParam(0, 1, 0, 0, &shapeIndices, 0xB);
    sEnemyLynelActionSlotNames.mPtrNumMax = 5;
    sEnemyLynelActionSlotNames.mPtrs = (void**)data_00741AF4;
    sEnemyLynelActionSlotNames.mPtrNum = 0;
    f32* sEnemyLynelBaseScale2 = sEnemyLynelBaseScale;
    if (!sEnemyLynelBaseScale2) sEnemyLynelBaseScale2 = &sEnemyLynelDefaultBaseScale;
    new ((void*)&sEnemyLynelProfile) ActorProfile((s32)&createEnemyLynel, cActorId_EnemyLynel, "EnemyLynel", (sead::PtrArrayImpl*)&sEnemyLynelActionSlotNames, "\203\211\203\103\203\154\203\213" /* ライネル */, sEnemyLynelBaseScale2);
}

void initEnemyPametStatics()
{
    EnemyShapeIndices shapeIndices;
    sEnemyPametTimeouts.mInfiniteLow = -1;
    sEnemyPametTimeouts.mInfiniteHigh = -1;
    sEnemyPametTimeouts.mZeroLow = 0;
    sEnemyPametTimeouts.mZeroHigh = 0;
    sEnemyPametActionSlotNames.mPtrNumMax = 5;
    sEnemyPametActionSlotNames.mPtrs = (void**)data_00743904;
    sEnemyPametActionSlotNames.mPtrNum = 0;
    f32* sEnemyPametBaseScale2 = sEnemyPametBaseScale;
    if (!sEnemyPametBaseScale2) sEnemyPametBaseScale2 = &sEnemyPametDefaultBaseScale;
    new ((void*)&sEnemyPametProfile) ActorProfile((s32)&createEnemyPamet, cActorId_EnemyPamet, "EnemyPamet", (sead::PtrArrayImpl*)&sEnemyPametActionSlotNames, "\203\160\203\201\203\142\203\147" /* パメット */, sEnemyPametBaseScale2);
    new ((void*)sEnemyPametAnimNames) sead::SafeString("walk");
    new ((void*)data_00743B68) sead::SafeString("turn");
    new ((void*)data_00743B70) sead::SafeString("struggle");
    new ((void*)data_00743B78) sead::SafeString("struggle_ed");
    new ((void*)data_00743B80) sead::SafeString("return");
    new ((void*)data_00743B88) sead::SafeString("jitabata");
    new ((void*)data_00743B90) sead::SafeString("jitabata_ura");
    new ((void*)data_00743B98) sead::SafeString("piyopiyo");
    new ((void*)data_00743BA0) sead::SafeString("piyopiyo_ura");
    sEnemyPametTurnStep = degToAngle(3.0f);
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mBody2 = -1;
    shapeIndices.mAttack2 = -1;
    new ((void*)&sEnemyPametParam) EnemyParam(0, 0, 0, 0, &shapeIndices, 0xB);
}

void initEnemyPeaceStatics()
{
    EnemyShapeIndices shapeIndices;
    sEnemyPeaceTimeouts.mInfiniteLow = -1;
    sEnemyPeaceTimeouts.mInfiniteHigh = -1;
    sEnemyPeaceTimeouts.mZeroLow = 0;
    sEnemyPeaceTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyPeaceAnimNames) sead::SafeString("wait");
    new ((void*)data_007443A0) sead::SafeString("walk");
    new ((void*)data_007443A8) sead::SafeString("run");
    new ((void*)data_007443B0) sead::SafeString("damage");
    new ((void*)data_007443B8) sead::SafeString("jitabata");
    new ((void*)data_007443C0) sead::SafeString("piyopiyo");
    new ((void*)data_007443C8) sead::SafeString("dead");
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mBody2 = -1;
    shapeIndices.mAttack2 = -1;
    new ((void*)&sEnemyPeaceParam) EnemyParam(0, 0, 0, 0, &shapeIndices, 0xB);
    sEnemyPeaceActionSlotNames.mPtrNumMax = 5;
    sEnemyPeaceActionSlotNames.mPtrs = (void**)data_00743ED4;
    sEnemyPeaceActionSlotNames.mPtrNum = 0;
    f32* sEnemyPeaceBaseScale2 = sEnemyPeaceBaseScale;
    if (!sEnemyPeaceBaseScale2) sEnemyPeaceBaseScale2 = &sEnemyPeaceDefaultBaseScale;
    new ((void*)&sEnemyPeaceProfile) ActorProfile((s32)&createEnemyPeace, cActorId_EnemyPeace, "EnemyPeace", (sead::PtrArrayImpl*)&sEnemyPeaceActionSlotNames, "\203\163\201\133\203\130" /* ピース */, sEnemyPeaceBaseScale2);
    sEnemyGooActionSlotNames.mPtrNumMax = 5;
    sEnemyGooActionSlotNames.mPtrs = (void**)data_0074413C;
    sEnemyGooActionSlotNames.mPtrNum = 0;
    f32* sEnemyGooBaseScale2 = sEnemyGooBaseScale;
    if (!sEnemyGooBaseScale2) sEnemyGooBaseScale2 = &sEnemyGooDefaultBaseScale;
    new ((void*)&sEnemyGooProfile) ActorProfile((s32)&createEnemyGoo, cActorId_EnemyGoo, "EnemyGoo", (sead::PtrArrayImpl*)&sEnemyGooActionSlotNames, "\203\117\201\133" /* グー */, sEnemyGooBaseScale2);
}

void initTimeouts_005A59B4()
{
    sTimeouts_0070B6D8.mInfiniteLow = -1;
    sTimeouts_0070B6D8.mInfiniteHigh = -1;
    sTimeouts_0070B6D8.mZeroLow = 0;
    sTimeouts_0070B6D8.mZeroHigh = 0;
}

void initTimeouts_005A59E0()
{
    sTimeouts_0070B7B0.mInfiniteLow = -1;
    sTimeouts_0070B7B0.mInfiniteHigh = -1;
    sTimeouts_0070B7B0.mZeroLow = 0;
    sTimeouts_0070B7B0.mZeroHigh = 0;
}

void initTimeouts_005A5A0C()
{
    sTimeouts_0070B7C0.mInfiniteLow = -1;
    sTimeouts_0070B7C0.mInfiniteHigh = -1;
    sTimeouts_0070B7C0.mZeroLow = 0;
    sTimeouts_0070B7C0.mZeroHigh = 0;
}

void initLayoutMgrStatics()
{
    sLayoutMgrTimeouts.mInfiniteLow = -1;
    sLayoutMgrTimeouts.mInfiniteHigh = -1;
    sLayoutMgrTimeouts.mZeroLow = 0;
    sLayoutMgrTimeouts.mZeroHigh = 0;
    sLayoutCameraFovy = 0.7853982f;
}

// The tilt of the camera and the projection of textures onto the world (as in MTXLightPerspective).
void initWorldRendererStatics()
{
    sWorldRendererTimeouts.mInfiniteLow = -1;
    sWorldRendererTimeouts.mInfiniteHigh = -1;
    sWorldRendererTimeouts.mZeroLow = 0;
    sWorldRendererTimeouts.mZeroHigh = 0;
    sIsDrawPassDisabled = 0;
    data_0070B96C = degToAngle(-30.0f);
    sTiltAngleMax = degToAngle(30.0f);
    sTiltStartPitch = degToAngle(55.0f);
    sTiltEndPitch = degToAngle(85.0f);
    sTexProjectionFovy = 0.6597344f;
    sTexProjectionScaleS = 0.5f;
    sTexProjectionScaleT = 0.5f;
    sTexProjectionTransS = 0.5f;
    sTexProjectionTransT = 0.5f;
}

void initTimeouts_005A5B1C()
{
    sTimeouts_0070BC10.mInfiniteLow = -1;
    sTimeouts_0070BC10.mInfiniteHigh = -1;
    sTimeouts_0070BC10.mZeroLow = 0;
    sTimeouts_0070BC10.mZeroHigh = 0;
}

void initTimeouts_005A5B48()
{
    sTimeouts_0070BCF8.mInfiniteLow = -1;
    sTimeouts_0070BCF8.mInfiniteHigh = -1;
    sTimeouts_0070BCF8.mZeroLow = 0;
    sTimeouts_0070BCF8.mZeroHigh = 0;
    data_0070BCF0 = 0;
}

void initMapDungeonStatics()
{
    sMapDungeonTimeouts.mInfiniteLow = -1;
    sMapDungeonTimeouts.mInfiniteHigh = -1;
    sMapDungeonTimeouts.mZeroLow = 0;
    sMapDungeonTimeouts.mZeroHigh = 0;
    sMapDungeonActionSlotNames.mPtrNum = 0;
    sMapDungeonActionSlotNames.mPtrNumMax = 5;
    sMapDungeonActionSlotNames.mPtrs = (void**)data_0076674C;
    new ((void*)&sMapDungeonProfile) ActorProfile((s32)&createMapDungeon, cActorId_MapDungeon, "MapDungeon", (sead::PtrArrayImpl*)&sMapDungeonActionSlotNames, "\203\137\203\223\203\127\203\207\203\223\222\156\214\140" /* ダンジョン地形 */, NULL);
}

void initMapSurfaceStatics()
{
    sMapSurfaceTimeouts.mInfiniteLow = -1;
    sMapSurfaceTimeouts.mInfiniteHigh = -1;
    sMapSurfaceTimeouts.mZeroLow = 0;
    sMapSurfaceTimeouts.mZeroHigh = 0;
    sMapSurfaceRoomActionSlotNames.mPtrNumMax = 5;
    sMapSurfaceRoomActionSlotNames.mPtrs = (void**)data_0076807C;
    sMapSurfaceRoomActionSlotNames.mPtrNum = 0;
    new ((void*)&sMapSurfaceRoomProfile) ActorProfile((s32)&createMapSurfaceRoom, cActorId_MapSurfaceRoom, "MapSurfaceRoom", (sead::PtrArrayImpl*)&sMapSurfaceRoomActionSlotNames, "\211\302\223\256\220\205\226\312\201\151\203\213\201\133\203\200\201\152" /* 可動水面（ルーム） */, NULL);
    sMapSurfaceFloorActionSlotNames.mPtrNumMax = 5;
    sMapSurfaceFloorActionSlotNames.mPtrs = (void**)data_007682E4;
    sMapSurfaceFloorActionSlotNames.mPtrNum = 0;
    new ((void*)&sMapSurfaceFloorProfile) ActorProfile((s32)&createMapSurfaceFloor, cActorId_MapSurfaceFloor, "MapSurfaceFloor", (sead::PtrArrayImpl*)&sMapSurfaceFloorActionSlotNames, "\211\302\223\256\220\205\226\312\201\151\203\164\203\215\203\101\201\152" /* 可動水面（フロア） */, NULL);
    sMapSurfaceFixedActionSlotNames.mPtrNumMax = 5;
    sMapSurfaceFixedActionSlotNames.mPtrs = (void**)data_0076854C;
    sMapSurfaceFixedActionSlotNames.mPtrNum = 0;
    new ((void*)&sMapSurfaceFixedProfile) ActorProfile((s32)&createMapSurfaceFixed, cActorId_MapSurfaceFixed, "MapSurfaceFixed", (sead::PtrArrayImpl*)&sMapSurfaceFixedActionSlotNames, "\214\305\222\350\220\205\226\312" /* 固定水面 */, NULL);
}
