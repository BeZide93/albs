#include "System/StaticInitializersMojBarrier.hpp"

#include "Actor/ActorFactories1.hpp"
#include "Actor/ActorIndex.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/EnemyJewelRockJointCallback.hpp"
#include "Actor/Enemy/ObjJavelin.hpp"
#include "Actor/Npc/NpcClimber.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcSahasrahla.hpp"
#include "Actor/Npc/NpcSoldier.hpp"
#include "Actor/Object/MojBarrier.hpp"
#include "Actor/Object/MojCurtain.hpp"
#include "Actor/Object/MojTileTornado.hpp"
#include "Actor/Object/ObjArrow.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Actor/Object/ObjFireBall.hpp"
#include "Actor/Object/ObjGoroIwa.hpp"
#include "Actor/Object/ObjGtEvSwordB.hpp"
#include "Actor/Object/ObjPendant.hpp"
#include "Actor/Player/PlayerStateSandRod.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Collision/WallTracerSteps.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/PerspectiveProjectionParts.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Input/PadStatus.hpp"
#include "Library/Applet.hpp"
#include "Library/EventSignaler.hpp"
#include "Library/GxCommands.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/OsHandleObjects.hpp"
#include "Library/UnusedNamedObject.hpp"
#include "Math/Angle.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Resource/SZSDecompressor.hpp"
#include "Scene/TaskCreators.hpp"
#include "System/ActionSlotNames.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/GameCoinData.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays14.hpp"
#include "System/StaticArrays15.hpp"
#include "System/StaticArrays18.hpp"
#include "System/StaticArrays19.hpp"
#include "System/StaticArrays7.hpp"
#include "System/StaticArrays8.hpp"
#include "System/StaticInitializersObjIceBlock.hpp"
#include "System/TaskClassId.hpp"
#include "System/TimeoutConstants.hpp"
#include "Types.hpp"

