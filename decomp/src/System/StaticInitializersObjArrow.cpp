#include "System/StaticInitializersObjArrow.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorCallbacks3.hpp"
#include "Actor/ActorFactories1.hpp"
#include "Actor/ActorFactories1C.hpp"
#include "Actor/ActorFactories2.hpp"
#include "Actor/ActorFactories3.hpp"
#include "Actor/ActorFactories7.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/DampedSwing.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyAmosParts.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBiriBase.hpp"
#include "Actor/Enemy/EnemyPawn.hpp"
#include "Actor/Enemy/EnemyPopoParts.hpp"
#include "Actor/Enemy/EnemyRopa.hpp"
#include "Actor/Enemy/EnemyRopaJump.hpp"
#include "Actor/Enemy/EnemyRopeBase.hpp"
#include "Actor/Enemy/EnemyStalParts.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/EnemyTail.hpp"
#include "Actor/Enemy/EnemyZoraBase.hpp"
#include "Actor/Enemy/EnemyZoraStates2.hpp"
#include "Actor/Item/ObjFairy.hpp"
#include "Actor/Object/KokkoParts.hpp"
#include "Actor/Object/MapleBase.hpp"
#include "Actor/Object/MassGrassUnit.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Actor/Object/ObjBombL.hpp"
#include "Actor/Object/ObjStopGoroNeedle.hpp"
#include "Event/BellEventStates.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/Curve.hpp"
#include "Library/CurveType.hpp"
#include "Library/GxCommands.hpp"
#include "Math/Angle.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/PackedColor.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays16.hpp"
#include "System/StaticArrays18.hpp"
#include "System/StaticArrays6.hpp"
#include "System/StaticArrays8.hpp"
#include "System/StaticInitializersObjIceBlock.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern f32 sEnemyAmosDefaultBaseScale;
extern f32 sEnemyGimosDefaultBaseScale;
extern f32 sEnemyIceGimosDefaultBaseScale;
extern f32 sEnemyFireGimosDefaultBaseScale;
extern f32 sEnemyPawnDefaultBaseScale;
extern f32 sEnemyPopoDefaultBaseScale;
extern f32 sEnemyRedPopoDefaultBaseScale;
extern f32 sEnemyRopaDefaultBaseScale;
extern f32 sEnemyRopeDefaultBaseScale;
extern f32 sEnemyBubbleRopeDefaultBaseScale;
extern f32 sEnemyStalDefaultBaseScale;
extern f32 sEnemyTailDefaultBaseScale;
extern f32 sEnemyUraTailDefaultBaseScale;
extern f32 sEnemyZoraDefaultBaseScale;
extern f32 sEnemyKuDefaultBaseScale;
extern u8 data_006A0BC0[];
extern u8 data_006F7574[];
extern TimeoutConstants sTimeouts_00706CE0;
extern TimeoutConstants sCameraMgrTimeouts;
extern f32 data_00709D70;
extern f32 data_00709D74;
extern f32 data_00709D78;
extern TimeoutConstants sTimeouts_00709D80;
extern TimeoutConstants sTimeouts_00709DA0;
extern TimeoutConstants sStageMgrTimeouts;
extern TimeoutConstants sTimeouts_0070A1C0;
extern TimeoutConstants sTimeouts_0070A1D0;
extern TimeoutConstants sTimeouts_0070A200;
extern f32* sEnemyAmosBaseScale;
extern f32* sEnemyGimosBaseScale;
extern f32* sEnemyIceGimosBaseScale;
extern f32* sEnemyFireGimosBaseScale;
extern TimeoutConstants sEnemyAmosTimeouts;
extern u8 data_0070A5AD;
extern u8 data_0070A5AE;
extern u8 data_0070A5AF;
extern TimeoutConstants sEnemyBaseTimeouts;
extern f32* sEnemyPawnBaseScale;
extern TimeoutConstants sEnemyPawnTimeouts;
extern f32* sEnemyPopoBaseScale;
extern f32* sEnemyRedPopoBaseScale;
extern TimeoutConstants sEnemyPopoTimeouts;
extern f32* sEnemyRopaBaseScale;
extern TimeoutConstants sEnemyRopaTimeouts;
extern f32* sEnemyRopeBaseScale;
extern f32* sEnemyBubbleRopeBaseScale;
extern TimeoutConstants sEnemyRopeTimeouts;
extern f32* sEnemyStalBaseScale;
extern TimeoutConstants sEnemyStalTimeouts;
extern f32* sEnemyTailBaseScale;
extern f32* sEnemyUraTailBaseScale;
extern TimeoutConstants sEnemyTailTimeouts;
extern f32* sEnemyZoraBaseScale;
extern f32* sEnemyKuBaseScale;
extern TimeoutConstants sEnemyZoraTimeouts;
extern TimeoutConstants sTimeouts_0070B650;
extern TimeoutConstants sTimeouts_0070B6C8;
extern TimeoutConstants sTimeouts_0070B6E8;
extern TimeoutConstants sTimeouts_0070B750;
extern TimeoutConstants sLayoutArchiveMgrTimeouts;
extern TimeoutConstants sFogMgrTimeouts;
extern TimeoutConstants sModelResourceMgrTimeouts;
extern TimeoutConstants sTimeouts_0070C988;
extern PackedColor sMassGrassBurnColors[4];
extern TimeoutConstants sMassGrassTimeouts;
extern f32 sMassGrassBurnCurveValues0[28];
extern f32 sMassGrassBurnCurveValues1[28];
extern f32 sMassGrassBurnCurveValues2[28];
extern f32 sMassGrassBurnCurveValues3[28];
extern TimeoutConstants sMassRupeeTimeouts;
extern TimeoutConstants sMassShrubTimeouts;
extern TimeoutConstants sObjArrowTimeouts;
extern TimeoutConstants sObjBombLTimeouts;
extern TimeoutConstants sObjBombTimeouts;
extern TimeoutConstants sObjFairyTimeouts;
extern TimeoutConstants sObjHeartTimeouts;
extern TimeoutConstants sObjKokkoTimeouts;
extern s32 data_0070F714;
extern s32 data_0070F718;
extern s32 data_0070F720;
extern TimeoutConstants sObjMapleTimeouts;
extern TimeoutConstants sObjPouchTimeouts;
extern TimeoutConstants sObjRupeeTimeouts;
extern TimeoutConstants sTimeouts_00711DB8;
extern TimeoutConstants sSoundMgrTimeouts;
extern sead::SafeString sSoundArchivePath;
extern TimeoutConstants sTagDummyTimeouts;
extern TimeoutConstants sTimeouts_00712F88;
extern TimeoutConstants sTimeouts_00714710;
extern TimeoutConstants sTimeouts_00714740;
extern TimeoutConstants sTimeouts_00715058;
extern TimeoutConstants sQuatTimeouts;
extern TimeoutConstants sTimeouts_00716618;
extern TimeoutConstants sTimeouts_007166C8;
extern s32 data_00725958;
extern f32 data_007347D0;
extern f32 data_007347D4;
extern f32 data_007347D8;
extern f32 data_007347DC;
extern f32 data_007347E0;
extern f32 data_007347E4;
extern u8 data_007347E8[];
extern u8 data_0073502C[];
extern u8 data_00735034[];
extern u8 data_0073503C[];
extern ActionSlotNames sEnemyAmosActionSlotNames;
extern u8 data_00735E58[];
extern ActorProfile sEnemyAmosProfile;
extern ActionSlotNames sEnemyGimosActionSlotNames;
extern u8 data_007360C0[];
extern ActorProfile sEnemyGimosProfile;
extern ActionSlotNames sEnemyIceGimosActionSlotNames;
extern u8 data_00736328[];
extern ActorProfile sEnemyIceGimosProfile;
extern ActionSlotNames sEnemyFireGimosActionSlotNames;
extern u8 data_00736590[];
extern ActorProfile sEnemyFireGimosProfile;
extern u8 data_007367F4[];
extern u8 data_007367FC[];
extern u8 data_00736804[];
extern u8 data_0073680C[];
extern u8 data_00736814[];
extern u8 data_00736824[];
extern ActionSlotNames sEnemyPawnActionSlotNames;
extern u8 data_00743BFC[];
extern ActorProfile sEnemyPawnProfile;
extern u8 data_00743E60[];
extern u8 data_00743E68[];
extern u8 data_00743E70[];
extern u8 data_00743E78[];
extern ActionSlotNames sEnemyPopoActionSlotNames;
extern u8 data_007450BC[];
extern ActorProfile sEnemyPopoProfile;
extern ActionSlotNames sEnemyRedPopoActionSlotNames;
extern u8 data_00745324[];
extern ActorProfile sEnemyRedPopoProfile;
extern u8 data_00745588[];
extern u8 data_00745590[];
extern u8 data_00745598[];
extern u8 data_007455A0[];
extern u8 data_007455A8[];
extern u8 data_007455B0[];
extern u8 data_007455B8[];
extern ActionSlotNames sEnemyRopaActionSlotNames;
extern u8 data_00745638[];
extern ActorProfile sEnemyRopaProfile;
extern u8 data_0074589C[];
extern u8 data_007458A4[];
extern u8 data_007458AC[];
extern u8 data_007458B4[];
extern u8 data_007458BC[];
extern u8 data_007458C4[];
extern u8 data_007458CC[];
extern u8 data_007458D4[];
extern ActionSlotNames sEnemyRopeActionSlotNames;
extern u8 data_0074593C[];
extern ActorProfile sEnemyRopeProfile;
extern ActionSlotNames sEnemyBubbleRopeActionSlotNames;
extern u8 data_00745BA4[];
extern ActorProfile sEnemyBubbleRopeProfile;
extern u8 data_00745E08[];
extern u8 data_00745E10[];
extern u8 data_00745E18[];
extern u8 data_00745E20[];
extern u8 data_00745E28[];
extern u8 data_00745E30[];
extern u8 data_00745E38[];
extern ActionSlotNames sEnemyStalActionSlotNames;
extern u8 data_0074BA30[];
extern ActorProfile sEnemyStalProfile;
extern u8 data_0074BC94[];
extern u8 data_0074BC9C[];
extern u8 data_0074BCA4[];
extern u8 data_0074BCAC[];
extern u8 data_0074BCB4[];
extern u8 data_0074BCBC[];
extern ActionSlotNames sEnemyTailActionSlotNames;
extern u8 data_0074C300[];
extern ActorProfile sEnemyTailProfile;
extern ActionSlotNames sEnemyUraTailActionSlotNames;
extern u8 data_0074C568[];
extern ActorProfile sEnemyUraTailProfile;
extern ActionSlotNames sEnemyZoraActionSlotNames;
extern u8 data_0074EB00[];
extern ActorProfile sEnemyZoraProfile;
extern ActionSlotNames sEnemyKuActionSlotNames;
extern u8 data_0074ED68[];
extern ActorProfile sEnemyKuProfile;
extern u8 data_0074EFCC[];
extern u8 data_0074EFD4[];
extern u8 data_0074EFDC[];
extern u8 data_0074EFE4[];
extern u8 data_0074EFEC[];
extern u8 data_0074EFF4[];
extern u8 data_0074EFFC[];
extern u8 data_0074F004[];
extern u8 data_0074F00C[];
extern u8 data_0074F014[];
extern u8 data_0074F1CC[];
extern u8 data_0074F1D4[];
extern u8 data_0074F1DC[];
extern u8 data_0074F520[];
extern u8 data_0074F528[];
extern u8 data_0074F530[];
extern u8 data_0074F5C8[];
extern u8 data_0074F5D0[];
extern u8 data_0074F5D8[];
extern u8 data_0074F5E0[];
extern u8 data_0074F5E8[];
extern u8 data_0074F5F0[];
extern u8 data_0074F5F8[];
extern u8 data_0074F600[];
extern u8 data_0074F608[];
extern u8 data_0074F610[];
extern u8 data_0074F618[];
extern u8 data_0074F620[];
extern u8 data_0074F628[];
extern u8 data_0074F630[];
extern u8 data_0074F638[];
extern u8 data_0074F640[];
extern ActionSlotNames sMassGrassActionSlotNames;
extern u8 data_00769D7C[];
extern ActorProfile sMassGrassProfile;
extern ActionSlotNames sMassGrassDarkActionSlotNames;
extern u8 data_00769FE4[];
extern ActorProfile sMassGrassDarkProfile;
extern ActionSlotNames sMassGrassHoleActionSlotNames;
extern u8 data_0076A24C[];
extern ActorProfile sMassGrassHoleProfile;
extern ActionSlotNames sMassLawnLightActionSlotNames;
extern u8 data_0076A4B4[];
extern ActorProfile sMassLawnLightProfile;
extern ActionSlotNames sMassLawnDarkActionSlotNames;
extern u8 data_0076A71C[];
extern ActorProfile sMassLawnDarkProfile;
extern sead::hostio::Curve sMassGrassBurnCurves[4];
extern u8 data_0076A981;
extern s32 data_0076A984;
extern u8 data_0076A98D;
extern s32 data_0076A990;
extern u8 data_0076A999;
extern s32 data_0076A99C;
extern u8 data_0076A9A5;
extern ActionSlotNames sMassRupeeActionSlotNames;
extern u8 data_0076C42C[];
extern ActorProfile sMassRupeeProfile;
extern ActionSlotNames sMassShrubLightActionSlotNames;
extern u8 data_0076C694[];
extern ActorProfile sMassShrubLightProfile;
extern ActionSlotNames sObjArrowActionSlotNames;
extern u8 data_0078232C[];
extern ActorProfile sObjArrowProfile;
extern ActionSlotNames sObjBombLActionSlotNames;
extern u8 data_00782814[];
extern ActorProfile sObjBombLProfile;
extern u8 data_00782A78[];
extern u8 data_00782A88[];
extern u8 data_00782A90[];
extern u8 data_00782A98[];
extern u8 data_00782AA8[];
extern u8 data_00782AB0[];
extern u8 data_00782AB8[];
extern u8 data_00782AC0[];
extern u8 data_00782AC8[];
extern u8 data_00782AD0[];
extern u8 data_00782AD8[];
extern u8 data_00782AE0[];
extern u8 data_00782AE8[];
extern u8 data_00782AF0[];
extern u8 data_00782AF8[];
extern u8 data_00782B00[];
extern u8 data_00782B08[];
extern u8 data_00782B10[];
extern u8 data_00782B18[];
extern u8 data_00782B20[];
extern u8 data_00782B28[];
extern u8 data_00782B30[];
extern u8 data_00782B38[];
extern u8 data_00782B40[];
extern u8 data_00782B48[];
extern u8 data_00782B50[];
extern u8 data_00782B58[];
extern u8 data_00782B60[];
extern u8 data_00782B68[];
extern u8 data_00782B70[];
extern u8 data_00782B78[];
extern u8 data_00782B80[];
extern u8 data_00782B88[];
extern u8 data_00782B90[];
extern u8 data_00782B98[];
extern ActionSlotNames sObjBombSActionSlotNames;
extern u8 data_00782BAC[];
extern ActorProfile sObjBombSProfile;
extern ActionSlotNames sObjBombIceActionSlotNames;
extern u8 data_00782E14[];
extern ActorProfile sObjBombIceProfile;
extern u8 data_00785D34[];
extern u8 data_00785D3C[];
extern u8 data_00785D44[];
extern u8 data_00785D4C[];
extern u8 data_00785D54[];
extern u8 data_00785D5C[];
extern u8 data_00785D64[];
extern u8 data_00785D6C[];
extern u8 data_00785D74[];
extern u8 data_00785D7C[];
extern u8 data_00785D84[];
extern u8 data_00785D8C[];
extern u8 data_00785D94[];
extern u8 data_00785D9C[];
extern u8 data_00785DA4[];
extern u8 data_00785DAC[];
extern u8 data_00785DB4[];
extern u8 data_00785DBC[];
extern u8 data_00785DC4[];
extern u8 data_00785DCC[];
extern u8 data_00785DD4[];
extern u8 data_00785DDC[];
extern u8 data_00785DE4[];
extern u8 data_00785DEC[];
extern u8 data_00785DF4[];
extern u8 data_00785DFC[];
extern u8 data_00785E04[];
extern u8 data_00785E0C[];
extern u8 data_00785E14[];
extern u8 data_00785E1C[];
extern u8 data_00785E24[];
extern ActionSlotNames sObjFairyActionSlotNames;
extern u8 data_00785E38[];
extern ActorProfile sObjFairyProfile;
extern s32 data_007860C0;
extern const char* data_007860C4;
extern u8 data_00787BBC[];
extern u8 data_00787BC4[];
extern u8 data_00787BCC[];
extern u8 data_00787BD4[];
extern u8 data_00787BDC[];
extern u8 data_00787BE4[];
extern u8 data_00787BEC[];
extern u8 data_00787BF4[];
extern u8 data_00787BFC[];
extern u8 data_00787C04[];
extern u8 data_00787C0C[];
extern u8 data_00787C14[];
extern u8 data_00787C1C[];
extern u8 data_00787C24[];
extern u8 data_00787C2C[];
extern u8 data_00787C34[];
extern u8 data_00787C3C[];
extern u8 data_00787C44[];
extern u8 data_00787C4C[];
extern u8 data_00787C54[];
extern u8 data_00787C5C[];
extern u8 data_00787C64[];
extern u8 data_00787C6C[];
extern u8 data_00787C74[];
extern u8 data_00787C7C[];
extern u8 data_00787C84[];
extern u8 data_00787C8C[];
extern u8 data_00787C94[];
extern u8 data_00787C9C[];
extern u8 data_00787CA4[];
extern u8 data_00787CAC[];
extern ActionSlotNames sObjHeartActionSlotNames;
extern u8 data_00787CC0[];
extern ActorProfile sObjHeartProfile;
extern ActionSlotNames sObjKokkoActionSlotNames;
extern u8 data_00789ED8[];
extern ActorProfile sObjKokkoProfile;
extern ActionSlotNames sObjHonekkoActionSlotNames;
extern u8 data_0078A140[];
extern ActorProfile sObjHonekkoProfile;
extern ActionSlotNames sObjKokkoMiniGameActionSlotNames;
extern u8 data_0078A3A8[];
extern ActorProfile sObjKokkoMiniGameProfile;
extern ActionSlotNames sObjKokkoBigActionSlotNames;
extern u8 data_0078A610[];
extern ActorProfile sObjKokkoBigProfile;
extern u8 data_0078A874[];
extern u8 data_0078A87C[];
extern u8 data_0078A884[];
extern u8 data_0078A894[];
extern u8 data_0078A89C[];
extern u8 data_0078A8A4[];
extern u8 data_0078A8AC[];
extern u8 data_0078A8B4[];
extern u8 data_0078A8BC[];
extern u8 data_0078A8C4[];
extern u8 data_0078A8CC[];
extern ActionSlotNames sObjMapleActionSlotNames;
extern u8 data_0078B068[];
extern ActorProfile sObjMapleProfile;
extern u8 data_0078B2CC[];
extern u8 data_0078B2D4[];
extern u8 data_0078B2DC[];
extern u8 data_0078B2EC[];
extern u8 data_0078B2F4[];
extern u8 data_0078B2FC[];
extern u8 data_0078B30C[];
extern f32 data_0078B320;
extern f32 data_0078B324;
extern f32 data_0078B328;
extern ActionSlotNames sObjPouchActionSlotNames;
extern u8 data_0078FBC0[];
extern ActorProfile sObjPouchProfile;
extern ActionSlotNames sObjRupeeActionSlotNames;
extern u8 data_007907C8[];
extern ActorProfile sObjRupeeProfile;
extern u8 data_0079667C[];
extern u8 data_00796684[];
extern u8 data_0079668C[];
extern u8 data_00796694[];
extern u8 data_0079669C[];
extern u8 data_007966A4[];
extern u8 data_007966AC[];
extern u8 data_007966B4[];
extern u8 data_007966BC[];
extern u8 data_007966C4[];
extern u8 data_007966CC[];
extern u8 data_007966D4[];
extern u8 data_007966DC[];
extern u8 data_007966E4[];
extern u8 data_007966EC[];
extern u8 data_007966F4[];
extern u8 data_007966FC[];
extern u8 data_00796704[];
extern u8 data_0079670C[];
extern u8 data_00796714[];
extern u8 data_0079671C[];
extern u8 data_00796724[];
extern u8 data_0079672C[];
extern u8 data_00796734[];
extern u8 data_0079673C[];
extern u8 data_00796744[];
extern u8 data_0079674C[];
extern u8 data_00796754[];
extern u8 data_0079675C[];
extern u8 data_00796764[];
extern u8 data_0079676C[];
extern ActionSlotNames sTagDummyActionSlotNames;
extern u8 data_007989E8[];
extern ActorProfile sTagDummyProfile;
extern f32 sIdentityMatrix33Elements[9];
extern u8 data_007A8108[];
extern s32 data_007A81A8;
extern s32 data_007A81AC;
extern s32 data_007A81B0;
extern f32 data_007A9148;
extern f32 data_007A914C;
extern f32 data_007A9150;
extern f32 data_007A9154;
extern f64 data_007A9158;
extern f64 data_007A9160;