extern void initInputStatics() __asm__("func_005A82A4");
extern f32 sObjGoroIronDefaultBaseScale;
extern f32 sObjGoroNeedleDefaultBaseScale;
extern u8 data_006A6D04[];
extern u8 data_006F6A5C[];
extern TimeoutConstants sMojBarrierTimeouts;
extern TimeoutConstants sMojCurtainTimeouts;
extern TimeoutConstants sMojDoorKeyTimeouts;
extern TimeoutConstants sMojIceCubeTimeouts;
extern TimeoutConstants sMojLiftIceTimeouts;
extern TimeoutConstants sMojMokuzouTimeouts;
extern TimeoutConstants sFontMgrTimeouts;
extern TimeoutConstants sNpcClimberTimeouts;
extern sead::SafeString sNpcClimberHandJointName;
extern u8 data_0070DA5C[];
extern u8 data_0070DA68[];
extern u8 data_0070DA74[];
extern u8 data_0070DA80[];
extern u8 data_0070DA8C[];
extern u8 data_0070DA98[];
extern u8 data_0070DAA4[];
extern u8 data_0070DAB0[];
extern u8 data_0070DABC[];
extern u8 data_0070DAC8[];
extern u8 data_0070DAD4[];
extern u8 data_0070DAE0[];
extern u8 data_0070DAEC[];
extern u8 data_0070DAF8[];
extern TimeoutConstants sNpcSoldierTimeouts;
extern u8 data_0070EE5C[];
extern u8 data_0070EE68[];
extern u8 data_0070EE74[];
extern u8 data_0070EE80[];
extern u8 data_0070EE8C[];
extern u8 data_0070EE98[];
extern TimeoutConstants sObjCrystalTimeouts;
extern TimeoutConstants sObjEyeBallTimeouts;
extern f32* sObjGoroIronBaseScale;
extern f32* sObjGoroNeedleBaseScale;
extern TimeoutConstants sObjGoroIwaTimeouts;
extern TimeoutConstants sObjJavelinTimeouts;
extern TimeoutConstants sObjPendantTimeouts;
extern TimeoutConstants sObjPictureTimeouts;
extern TimeoutConstants sObjSandRodTimeouts;
extern TimeoutConstants sObjTornadeTimeouts;
extern TimeoutConstants sTimeouts_00711000;
extern TimeoutConstants sGameAudio3DMgrTimeouts;
extern TimeoutConstants sFaderMgrTimeouts;
extern TimeoutConstants sTimeouts_00712478;
extern TimeoutConstants sTimeouts_007124B8;
extern TimeoutConstants sTimeouts_00712528;
extern TimeoutConstants sTimeouts_007128F0;
extern TimeoutConstants sTaskRenderTimeouts;
extern TimeoutConstants sTimeouts_00713290;
extern TimeoutConstants sTimeouts_007132A0;
extern TimeoutConstants sTimeouts_007132B0;
extern TimeoutConstants sTimeouts_007132E0;
extern TimeoutConstants sTimeouts_00713340;
extern TimeoutConstants sTimeouts_007133E0;
extern TimeoutConstants sTimeouts_00714238;
extern TimeoutConstants sStereoCameraTimeouts;
extern TimeoutConstants sTimeouts_00714AE8;
extern TimeoutConstants sTimeouts_00714E70;
extern TimeoutConstants sTimeouts_00715100;
extern s32 data_007152D0;
extern s32 data_007152D4;
extern s32 data_007152D8;
extern s32 data_007152DC;
extern s32 data_007152F0;
extern s32 data_007152F4;
extern s32 data_007152F8;
extern s32 data_007152FC;
extern TimeoutConstants sTimeouts_007153A0;
extern s32 data_00715408;
extern TimeoutConstants sTimeouts_00715410;
extern TimeoutConstants sTimeouts_00715448;
extern TimeoutConstants sTimeouts_00715848;
extern TimeoutConstants sAppletSessionTimeouts;
extern TimeoutConstants sTimeouts_00715948;
extern TimeoutConstants sTimeouts_007161A8;
extern TimeoutConstants sTimeouts_00716508;
extern TimeoutConstants sTimeouts_00716658;
extern TimeoutConstants sTimeouts_007166E8;
extern TimeoutConstants sTimeouts_00725780;
extern TimeoutConstants sTimeouts_007257C8;
extern f32 data_00725988;
extern f32 data_0072598C;
extern f32 data_00725990;
extern s32 data_007259A4;
extern s32 data_007259A8;
extern s32 data_007259AC;
extern s32 data_007259B0;
extern s32 data_007259B4;
extern s32 data_007259B8;
extern s32 data_007259BC;
extern s32 data_007259C0;
extern s32 data_007259C4;
extern s32 data_007259C8;
extern s32 data_007259CC;
extern s32 data_007259D0;
extern s32 data_007259D4;
extern s32 data_007259D8;
extern s32 data_007259DC;
extern s32 data_007259E0;
extern ActionSlotNames sMojBarrierActionSlotNames;
extern u8 data_0074FD54[];
extern ActorProfile sMojBarrierProfile;
extern u8 data_0074FFB8[];
extern ActionSlotNames sMojCurtainActionSlotNames;
extern u8 data_007530B4[];
extern ActorProfile sMojCurtainProfile;
extern u8 data_00753318[];
extern u8 data_00753320[];
extern u8 data_00753330[];
extern ActionSlotNames sMojDoorKeyActionSlotNames;
extern u8 data_007555CC[];
extern ActorProfile sMojDoorKeyProfile;
extern ActionSlotNames sMojIceCubeActionSlotNames;
extern u8 data_00758894[];
extern ActorProfile sMojIceCubeProfile;
extern ActionSlotNames sMojLiftIceActionSlotNames;
extern u8 data_00759C9C[];
extern ActorProfile sMojLiftIceProfile;
extern ActionSlotNames sMojMokuzouActionSlotNames;
extern u8 data_0075A41C[];
extern ActorProfile sMojMokuzouProfile;
extern ActionSlotNames sNpcClimberActionSlotNames;
extern u8 data_00771210[];
extern ActorProfile sNpcClimberProfile;
extern u8 data_00771474[];
extern u8 data_0077147C[];
extern u8 data_00771484[];
extern ActionSlotNames sNpcSoldierActionSlotNames;
extern u8 data_0077FD1C[];
extern ActorProfile sNpcSoldierProfile;
extern u8 data_0077FF80[];
extern u8 data_0077FF88[];
extern u8 data_0077FF90[];
extern ActionSlotNames sObjCrystalActionSlotNames;
extern u8 data_00783FF8[];
extern ActorProfile sObjCrystalProfile;
extern ActionSlotNames sObjEyeBallActionSlotNames;
extern u8 data_00785AD0[];
extern ActorProfile sObjEyeBallProfile;
extern ActionSlotNames sObjGoroIwaActionSlotNames;
extern u8 data_00786830[];
extern ActorProfile sObjGoroIwaProfile;
extern ActionSlotNames sObjGoroIronActionSlotNames;
extern u8 data_00786A98[];
extern ActorProfile sObjGoroIronProfile;
extern ActionSlotNames sObjGoroNeedleActionSlotNames;
extern u8 data_00786D00[];
extern ActorProfile sObjGoroNeedleProfile;
extern ActionSlotNames sObjJavelinActionSlotNames;
extern u8 data_00788F98[];
extern ActorProfile sObjJavelinProfile;
extern ActionSlotNames sObjPendantActionSlotNames;
extern u8 data_0078D884[];
extern ActorProfile sObjPendantProfile;
extern u8 data_0078DAE8[];
extern u8 data_0078DAF0[];
extern u8 data_0078DAF8[];
extern ActionSlotNames sObjPictureMapleActionSlotNames;
extern u8 data_0078DB18[];
extern ActorProfile sObjPictureMapleProfile;
extern ActionSlotNames sObjPictureBlacksmithBoyActionSlotNames;
extern u8 data_0078DD80[];
extern ActorProfile sObjPictureBlacksmithBoyProfile;
extern ActionSlotNames sObjPictureSahasPupilWarpActionSlotNames;
extern u8 data_0078DFE8[];
extern ActorProfile sObjPictureSahasPupilWarpProfile;
extern ActionSlotNames sObjPicturePriestGirlActionSlotNames;
extern u8 data_0078E250[];
extern ActorProfile sObjPicturePriestGirlProfile;
extern ActionSlotNames sObjPictureInpaActionSlotNames;
extern u8 data_0078E4B8[];
extern ActorProfile sObjPictureInpaProfile;
extern ActionSlotNames sObjPictureMountaineerActionSlotNames;
extern u8 data_0078E720[];
extern ActorProfile sObjPictureMountaineerProfile;
extern ActionSlotNames sObjPictureZoraQueenActionSlotNames;
extern u8 data_0078E988[];
extern ActorProfile sObjPictureZoraQueenProfile;
extern u8 data_0078EBEC[];
extern u8 data_0078EBF4[];
extern u8 data_0078EBFC[];
extern u8 data_0078EC0C[];
extern u8 data_0078EC14[];
extern u8 data_0078EC1C[];
extern u8 data_0078EC24[];
extern u8 data_0078EC2C[];
extern u8 data_0078EC34[];
extern u8 data_0079174C[];
extern u8 data_00791754[];
extern u8 data_0079175C[];
extern u8 data_00791764[];
extern u8 data_0079176C[];
extern u8 data_00791774[];
extern u8 data_0079177C[];
extern u8 data_00791784[];
extern u8 data_0079178C[];
extern u8 data_00791794[];
extern u8 data_0079179C[];
extern u8 data_007917A4[];
extern u8 data_007917AC[];
extern u8 data_007917B4[];
extern u8 data_007917BC[];
extern u8 data_007917C4[];
extern u8 data_007917CC[];
extern u8 data_007917D4[];
extern u8 data_007917DC[];
extern u8 data_007917E4[];
extern u8 data_007917EC[];
extern u8 data_007917F4[];
extern u8 data_007917FC[];
extern u8 data_00791804[];
extern u8 data_0079180C[];
extern u8 data_00791814[];
extern u8 data_0079181C[];
extern u8 data_00791824[];
extern u8 data_0079182C[];
extern u8 data_00791834[];
extern u8 data_0079183C[];
extern ActionSlotNames sObjSandRodActionSlotNames;
extern u8 data_00791850[];
extern ActorProfile sObjSandRodProfile;
extern ActionSlotNames sObjTornadeActionSlotNames;
extern u8 data_007946F4[];
extern ActorProfile sObjTornadeProfile;
extern u8 data_0079C8A4[];
extern u8 data_0079C8AC[];
extern u8 data_0079C8B4[];
extern u8 data_0079E0DC[];
extern f64 data_007A9178;
extern f64 data_007A9180;
extern f64 data_007A9188;
extern f64 data_007A9190;
extern f64 data_007A9198;
extern f64 data_007A91A0;
extern f64 data_007A91A8;
extern f64 data_007A91B0;
extern f64 data_007A91B8;
extern f64 data_007A91C0;
extern f64 data_007A91C8;
extern f64 data_007A91D0;
extern f64 data_007A91D8;
extern f64 data_007A91E0;
extern f64 data_007A91E8;
extern f64 data_007A91F0;
extern f64 data_007A91F8;
extern f64 data_007A9200;
extern f64 data_007A9208;
extern f64 data_007A9210;
extern f32 data_007A9218;
extern f32 data_007A921C;
extern f32 data_007A9220;
extern f32 data_007A9224;
extern f32 data_007A9228;
extern f32 data_007A922C;
extern s32 data_007A926C;
extern s32 data_007A9270;
extern s32 data_007A9274;
extern s32 data_007A9278;
extern s32 data_007A927C;
extern s32 data_007A9280;
extern s32 data_007A9284;
extern s32 data_007A9288;
extern s32 data_007A928C;
extern s32 data_007A9290;
extern s32 data_007A9294;
extern s32 data_007A9298;
extern s32 data_007A92A8;
extern s32 data_007A92AC;
extern s32 data_007A92B0;
extern s32 data_007A92B4;
extern s32 data_007A92B8;
extern s32 data_007A92BC;
extern s32 data_007A92C0;
extern s32 data_007A92C4;
extern s32 data_007A92C8;
extern s32 data_007A92CC;
extern s32 data_007A92D0;
extern s32 data_007A92D4;
extern s32 data_007A92D8;
extern s32 data_007A92DC;
extern s32 data_007A92E0;
extern f64 data_007A92E8;
extern f64 data_007A92F0;
extern f64 data_007A92F8;
extern f64 data_007A9300;
extern f64 data_007A9308;
extern f64 data_007A9310;
extern f64 data_007A9318;
extern f64 data_007A9320;
extern f64 data_007A9328;
extern f64 data_007A9330;
extern f64 data_007A9338;
extern f64 data_007A9340;
extern f64 data_007A9348;
extern f64 data_007A9350;
extern f64 data_007A9358;
extern f64 data_007A9360;
extern f64 data_007A9368;
extern f64 data_007A9370;
extern f64 data_007A9378;
extern f64 data_007A9380;
extern f64 data_007A9388;
extern f64 data_007A9390;
extern f64 data_007A9398;
extern f64 data_007A93A0;
extern f32 data_007A93AC;
extern f32 data_007A93B0;
extern f32 data_007A93B4;
extern f32 data_007A93B8;
extern f32 data_007A93BC;
extern f32 data_007A93C0;
extern f32 data_007A93C4;
extern f32 data_007A93C8;
extern f32 data_007A93CC;
extern f32 data_007A93D0;
extern f32 data_007A93D4;
extern f32 data_007A93D8;
extern f32 data_007A93DC;
extern f32 data_007A93E0;
extern f32 data_007A93E4;
extern s32 data_007A9408;
extern s32 data_007A940C;
extern s32 data_007A9410;
extern s32 data_007A9414;
extern s32 data_007A9418;
extern s32 data_007A941C;
extern s32 data_007A9420;
extern s32 data_007A9424;
extern s32 data_007A9428;
extern s32 data_007A942C;
extern s32 data_007A9430;
extern s32 data_007A9434;
extern s32 data_007A9438;
extern s32 data_007A943C;
extern s32 data_007A9440;
extern s32 data_007A9444;
extern s32 data_007A9448;
extern s32 data_007A944C;
extern s32 data_007A9450;
extern s32 data_007A9454;
extern s32 data_007A9458;
extern s32 data_007A945C;
extern s32 data_007A9460;
extern s32 data_007A9464;
extern s32 data_007A9468;
extern s32 data_007A946C;
extern s32 data_007A9470;
extern s32 data_007A9474;
extern s32 data_007A9478;
extern s32 data_007A947C;
extern s32 data_007A9480;
extern s32 data_007A9484;
extern s32 data_007A9488;
extern s32 data_007A948C;
extern s32 data_007A9490;
extern s32 data_007A9494;
extern s32 data_007A9498;
extern s32 data_007A949C;
extern s32 data_007A94A0;
extern s32 data_007A94A4;
extern s32 data_007A94A8;
extern s32 data_007A94AC;
extern s32 data_007A94B0;
extern s32 data_007A94B4;
extern s32 data_007A94B8;
extern s32 data_007A94BC;
extern s32 data_007A94C0;
extern s32 data_007A94C4;
extern f64 data_007A94C8;
extern f64 data_007A94D0;
extern f64 data_007A94D8;
extern f64 data_007A94E0;
extern f64 data_007A94E8;
extern f64 data_007A94F0;
extern f64 data_007A94F8;
extern f64 data_007A9500;
extern f32 data_007A9508;
extern f32 data_007A950C;
extern f32 data_007A9510;
extern f32 data_007A9514;
extern f32 data_007A9518;
extern f32 data_007A951C;
extern f32 data_007A9520;
extern f32 data_007A9524;
extern f32 data_007A9528;
extern f32 data_007A952C;
extern f32 data_007A9530;
extern f32 data_007A9534;
extern f32 data_007A9538;
extern f32 data_007A953C;
extern f32 data_007A9540;
extern f32 data_007A9544;
extern f64 data_007A9548;
extern f64 data_007A9550;
extern f64 data_007A9558;
extern f64 data_007A9560;
extern f64 data_007A9568;
extern f64 data_007A9570;
extern f32 data_007A9578;
extern f32 data_007A957C;
extern f32 data_007A9580;
extern f32 data_007A9584;
extern f64 data_007A9588;
extern f64 data_007A9590;
extern f64 data_007A9598;
extern f64 data_007A95A0;
extern f64 data_007A95A8;
extern f64 data_007A95B0;
extern sead::Matrix33f sZeroMatrix33;
extern f32 data_007A9600;
extern f32 data_007A9604;
extern f32 data_007A9608;
extern f32 data_007A960C;
extern f32 data_007A9610;
extern f32 data_007A9614;
extern f32 data_007A9618;
extern f32 data_007A961C;
extern f32 data_007A9620;
extern f32 data_007A9624;
extern f32 data_007A9628;
extern f32 data_007A962C;
extern f32 data_007A9630;
extern f32 data_007A9634;
extern f64 data_007A9638;
extern f64 data_007A9640;
extern f64 data_007A9648;
extern f64 data_007A9650;
extern f64 data_007A9658;
extern f64 data_007A9660;
extern f32 data_007A9668;
extern f32 data_007A966C;
extern f32 data_007A9670;
extern f32 data_007A9674;
extern f32 data_007A9678;
extern f32 data_007A967C;
extern f32 data_007A9680;
extern f32 data_007A9684;
extern f32 data_007A9688;
extern f32 data_007A968C;
extern f32 data_007A9690;
extern f32 data_007A9694;
extern f64 data_007A9698;
extern f64 data_007A96A0;
extern f64 data_007A96A8;
extern f64 data_007A96B0;
extern f64 data_007A96B8;
extern f32 data_007A9720;
extern f32 data_007A9724;
extern f32 data_007A9728;
extern f32 data_007A972C;
extern f32 data_007A9730;
extern f32 data_007A9734;
extern f32 data_007A9738;
extern f32 data_007A973C;
extern f64 data_007A9740;
extern f64 data_007A9748;
extern f64 data_007A9750;
extern f64 data_007A9758;
extern f64 data_007A9760;
extern f64 data_007A9768;
extern f64 data_007A9770;
extern f64 data_007A9778;
extern f64 data_007A9780;
extern f64 data_007A9788;
extern f64 data_007A9790;
extern f64 data_007A9798;
extern f64 data_007A97A0;
extern f32 data_007A97A8;
extern f32 data_007A97AC;
extern f32 data_007A97B0;
extern f32 data_007A97B4;
extern f32 data_007A97B8;
extern f32 data_007A97BC;
extern f32 data_007A97C0;
extern f32 data_007A97C4;
extern f32 data_007A97C8;
extern f32 data_007A97CC;
extern f32 data_007A97D0;
extern f32 data_007A97D4;
extern f64 data_007A97D8;
extern f64 data_007A97E0;
extern f64 data_007A97E8;
extern f64 data_007A97F0;
extern f64 data_007A97F8;
extern f64 data_007A9800;
extern f64 data_007A9808;
extern f64 data_007A9810;
extern f64 data_007A9818;
extern sead::Matrix44f sZeroMatrix44;