void initObjArrowStatics()
{
    sObjArrowTimeouts.mInfiniteLow = -1;
    sObjArrowTimeouts.mInfiniteHigh = -1;
    sObjArrowTimeouts.mZeroLow = 0;
    sObjArrowTimeouts.mZeroHigh = 0;
    sObjArrowShapeSize.x = 0.15f;
    sObjArrowShapeSize.y = 0.25f;
    sObjArrowShapeSize.z = 0.3f;
    sObjArrowEnemyShapeSize.x = 0.15f;
    sObjArrowEnemyShapeSize.y = 0.25f;
    sObjArrowEnemyShapeSize.z = 0.4f;
    sObjArrowActionSlotNames.mPtrNum = 0;
    sObjArrowActionSlotNames.mPtrNumMax = 5;
    sObjArrowActionSlotNames.mPtrs = (void**)data_0078232C;
    new ((void*)&sObjArrowProfile) ActorProfile((s32)&createObjArrow, cActorId_ObjArrow, "ObjArrow", (sead::PtrArrayImpl*)&sObjArrowActionSlotNames, "\226\356" /* 矢 */, NULL);
}

void initObjBombLStatics()
{
    sObjBombLTimeouts.mInfiniteLow = -1;
    sObjBombLTimeouts.mInfiniteHigh = -1;
    sObjBombLTimeouts.mZeroLow = 0;
    sObjBombLTimeouts.mZeroHigh = 0;
    sObjBombLTurnSpeed = degToAngle(5.0f);
    new ((void*)sObjBombLMaterialAnimNames) sead::SafeString("damage");
    new ((void*)data_00782A78) sead::SafeString("start");
    new ((void*)sObjBombLAnimNames) sead::SafeString("damage");
    new ((void*)data_00782A88) sead::SafeString("walk");
    new ((void*)data_00782A90) sead::SafeString("birth");
    new ((void*)data_00782A98) sead::SafeString("start");
    sObjBombLActionSlotNames.mPtrNum = 0;
    sObjBombLActionSlotNames.mPtrNumMax = 5;
    sObjBombLActionSlotNames.mPtrs = (void**)data_00782814;
    new ((void*)&sObjBombLProfile) ActorProfile((s32)&createObjBombL, cActorId_ObjBombL, "ObjBombL", (sead::PtrArrayImpl*)&sObjBombLActionSlotNames, "\221\345\203\157\203\116\203\137\203\223" /* 大バクダン */, (f32*)data_006A0BC0);
}

void initObjBombStatics()
{
    sObjBombTimeouts.mInfiniteLow = -1;
    sObjBombTimeouts.mInfiniteHigh = -1;
    sObjBombTimeouts.mZeroLow = 0;
    sObjBombTimeouts.mZeroHigh = 0;
    new ((void*)sObjBombItemNames) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00782AA8) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00782AB0) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00782AB8) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00782AC0) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00782AC8) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00782AD0) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00782AD8) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00782AE0) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00782AE8) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00782AF0) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00782AF8) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00782B00) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00782B08) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00782B10) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00782B18) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00782B20) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00782B28) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00782B30) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00782B38) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00782B40) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00782B48) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00782B50) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00782B58) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00782B60) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00782B68) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00782B70) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00782B78) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00782B80) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00782B88) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00782B90) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00782B98) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sObjBombSActionSlotNames.mPtrNumMax = 5;
    sObjBombSActionSlotNames.mPtrs = (void**)data_00782BAC;
    sObjBombSActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjBombSProfile) ActorProfile((s32)&createObjBombS, cActorId_ObjBombS, "ObjBombS", (sead::PtrArrayImpl*)&sObjBombSActionSlotNames, "\203\157\203\116\203\137\203\223" /* バクダン */, NULL);
    sObjBombIceActionSlotNames.mPtrNumMax = 5;
    sObjBombIceActionSlotNames.mPtrs = (void**)data_00782E14;
    sObjBombIceActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjBombIceProfile) ActorProfile((s32)&createObjBombIce, cActorId_ObjBombIce, "ObjBombIce", (sead::PtrArrayImpl*)&sObjBombIceActionSlotNames, "\203\157\203\116\203\137\203\223\220\341\213\312" /* バクダン雪玉 */, NULL);
}

void initObjFairyStatics()
{
    sObjFairyTimeouts.mInfiniteLow = -1;
    sObjFairyTimeouts.mInfiniteHigh = -1;
    sObjFairyTimeouts.mZeroLow = 0;
    sObjFairyTimeouts.mZeroHigh = 0;
    new ((void*)sObjFairyItemNames) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00785D34) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00785D3C) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00785D44) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00785D4C) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00785D54) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00785D5C) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00785D64) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00785D6C) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00785D74) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00785D7C) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00785D84) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00785D8C) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00785D94) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00785D9C) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00785DA4) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00785DAC) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00785DB4) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00785DBC) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00785DC4) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00785DCC) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00785DD4) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00785DDC) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00785DE4) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00785DEC) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00785DF4) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00785DFC) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00785E04) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00785E0C) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00785E14) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00785E1C) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00785E24) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sObjFairyTurnSpeed = degToAngle(1.3f);
    sObjFairyReturnTurnSpeed = degToAngle(1.8f);
    sObjFairyCircleSpeedStart = degToAngle(15.0f);
    sObjFairyCircleSpeedStep = degToAngle(0.4f);
    sObjFairyCircleSpeedGoal = degToAngle(20.0f);
    sObjFairyAppearOffset.x = -0.2f;
    sObjFairyAppearOffset.y = 1.8f;
    sObjFairyAppearOffset.z = -0.5f;
    sObjFairyFlyAwayVelocity.x = 0.05f;
    sObjFairyFlyAwayVelocity.y = 0.05f;
    sObjFairyFlyAwayVelocity.z = 0.0f;
    sObjFairyFlyAwayAccel.x = 0.005f;
    sObjFairyFlyAwayAccel.y = 0.005f;
    sObjFairyFlyAwayAccel.z = 0.0f;
    new ((void*)sObjFairyAnimNames) sead::SafeString("Fairy");
    data_007860C0 = (s32)data_006F5988;
    data_007860C4 = "life";
    sObjFairyActionSlotNames.mPtrNum = 0;
    sObjFairyActionSlotNames.mPtrNumMax = 5;
    sObjFairyActionSlotNames.mPtrs = (void**)data_00785E38;
    new ((void*)&sObjFairyProfile) ActorProfile((s32)&createObjFairy, cActorId_ObjFairy, "ObjFairy", (sead::PtrArrayImpl*)&sObjFairyActionSlotNames, "\227\144\220\270" /* 妖精 */, NULL);
}

void initObjHeartStatics()
{
    sObjHeartTimeouts.mInfiniteLow = -1;
    sObjHeartTimeouts.mInfiniteHigh = -1;
    sObjHeartTimeouts.mZeroLow = 0;
    sObjHeartTimeouts.mZeroHigh = 0;
    new ((void*)sObjHeartItemNames) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_00787BBC) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00787BC4) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_00787BCC) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00787BD4) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_00787BDC) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00787BE4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_00787BEC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00787BF4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_00787BFC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00787C04) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_00787C0C) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_00787C14) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_00787C1C) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_00787C24) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_00787C2C) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_00787C34) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_00787C3C) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00787C44) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_00787C4C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00787C54) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_00787C5C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00787C64) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_00787C6C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00787C74) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_00787C7C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00787C84) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_00787C8C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00787C94) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_00787C9C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00787CA4) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_00787CAC) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sObjHeartActionSlotNames.mPtrNum = 0;
    sObjHeartActionSlotNames.mPtrNumMax = 5;
    sObjHeartActionSlotNames.mPtrs = (void**)data_00787CC0;
    new ((void*)&sObjHeartProfile) ActorProfile((s32)&createObjHeart, cActorId_ObjHeart, "ObjHeart", (sead::PtrArrayImpl*)&sObjHeartActionSlotNames, "\203\156\201\133\203\147" /* ハート */, NULL);
}