void initMojBarrierStatics()
{
    sMojBarrierTimeouts.mInfiniteLow = -1;
    sMojBarrierTimeouts.mInfiniteHigh = -1;
    sMojBarrierTimeouts.mZeroLow = 0;
    sMojBarrierTimeouts.mZeroHigh = 0;
    new ((void*)sMojBarrierMaterialAnimNames) sead::SafeString("Barrier");
    new ((void*)data_0074FFB8) sead::SafeString("Hide");
    sMojBarrierModelOffset.x = 0.0f;
    sMojBarrierModelOffset.y = 0.0f;
    sMojBarrierModelOffset.z = -8.0f;
    sMojBarrierCameraAngleX = degToAngle(35.0f);
    sMojBarrierCameraAngleY = degToAngle(0.0f);
    sMojBarrierCameraOffset.x = 0.0f;
    sMojBarrierCameraOffset.y = 2.3f;
    sMojBarrierCameraOffset.z = 2.5f;
    sMojBarrierActionSlotNames.mPtrNum = 0;
    sMojBarrierActionSlotNames.mPtrNumMax = 5;
    sMojBarrierActionSlotNames.mPtrs = (void**)data_0074FD54;
    new ((void*)&sMojBarrierProfile) ActorProfile((s32)&createMojBarrier, cActorId_MojBarrier, "MojBarrier", (sead::PtrArrayImpl*)&sMojBarrierActionSlotNames, "\214\213\212\105" /* 結界 */, NULL);
}

void initMojCurtainStatics()
{
    sMojCurtainTimeouts.mInfiniteLow = -1;
    sMojCurtainTimeouts.mInfiniteHigh = -1;
    sMojCurtainTimeouts.mZeroLow = 0;
    sMojCurtainTimeouts.mZeroHigh = 0;
    sMojCurtainActionSlotNames.mPtrNum = 0;
    sMojCurtainActionSlotNames.mPtrNumMax = 5;
    sMojCurtainActionSlotNames.mPtrs = (void**)data_007530B4;
    new ((void*)&sMojCurtainProfile) ActorProfile((s32)&createMojCurtain, cActorId_MojCurtain, "MojCurtain", (sead::PtrArrayImpl*)&sMojCurtainActionSlotNames, "\203\112\201\133\203\145\203\223" /* カーテン */, NULL);
    new ((void*)sMojCurtainAnimNames) sead::SafeString("wait");
    new ((void*)data_00753318) sead::SafeString("fire");
    new ((void*)data_00753320) sead::SafeString("cut");
    new ((void*)sMojCurtainMaterialAnimNames) sead::SafeString("fire");
    new ((void*)data_00753330) sead::SafeString("cut");
}

void initMojDoorKeyStatics()
{
    sMojDoorKeyTimeouts.mInfiniteLow = -1;
    sMojDoorKeyTimeouts.mInfiniteHigh = -1;
    sMojDoorKeyTimeouts.mZeroLow = 0;
    sMojDoorKeyTimeouts.mZeroHigh = 0;
    new ((void*)sMojDoorKeyAnimNames) sead::SafeString("DoorKey");
    sMojDoorKeyActionSlotNames.mPtrNum = 0;
    sMojDoorKeyActionSlotNames.mPtrNumMax = 5;
    sMojDoorKeyActionSlotNames.mPtrs = (void**)data_007555CC;
    new ((void*)&sMojDoorKeyProfile) ActorProfile((s32)&createMojDoorKey, cActorId_MojDoorKey, "MojDoorKey", (sead::PtrArrayImpl*)&sMojDoorKeyActionSlotNames, "\214\256\203\150\203\101" /* 鍵ドア */, NULL);
}

void initMojIceCubeStatics()
{
    sMojIceCubeTimeouts.mInfiniteLow = -1;
    sMojIceCubeTimeouts.mInfiniteHigh = -1;
    sMojIceCubeTimeouts.mZeroLow = 0;
    sMojIceCubeTimeouts.mZeroHigh = 0;
    sMojIceCubeActionSlotNames.mPtrNum = 0;
    sMojIceCubeActionSlotNames.mPtrNumMax = 5;
    sMojIceCubeActionSlotNames.mPtrs = (void**)data_00758894;
    new ((void*)&sMojIceCubeProfile) ActorProfile((s32)&createMojIceCube, cActorId_MojIceCube, "MojIceCube", (sead::PtrArrayImpl*)&sMojIceCubeActionSlotNames, "\225\130\203\165\203\215\203\142\203\116\201\151\221\345\201\152" /* 氷ブロック（大） */, NULL);
}

void initMojLiftIceStatics()
{
    sMojLiftIceTimeouts.mInfiniteLow = -1;
    sMojLiftIceTimeouts.mInfiniteHigh = -1;
    sMojLiftIceTimeouts.mZeroLow = 0;
    sMojLiftIceTimeouts.mZeroHigh = 0;
    sMojLiftIceActionSlotNames.mPtrNum = 0;
    sMojLiftIceActionSlotNames.mPtrNumMax = 5;
    sMojLiftIceActionSlotNames.mPtrs = (void**)data_00759C9C;
    new ((void*)&sMojLiftIceProfile) ActorProfile((s32)&createMojLiftIce, cActorId_MojLiftIce, "MojLiftIce", (sead::PtrArrayImpl*)&sMojLiftIceActionSlotNames, "\227\254\225\130\203\212\203\164\203\147" /* 流氷リフト */, NULL);
}

void initMojMokuzouStatics()
{
    sMojMokuzouTimeouts.mInfiniteLow = -1;
    sMojMokuzouTimeouts.mInfiniteHigh = -1;
    sMojMokuzouTimeouts.mZeroLow = 0;
    sMojMokuzouTimeouts.mZeroHigh = 0;
    sMojMokuzouActionSlotNames.mPtrNum = 0;
    sMojMokuzouActionSlotNames.mPtrNumMax = 5;
    sMojMokuzouActionSlotNames.mPtrs = (void**)data_0075A41C;
    new ((void*)&sMojMokuzouProfile) ActorProfile((s32)&createMojMokuzou, cActorId_MojMokuzou, "MojMokuzou", (sead::PtrArrayImpl*)&sMojMokuzouActionSlotNames, "\226\330\221\234" /* 木像 */, NULL);
}

void initFontMgrStatics()
{
    sFontMgrTimeouts.mInfiniteLow = -1;
    sFontMgrTimeouts.mInfiniteHigh = -1;
    sFontMgrTimeouts.mZeroLow = 0;
    sFontMgrTimeouts.mZeroHigh = 0;
}

void initNpcClimberStatics()
{
    sNpcClimberTimeouts.mInfiniteLow = -1;
    sNpcClimberTimeouts.mInfiniteHigh = -1;
    sNpcClimberTimeouts.mZeroLow = 0;
    sNpcClimberTimeouts.mZeroHigh = 0;
    new ((void*)sNpcClimberArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_00771474) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077147C) sead::SafeString("N_ArrowL_00");
    new ((void*)data_00771484) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcClimberSubModelAnimTable) sead::SafeString("wait");
    new ((void*)data_0070DA5C) sead::SafeString("talk");
    new ((void*)data_0070DA68) sead::SafeString("step");
    new ((void*)data_0070DA74) sead::SafeString("walk");
    new ((void*)data_0070DA80) sead::SafeString("wait_down");
    new ((void*)data_0070DA8C) sead::SafeString("talk_down");
    new ((void*)data_0070DA98) sead::SafeString("wait_bottle");
    new ((void*)data_0070DAA4) sead::SafeString("talk_bottle");
    new ((void*)data_0070DAB0) sead::SafeString("happy_down");
    new ((void*)data_0070DABC) sead::SafeString("drink_down");
    new ((void*)data_0070DAC8) sead::SafeString("drink_ed");
    new ((void*)data_0070DAD4) sead::SafeString("pass");
    new ((void*)data_0070DAE0) sead::SafeString("wait_bar");
    new ((void*)data_0070DAEC) sead::SafeString("talk_bar");
    new ((void*)data_0070DAF8) sead::SafeString("step_bar");
    new ((void*)&sNpcClimberHandJointName) sead::SafeString("HandR");
    sNpcClimberParam.mWalkSpeed = 0.04f;
    sNpcClimberParam.mScale = 1.0f;
    sNpcClimberParam.mLookTurnMin = 1.5f;
    sNpcClimberParam.mLookTurnMax = 5.0f;
    sNpcClimberParam.mLookDistance = 3.0f;
    sNpcClimberParam.mInteractRadius = 1.25f;
    sNpcClimberParam.mBlendFrames = 0xB;
    sNpcClimberParam.mLookAngle = 0x5F;
    sNpcClimberParam.mTalkAngle = 0xB4;
    sNpcClimberParam.mCameraPitch = 0xEE;
    sNpcClimberParam.mMinHeadPitch = 0xEC;
    sNpcClimberParam.mMaxHeadPitch = 0xF;
    sNpcClimberParam.mMaxHeadYaw = 0x28;
    sNpcClimberParam.mMaxSpineYaw = 0x14;
    sNpcClimberActionSlotNames.mPtrNum = 0;
    sNpcClimberActionSlotNames.mPtrNumMax = 5;
    sNpcClimberActionSlotNames.mPtrs = (void**)data_00771210;
    new ((void*)&sNpcClimberProfile) ActorProfile((s32)&createNpcClimber, cActorId_NpcClimber, "NpcClimber", (sead::PtrArrayImpl*)&sNpcClimberActionSlotNames, "\223\157\216\122\216\322" /* 登山者 */, NULL);
}