void initObjKokkoStatics()
{
    sObjKokkoTimeouts.mInfiniteLow = -1;
    sObjKokkoTimeouts.mInfiniteHigh = -1;
    sObjKokkoTimeouts.mZeroLow = 0;
    sObjKokkoTimeouts.mZeroHigh = 0;
    new ((void*)sObjKokkoArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0078A874) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0078A87C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0078A884) sead::SafeString("N_ArrowR_00");
    new ((void*)&sKokkoStartLabel) sead::SafeString("kokko_start");
    new ((void*)&sKokkoGameLabel) sead::SafeString("kokko_game");
    new ((void*)sObjKokkoAnimNames) sead::SafeString("wait");
    new ((void*)data_0078A894) sead::SafeString("walk");
    new ((void*)data_0078A89C) sead::SafeString("run");
    new ((void*)data_0078A8A4) sead::SafeString("damage");
    new ((void*)data_0078A8AC) sead::SafeString("run");
    new ((void*)data_0078A8B4) sead::SafeString("damage");
    new ((void*)data_0078A8BC) sead::SafeString("surprise");
    new ((void*)data_0078A8C4) sead::SafeString("fly");
    new ((void*)data_0078A8CC) sead::SafeString("fly");
    sKokkoFlashColor[0] = 128;
    sKokkoFlashColor[1] = 0;
    sKokkoFlashColor[2] = 0x64;
    sKokkoFlashColor[3] = 0xFF;
    s32 oneDegree = degToAngle(1.0f);
    sKokkoTurnSpeedMin = oneDegree;
    sKokkoTurnSpeedMax = degToAngle(2.0f);
    sKokkoWallAngle = degToAngle(135.0f);
    sKokkoAttackTurnSpeedMin = oneDegree;
    sKokkoAttackTurnSpeedMax = degToAngle(10.0f);
    sObjKokkoActionSlotNames.mPtrs = (void**)data_00789ED8;
    sObjKokkoActionSlotNames.mPtrNumMax = 5;
    sObjKokkoActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjKokkoProfile) ActorProfile((s32)&createObjKokko, cActorId_ObjKokko, "ObjKokko", (sead::PtrArrayImpl*)&sObjKokkoActionSlotNames, "\203\122\203\142\203\122" /* コッコ */, NULL);
    sObjHonekkoActionSlotNames.mPtrs = (void**)data_0078A140;
    sObjHonekkoActionSlotNames.mPtrNumMax = 5;
    sObjHonekkoActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjHonekkoProfile) ActorProfile((s32)&createObjHonekko, cActorId_ObjHonekko, "ObjHonekko", (sead::PtrArrayImpl*)&sObjHonekkoActionSlotNames, "\215\234\203\122\203\142\203\122" /* 骨コッコ */, NULL);
    sObjKokkoMiniGameActionSlotNames.mPtrs = (void**)data_0078A3A8;
    sObjKokkoMiniGameActionSlotNames.mPtrNumMax = 5;
    sObjKokkoMiniGameActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjKokkoMiniGameProfile) ActorProfile((s32)&createObjKokko, cActorId_ObjKokkoMiniGame, "ObjKokkoMiniGame", (sead::PtrArrayImpl*)&sObjKokkoMiniGameActionSlotNames, "\203\122\203\142\203\122\203\121\201\133\203\200\227\160" /* コッコゲーム用 */, NULL);
    sObjKokkoBigActionSlotNames.mPtrNumMax = 5;
    sObjKokkoBigActionSlotNames.mPtrs = (void**)data_0078A610;
    sObjKokkoBigActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjKokkoBigProfile) ActorProfile((s32)&createObjKokko, cActorId_ObjKokkoBig, "ObjKokkoBig", (sead::PtrArrayImpl*)&sObjKokkoBigActionSlotNames, "\203\122\203\142\203\122\203\121\201\133\203\200\227\160\203\146\203\165\203\122\203\142\203\122" /* コッコゲーム用デブコッコ */, NULL);
}

void initObjMapleStatics()
{
    sObjMapleTimeouts.mInfiniteLow = -1;
    sObjMapleTimeouts.mInfiniteHigh = -1;
    sObjMapleTimeouts.mZeroLow = 0;
    sObjMapleTimeouts.mZeroHigh = 0;
    new ((void*)sObjMapleArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0078B2CC) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0078B2D4) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0078B2DC) sead::SafeString("N_ArrowR_00");
    new ((void*)sObjMapleAnimNames) sead::SafeString("fly");
    new ((void*)data_0078B2EC) sead::SafeString("fly_talk");
    new ((void*)data_0078B2F4) sead::SafeString("fly_wait");
    new ((void*)data_0078B2FC) sead::SafeString("lower");
    new ((void*)sObjMapleBroomAnimNames) sead::SafeString("fly_wait");
    new ((void*)data_0078B30C) sead::SafeString("lower");
    sMapleTalkHeadAngle = degToAngle(-90.0f);
    sMaplePickUpOffset.z = 0.0f;
    sMaplePickUpOffset.x = 0.7f;
    sMaplePickUpOffset.y = 5.0f;
    data_0070F714 = degToAngle(0.2f);
    s32 oneDegree = degToAngle(1.0f);
    data_0070F718 = oneDegree;
    sMapleRiseTiltMaxStep = oneDegree;
    data_0070F720 = degToAngle(25.0f);
    sMapleSetDownTilt = degToAngle(-45.0f);
    sMapleTiltMinStep = degToAngle(0.0f);
    sMapleTiltMaxStep = degToAngle(2.0f);
    data_0078B320 = 0.0f;
    data_0078B324 = -0.2f;
    data_0078B328 = 0.0f;
    sMapleDeliveryOffset.z = 0.0f;
    sMapleDeliveryOffset.x = -2.0f;
    sMapleDeliveryOffset.y = 20.0f;
    sObjMapleActionSlotNames.mPtrNum = 0;
    sObjMapleActionSlotNames.mPtrNumMax = 5;
    sObjMapleActionSlotNames.mPtrs = (void**)data_0078B068;
    new ((void*)&sObjMapleProfile) ActorProfile((s32)&createObjMaple, cActorId_ObjMaple, "ObjMaple", (sead::PtrArrayImpl*)&sObjMapleActionSlotNames, "\203\170\203\213\203\217\201\133\203\166\203\201\203\103\203\166\203\213" /* ベルワープメイプル */, NULL);
}

void initObjPouchStatics()
{
    sObjPouchTimeouts.mInfiniteLow = -1;
    sObjPouchTimeouts.mInfiniteHigh = -1;
    sObjPouchTimeouts.mZeroLow = 0;
    sObjPouchTimeouts.mZeroHigh = 0;
    sObjPouchActionSlotNames.mPtrNum = 0;
    sObjPouchActionSlotNames.mPtrNumMax = 5;
    sObjPouchActionSlotNames.mPtrs = (void**)data_0078FBC0;
    new ((void*)&sObjPouchProfile) ActorProfile((s32)&createObjPouch, cActorId_ObjPouch, "ObjPouch", (sead::PtrArrayImpl*)&sObjPouchActionSlotNames, "\203\174\201\133\203\140" /* ポーチ */, NULL);
}

void initObjRupeeStatics()
{
    sObjRupeeTimeouts.mInfiniteLow = -1;
    sObjRupeeTimeouts.mInfiniteHigh = -1;
    sObjRupeeTimeouts.mZeroLow = 0;
    sObjRupeeTimeouts.mZeroHigh = 0;
    sObjRupeeActionSlotNames.mPtrNum = 0;
    sObjRupeeActionSlotNames.mPtrNumMax = 5;
    sObjRupeeActionSlotNames.mPtrs = (void**)data_007907C8;
    new ((void*)&sObjRupeeProfile) ActorProfile((s32)&createObjRupee, cActorId_ObjRupee, "ObjRupee", (sead::PtrArrayImpl*)&sObjRupeeActionSlotNames, "\203\213\203\163\201\133" /* ルピー */, NULL);
}

void initTimeouts_0059F220()
{
    sTimeouts_00711DB8.mInfiniteLow = -1;
    sTimeouts_00711DB8.mInfiniteHigh = -1;
    sTimeouts_00711DB8.mZeroLow = 0;
    sTimeouts_00711DB8.mZeroHigh = 0;
}

void initSoundMgrStatics()
{
    sSoundMgrTimeouts.mInfiniteLow = -1;
    sSoundMgrTimeouts.mInfiniteHigh = -1;
    sSoundMgrTimeouts.mZeroLow = 0;
    sSoundMgrTimeouts.mZeroHigh = 0;
    new ((void*)sSoundItemNames) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0079667C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00796684) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_0079668C) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00796694) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_0079669C) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_007966A4) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_007966AC) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_007966B4) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_007966BC) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_007966C4) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_007966CC) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007966D4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007966DC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_007966E4) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_007966EC) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_007966F4) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_007966FC) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_00796704) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_0079670C) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_00796714) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_0079671C) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_00796724) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_0079672C) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00796734) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0079673C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00796744) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0079674C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00796754) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0079675C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00796764) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0079676C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    new ((void*)&sSoundArchivePath) sead::SafeString("Sound/Jack.bcsar");
    __aeabi_atexit();
}

void initTagDummyStatics()
{
    sTagDummyTimeouts.mInfiniteLow = -1;
    sTagDummyTimeouts.mInfiniteHigh = -1;
    sTagDummyTimeouts.mZeroLow = 0;
    sTagDummyTimeouts.mZeroHigh = 0;
    sTagDummyActionSlotNames.mPtrNum = 0;
    sTagDummyActionSlotNames.mPtrNumMax = 5;
    sTagDummyActionSlotNames.mPtrs = (void**)data_007989E8;
    new ((void*)&sTagDummyProfile) ActorProfile((s32)&createTagDummy, cActorId_TagDummy, "TagDummy", (sead::PtrArrayImpl*)&sTagDummyActionSlotNames, "\203\137\203\176\201\133\203\136\203\117" /* ダミータグ */, NULL);
}

void initTimeouts_0059F6A4()
{
    sTimeouts_00712F88.mInfiniteLow = -1;
    sTimeouts_00712F88.mInfiniteHigh = -1;
    sTimeouts_00712F88.mZeroLow = 0;
    sTimeouts_00712F88.mZeroHigh = 0;
}

void initMatrix33Constants()
{
    sTimeouts_00714710.mInfiniteLow = -1;
    sTimeouts_00714710.mInfiniteHigh = -1;
    sTimeouts_00714710.mZeroLow = 0;
    sTimeouts_00714710.mZeroHigh = 0;
    sIdentityMatrix33Elements[0] = 1.0f;
    sIdentityMatrix33Elements[1] = 0.0f;
    sIdentityMatrix33Elements[2] = 0.0f;
    sIdentityMatrix33Elements[3] = 0.0f;
    sIdentityMatrix33Elements[4] = 1.0f;
    sIdentityMatrix33Elements[5] = 0.0f;
    sIdentityMatrix33Elements[6] = 0.0f;
    sIdentityMatrix33Elements[7] = 0.0f;
    sIdentityMatrix33Elements[8] = 1.0f;
}