void initNpcSoldierStatics()
{
    sNpcSoldierTimeouts.mInfiniteLow = -1;
    sNpcSoldierTimeouts.mInfiniteHigh = -1;
    sNpcSoldierTimeouts.mZeroLow = 0;
    sNpcSoldierTimeouts.mZeroHigh = 0;
    new ((void*)sNpcSoldierArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0077FF80) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0077FF88) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0077FF90) sead::SafeString("N_ArrowR_00");
    new ((void*)sNpcSoldierAnimTable) sead::SafeString("wait");
    new ((void*)data_0070EE5C) sead::SafeString("talk");
    new ((void*)data_0070EE68) sead::SafeString("step");
    new ((void*)data_0070EE74) sead::SafeString("walk");
    new ((void*)data_0070EE80) sead::SafeString("cut");
    new ((void*)data_0070EE8C) sead::SafeString("cutturn");
    new ((void*)data_0070EE98) sead::SafeString("clean");
    new ((void*)sNpcSoldierExtraAnimNames) sead::SafeString("item");
    sNpcSoldierParam.mWalkSpeed = 0.05f;
    sNpcSoldierParam.mScale = 1.0f;
    sNpcSoldierParam.mLookTurnMin = 1.5f;
    sNpcSoldierParam.mLookTurnMax = 5.0f;
    sNpcSoldierParam.mLookDistance = 3.0f;
    sNpcSoldierParam.mInteractRadius = 1.2f;
    sNpcSoldierParam.mBlendFrames = 0xE;
    sNpcSoldierParam.mLookAngle = 0x5A;
    sNpcSoldierParam.mTalkAngle = 0xB4;
    sNpcSoldierParam.mCameraPitch = 0xEE;
    sNpcSoldierParam.mMinHeadPitch = 0xEC;
    sNpcSoldierParam.mMaxHeadPitch = 0xF;
    sNpcSoldierParam.mMaxHeadYaw = 0x1E;
    sNpcSoldierParam.mMaxSpineYaw = 0x14;
    sNpcSoldierModelInfo.mType = 1;
    sNpcSoldierModelInfo.mModelIndex = 0;
    sNpcSoldierModelInfo.mIndex = 0;
    sNpcSoldierModelInfo.mInteractShapeIndex = 0;
    sNpcSoldierModelInfo.unkD = 1;
    sNpcSoldierActionSlotNames.mPtrNum = 0;
    sNpcSoldierActionSlotNames.mPtrNumMax = 5;
    sNpcSoldierActionSlotNames.mPtrs = (void**)data_0077FD1C;
    new ((void*)&sNpcSoldierProfile) ActorProfile((s32)&createNpcSoldier, cActorId_NpcSoldier, "NpcSoldier", (sead::PtrArrayImpl*)&sNpcSoldierActionSlotNames, "NPC\225\272\216\155" /* NPC兵士 */, NULL);
}

void initObjCrystalStatics()
{
    sObjCrystalTimeouts.mInfiniteLow = -1;
    sObjCrystalTimeouts.mInfiniteHigh = -1;
    sObjCrystalTimeouts.mZeroLow = 0;
    sObjCrystalTimeouts.mZeroHigh = 0;
    sObjCrystalActionSlotNames.mPtrNum = 0;
    sObjCrystalActionSlotNames.mPtrNumMax = 5;
    sObjCrystalActionSlotNames.mPtrs = (void**)data_00783FF8;
    new ((void*)&sObjCrystalProfile) ActorProfile((s32)&createObjCrystal, cActorId_ObjCrystal, "ObjCrystal", (sead::PtrArrayImpl*)&sObjCrystalActionSlotNames, "\203\116\203\212\203\130\203\136\203\213" /* クリスタル */, NULL);
}

void initObjEyeBallStatics()
{
    sObjEyeBallTimeouts.mInfiniteLow = -1;
    sObjEyeBallTimeouts.mInfiniteHigh = -1;
    sObjEyeBallTimeouts.mZeroLow = 0;
    sObjEyeBallTimeouts.mZeroHigh = 0;
    sObjEyeBallActionSlotNames.mPtrNum = 0;
    sObjEyeBallActionSlotNames.mPtrNumMax = 5;
    sObjEyeBallActionSlotNames.mPtrs = (void**)data_00785AD0;
    new ((void*)&sObjEyeBallProfile) ActorProfile((s32)&createObjEyeBall, cActorId_ObjEyeBall, "ObjEyeBall", (sead::PtrArrayImpl*)&sObjEyeBallActionSlotNames, "\226\332\213\312" /* 目玉 */, NULL);
}

void initObjGoroIwaStatics()
{
    sObjGoroIwaTimeouts.mInfiniteLow = -1;
    sObjGoroIwaTimeouts.mInfiniteHigh = -1;
    sObjGoroIwaTimeouts.mZeroLow = 0;
    sObjGoroIwaTimeouts.mZeroHigh = 0;
    sObjGoroIwaActionSlotNames.mPtrNumMax = 5;
    sObjGoroIwaActionSlotNames.mPtrs = (void**)data_00786830;
    sObjGoroIwaActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjGoroIwaProfile) ActorProfile((s32)&createObjGoroIwa, cActorId_ObjGoroIwa, "ObjGoroIwa", (sead::PtrArrayImpl*)&sObjGoroIwaActionSlotNames, "\203\123\203\215\212\342" /* ゴロ岩 */, NULL);
    sObjGoroIronActionSlotNames.mPtrNumMax = 5;
    sObjGoroIronActionSlotNames.mPtrs = (void**)data_00786A98;
    sObjGoroIronActionSlotNames.mPtrNum = 0;
    f32* goroIronBaseScale = sObjGoroIronBaseScale;
    if (!goroIronBaseScale) goroIronBaseScale = &sObjGoroIronDefaultBaseScale;
    new ((void*)&sObjGoroIronProfile) ActorProfile((s32)&createObjGoroIwa, cActorId_ObjGoroIron, "ObjGoroIron", (sead::PtrArrayImpl*)&sObjGoroIronActionSlotNames, "\203\123\203\215\223\123\213\205" /* ゴロ鉄球 */, goroIronBaseScale);
    sObjGoroNeedleActionSlotNames.mPtrNumMax = 5;
    sObjGoroNeedleActionSlotNames.mPtrs = (void**)data_00786D00;
    sObjGoroNeedleActionSlotNames.mPtrNum = 0;
    f32* goroNeedleBaseScale = sObjGoroNeedleBaseScale;
    if (!goroNeedleBaseScale) goroNeedleBaseScale = &sObjGoroNeedleDefaultBaseScale;
    new ((void*)&sObjGoroNeedleProfile) ActorProfile((s32)&createObjGoroIwa, cActorId_ObjGoroNeedle, "ObjGoroNeedle", (sead::PtrArrayImpl*)&sObjGoroNeedleActionSlotNames, "\203\123\203\215\202\306\202\260\223\123\213\205" /* ゴロとげ鉄球 */, goroNeedleBaseScale);
    sObjGoroIwaEmptyBox.mMin.x = 0.0f;
    sObjGoroIwaEmptyBox.mMax.x = 0.0f;
    sObjGoroIwaEmptyBox.mMin.y = 0.0f;
    sObjGoroIwaEmptyBox.mMax.y = 0.0f;
    sObjGoroIwaEmptyBox.mMin.z = 0.0f;
    sObjGoroIwaEmptyBox.mMax.z = 0.0f;
}

void initObjJavelinStatics()
{
    sObjJavelinTimeouts.mInfiniteLow = -1;
    sObjJavelinTimeouts.mInfiniteHigh = -1;
    sObjJavelinTimeouts.mZeroLow = 0;
    sObjJavelinTimeouts.mZeroHigh = 0;
    sObjJavelinShapeOffset.x = 0.0f;
    sObjJavelinShapeOffset.y = 0.0f;
    sObjJavelinShapeOffset.z = 0.8f;
    sObjJavelinTipOffset.x = 0.0f;
    sObjJavelinTipOffset.y = 0.0f;
    sObjJavelinTipOffset.z = 0.4f;
    sObjJavelinFallPitchMax = degToAngle(15.0f);
    sObjJavelinActionSlotNames.mPtrNum = 0;
    sObjJavelinActionSlotNames.mPtrNumMax = 5;
    sObjJavelinActionSlotNames.mPtrs = (void**)data_00788F98;
    new ((void*)&sObjJavelinProfile) ActorProfile((s32)&createObjJavelin, cActorId_ObjJavelin, "ObjJavelin", (sead::PtrArrayImpl*)&sObjJavelinActionSlotNames, "\223\212\221\204" /* 投槍 */, NULL);
}

void initObjPendantStatics()
{
    sObjPendantTimeouts.mInfiniteLow = -1;
    sObjPendantTimeouts.mInfiniteHigh = -1;
    sObjPendantTimeouts.mZeroLow = 0;
    sObjPendantTimeouts.mZeroHigh = 0;
    new ((void*)sObjPendantArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0078DAE8) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0078DAF0) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0078DAF8) sead::SafeString("N_ArrowR_00");
    sObjPendantActionSlotNames.mPtrNum = 0;
    sObjPendantActionSlotNames.mPtrNumMax = 5;
    sObjPendantActionSlotNames.mPtrs = (void**)data_0078D884;
    new ((void*)&sObjPendantProfile) ActorProfile((s32)&createObjPendant, cActorId_ObjPendant, "ObjPendant", (sead::PtrArrayImpl*)&sObjPendantActionSlotNames, "\203\171\203\223\203\137\203\223\203\147" /* ペンダント */, NULL);
    new ((void*)sObjPendantMaterialAnimNames) sead::SafeString("Pendant");
    sObjPendantCameraOffset.x = 0.0f;
    sObjPendantCameraOffset.y = 1.0f;
    sObjPendantCameraOffset.z = 0.0f;
    sObjPendantFloatAngleSpeed = degToAngle(3.0f);
}

void initObjPictureStatics()
{
    sObjPictureTimeouts.mInfiniteLow = -1;
    sObjPictureTimeouts.mInfiniteHigh = -1;
    sObjPictureTimeouts.mZeroLow = 0;
    sObjPictureTimeouts.mZeroHigh = 0;
    new ((void*)sObjPictureArrowPaneNames) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0078EBEC) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0078EBF4) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0078EBFC) sead::SafeString("N_ArrowR_00");
    new ((void*)sObjPictureMessageLabels) sead::SafeString("Sand_picture");
    new ((void*)data_0078EC0C) sead::SafeString("Dark_picture");
    new ((void*)data_0078EC14) sead::SafeString("Hagure_picture");
    new ((void*)data_0078EC1C) sead::SafeString("Dokuro_picture");
    new ((void*)data_0078EC24) sead::SafeString("Kame_picture");
    new ((void*)data_0078EC2C) sead::SafeString("Ice_picture");
    new ((void*)data_0078EC34) sead::SafeString("Water_picture");
    sObjPictureMapleActionSlotNames.mPtrNumMax = 5;
    sObjPictureMapleActionSlotNames.mPtrs = (void**)data_0078DB18;
    sObjPictureMapleActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjPictureMapleProfile) ActorProfile((s32)&createObjPicture, cActorId_ObjPictureMaple, "ObjPictureMaple", (sead::PtrArrayImpl*)&sObjPictureMapleActionSlotNames, "\214\253\216\322\202\314\212\107\201\106\203\201\203\103\203\166\203\213" /* 賢者の絵：メイプル */, NULL);
    sObjPictureBlacksmithBoyActionSlotNames.mPtrNumMax = 5;
    sObjPictureBlacksmithBoyActionSlotNames.mPtrs = (void**)data_0078DD80;
    sObjPictureBlacksmithBoyActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjPictureBlacksmithBoyProfile) ActorProfile((s32)&createObjPicture, cActorId_ObjPictureBlacksmithBoy, "ObjPictureBlacksmithBoy", (sead::PtrArrayImpl*)&sObjPictureBlacksmithBoyActionSlotNames, "\214\253\216\322\202\314\212\107\201\106\220\145\225\373\202\314\221\247\216\161" /* 賢者の絵：親方の息子 */, NULL);
    sObjPictureSahasPupilWarpActionSlotNames.mPtrs = (void**)data_0078DFE8;
    sObjPictureSahasPupilWarpActionSlotNames.mPtrNumMax = 5;
    sObjPictureSahasPupilWarpActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjPictureSahasPupilWarpProfile) ActorProfile((s32)&createObjPicture, cActorId_ObjPictureSahasPupilWarp, "ObjPictureSahasPupilWarp", (sead::PtrArrayImpl*)&sObjPictureSahasPupilWarpActionSlotNames, "\214\253\216\322\202\314\212\107\201\106\203\211\203\116\203\140\203\203\201\151\203\217\201\133\203\166\227\160\201\152" /* 賢者の絵：ラクチャ（ワープ用） */, NULL);
    sObjPicturePriestGirlActionSlotNames.mPtrNumMax = 5;
    sObjPicturePriestGirlActionSlotNames.mPtrs = (void**)data_0078E250;
    sObjPicturePriestGirlActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjPicturePriestGirlProfile) ActorProfile((s32)&createObjPicture, cActorId_ObjPicturePriestGirl, "ObjPicturePriestGirl", (sead::PtrArrayImpl*)&sObjPicturePriestGirlActionSlotNames, "\214\253\216\322\202\314\212\107\201\106\203\126\203\130\203\136\201\133" /* 賢者の絵：シスター */, NULL);
    sObjPictureInpaActionSlotNames.mPtrs = (void**)data_0078E4B8;
    sObjPictureInpaActionSlotNames.mPtrNumMax = 5;
    sObjPictureInpaActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjPictureInpaProfile) ActorProfile((s32)&createObjPicture, cActorId_ObjPictureInpa, "ObjPictureInpa", (sead::PtrArrayImpl*)&sObjPictureInpaActionSlotNames, "\214\253\216\322\202\314\212\107\201\106\203\103\203\223\203\160" /* 賢者の絵：インパ */, NULL);
    sObjPictureMountaineerActionSlotNames.mPtrNumMax = 5;
    sObjPictureMountaineerActionSlotNames.mPtrs = (void**)data_0078E720;
    sObjPictureMountaineerActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjPictureMountaineerProfile) ActorProfile((s32)&createObjPicture, cActorId_ObjPictureMountaineer, "ObjPictureMountaineer", (sead::PtrArrayImpl*)&sObjPictureMountaineerActionSlotNames, "\214\253\216\322\202\314\212\107\201\106\215\172\220\316\211\256" /* 賢者の絵：鉱石屋 */, NULL);
    sObjPictureZoraQueenActionSlotNames.mPtrNumMax = 5;
    sObjPictureZoraQueenActionSlotNames.mPtrs = (void**)data_0078E988;
    sObjPictureZoraQueenActionSlotNames.mPtrNum = 0;
    new ((void*)&sObjPictureZoraQueenProfile) ActorProfile((s32)&createObjPicture, cActorId_ObjPictureZoraQueen, "ObjPictureZoraQueen", (sead::PtrArrayImpl*)&sObjPictureZoraQueenActionSlotNames, "\214\253\216\322\202\314\212\107\201\106\203\135\201\133\203\211\203\116\203\102\201\133\203\223" /* 賢者の絵：ゾーラクィーン */, NULL);
}