void initTimeouts_0059F738()
{
    sTimeouts_00714740.mInfiniteLow = -1;
    sTimeouts_00714740.mInfiniteHigh = -1;
    sTimeouts_00714740.mZeroLow = 0;
    sTimeouts_00714740.mZeroHigh = 0;
}

void func_0059F764()
{
    data_00725958 = 0;
}

void initPaneTypeInfoStatics()
{
    sPaneTypeInfo = 0;
}

void initTimeouts_0059F78C()
{
    sTimeouts_007166C8.mInfiniteLow = -1;
    sTimeouts_007166C8.mInfiniteHigh = -1;
    sTimeouts_007166C8.mZeroLow = 0;
    sTimeouts_007166C8.mZeroHigh = 0;
}

void initTimeouts_0059F7B8()
{
    sTimeouts_00716618.mInfiniteLow = -1;
    sTimeouts_00716618.mInfiniteHigh = -1;
    sTimeouts_00716618.mZeroLow = 0;
    sTimeouts_00716618.mZeroHigh = 0;
}

void initQuatConstants()
{
    sQuatTimeouts.mInfiniteLow = -1;
    sQuatTimeouts.mInfiniteHigh = -1;
    sQuatTimeouts.mZeroLow = 0;
    sQuatTimeouts.mZeroHigh = 0;
    sIdentityQuat.x = 0.0f;
    sIdentityQuat.y = 0.0f;
    sIdentityQuat.z = 0.0f;
    sIdentityQuat.w = 1.0f;
    data_007A9160 = 1.0;
    data_007A9148 = 0.0f;
    data_007A914C = 0.0f;
    data_007A9150 = 0.0f;
    data_007A9154 = 0.0f;
    data_007A9158 = 0.0;
}

void initTimeouts_0059F878()
{
    sTimeouts_00715058.mInfiniteLow = -1;
    sTimeouts_00715058.mInfiniteHigh = -1;
    sTimeouts_00715058.mZeroLow = 0;
    sTimeouts_00715058.mZeroHigh = 0;
}

void func_0059F8A4()
{
    __aeabi_vec_ctor_nocookie_nodtor((void*)data_007A8108, (void*)&func_00118658, 8, 0x14);
    data_007A81A8 = 0;
    data_007A81AC = 0;
    data_007A81B0 = 0;
}

void initTimeouts_0059F8DC()
{
    sTimeouts_00706CE0.mInfiniteLow = -1;
    sTimeouts_00706CE0.mInfiniteHigh = -1;
    sTimeouts_00706CE0.mZeroLow = 0;
    sTimeouts_00706CE0.mZeroHigh = 0;
}

void initCameraMgrStatics()
{
    sCameraMgrTimeouts.mInfiniteLow = -1;
    sCameraMgrTimeouts.mInfiniteHigh = -1;
    sCameraMgrTimeouts.mZeroLow = 0;
    sCameraMgrTimeouts.mZeroHigh = 0;
}

void initCollisionConstants()
{
    sTimeouts_00709D80.mInfiniteLow = -1;
    sTimeouts_00709D80.mInfiniteHigh = -1;
    sTimeouts_00709D80.mZeroLow = 0;
    sTimeouts_00709D80.mZeroHigh = 0;
    data_007347D0 = 0.0f;
    data_007347D4 = 0.0f;
    data_007347D8 = 0.0f;
    data_007347DC = 1.0f;
    data_007347E0 = 1.0f;
    data_007347E4 = 1.0f;
    data_00709D70 = 0.0f;
    data_00709D74 = 0.0f;
    data_00709D78 = 0.0f;
    copy<3>((void*)data_007347E8, (void*)&sead::Vector3f::ones);
}

void initTimeouts_0059F9B4()
{
    sTimeouts_00709DA0.mInfiniteLow = -1;
    sTimeouts_00709DA0.mInfiniteHigh = -1;
    sTimeouts_00709DA0.mZeroLow = 0;
    sTimeouts_00709DA0.mZeroHigh = 0;
}

void initStageMgrStatics()
{
    sStageMgrTimeouts.mInfiniteLow = -1;
    sStageMgrTimeouts.mInfiniteHigh = -1;
    sStageMgrTimeouts.mZeroLow = 0;
    sStageMgrTimeouts.mZeroHigh = 0;
    new ((void*)sArrowPaneNames39) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0073502C) sead::SafeString("N_ArrowB_00");
    new ((void*)data_00735034) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0073503C) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initTimeouts_0059FA90()
{
    sTimeouts_0070A1C0.mInfiniteLow = -1;
    sTimeouts_0070A1C0.mInfiniteHigh = -1;
    sTimeouts_0070A1C0.mZeroLow = 0;
    sTimeouts_0070A1C0.mZeroHigh = 0;
}

void initTimeouts_0059FABC()
{
    sTimeouts_0070A1D0.mInfiniteLow = -1;
    sTimeouts_0070A1D0.mInfiniteHigh = -1;
    sTimeouts_0070A1D0.mZeroLow = 0;
    sTimeouts_0070A1D0.mZeroHigh = 0;
}

void initTimeouts_0059FAE8()
{
    sTimeouts_0070A200.mInfiniteLow = -1;
    sTimeouts_0070A200.mInfiniteHigh = -1;
    sTimeouts_0070A200.mZeroLow = 0;
    sTimeouts_0070A200.mZeroHigh = 0;
}

void initEnemyAmosStatics()
{
    EnemyShapeIndices iceGimosShapeIndices;
    EnemyShapeIndices shapeIndices;
    sEnemyAmosTimeouts.mInfiniteLow = -1;
    sEnemyAmosTimeouts.mInfiniteHigh = -1;
    sEnemyAmosTimeouts.mZeroLow = 0;
    sEnemyAmosTimeouts.mZeroHigh = 0;
    sEnemyAmosActionSlotNames.mPtrs = (void**)data_00735E58;
    sEnemyAmosActionSlotNames.mPtrNumMax = 5;
    sEnemyAmosActionSlotNames.mPtrNum = 0;
    f32* sEnemyAmosBaseScale2 = sEnemyAmosBaseScale;
    if (!sEnemyAmosBaseScale2) sEnemyAmosBaseScale2 = &sEnemyAmosDefaultBaseScale;
    new ((void*)&sEnemyAmosProfile) ActorProfile((s32)&createEnemyAmos, cActorId_EnemyAmos, "EnemyAmos", (sead::PtrArrayImpl*)&sEnemyAmosActionSlotNames, "\203\101\203\202\203\130" /* アモス */, sEnemyAmosBaseScale2);
    sEnemyGimosActionSlotNames.mPtrNumMax = 5;
    sEnemyGimosActionSlotNames.mPtrs = (void**)data_007360C0;
    sEnemyGimosActionSlotNames.mPtrNum = 0;
    f32* sEnemyGimosBaseScale2 = sEnemyGimosBaseScale;
    if (!sEnemyGimosBaseScale2) sEnemyGimosBaseScale2 = &sEnemyGimosDefaultBaseScale;
    new ((void*)&sEnemyGimosProfile) ActorProfile((s32)&createEnemyAmos, cActorId_EnemyGimos, "EnemyGimos", (sead::PtrArrayImpl*)&sEnemyGimosActionSlotNames, "\203\115\203\202\203\130" /* ギモス */, sEnemyGimosBaseScale2);
    sEnemyIceGimosActionSlotNames.mPtrNumMax = 5;
    sEnemyIceGimosActionSlotNames.mPtrs = (void**)data_00736328;
    sEnemyIceGimosActionSlotNames.mPtrNum = 0;
    f32* sEnemyIceGimosBaseScale2 = sEnemyIceGimosBaseScale;
    if (!sEnemyIceGimosBaseScale2) sEnemyIceGimosBaseScale2 = &sEnemyIceGimosDefaultBaseScale;
    new ((void*)&sEnemyIceGimosProfile) ActorProfile((s32)&createEnemyAmos, cActorId_EnemyIceGimos, "EnemyIceGimos", (sead::PtrArrayImpl*)&sEnemyIceGimosActionSlotNames, "\203\101\203\103\203\130\203\115\203\202\203\130" /* アイスギモス */, sEnemyIceGimosBaseScale2);
    sEnemyFireGimosActionSlotNames.mPtrNumMax = 5;
    sEnemyFireGimosActionSlotNames.mPtrs = (void**)data_00736590;
    sEnemyFireGimosActionSlotNames.mPtrNum = 0;
    f32* sEnemyFireGimosBaseScale2 = sEnemyFireGimosBaseScale;
    if (!sEnemyFireGimosBaseScale2) sEnemyFireGimosBaseScale2 = &sEnemyFireGimosDefaultBaseScale;
    new ((void*)&sEnemyFireGimosProfile) ActorProfile((s32)&createEnemyAmos, cActorId_EnemyFireGimos, "EnemyFireGimos", (sead::PtrArrayImpl*)&sEnemyFireGimosActionSlotNames, "\203\164\203\100\203\103\203\101\203\115\203\202\203\130" /* ファイアギモス */, sEnemyFireGimosBaseScale2);
    new ((void*)sEnemyGimosAnimNames) sead::SafeString("move");
    new ((void*)data_007367F4) sead::SafeString("touchdown");
    new ((void*)data_007367FC) sead::SafeString("damage");
    new ((void*)data_00736804) sead::SafeString("dead");
    new ((void*)data_0073680C) sead::SafeString("jitabata");
    new ((void*)data_00736814) sead::SafeString("piyopiyo");
    new ((void*)sEnemyGimosMaterialAnimNames) sead::SafeString("LavaAppear");
    new ((void*)data_00736824) sead::SafeString("LavaDisappear");
    sEnemyAmosSphereOffset.x = 0.0f;
    sEnemyAmosSphereOffset.y = 0.8f;
    sEnemyAmosSphereOffset.z = -0.4f;
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mAttack2 = -1;
    shapeIndices.mBody2 = -1;
    new ((void*)&sEnemyAmosParam) EnemyParam(0, 1, 0, 0, &shapeIndices, 0xB);
    iceGimosShapeIndices.mAttack = 0;
    iceGimosShapeIndices.mBody = 0;
    iceGimosShapeIndices.mCollision = 0;
    iceGimosShapeIndices.mAttack2 = -1;
    iceGimosShapeIndices.mBody2 = -1;
    new ((void*)&sEnemyIceGimosParam) EnemyParam("Ice_Gimos", 0, 1, 0, &iceGimosShapeIndices, 0xB);
}