void initObjSandRodStatics()
{
    sObjSandRodTimeouts.mInfiniteLow = -1;
    sObjSandRodTimeouts.mInfiniteHigh = -1;
    sObjSandRodTimeouts.mZeroLow = 0;
    sObjSandRodTimeouts.mZeroHigh = 0;
    new ((void*)sObjSandRodItemNames) sead::SafeString("\202\310\202\265" /* なし */);
    new ((void*)data_0079174C) sead::SafeString("\214\225" /* 剣 */);
    new ((void*)data_00791754) sead::SafeString("\217\202" /* 盾 */);
    new ((void*)data_0079175C) sead::SafeString("\213\174" /* 弓 */);
    new ((void*)data_00791764) sead::SafeString("\203\165\201\133\203\201\203\211\203\223" /* ブーメラン */);
    new ((void*)data_0079176C) sead::SafeString("\203\157\203\116\203\137\203\223" /* バクダン */);
    new ((void*)data_00791774) sead::SafeString("\203\164\203\100\203\103\203\204\201\133\203\215\203\142\203\150" /* ファイヤーロッド */);
    new ((void*)data_0079177C) sead::SafeString("\203\101\203\103\203\130\203\215\203\142\203\150" /* アイスロッド */);
    new ((void*)data_00791784) sead::SafeString("\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */);
    new ((void*)data_0079178C) sead::SafeString("\203\147\203\213\203\154\201\133\203\150\203\215\203\142\203\150" /* トルネードロッド */);
    new ((void*)data_00791794) sead::SafeString("\203\156\203\223\203\175\201\133" /* ハンマー */);
    new ((void*)data_0079179C) sead::SafeString("\203\164\203\142\203\116\203\126\203\207\203\142\203\147" /* フックショット */);
    new ((void*)data_007917A4) sead::SafeString("\203\171\203\113\203\124\203\130\203\165\201\133\203\143" /* ペガサスブーツ */);
    new ((void*)data_007917AC) sead::SafeString("\222\216\202\240\202\335" /* 虫あみ */);
    new ((void*)data_007917B4) sead::SafeString("\203\112\203\223\203\145\203\211" /* カンテラ */);
    new ((void*)data_007917BC) sead::SafeString("\203\161\203\223\203\147\203\201\203\113\203\154" /* ヒントメガネ */);
    new ((void*)data_007917C4) sead::SafeString("\213\363\202\253\203\162\203\223" /* 空きビン */);
    new ((void*)data_007917CC) sead::SafeString("\220\324\202\255\202\267\202\350" /* 赤くすり */);
    new ((void*)data_007917D4) sead::SafeString("\211\251\203\116\203\130\203\212" /* 黄クスリ */);
    new ((void*)data_007917DC) sead::SafeString("\216\207\203\116\203\130\203\212" /* 紫クスリ */);
    new ((void*)data_007917E4) sead::SafeString("\220\302\203\116\203\130\203\212" /* 青クスリ */);
    new ((void*)data_007917EC) sead::SafeString("\227\144\220\270" /* 妖精 */);
    new ((void*)data_007917F4) sead::SafeString("\203\156\203\140" /* ハチ */);
    new ((void*)data_007917FC) sead::SafeString("\211\251\213\340\203\156\203\140" /* 黄金ハチ */);
    new ((void*)data_00791804) sead::SafeString("\203\137\203\212\203\101\203\223" /* ダリアン */);
    new ((void*)data_0079180C) sead::SafeString("\203\150\203\215\203\223" /* ドロン */);
    new ((void*)data_00791814) sead::SafeString("\203\156\201\133\203\147" /* ハート */);
    new ((void*)data_0079181C) sead::SafeString("\220\324\202\350\202\361\202\262" /* 赤りんご */);
    new ((void*)data_00791824) sead::SafeString("\220\302\202\350\202\361\202\262" /* 青りんご */);
    new ((void*)data_0079182C) sead::SafeString("\203\201\203\142\203\132\201\133\203\127\203\173\203\147\203\213" /* メッセージボトル */);
    new ((void*)data_00791834) sead::SafeString("\213\215\223\373" /* 牛乳 */);
    new ((void*)data_0079183C) sead::SafeString("\217\156\220\254\213\215\223\373" /* 熟成牛乳 */);
    sObjSandRodActionSlotNames.mPtrNum = 0;
    sObjSandRodActionSlotNames.mPtrNumMax = 5;
    sObjSandRodActionSlotNames.mPtrs = (void**)data_00791850;
    new ((void*)&sObjSandRodProfile) ActorProfile((s32)&createObjSandRod, cActorId_ObjSandRod, "ObjSandRod", (sead::PtrArrayImpl*)&sObjSandRodActionSlotNames, "\203\124\203\223\203\150\203\215\203\142\203\150" /* サンドロッド */, NULL);
}

void initObjTornadeStatics()
{
    sObjTornadeTimeouts.mInfiniteLow = -1;
    sObjTornadeTimeouts.mInfiniteHigh = -1;
    sObjTornadeTimeouts.mZeroLow = 0;
    sObjTornadeTimeouts.mZeroHigh = 0;
    sObjTornadeActionSlotNames.mPtrNum = 0;
    sObjTornadeActionSlotNames.mPtrNumMax = 5;
    sObjTornadeActionSlotNames.mPtrs = (void**)data_007946F4;
    new ((void*)&sObjTornadeProfile) ActorProfile((s32)&createObjTornade, cActorId_ObjTornade, "ObjTornade", (sead::PtrArrayImpl*)&sObjTornadeActionSlotNames, "\202\275\202\302\202\334\202\253" /* たつまき */, NULL);
}

void initTimeouts_005A7C94()
{
    sTimeouts_00711000.mInfiniteLow = -1;
    sTimeouts_00711000.mInfiniteHigh = -1;
    sTimeouts_00711000.mZeroLow = 0;
    sTimeouts_00711000.mZeroHigh = 0;
}

void initGameAudio3DMgrStatics()
{
    sGameAudio3DMgrTimeouts.mInfiniteLow = -1;
    sGameAudio3DMgrTimeouts.mInfiniteHigh = -1;
    sGameAudio3DMgrTimeouts.mZeroLow = 0;
    sGameAudio3DMgrTimeouts.mZeroHigh = 0;
}

void initFaderMgrStatics()
{
    sFaderMgrTimeouts.mInfiniteLow = -1;
    sFaderMgrTimeouts.mInfiniteHigh = -1;
    sFaderMgrTimeouts.mZeroLow = 0;
    sFaderMgrTimeouts.mZeroHigh = 0;
    sFaderClassIds[0].mType = 2;
    sFaderClassIds[0].mFactory = (s32)&createTaskLoadingFader;
    sFaderClassIds[1].mType = 2;
    sFaderClassIds[1].mFactory = (s32)&createTaskCircleWipe;
    sFaderClassIds[2].mType = 2;
    sFaderClassIds[2].mFactory = (s32)&createTaskWipeFader;
    sFaderClassIds[3].mType = 2;
    sFaderClassIds[3].mFactory = (s32)&createTaskLoadingFaderWhite;
    sFaderClassIds[4].mType = 2;
    sFaderClassIds[4].mFactory = (s32)&createTaskBattleStartFader;
    sFaderClassIds[5].mType = 2;
    sFaderClassIds[5].mFactory = (s32)&createTaskSimpleBlackFader;
    sFaderClassIds[6].mType = 2;
    sFaderClassIds[6].mFactory = (s32)&createTaskSimpleWhiteFader;
    sFaderClassIds[7].mType = 2;
    sFaderClassIds[7].mFactory = (s32)&createTaskMosaicFader;
    sFaderClassIds[8].mType = 2;
    sFaderClassIds[8].mFactory = (s32)&createTaskMosaicOutWhiteFader;
    sFaderClassIds[9].mType = 2;
    sFaderClassIds[9].mFactory = (s32)&createTaskStageMosaicFader;
    sFaderClassIds[10].mType = 2;
    sFaderClassIds[10].mFactory = (s32)&createTaskStageMosaicOutWhiteFader;
    sFaderClassIds[11].mType = 2;
    sFaderClassIds[11].mFactory = (s32)&createTaskCapFaderUraOmote;
    sFaderClassIds[12].mType = 2;
    sFaderClassIds[12].mFactory = (s32)&createTaskFaderNone;
    sFaderClassIds[13].mType = 2;
    sFaderClassIds[13].mFactory = (s32)&createTaskLoadingFaderBattleOut;
    sFaderClassIds[14].mType = 2;
    sFaderClassIds[14].mFactory = (s32)&createTaskBootLoadFader;
}

void initTimeouts_005A7E14()
{
    sTimeouts_00712478.mInfiniteLow = -1;
    sTimeouts_00712478.mInfiniteHigh = -1;
    sTimeouts_00712478.mZeroLow = 0;
    sTimeouts_00712478.mZeroHigh = 0;
}

void initTimeouts_005A7E40()
{
    sTimeouts_007124B8.mInfiniteLow = -1;
    sTimeouts_007124B8.mInfiniteHigh = -1;
    sTimeouts_007124B8.mZeroLow = 0;
    sTimeouts_007124B8.mZeroHigh = 0;
}

void initTimeouts_005A7E6C()
{
    sTimeouts_00712528.mInfiniteLow = -1;
    sTimeouts_00712528.mInfiniteHigh = -1;
    sTimeouts_00712528.mZeroLow = 0;
    sTimeouts_00712528.mZeroHigh = 0;
}

void initTimeouts_005A7E98()
{
    sTimeouts_007128F0.mInfiniteLow = -1;
    sTimeouts_007128F0.mInfiniteHigh = -1;
    sTimeouts_007128F0.mZeroLow = 0;
    sTimeouts_007128F0.mZeroHigh = 0;
}

void initTaskRenderStatics()
{
    sTaskRenderTimeouts.mInfiniteLow = -1;
    sTaskRenderTimeouts.mInfiniteHigh = -1;
    sTaskRenderTimeouts.mZeroLow = 0;
    sTaskRenderTimeouts.mZeroHigh = 0;
}

void initTimeouts_005A7EF0()
{
    sTimeouts_00713290.mInfiniteLow = -1;
    sTimeouts_00713290.mInfiniteHigh = -1;
    sTimeouts_00713290.mZeroLow = 0;
    sTimeouts_00713290.mZeroHigh = 0;
}

void initTimeouts_005A7F1C()
{
    sTimeouts_007132A0.mInfiniteLow = -1;
    sTimeouts_007132A0.mInfiniteHigh = -1;
    sTimeouts_007132A0.mZeroLow = 0;
    sTimeouts_007132A0.mZeroHigh = 0;
}

void initTimeouts_005A7F48()
{
    sTimeouts_007132B0.mInfiniteLow = -1;
    sTimeouts_007132B0.mInfiniteHigh = -1;
    sTimeouts_007132B0.mZeroLow = 0;
    sTimeouts_007132B0.mZeroHigh = 0;
}

void initTimeouts_005A7F74()
{
    sTimeouts_007132E0.mInfiniteLow = -1;
    sTimeouts_007132E0.mInfiniteHigh = -1;
    sTimeouts_007132E0.mZeroLow = 0;
    sTimeouts_007132E0.mZeroHigh = 0;
}

void initTimeouts_005A7FA0()
{
    sTimeouts_00713340.mInfiniteLow = -1;
    sTimeouts_00713340.mInfiniteHigh = -1;
    sTimeouts_00713340.mZeroLow = 0;
    sTimeouts_00713340.mZeroHigh = 0;
}

void initTimeouts_005A7FCC()
{
    sTimeouts_007133E0.mInfiniteLow = -1;
    sTimeouts_007133E0.mInfiniteHigh = -1;
    sTimeouts_007133E0.mZeroLow = 0;
    sTimeouts_007133E0.mZeroHigh = 0;
}

void initArrowPaneNames27()
{
    sTimeouts_00714238.mInfiniteLow = -1;
    sTimeouts_00714238.mInfiniteHigh = -1;
    sTimeouts_00714238.mZeroLow = 0;
    sTimeouts_00714238.mZeroHigh = 0;
    new ((void*)sArrowPaneNames27) sead::SafeString("N_ArrowT_00");
    new ((void*)data_0079C8A4) sead::SafeString("N_ArrowB_00");
    new ((void*)data_0079C8AC) sead::SafeString("N_ArrowL_00");
    new ((void*)data_0079C8B4) sead::SafeString("N_ArrowR_00");
    __aeabi_atexit();
}

void initAppletStatics()
{
    sInfiniteTimeoutLow = -1;
    sInfiniteTimeoutHigh = -1;
    sZeroTimeoutLow = 0;
    sZeroTimeoutHigh = 0;
    sAppletNotificationHandler.mNode.mNext = NULL;
    sAppletNotificationHandler.mNode.mPrev = NULL;
    sAppletNotificationHandler.mMessage = 0;
    (s32&)sAppletNotificationHandler = (s32)data_006A6D04;
    sNoHandle = 0;
}

void initTimeouts_005A811C()
{
    sTimeouts_00715848.mInfiniteLow = -1;
    sTimeouts_00715848.mInfiniteHigh = -1;
    sTimeouts_00715848.mZeroLow = 0;
    sTimeouts_00715848.mZeroHigh = 0;
}

void initAppletSessionStatics()
{
    sAppletSessionTimeouts.mInfiniteLow = -1;
    sAppletSessionTimeouts.mInfiniteHigh = -1;
    sAppletSessionTimeouts.mZeroLow = 0;
    sAppletSessionTimeouts.mZeroHigh = 0;
    sAptSession = 0;
}

void initCecSystemSession()
{
    sCecSystemSession = 0;
}

void initCfgSystemSession()
{
    sCfgSystemSession = 0;
}

void initEffectRandom()
{
    sEffectRandom.mX = 1;
    sEffectRandom.mY = 0x6C078967;
    sEffectRandom.mZ = 0x714ACB41;
    sEffectRandom.mW = 0x48077044;
}

void initTimeouts_005A81C8()
{
    sTimeouts_00725780.mInfiniteLow = -1;
    sTimeouts_00725780.mInfiniteHigh = -1;
    sTimeouts_00725780.mZeroLow = 0;
    sTimeouts_00725780.mZeroHigh = 0;
}

void initTimeouts_005A81F4()
{
    sTimeouts_00714AE8.mInfiniteLow = -1;
    sTimeouts_00714AE8.mInfiniteHigh = -1;
    sTimeouts_00714AE8.mZeroLow = 0;
    sTimeouts_00714AE8.mZeroHigh = 0;
}

void initTimeouts_005A8220()
{
    sTimeouts_007161A8.mInfiniteLow = -1;
    sTimeouts_007161A8.mInfiniteHigh = -1;
    sTimeouts_007161A8.mZeroLow = 0;
    sTimeouts_007161A8.mZeroHigh = 0;
}

void initStereoCameraStatics()
{
    sStereoCameraTimeouts.mInfiniteLow = -1;
    sStereoCameraTimeouts.mInfiniteHigh = -1;
    sStereoCameraTimeouts.mZeroLow = 0;
    sStereoCameraTimeouts.mZeroHigh = 0;
}

void initTimeouts_005A8278()
{
    sTimeouts_00715948.mInfiniteLow = -1;
    sTimeouts_00715948.mInfiniteHigh = -1;
    sTimeouts_00715948.mZeroLow = 0;
    sTimeouts_00715948.mZeroHigh = 0;
}

// Settings that nothing but this function was found to use.
struct InputParam {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4[3];
    u8 unk10;
    u8 unk11;
    u8 unk12;
};

// The last eight readings, with the count of the newest one. -1: nothing yet.
struct InputRing {
    s64 mCount;           // 0
    s64 mLastCount;       // 8
    s32 mIndex;           // 10
    u8 unk14[0x4];
    S_003E60D4 mLatest;   // 18
    S_003E60D4 mItems[8]; // 30
};

extern s32 data_00725908;
extern s32 data_0072590C;
extern bool data_00725910;
extern s32 data_00725914[2];
extern s64 data_00725920;
extern s64 data_00725928;
extern s64 data_00725930;
extern s64 data_00725938;
extern s64 data_00725940;
extern TimeoutConstants data_00725948;
extern InputParam data_007A8900[2];
extern InputRing data_007A8D28;
extern nn::os::EventSignaler data_007A8E30;
extern nn::os::EventSignaler data_007A8E44;

static void clear(S_003E60D4* reading)
{
    reading->unk0 = 0;
    reading->unk4 = 0;
    reading->unk8 = 0;
    reading->unkC = 0;
    reading->unkD = 0;
    reading->unk10 = 0;
    reading->unk12 = 0;
    reading->unk14 = 0;
    reading->unk16 = 0;
}

void initInputStatics()
{
    data_00725948.mInfiniteLow = -1;
    data_00725948.mInfiniteHigh = -1;
    data_00725948.mZeroLow = 0;
    data_00725948.mZeroHigh = 0;

    InputParam& param = data_007A8900[0];
    param.unk0 = 0x87;
    param.unk1 = 8;
    param.unk2 = 10;
    param.unk3 = 2;
    param.unk4[0] = 10;
    param.unk4[1] = 14;
    param.unk4[2] = 4;
    param.unk10 = 4;
    param.unk11 = 100;
    param.unk12 = 10;
    data_007A8900[1] = param;

    data_0072590C = 0;
    data_00725910 = true;

    InputRing& ring = data_007A8D28;
    ring.mCount = 0;
    ring.mLastCount = 0;
    ring.mIndex = 0;
    __atomic_store_n(&ring.mCount, -1, __ATOMIC_RELAXED);
    __atomic_store_n(&ring.mLastCount, -1, __ATOMIC_RELAXED);
    __atomic_store_n(&ring.mIndex, -1, __ATOMIC_RELAXED);
    clear(&ring.mLatest);
    __aeabi_vec_ctor_nocookie_nodtor(ring.mItems, (void*)&func_003E60D4, sizeof(S_003E60D4), 8);

    new (&data_007A8E30) nn::os::EventSignaler();
    new (&data_007A8E44) nn::os::EventSignaler();
    data_00725914[0] = 0;
    data_00725914[1] = 0;

    // Times in nanoseconds.
    data_00725920 = 1000000000;
    data_00725928 = 20000000;
    data_00725930 = 450000000;
    data_00725938 = 2000000000;
    data_00725940 = 100000000;

    // The slope of a line at 60 degrees, with 8 binary digits behind the point.
    f32 sin;
    f32 cos;
    nn::math::SinCosFIdx(&sin, &cos, 42.666668f);
    data_00725908 = (s32)(sin / cos * 256.0f);
}

void initLayoutTypeInfo()
{
    sLayoutTypeInfo = 0;
}

void initWindowTypeInfo()
{
    sWindowTypeInfo = (s32)&sPaneTypeInfo;
}

void initDefaultAutoStackManager()
{
    sDefaultAutoStackManager.unk0 = (S_001023E8_0*)data_006B4948;
    sDefaultAutoStackManager.mHandle = 0;
    sDefaultAutoStackManager.mIsInitialized = false;
    __aeabi_atexit();
}

void initPtmSession()
{
    sPtmSession = 0;
}

void initTimeouts_005A857C()
{
    sTimeouts_007257C8.mInfiniteLow = -1;
    sTimeouts_007257C8.mInfiniteHigh = -1;
    sTimeouts_007257C8.mZeroLow = 0;
    sTimeouts_007257C8.mZeroHigh = 0;
}

void initTimeouts_005A85A8()
{
    sTimeouts_00715100.mInfiniteLow = -1;
    sTimeouts_00715100.mInfiniteHigh = -1;
    sTimeouts_00715100.mZeroLow = 0;
    sTimeouts_00715100.mZeroHigh = 0;
}

void initHostEndian()
{
    sTimeouts_007166E8.mInfiniteLow = -1;
    sTimeouts_007166E8.mInfiniteHigh = -1;
    sTimeouts_007166E8.mZeroLow = 0;
    sTimeouts_007166E8.mZeroHigh = 0;
    s32 mark = 0xFEFF;
    s32 endian = 1;
    if (false) {
        mark = (u32)(mark << 16) >> 0x18;
        if (mark == 0xFF) endian = 0;
    }
    sHostEndian = endian;
}

void initMatrixConstants()
{
    data_007152D0 = -1;
    data_007152D4 = -1;
    data_007152D8 = 0;
    data_007152DC = 0;
    data_007A9508 = 0.0f;
    data_007A950C = 0.0f;
    data_007A9510 = 0.0f;
    data_007A9514 = 0.0f;
    data_007A9518 = 1.0f;
    data_007A951C = 0.0f;
    data_007A9520 = 0.0f;
    data_007A9524 = 1.0f;
    sZeroMatrix33.m[0][0] = 0.0f;
    sZeroMatrix33.m[0][1] = 0.0f;
    sZeroMatrix33.m[0][2] = 0.0f;
    sZeroMatrix33.m[1][0] = 0.0f;
    sZeroMatrix33.m[1][1] = 0.0f;
    sZeroMatrix33.m[1][2] = 0.0f;
    sZeroMatrix33.m[2][0] = 0.0f;
    sZeroMatrix33.m[2][1] = 0.0f;
    sZeroMatrix33.m[2][2] = 0.0f;
    sIdentityMatrix33.m[0][0] = 1.0f;
    sIdentityMatrix33.m[0][1] = 0.0f;
    sIdentityMatrix33.m[0][2] = 0.0f;
    sIdentityMatrix33.m[1][0] = 0.0f;
    sIdentityMatrix33.m[1][1] = 1.0f;
    sIdentityMatrix33.m[1][2] = 0.0f;
    sIdentityMatrix33.m[2][0] = 0.0f;
    sIdentityMatrix33.m[2][1] = 0.0f;
    sIdentityMatrix33.m[2][2] = 1.0f;
    sZeroMatrix34.m[0][0] = 0.0f;
    sZeroMatrix34.m[0][1] = 0.0f;
    sZeroMatrix34.m[0][2] = 0.0f;
    sZeroMatrix34.m[0][3] = 0.0f;
    sZeroMatrix34.m[1][0] = 0.0f;
    sZeroMatrix34.m[1][1] = 0.0f;
    sZeroMatrix34.m[1][2] = 0.0f;
    sZeroMatrix34.m[1][3] = 0.0f;
    sZeroMatrix34.m[2][0] = 0.0f;
    sZeroMatrix34.m[2][1] = 0.0f;
    sZeroMatrix34.m[2][2] = 0.0f;
    sZeroMatrix34.m[2][3] = 0.0f;
    sIdentityMatrix.m[0][0] = 1.0f;
    sIdentityMatrix.m[0][1] = 0.0f;
    sIdentityMatrix.m[0][2] = 0.0f;
    sIdentityMatrix.m[0][3] = 0.0f;
    sIdentityMatrix.m[1][0] = 0.0f;
    sIdentityMatrix.m[1][1] = 1.0f;
    sIdentityMatrix.m[1][2] = 0.0f;
    sIdentityMatrix.m[1][3] = 0.0f;
    sIdentityMatrix.m[2][0] = 0.0f;
    sIdentityMatrix.m[2][1] = 0.0f;
    sIdentityMatrix.m[2][2] = 1.0f;
    sIdentityMatrix.m[2][3] = 0.0f;
    sZeroMatrix44.m[0][0] = 0.0f;
    sZeroMatrix44.m[0][1] = 0.0f;
    sZeroMatrix44.m[0][2] = 0.0f;
    sZeroMatrix44.m[0][3] = 0.0f;
    sZeroMatrix44.m[1][0] = 0.0f;
    sZeroMatrix44.m[1][1] = 0.0f;
    sZeroMatrix44.m[1][2] = 0.0f;
    sZeroMatrix44.m[1][3] = 0.0f;
    sZeroMatrix44.m[2][0] = 0.0f;
    sZeroMatrix44.m[2][1] = 0.0f;
    sZeroMatrix44.m[2][2] = 0.0f;
    sZeroMatrix44.m[2][3] = 0.0f;
    sZeroMatrix44.m[3][0] = 0.0f;
    sZeroMatrix44.m[3][1] = 0.0f;
    sZeroMatrix44.m[3][2] = 0.0f;
    sZeroMatrix44.m[3][3] = 0.0f;
    sIdentityMatrix44.m[0][0] = 1.0f;
    sIdentityMatrix44.m[0][1] = 0.0f;
    sIdentityMatrix44.m[0][2] = 0.0f;
    sIdentityMatrix44.m[0][3] = 0.0f;
    sIdentityMatrix44.m[1][0] = 0.0f;
    sIdentityMatrix44.m[1][1] = 1.0f;
    sIdentityMatrix44.m[1][2] = 0.0f;
    sIdentityMatrix44.m[1][3] = 0.0f;
    sIdentityMatrix44.m[2][0] = 0.0f;
    sIdentityMatrix44.m[2][1] = 0.0f;
    sIdentityMatrix44.m[2][2] = 1.0f;
    sIdentityMatrix44.m[2][3] = 0.0f;
    sIdentityMatrix44.m[3][0] = 0.0f;
    sIdentityMatrix44.m[3][1] = 0.0f;
    sIdentityMatrix44.m[3][2] = 0.0f;
    sIdentityMatrix44.m[3][3] = 1.0f;
    data_007A94C8 = 0.0;
    data_007A94D0 = 0.0;
    data_007A94D8 = 0.0;
    data_007A94E0 = 0.0;
    data_007A94E8 = 1.0;
    data_007A94F0 = 0.0;
    data_007A94F8 = 0.0;
    data_007A9500 = 1.0;
    data_007A9528 = 0.0f;
    data_007A952C = 0.0f;
    data_007A9530 = 0.0f;
    data_007A9534 = 0.0f;
    data_007A9538 = 0.0f;
    data_007A953C = 0.0f;
    data_007A9540 = 0.0f;
    data_007A9544 = 0.0f;
    data_007A9548 = 0.0;
    data_007A9550 = 0.0;
    data_007A9558 = 0.0;
    data_007A9560 = 0.0;
    data_007A9568 = 0.0;
    data_007A9570 = 1.0;
    data_007A9578 = 0.0f;
    data_007A957C = 0.0f;
    data_007A9580 = 0.0f;
    data_007A9584 = 0.0f;
    data_007A9588 = 0.0;
    data_007A9590 = 1.0;
    data_007A9598 = 0.0;
    data_007A95A0 = 0.0;
    data_007A95A8 = 0.0;
    data_007A95B0 = 1.0;
    data_007A9600 = 0.0f;
    data_007A9604 = 0.0f;
    data_007A9608 = 0.0f;
    data_007A960C = 0.0f;
    data_007A9610 = 0.0f;
    data_007A9614 = 0.0f;
    data_007A9618 = 0.0f;
    data_007A961C = 0.0f;
    data_007A9638 = 0.0;
    data_007A9640 = 0.0;
    data_007A9648 = 0.0;
    data_007A9650 = 0.0;
    data_007A9658 = 0.0;
    data_007A9620 = 0.0f;
    data_007A9624 = 0.0f;
    data_007A9628 = 0.0f;
    data_007A962C = 0.0f;
    data_007A9630 = 0.0f;
    data_007A9634 = 0.0f;
    data_007A9660 = 1.0;
    data_007A9668 = 0.0f;
    data_007A966C = 0.0f;
    data_007A9670 = 0.0f;
    data_007A9674 = 0.0f;
    data_007A9678 = 0.0f;
    data_007A967C = 0.0f;
    data_007A9680 = 0.0f;
    data_007A9684 = 0.0f;
    data_007A9698 = 0.0;
    data_007A96A0 = 0.0;
    data_007A96A8 = 0.0;
    data_007A96B0 = 1.0;
    data_007A96B8 = 0.0;
    data_007A9688 = 0.0f;
    data_007A968C = 1.875f;
    data_007A9690 = 0.0f;
    data_007A9694 = 0.0f;
    data_007A9720 = 0.0f;
    data_007A9724 = 0.0f;
    data_007A9728 = 0.0f;
    data_007A972C = 0.0f;
    data_007A9730 = 0.0f;
    data_007A9734 = 0.0f;
    data_007A9738 = 0.0f;
    data_007A973C = 0.0f;
    data_007A9740 = 0.0;
    data_007A9748 = 0.0;
    data_007A9750 = 0.0;
    data_007A9758 = 0.0;
    data_007A9760 = 0.0;
    data_007A9768 = 0.0;
    data_007A9770 = 0.0;
    data_007A9778 = 0.0;
    data_007A9780 = 0.0;
    data_007A9788 = 0.0;
    data_007A9790 = 0.0;
    data_007A9798 = 0.0;
    data_007A97A0 = 1.0;
    data_007A97A8 = 0.0f;
    data_007A97AC = 0.0f;
    data_007A97B0 = 0.0f;
    data_007A97B4 = 0.0f;
    data_007A97B8 = 0.0f;
    data_007A97BC = 0.0f;
    data_007A97C0 = 0.0f;
    data_007A97C4 = 0.0f;
    data_007A97D8 = 0.0;
    data_007A97E0 = 0.0;
    data_007A97E8 = 0.0;
    data_007A97F0 = 1.0;
    data_007A97F8 = 0.0;
    data_007A9800 = 0.0;
    data_007A9808 = 0.0;
    data_007A9810 = 0.0;
    data_007A9818 = 1.0;
    data_007A97C8 = 0.0f;
    data_007A97CC = 1.875f;
    data_007A97D0 = 0.0f;
    data_007A97D4 = 0.0f;
}

void initTimeouts_005A89BC()
{
    sTimeouts_00714E70.mInfiniteLow = -1;
    sTimeouts_00714E70.mInfiniteHigh = -1;
    sTimeouts_00714E70.mZeroLow = 0;
    sTimeouts_00714E70.mZeroHigh = 0;
}

void initTimeouts_005A89E8()
{
    sTimeouts_007153A0.mInfiniteLow = -1;
    sTimeouts_007153A0.mInfiniteHigh = -1;
    sTimeouts_007153A0.mZeroLow = 0;
    sTimeouts_007153A0.mZeroHigh = 0;
}

void func_005A8A14()
{
    sTimeouts_00715410.mInfiniteLow = -1;
    sTimeouts_00715410.mInfiniteHigh = -1;
    sTimeouts_00715410.mZeroLow = 0;
    sTimeouts_00715410.mZeroHigh = 0;
    data_00715408 = (s32)data_006F6A5C;
    func_004941D0((S_004941D0*)data_0079E0DC);
    __aeabi_atexit();
}

void initTimeouts_005A8A74()
{
    sTimeouts_00716658.mInfiniteLow = -1;
    sTimeouts_00716658.mInfiniteHigh = -1;
    sTimeouts_00716658.mZeroLow = 0;
    sTimeouts_00716658.mZeroHigh = 0;
}

void initTimeouts_005A8AA0()
{
    sTimeouts_00715448.mInfiniteLow = -1;
    sTimeouts_00715448.mInfiniteHigh = -1;
    sTimeouts_00715448.mZeroLow = 0;
    sTimeouts_00715448.mZeroHigh = 0;
}

void initVectorConstants()
{
    data_007152F0 = -1;
    data_007152F4 = -1;
    data_007152F8 = 0;
    data_007152FC = 0;
    data_007259BC = 0;
    data_007259C0 = 0;
    data_007259A4 = 1;
    data_007259A8 = 0;
    data_007259AC = 0;
    data_007259B0 = 1;
    data_007259B4 = 1;
    data_007259B8 = 1;
    sVector3iZero[0] = 0;
    sVector3iZero[1] = 0;
    sVector3iZero[2] = 0;
    data_007A926C = 1;
    data_007A9270 = 0;
    data_007A9274 = 0;
    data_007A9278 = 0;
    data_007A927C = 1;
    data_007A9280 = 0;
    data_007A9284 = 0;
    data_007A9288 = 0;
    data_007A928C = 1;
    data_007A9290 = 1;
    data_007A9294 = 1;
    data_007A9298 = 1;
    data_007A9458 = 0;
    data_007A945C = 0;
    data_007A9460 = 0;
    data_007A9464 = 0;
    data_007A9418 = 1;
    data_007A941C = 0;
    data_007A9420 = 0;
    data_007A9424 = 0;
    data_007A9428 = 0;
    data_007A942C = 1;
    data_007A9430 = 0;
    data_007A9434 = 0;
    data_007A9438 = 0;
    data_007A943C = 0;
    data_007A9440 = 1;
    data_007A9444 = 0;
    data_007A9408 = 0;
    data_007A940C = 0;
    data_007A9410 = 0;
    data_007A9414 = 1;
    data_007A9448 = 1;
    data_007A944C = 1;
    data_007A9450 = 1;
    data_007A9454 = 1;
    data_007259DC = 0;
    data_007259E0 = 0;
    data_007259C4 = 1;
    data_007259C8 = 0;
    data_007259CC = 0;
    data_007259D0 = 1;
    data_007259D4 = 1;
    data_007259D8 = 1;
    data_007A92D8 = 0;
    data_007A92DC = 0;
    data_007A92E0 = 0;
    data_007A92A8 = 1;
    data_007A92AC = 0;
    data_007A92B0 = 0;
    data_007A92B4 = 0;
    data_007A92B8 = 1;
    data_007A92BC = 0;
    data_007A92C0 = 0;
    data_007A92C4 = 0;
    data_007A92C8 = 1;
    data_007A92CC = 1;
    data_007A92D0 = 1;
    data_007A92D4 = 1;
    data_007A94B8 = 0;
    data_007A94BC = 0;
    data_007A94C0 = 0;
    data_007A94C4 = 0;
    data_007A9478 = 1;
    data_007A947C = 0;
    data_007A9480 = 0;
    data_007A9484 = 0;
    data_007A9488 = 0;
    data_007A948C = 1;
    data_007A9490 = 0;
    data_007A9494 = 0;
    data_007A9498 = 0;
    data_007A949C = 0;
    data_007A94A0 = 1;
    data_007A94A4 = 0;
    data_007A9468 = 0;
    data_007A946C = 0;
    data_007A9470 = 0;
    data_007A9474 = 1;
    data_007A94A8 = 1;
    data_007A94AC = 1;
    data_007A94B0 = 1;
    data_007A94B4 = 1;
    sVector2Zero.x = 0.0f;
    sVector2Zero.y = 0.0f;
    data_00725984 = 1.0f;
    data_00725988 = 0.0f;
    data_0072598C = 0.0f;
    data_00725990 = 1.0f;
    sVector2Ones.x = 1.0f;
    sVector2Ones.y = 1.0f;
    ((sead::Vector3f&)sead::Vector3f::zero).x = 0.0f;
    ((sead::Vector3f&)sead::Vector3f::zero).y = 0.0f;
    ((sead::Vector3f&)sead::Vector3f::zero).z = 0.0f;
    sead::Vector3f::ex.x = 1.0f;
    (f32&)data_007A9234 = 0.0f;
    (f32&)data_007A9238 = 0.0f;
    sead::Vector3f::ey.x = 0.0f;
    (f32&)data_007A9240 = 1.0f;
    (f32&)data_007A9244 = 0.0f;
    sead::Vector3f::ez.x = 0.0f;
    sead::Vector3f::ez.y = 0.0f;
    sead::Vector3f::ez.z = 1.0f;
    sead::Vector3f::ones.x = 1.0f;
    (f32&)data_007A9258 = 1.0f;
    (f32&)data_007A925C = 1.0f;
    (f32&)data_007A93F8 = 0.0f;
    (f32&)data_007A93FC = 0.0f;
    (f32&)data_007A9400 = 0.0f;
    (f32&)data_007A9404 = 0.0f;
    data_007A93B8 = 1.0f;
    data_007A93BC = 0.0f;
    data_007A93C0 = 0.0f;
    data_007A93C4 = 0.0f;
    data_007A93C8 = 0.0f;
    data_007A93CC = 1.0f;
    data_007A93D0 = 0.0f;
    data_007A93D4 = 0.0f;
    data_007A93D8 = 0.0f;
    data_007A93DC = 0.0f;
    data_007A93E0 = 1.0f;
    data_007A93E4 = 0.0f;
    data_007A93A8 = 0.0f;
    data_007A93AC = 0.0f;
    data_007A93B0 = 0.0f;
    data_007A93B4 = 1.0f;
    (f32&)data_007A93E8 = 1.0f;
    (f32&)data_007A93EC = 1.0f;
    (f32&)data_007A93F0 = 1.0f;
    (f32&)data_007A93F4 = 1.0f;
    data_007A91A8 = 0.0;
    data_007A91B0 = 0.0;
    data_007A9178 = 1.0;
    data_007A9180 = 0.0;
    data_007A9188 = 0.0;
    data_007A9190 = 1.0;
    data_007A9198 = 1.0;
    data_007A91A0 = 1.0;
    data_007A9218 = 0.0f;
    data_007A921C = 0.0f;
    data_007A9220 = 0.0f;
    data_007A9224 = 0.0f;
    data_007A9228 = 0.0f;
    data_007A922C = 0.0f;
    data_007A91B8 = 1.0;
    data_007A91C0 = 0.0;
    data_007A91C8 = 0.0;
    data_007A91D0 = 0.0;
    data_007A91D8 = 1.0;
    data_007A91E0 = 0.0;
    data_007A91E8 = 0.0;
    data_007A91F0 = 0.0;
    data_007A91F8 = 1.0;
    data_007A9200 = 1.0;
    data_007A9208 = 1.0;
    data_007A9210 = 1.0;
    data_007A9388 = 0.0;
    data_007A9390 = 0.0;
    data_007A9398 = 0.0;
    data_007A93A0 = 0.0;
    data_007A9308 = 1.0;
    data_007A9310 = 0.0;
    data_007A9318 = 0.0;
    data_007A9320 = 0.0;
    data_007A9328 = 0.0;
    data_007A9330 = 1.0;
    data_007A9338 = 0.0;
    data_007A9340 = 0.0;
    data_007A9348 = 0.0;
    data_007A9350 = 0.0;
    data_007A9358 = 1.0;
    data_007A9360 = 0.0;
    data_007A92E8 = 0.0;
    data_007A92F0 = 0.0;
    data_007A92F8 = 0.0;
    data_007A9300 = 1.0;
    data_007A9368 = 1.0;
    data_007A9370 = 1.0;
    data_007A9378 = 1.0;
    data_007A9380 = 1.0;
}

void initTimeouts_005A9070()
{
    sTimeouts_00716508.mInfiniteLow = -1;
    sTimeouts_00716508.mInfiniteHigh = -1;
    sTimeouts_00716508.mZeroLow = 0;
    sTimeouts_00716508.mZeroHigh = 0;
}