void initEnemyBaseStatics()
{
    sEnemyBaseTimeouts.mInfiniteLow = -1;
    sEnemyBaseTimeouts.mInfiniteHigh = -1;
    sEnemyBaseTimeouts.mZeroLow = 0;
    sEnemyBaseTimeouts.mZeroHigh = 0;
    sEnemyFlashColor.a = 0xA0;
    sEnemyFlashColor.b = 0xFF;
    sEnemyFlashColor.g = 0xFF;
    sEnemyFlashColor.r = 0xFF;
    sBossFlashColor.a = 0xA0;
    sBossFlashColor.b = 0xFF;
    sBossFlashColor.g = 0xFF;
    sBossFlashColor.r = 0xFF;
    (u8&)sDefaultPulseColor = 0xFF;
    data_0070A5AD = 0x50;
    data_0070A5AE = 0x46;
    data_0070A5AF = 0x96;
}

void initEnemyPawnStatics()
{
    EnemyShapeIndices shapeIndices;
    sEnemyPawnTimeouts.mInfiniteLow = -1;
    sEnemyPawnTimeouts.mInfiniteHigh = -1;
    sEnemyPawnTimeouts.mZeroLow = 0;
    sEnemyPawnTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyPawnAnimNames) sead::SafeString("walk");
    new ((void*)data_00743E60) sead::SafeString("hit");
    new ((void*)data_00743E68) sead::SafeString("fall");
    new ((void*)data_00743E70) sead::SafeString("dead");
    new ((void*)data_00743E78) sead::SafeString("piyopiyo");
    new ((void*)sEnemyPawnMaterialAnimNames) sead::SafeString("Pawn");
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mBody2 = -1;
    shapeIndices.mAttack2 = -1;
    new ((void*)&sEnemyPawnParam) EnemyParam(0, 1, 0, 0, &shapeIndices, 0xB);
    sEnemyPawnActionSlotNames.mPtrNumMax = 5;
    sEnemyPawnActionSlotNames.mPtrs = (void**)data_00743BFC;
    sEnemyPawnActionSlotNames.mPtrNum = 0;
    f32* sEnemyPawnBaseScale2 = sEnemyPawnBaseScale;
    if (!sEnemyPawnBaseScale2) sEnemyPawnBaseScale2 = &sEnemyPawnDefaultBaseScale;
    new ((void*)&sEnemyPawnProfile) ActorProfile((s32)&createEnemyPawn, cActorId_EnemyPawn, "EnemyPawn", (sead::PtrArrayImpl*)&sEnemyPawnActionSlotNames, "\203\174\201\133\203\223" /* ポーン */, sEnemyPawnBaseScale2);
}

void initEnemyPopoStatics()
{
    EnemyShapeIndices shapeIndices;
    sEnemyPopoTimeouts.mInfiniteLow = -1;
    sEnemyPopoTimeouts.mInfiniteHigh = -1;
    sEnemyPopoTimeouts.mZeroLow = 0;
    sEnemyPopoTimeouts.mZeroHigh = 0;
    sEnemyPopoActionSlotNames.mPtrNumMax = 5;
    sEnemyPopoActionSlotNames.mPtrs = (void**)data_007450BC;
    sEnemyPopoActionSlotNames.mPtrNum = 0;
    f32* sEnemyPopoBaseScale2 = sEnemyPopoBaseScale;
    if (!sEnemyPopoBaseScale2) sEnemyPopoBaseScale2 = &sEnemyPopoDefaultBaseScale;
    new ((void*)&sEnemyPopoProfile) ActorProfile((s32)&createEnemyPopo, cActorId_EnemyPopo, "EnemyPopo", (sead::PtrArrayImpl*)&sEnemyPopoActionSlotNames, "\203\174\203\174" /* ポポ */, sEnemyPopoBaseScale2);
    sEnemyRedPopoActionSlotNames.mPtrNumMax = 5;
    sEnemyRedPopoActionSlotNames.mPtrs = (void**)data_00745324;
    sEnemyRedPopoActionSlotNames.mPtrNum = 0;
    f32* sEnemyRedPopoBaseScale2 = sEnemyRedPopoBaseScale;
    if (!sEnemyRedPopoBaseScale2) sEnemyRedPopoBaseScale2 = &sEnemyRedPopoDefaultBaseScale;
    new ((void*)&sEnemyRedPopoProfile) ActorProfile((s32)&createEnemyPopo, cActorId_EnemyRedPopo, "EnemyRedPopo", (sead::PtrArrayImpl*)&sEnemyRedPopoActionSlotNames, "\220\324\203\174\203\174" /* 赤ポポ */, sEnemyRedPopoBaseScale2);
    new ((void*)sEnemyPopoAnimNames) sead::SafeString("wait");
    new ((void*)data_00745588) sead::SafeString("walk");
    new ((void*)data_00745590) sead::SafeString("appear");
    new ((void*)data_00745598) sead::SafeString("jitabata");
    new ((void*)data_007455A0) sead::SafeString("piyopiyo");
    new ((void*)data_007455A8) sead::SafeString("damage");
    new ((void*)data_007455B0) sead::SafeString("dead_st");
    new ((void*)data_007455B8) sead::SafeString("dead_ed");
    sEnemyPopoSphereOffset.x = 0.0f;
    sEnemyPopoSphereOffset.y = 0.5f;
    sEnemyPopoSphereOffset.z = -0.5f;
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mBody2 = -1;
    shapeIndices.mAttack2 = -1;
    new ((void*)&sEnemyPopoParam) EnemyParam(0, 0, 0, 0, &shapeIndices, 0xB);
}

void initEnemyRopaStatics()
{
    EnemyShapeIndices shapeIndices;
    sEnemyRopaTimeouts.mInfiniteLow = -1;
    sEnemyRopaTimeouts.mInfiniteHigh = -1;
    sEnemyRopaTimeouts.mZeroLow = 0;
    sEnemyRopaTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyRopaAnimNames) sead::SafeString("wait");
    new ((void*)data_0074589C) sead::SafeString("jump_st");
    new ((void*)data_007458A4) sead::SafeString("jump_md");
    new ((void*)data_007458AC) sead::SafeString("jump_ed");
    new ((void*)data_007458B4) sead::SafeString("damage");
    new ((void*)data_007458BC) sead::SafeString("dead_st");
    new ((void*)data_007458C4) sead::SafeString("dead_ed");
    new ((void*)data_007458CC) sead::SafeString("jitabata");
    new ((void*)data_007458D4) sead::SafeString("piyopiyo");
    sEnemyRopaJumpTilt = degToAngle(20.0f);
    sEnemyRopaFallTilt = degToAngle(-20.0f);
    sEnemyRopaSphereOffset.x = 0.0f;
    sEnemyRopaSphereOffset.y = 0.4f;
    sEnemyRopaSphereOffset.z = -0.55f;
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mBody2 = -1;
    shapeIndices.mAttack2 = -1;
    new ((void*)&sEnemyRopaParam) EnemyParam(0, 1, 0, 0, &shapeIndices, 0xB);
    sEnemyRopaActionSlotNames.mPtrNumMax = 5;
    sEnemyRopaActionSlotNames.mPtrs = (void**)data_00745638;
    sEnemyRopaActionSlotNames.mPtrNum = 0;
    f32* sEnemyRopaBaseScale2 = sEnemyRopaBaseScale;
    if (!sEnemyRopaBaseScale2) sEnemyRopaBaseScale2 = &sEnemyRopaDefaultBaseScale;
    new ((void*)&sEnemyRopaProfile) ActorProfile((s32)&createEnemyRopa, cActorId_EnemyRopa, "EnemyRopa", (sead::PtrArrayImpl*)&sEnemyRopaActionSlotNames, "\203\215\201\133\203\160" /* ローパ */, sEnemyRopaBaseScale2);
}

void initEnemyRopeStatics()
{
    EnemyShapeIndices shapeIndices;
    sEnemyRopeTimeouts.mInfiniteLow = -1;
    sEnemyRopeTimeouts.mInfiniteHigh = -1;
    sEnemyRopeTimeouts.mZeroLow = 0;
    sEnemyRopeTimeouts.mZeroHigh = 0;
    sEnemyRopeActionSlotNames.mPtrNumMax = 5;
    sEnemyRopeActionSlotNames.mPtrs = (void**)data_0074593C;
    sEnemyRopeActionSlotNames.mPtrNum = 0;
    f32* sEnemyRopeBaseScale2 = sEnemyRopeBaseScale;
    if (!sEnemyRopeBaseScale2) sEnemyRopeBaseScale2 = &sEnemyRopeDefaultBaseScale;
    new ((void*)&sEnemyRopeProfile) ActorProfile((s32)&createEnemyRope, cActorId_EnemyRope, "EnemyRope", (sead::PtrArrayImpl*)&sEnemyRopeActionSlotNames, "\203\215\201\133\203\166(\214\365)" /* ロープ(光) */, sEnemyRopeBaseScale2);
    sEnemyBubbleRopeActionSlotNames.mPtrs = (void**)data_00745BA4;
    sEnemyBubbleRopeActionSlotNames.mPtrNumMax = 5;
    sEnemyBubbleRopeActionSlotNames.mPtrNum = 0;
    f32* sEnemyBubbleRopeBaseScale2 = sEnemyBubbleRopeBaseScale;
    if (!sEnemyBubbleRopeBaseScale2) sEnemyBubbleRopeBaseScale2 = &sEnemyBubbleRopeDefaultBaseScale;
    new ((void*)&sEnemyBubbleRopeProfile) ActorProfile((s32)&createEnemyBubbleRope, cActorId_EnemyBubbleRope, "EnemyBubbleRope", (sead::PtrArrayImpl*)&sEnemyBubbleRopeActionSlotNames, "\203\157\203\165\203\215\201\133\203\166(\210\305)" /* バブロープ(闇) */, sEnemyBubbleRopeBaseScale2);
    new ((void*)sEnemyRopeAnimNames) sead::SafeString("wait00");
    new ((void*)data_00745E08) sead::SafeString("move00");
    new ((void*)data_00745E10) sead::SafeString("run00");
    new ((void*)data_00745E18) sead::SafeString("fall00");
    new ((void*)data_00745E20) sead::SafeString("damage00");
    new ((void*)data_00745E28) sead::SafeString("piyopiyo00");
    new ((void*)data_00745E30) sead::SafeString("jitabata00");
    new ((void*)data_00745E38) sead::SafeString("dead00");
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mBody2 = -1;
    shapeIndices.mAttack2 = -1;
    new ((void*)&sEnemyRopeParam) EnemyParam(0, 1, 0, 0, &shapeIndices, 0xB);
}

void initEnemyStalStatics()
{
    EnemyShapeIndices shapeIndices;
    sEnemyStalTimeouts.mInfiniteLow = -1;
    sEnemyStalTimeouts.mInfiniteHigh = -1;
    sEnemyStalTimeouts.mZeroLow = 0;
    sEnemyStalTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyStalAnimNames) sead::SafeString("attack");
    new ((void*)data_0074BC94) sead::SafeString("damage");
    new ((void*)data_0074BC9C) sead::SafeString("move");
    new ((void*)data_0074BCA4) sead::SafeString("jitabata");
    new ((void*)data_0074BCAC) sead::SafeString("piyopiyo");
    new ((void*)data_0074BCB4) sead::SafeString("wait");
    new ((void*)data_0074BCBC) sead::SafeString("dead");
    sEnemyStalTurnSpeed = degToAngle(15.0f);
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mBody2 = -1;
    shapeIndices.mAttack2 = -1;
    new ((void*)&sEnemyStalParam) EnemyParam(0, 1, 0, 0, &shapeIndices, 0xB);
    sEnemyStalActionSlotNames.mPtrNumMax = 5;
    sEnemyStalActionSlotNames.mPtrs = (void**)data_0074BA30;
    sEnemyStalActionSlotNames.mPtrNum = 0;
    f32* sEnemyStalBaseScale2 = sEnemyStalBaseScale;
    if (!sEnemyStalBaseScale2) sEnemyStalBaseScale2 = &sEnemyStalDefaultBaseScale;
    new ((void*)&sEnemyStalProfile) ActorProfile((s32)&createEnemyStal, cActorId_EnemyStal, "EnemyStal", (sead::PtrArrayImpl*)&sEnemyStalActionSlotNames, "\203\130\203\136\203\213" /* スタル */, sEnemyStalBaseScale2);
}

void initEnemyTailStatics()
{
    EnemyShapeIndices shapeIndices;
    sEnemyTailTimeouts.mInfiniteLow = -1;
    sEnemyTailTimeouts.mInfiniteHigh = -1;
    sEnemyTailTimeouts.mZeroLow = 0;
    sEnemyTailTimeouts.mZeroHigh = 0;
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mBody2 = -1;
    shapeIndices.mAttack2 = -1;
    new ((void*)&sEnemyTailParam) EnemyParam(4, 0, 0, 0, &shapeIndices, 0xB);
    sEnemyTailActionSlotNames.mPtrNumMax = 5;
    sEnemyTailActionSlotNames.mPtrs = (void**)data_0074C300;
    sEnemyTailActionSlotNames.mPtrNum = 0;
    f32* sEnemyTailBaseScale2 = sEnemyTailBaseScale;
    if (!sEnemyTailBaseScale2) sEnemyTailBaseScale2 = &sEnemyTailDefaultBaseScale;
    new ((void*)&sEnemyTailProfile) ActorProfile((s32)&createEnemyTail, cActorId_EnemyTail, "EnemyTail", (sead::PtrArrayImpl*)&sEnemyTailActionSlotNames, "\203\145\201\133\203\213" /* テール */, sEnemyTailBaseScale2);
    sEnemyUraTailActionSlotNames.mPtrNumMax = 5;
    sEnemyUraTailActionSlotNames.mPtrs = (void**)data_0074C568;
    sEnemyUraTailActionSlotNames.mPtrNum = 0;
    f32* sEnemyUraTailBaseScale2 = sEnemyUraTailBaseScale;
    if (!sEnemyUraTailBaseScale2) sEnemyUraTailBaseScale2 = &sEnemyUraTailDefaultBaseScale;
    new ((void*)&sEnemyUraTailProfile) ActorProfile((s32)&createEnemyTail, cActorId_EnemyUraTail, "EnemyUraTail", (sead::PtrArrayImpl*)&sEnemyUraTailActionSlotNames, "\227\240\203\145\201\133\203\213" /* 裏テール */, sEnemyUraTailBaseScale2);
}

void initEnemyZoraStatics()
{
    EnemyShapeIndices shapeIndices;
    sEnemyZoraTimeouts.mInfiniteLow = -1;
    sEnemyZoraTimeouts.mInfiniteHigh = -1;
    sEnemyZoraTimeouts.mZeroLow = 0;
    sEnemyZoraTimeouts.mZeroHigh = 0;
    new ((void*)sEnemyZoraAnimNames) sead::SafeString("water_wait");
    new ((void*)data_0074EFCC) sead::SafeString("water_up");
    new ((void*)data_0074EFD4) sead::SafeString("water_turn");
    new ((void*)data_0074EFDC) sead::SafeString("water_fire_st");
    new ((void*)data_0074EFE4) sead::SafeString("water_fire_ed");
    new ((void*)data_0074EFEC) sead::SafeString("water_fire");
    new ((void*)data_0074EFF4) sead::SafeString("water_dive");
    new ((void*)data_0074EFFC) sead::SafeString("water_damage");
    new ((void*)data_0074F004) sead::SafeString("water_dead_fire");
    new ((void*)data_0074F00C) sead::SafeString("water_dead");
    new ((void*)data_0074F014) sead::SafeString("water_piyopiyo");
    new ((void*)&sEnemyZoraMouthJointName) sead::SafeString("mouth");
    shapeIndices.mAttack = 0;
    shapeIndices.mBody = 0;
    shapeIndices.mCollision = 0;
    shapeIndices.mBody2 = -1;
    shapeIndices.mAttack2 = -1;
    new ((void*)&sEnemyZoraParam) EnemyParam(0, 1, 0, 0, &shapeIndices, 0xB);
    sEnemyZoraActionSlotNames.mPtrs = (void**)data_0074EB00;
    sEnemyZoraActionSlotNames.mPtrNumMax = 5;
    sEnemyZoraActionSlotNames.mPtrNum = 0;
    f32* sEnemyZoraBaseScale2 = sEnemyZoraBaseScale;
    if (!sEnemyZoraBaseScale2) sEnemyZoraBaseScale2 = &sEnemyZoraDefaultBaseScale;
    new ((void*)&sEnemyZoraProfile) ActorProfile((s32)&createEnemyZora, cActorId_EnemyZora, "EnemyZora", (sead::PtrArrayImpl*)&sEnemyZoraActionSlotNames, "\203\135\201\133\203\211\223\107 \214\365" /* ゾーラ敵 光 */, sEnemyZoraBaseScale2);
    sEnemyKuActionSlotNames.mPtrNumMax = 5;
    sEnemyKuActionSlotNames.mPtrs = (void**)data_0074ED68;
    sEnemyKuActionSlotNames.mPtrNum = 0;
    f32* sEnemyKuBaseScale2 = sEnemyKuBaseScale;
    if (!sEnemyKuBaseScale2) sEnemyKuBaseScale2 = &sEnemyKuDefaultBaseScale;
    new ((void*)&sEnemyKuProfile) ActorProfile((s32)&createEnemyKu, cActorId_EnemyKu, "EnemyKu", (sead::PtrArrayImpl*)&sEnemyKuActionSlotNames, "\203\116\201\133\223\107 \210\305" /* クー敵 闇 */, sEnemyKuBaseScale2);
}

void initTimeouts_005A1084()
{
    sTimeouts_0070B650.mInfiniteLow = -1;
    sTimeouts_0070B650.mInfiniteHigh = -1;
    sTimeouts_0070B650.mZeroLow = 0;
    sTimeouts_0070B650.mZeroHigh = 0;
}

void initArrowPaneNames21()
{
    sTimeouts_0070B6C8.mInfiniteLow = -1;
    sTimeouts_0070B6C8.mInfiniteHigh = -1;
    sTimeouts_0070B6C8.mZeroLow = 0;
    sTimeouts_0070B6C8.mZeroHigh = 0;
    new ((void*)sArrowPaneNames21) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0074F1CC) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0074F1D4) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0074F1DC) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initTimeouts_005A1160()
{
    sTimeouts_0070B6E8.mInfiniteLow = -1;
    sTimeouts_0070B6E8.mInfiniteHigh = -1;
    sTimeouts_0070B6E8.mZeroLow = 0;
    sTimeouts_0070B6E8.mZeroHigh = 0;
}

void initArrowPaneNames14()
{
    sTimeouts_0070B750.mInfiniteLow = -1;
    sTimeouts_0070B750.mInfiniteHigh = -1;
    sTimeouts_0070B750.mZeroLow = 0;
    sTimeouts_0070B750.mZeroHigh = 0;
    new ((void*)sArrowPaneNames14) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0074F520) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0074F528) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0074F530) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initLayoutArchiveMgrStatics()
{
    sLayoutArchiveMgrTimeouts.mInfiniteLow = -1;
    sLayoutArchiveMgrTimeouts.mInfiniteHigh = -1;
    sLayoutArchiveMgrTimeouts.mZeroLow = 0;
    sLayoutArchiveMgrTimeouts.mZeroHigh = 0;
    new ((void*)sLayoutArchiveNames) sead::SafeString("Lyt_Boot");
    new ((void*)data_0074F5C8) sead::SafeString("Lyt_Collect");
    new ((void*)data_0074F5D0) sead::SafeString("Lyt_Common");
    new ((void*)data_0074F5D8) sead::SafeString("Lyt_Dark");
    new ((void*)data_0074F5E0) sead::SafeString("Lyt_Demo");
    new ((void*)data_0074F5E8) sead::SafeString("Lyt_Dungeon");
    new ((void*)data_0074F5F0) sead::SafeString("Lyt_Ending");
    new ((void*)data_0074F5F8) sead::SafeString("Lyt_Field");
    new ((void*)data_0074F600) sead::SafeString("Lyt_Game");
    new ((void*)data_0074F608) sead::SafeString("Lyt_Light");
    new ((void*)data_0074F610) sead::SafeString("Lyt_Menu");
    new ((void*)data_0074F618) sead::SafeString("Lyt_Versus");
    new ((void*)data_0074F620) sead::SafeString("Lyt_Obaba");
    new ((void*)data_0074F628) sead::SafeString("Lyt_PowerUp");
    new ((void*)data_0074F630) sead::SafeString("Lyt_Rental");
    new ((void*)data_0074F638) sead::SafeString("Lyt_Stadium");
    new ((void*)data_0074F640) sead::SafeString("");
    __aeabi_atexit();
}

void initFogMgrStatics()
{
    sFogMgrTimeouts.mInfiniteLow = -1;
    sFogMgrTimeouts.mInfiniteHigh = -1;
    sFogMgrTimeouts.mZeroLow = 0;
    sFogMgrTimeouts.mZeroHigh = 0;
    sFogNoDistance = -3.40282347e38f;
}

void initModelResourceMgrStatics()
{
    sModelResourceMgrTimeouts.mInfiniteLow = -1;
    sModelResourceMgrTimeouts.mInfiniteHigh = -1;
    sModelResourceMgrTimeouts.mZeroLow = 0;
    sModelResourceMgrTimeouts.mZeroHigh = 0;
    new ((void*)&sLoadingResourceName) sead::SafeString("");
    __aeabi_atexit();
}

void initTimeouts_005A14A0()
{
    sTimeouts_0070C988.mInfiniteLow = -1;
    sTimeouts_0070C988.mInfiniteHigh = -1;
    sTimeouts_0070C988.mZeroLow = 0;
    sTimeouts_0070C988.mZeroHigh = 0;
}

void initMassGrassStatics()
{
    sMassGrassTimeouts.mInfiniteLow = -1;
    sMassGrassTimeouts.mInfiniteHigh = -1;
    sMassGrassTimeouts.mZeroLow = 0;
    sMassGrassTimeouts.mZeroHigh = 0;
    sMassGrassBurnColors[0].a = 0x66;
    sMassGrassBurnColors[0].b = 0xD;
    sMassGrassBurnColors[0].g = 0x14;
    sMassGrassBurnColors[0].r = 0x46;
    sMassGrassBurnColors[1].a = 0xFF;
    sMassGrassBurnColors[1].b = 0x64;
    sMassGrassBurnColors[1].g = 0xA0;
    sMassGrassBurnColors[1].r = 0xFF;
    sMassGrassBurnColors[2].a = 0x66;
    sMassGrassBurnColors[2].b = 0xA;
    sMassGrassBurnColors[2].g = 0x19;
    sMassGrassBurnColors[2].r = 0x32;
    sMassGrassBurnColors[3].a = 0xFF;
    sMassGrassBurnColors[3].b = 0x78;
    sMassGrassBurnColors[3].g = 0xA0;
    sMassGrassBurnColors[3].r = 0xF0;
    (s32&)sMassGrassBurnCurves = (s32)data_006F7574;
    sMassGrassBurnCurves[0].mInfo.mCurveType = cCurveType_Hermit2D;
    sMassGrassBurnCurves[0].mInfo.mFloatNum = 0x1C;
    sMassGrassBurnCurves[0].mInfo.mUsedNum = 6;
    data_0076A981 = 4;
    sMassGrassBurnCurves[0].mFloats = &sMassGrassBurnCurveValues0[0];
    data_0076A984 = (s32)data_006F7574;
    sMassGrassBurnCurves[1].mInfo.mCurveType = cCurveType_Hermit2D;
    sMassGrassBurnCurves[1].mInfo.mFloatNum = 0x1C;
    sMassGrassBurnCurves[1].mInfo.mUsedNum = 6;
    data_0076A98D = 4;
    sMassGrassBurnCurves[1].mFloats = &sMassGrassBurnCurveValues1[0];
    data_0076A990 = (s32)data_006F7574;
    sMassGrassBurnCurves[2].mInfo.mCurveType = cCurveType_Hermit2D;
    sMassGrassBurnCurves[2].mInfo.mFloatNum = 0x1C;
    sMassGrassBurnCurves[2].mInfo.mUsedNum = 6;
    data_0076A999 = 4;
    sMassGrassBurnCurves[2].mFloats = &sMassGrassBurnCurveValues2[0];
    data_0076A99C = (s32)data_006F7574;
    sMassGrassBurnCurves[3].mInfo.mCurveType = cCurveType_Hermit2D;
    sMassGrassBurnCurves[3].mInfo.mFloatNum = 0x1C;
    sMassGrassBurnCurves[3].mInfo.mUsedNum = 6;
    data_0076A9A5 = 4;
    sMassGrassBurnCurves[3].mFloats = &sMassGrassBurnCurveValues3[0];
    sMassGrassActionSlotNames.mPtrNumMax = 5;
    sMassGrassActionSlotNames.mPtrs = (void**)data_00769D7C;
    sMassGrassActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassGrassProfile) ActorProfile((s32)&createMassGrass, cActorId_MassGrass, "MassGrass", (sead::PtrArrayImpl*)&sMassGrassActionSlotNames, "\221\220" /* 草 */, NULL);
    sMassGrassDarkActionSlotNames.mPtrNumMax = 5;
    sMassGrassDarkActionSlotNames.mPtrs = (void**)data_00769FE4;
    sMassGrassDarkActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassGrassDarkProfile) ActorProfile((s32)&createMassGrass, cActorId_MassGrassDark, "MassGrassDark", (sead::PtrArrayImpl*)&sMassGrassDarkActionSlotNames, "\221\220\201\151\210\305\201\152" /* 草（闇） */, NULL);
    sMassGrassHoleActionSlotNames.mPtrNumMax = 5;
    sMassGrassHoleActionSlotNames.mPtrs = (void**)data_0076A24C;
    sMassGrassHoleActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassGrassHoleProfile) ActorProfile((s32)&createMassGrassHole, cActorId_MassGrassHole, "MassGrassHole", (sead::PtrArrayImpl*)&sMassGrassHoleActionSlotNames, "\221\220\201\151\203\150\203\116\203\215\202\314\220\130\201\152" /* 草（ドクロの森） */, NULL);
    sMassLawnLightActionSlotNames.mPtrNumMax = 5;
    sMassLawnLightActionSlotNames.mPtrs = (void**)data_0076A4B4;
    sMassLawnLightActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassLawnLightProfile) ActorProfile((s32)&createMassLawn, cActorId_MassLawnLight, "MassLawnLight", (sead::PtrArrayImpl*)&sMassLawnLightActionSlotNames, "\216\305\221\220\201\151\214\365\201\152" /* 芝草（光） */, NULL);
    sMassLawnDarkActionSlotNames.mPtrs = (void**)data_0076A71C;
    sMassLawnDarkActionSlotNames.mPtrNumMax = 5;
    sMassLawnDarkActionSlotNames.mPtrNum = 0;
    new ((void*)&sMassLawnDarkProfile) ActorProfile((s32)&createMassLawn, cActorId_MassLawnDark, "MassLawnDark", (sead::PtrArrayImpl*)&sMassLawnDarkActionSlotNames, "\216\305\221\220\201\151\210\305\201\152" /* 芝草（闇） */, NULL);
}

void initMassRupeeStatics()
{
    sMassRupeeTimeouts.mInfiniteLow = -1;
    sMassRupeeTimeouts.mInfiniteHigh = -1;
    sMassRupeeTimeouts.mZeroLow = 0;
    sMassRupeeTimeouts.mZeroHigh = 0;
    sMassRupeeActionSlotNames.mPtrNum = 0;
    sMassRupeeActionSlotNames.mPtrNumMax = 5;
    sMassRupeeActionSlotNames.mPtrs = (void**)data_0076C42C;
    new ((void*)&sMassRupeeProfile) ActorProfile((s32)&createMassRupee, cActorId_MassRupee, "MassRupee", (sead::PtrArrayImpl*)&sMassRupeeActionSlotNames, "\203\213\203\163\201\133\201\151\222\274\222\165\202\253\201\152" /* ルピー（直置き） */, NULL);
}

void initMassShrubStatics()
{
    sMassShrubTimeouts.mInfiniteLow = -1;
    sMassShrubTimeouts.mInfiniteHigh = -1;
    sMassShrubTimeouts.mZeroLow = 0;
    sMassShrubTimeouts.mZeroHigh = 0;
    sMassShrubRollSpeed = degToAngle(6.0f);
    sMassShrubTurnSpeed = degToAngle(0.3f);
    sMassShrubLightActionSlotNames.mPtrNum = 0;
    sMassShrubLightActionSlotNames.mPtrNumMax = 5;
    sMassShrubLightActionSlotNames.mPtrs = (void**)data_0076C694;
    new ((void*)&sMassShrubLightProfile) ActorProfile((s32)&createMassShrubLight, cActorId_MassShrubLight, "MassShrubLight", (sead::PtrArrayImpl*)&sMassShrubLightActionSlotNames, "\222\341\226\330\201\151\214\365\201\152" /* 低木（光） */, NULL);
}
