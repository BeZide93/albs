#include "Gfx/LayoutArchiveMgr.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorModelKind.hpp"
#include "Actor/ActorModelNum.hpp"
#include "Actor/ActorModelTypes.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerFunctions.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraWorldToCamera.hpp"
#include "Camera/DirectCamera.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Collision/Material.hpp"
#include "Collision/MaterialTable.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Collision/WallTracerSteps.hpp"
#include "Cutscene/DemoLinkSetLook.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Cutscene/DemoMgrRead5.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Effect/EffectCallback.hpp"
#include "Effect/EffectDepth.hpp"
#include "Effect/EffectMgrDisposer.hpp"
#include "Effect/EffectSystemDisposer.hpp"
#include "Effect/Emitter.hpp"
#include "Effect/ErrorMgrClear.hpp"
#include "Effect/SystemELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/Billboard.hpp"
#include "Gfx/BillboardUpright.hpp"
#include "Gfx/CameraAxes.hpp"
#include "Gfx/CaptureRequest.hpp"
#include "Gfx/Color4u8.hpp"
#include "Gfx/CommandList.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/CullingMgrDisposer.hpp"
#include "Gfx/CullingMgrUnregister.hpp"
#include "Gfx/CullingThread.hpp"
#include "Gfx/DarkLightFollower.hpp"
#include "Gfx/DefaultShaderMgrDisposer.hpp"
#include "Gfx/DepthTestCommands.hpp"
#include "Gfx/Drawable.hpp"
#include "Gfx/DrawableListNode.hpp"
#include "Gfx/EffectDrawList.hpp"
#include "Gfx/EffectLightInfo.hpp"
#include "Gfx/EffectLightKind.hpp"
#include "Gfx/EffectLightStates.hpp"
#include "Gfx/FilterMgrDisposer.hpp"
#include "Gfx/FilterMgrExtra.hpp"
#include "Gfx/FogMgrDisposer.hpp"
#include "Gfx/FrameBuffer.hpp"
#include "Gfx/GfxMemoryMgr.hpp"
#include "Gfx/GlassFilter.hpp"
#include "Gfx/Graphics.hpp"
#include "Gfx/H3dAnimTarget.hpp"
#include "Gfx/H3dCurve.hpp"
#include "Gfx/H3dCurveEvaluate.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LightCommandRange.hpp"
#include "Gfx/LightCommandsSlot.hpp"
#include "Gfx/LightFixedPoint.hpp"
#include "Gfx/LightFollower.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightMgrAddTransition.hpp"
#include "Gfx/LightMgrDisposer.hpp"
#include "Gfx/LightTables.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Gfx/LightType.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/ModelColorTransition.hpp"
#include "Gfx/ModelCullingEntry.hpp"
#include "Gfx/MosaicCaptureFrames.hpp"
#include "Gfx/OffscreenMgrDisposer.hpp"
#include "Gfx/OffscreenMgrSetDepthBuffer.hpp"
#include "Gfx/OrthoCamera.hpp"
#include "Gfx/OrthoProjection.hpp"
#include "Gfx/PartCullerSubmit.hpp"
#include "Gfx/PerspectiveProjection.hpp"
#include "Gfx/PerspectiveProjectionParts.hpp"
#include "Gfx/PrepareSceneHooks.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/PrimitiveRendererDestructor.hpp"
#include "Gfx/RenderCamera.hpp"
#include "Gfx/RenderDefaults.hpp"
#include "Gfx/RenderEnvironment.hpp"
#include "Gfx/RenderEnvironmentArg.hpp"
#include "Gfx/RenderEnvironmentCamera.hpp"
#include "Gfx/RenderFog.hpp"
#include "Gfx/RenderLightSet.hpp"
#include "Gfx/RenderStateCommands.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/ShadowMgr.hpp"
#include "Gfx/ShadowMgrDisposer.hpp"
#include "Gfx/ShadowModelBounds.hpp"
#include "Gfx/ShadowVolumeDrawable.hpp"
#include "Gfx/StereoRenderCamera.hpp"
#include "Gfx/TaskRender.hpp"
#include "Gfx/UraTexture.hpp"
#include "Gfx/Viewport.hpp"
#include "Gfx/WBufferCommands.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Gfx/WorldRendererDisposer.hpp"
#include "Heap/AllocateAligned.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/FrameHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Heap/HeapMgrInitialize.hpp"
#include "Heap/VramHeapSet.hpp"
#include "Input/Controller.hpp"
#include "Input/ControllerBase.hpp"
#include "Input/ControllerBaseParts.hpp"
#include "Input/ControllerMgr.hpp"
#include "Input/ControllerMgrInstance.hpp"
#include "Input/ControllerWrapperBase.hpp"
#include "Input/Pad.hpp"
#include "Layout/AnimResourceGroups.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/CaptureWindow.hpp"
#include "Layout/FontMgrDisposer.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Layout/GameDrawer.hpp"
#include "Layout/HomeButtonIcon.hpp"
#include "Layout/LayoutAllocator.hpp"
#include "Layout/LayoutArchiveMgrDisposer.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutMgrDisposer.hpp"
#include "Layout/LayoutMgrParts.hpp"
#include "Layout/LayoutResourceAccessor.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/LoadIcon.hpp"
#include "Layout/StaffCreditTextEmpty.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/WindowFocusMgrDisposer.hpp"
#include "Library/CameraActivate.hpp"
#include "Library/CmdlistParameter.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/CompareText.hpp"
#include "Library/EffectEmitterSetFind.hpp"
#include "Library/EffectLibraryConfig.hpp"
#include "Library/EffectLibrarySystem.hpp"
#include "Library/EffectShaderProgramCommands.hpp"
#include "Library/EffectVramCopy.hpp"
#include "Library/EmitterCalc.hpp"
#include "Library/EmitterSetKill.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Library/FallbackFont.hpp"
#include "Library/FontResFont.hpp"
#include "Library/Gfx/AlphaTest.hpp"
#include "Library/Gfx/BindSymbol.hpp"
#include "Library/Gfx/CullingTest.hpp"
#include "Library/Gfx/LogicOp.hpp"
#include "Library/Gfx/NngxCommand.hpp"
#include "Library/Gfx/RenderState.hpp"
#include "Library/Gfx/Shader.hpp"
#include "Library/GxLowCache.hpp"
#include "Library/GxLowCommands.hpp"
#include "Library/GxLowRequests.hpp"
#include "Library/GxRequestKind.hpp"
#include "Library/ListSort.hpp"
#include "Library/Math/SinCosSample.hpp"
#include "Library/MathFrustumRotation.hpp"
#include "Library/MathHermitePivotLookAt.hpp"
#include "Library/MessageStudio.hpp"
#include "Library/NngxClearCmdlist.hpp"
#include "Library/NngxDisplayTransfer.hpp"
#include "Library/NngxMemoryFill.hpp"
#include "Library/NngxMoveCommandbufferPointer.hpp"
#include "Library/NngxRequests.hpp"
#include "Library/NngxRequestsSize.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/PaneVisitor.hpp"
#include "Library/ParticleDrawEnd.hpp"
#include "Library/ParticleUpdates.hpp"
#include "Library/ShaderOutputMap.hpp"
#include "Library/ThreadStart.hpp"
#include "Library/ThreadSync.hpp"
#include "Library/Util/IAllocator.hpp"
#include "Math/CopyMatrix44.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/FloatFunctions.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/RayPlane.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Menu/CtpkFile.hpp"
#include "Menu/CursorEdge.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/PauseMenu.hpp"
#include "Menu/PauseMenuMgrDisposer.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Menu/StringIterator.hpp"
#include "Menu/TextMenu.hpp"
#include "Message/MessageMgrDisposer.hpp"
#include "Message/MessageSetLoad.hpp"
#include "Message/MessageWriterPage.hpp"
#include "Raw.hpp"
#include "Resource/FileDevice.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/GameResourceMgrFind.hpp"
#include "Resource/H3dHeader.hpp"
#include "Resource/ModelResource.hpp"
#include "Resource/ModelResourceMgrDisposer.hpp"
#include "Resource/ResourceMgr.hpp"
#include "Resource/ResourceMgrFactory.hpp"
#include "Save/FileOutputStream.hpp"
#include "Scene/ColorSet.hpp"
#include "Scene/FaderMgrDisposer.hpp"
#include "Scene/SceneEnv.hpp"
#include "Scene/SceneEnvMgrDisposer.hpp"
#include "Scene/SceneEnvScope.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageSceneEnv.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "Sound/SystemSLink.hpp"
#include "System/AppFramework.hpp"
#include "System/Byaml.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/EmptyFunction.hpp"
#include "System/FramebufferState.hpp"
#include "System/Framework.hpp"
#include "System/FrameworkArg.hpp"
#include "System/GameFrameworkCtr.hpp"
#include "System/Heap.hpp"
#include "System/HeapFunctions.hpp"
#include "System/MethodTreeMgr.hpp"
#include "System/SafeString.hpp"
#include "System/SafeStringFunctions.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays5.hpp"
#include "System/StaticArrays9.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersMojBarrier.hpp"
#include "System/StaticInitializersMojBeamos.hpp"
#include "System/StaticInitializersObjArrow.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskClassId.hpp"
#include "System/TaskCtrStereo.hpp"
#include "System/TaskMgr.hpp"
#include "System/TaskRoot.hpp"
#include "System/ThreadMgr.hpp"
#include "System/TickTimeDiffToNow.hpp"
#include "System/TreeMapNodeColor.hpp"
#include "Types.hpp"

void func_001B80C0();
void func_001B8100();
void func_001DB504();
void func_002334E0();
void func_002E3DD8();
void func_003A40D0();
void func_003FA678();
void func_0049EE00();
void func_004AF178();
void func_004C86E8();
void func_006874D4();
extern s32 data_00694FC0[];
extern u8 data_006A8024[];
extern u8 data_006A802C[];
extern s32 data_006A8038;
extern u8 data_006A8064[];
extern u8 data_006A813C[];
extern u8 data_006A81A4[];
extern s32 data_006A82E8;
extern s32 data_006A82EC;
extern s32 data_006A82F0;
extern s32 data_006A82F8;
extern s32 data_006A82FC;
extern s32 data_006A8300;
extern u8 data_006A8304[];
extern s32 data_006A831C;
extern s32 data_006A8320;
extern s32 data_006A8324;
extern s32 data_006A8328;
extern s32 data_006A832C;
extern s32 data_006A8330;
extern u8 data_006A8334[];
extern u8 data_006A8354[];
extern s32 data_006A8370;
extern s32 data_006A8378;
extern u8 data_006A837C[];
extern u8 data_006A8394[];
extern s32 data_006A842C;
extern s32 data_006A8430;
extern s32 data_006A843C;
extern s32 data_006A8440;
extern u8 data_006D1A70[];
extern u8 data_006D2490[];
extern u8 data_006E36FC[];
extern u8 data_006EF598[];
extern u8 data_006EF5A8[];
extern u8 data_006EF5B8[];
extern u8 data_006EF5C8[];
extern u8 data_006EF5E8[];
extern u8 data_006EF60C[];
extern u8 data_006EF64C[];
extern u8 data_006EF67C[];
extern u8 data_006EF6AC[];
extern u8 data_006EF6BC[];
extern u8 data_006EF724[];
extern u8 data_006EF734[];
extern u8 data_006EF780[];
extern u8 data_006EFE5C[];
extern u8 data_006F4F10[];
extern u8 data_006F4F5C[];
extern u8 data_006F5108[];
extern u8 data_006F5920[];
extern u8 data_006F7500[];
extern u8 data_006F8000[];
extern u8 data_006F8020[];
extern u8 data_006F8070[];
extern u8 data_006F8144[];
extern u8 data_006F8154[];
extern u8 data_006F8164[];
extern s32 data_0070A520;
extern s32 sModelColorTransitionFrames;
extern f32 sFireLightAttenuationStart;
extern f32 sFireLightAttenuationEnd;
extern s32 data_0070BCD8;
extern s32 data_0070D788;
extern f32 data_0074F7B8;
extern f32 data_0074F7BC;
extern f32 data_0074F7C0;
extern f32 data_0074F7C4;
extern f32 data_0074F7C8;
extern f32 data_0074F7CC;
extern f32 data_0074F7D0;
extern f32 data_0074F7D4;
extern f32 data_0074F7D8;
extern f32 data_0074F7DC;
extern f32 data_0074F7E0;
extern f32 data_0074F7E4;
extern u8 data_0076F098[];
extern u8 data_0076F0A0[];
extern u8 data_0076F0A8[];

void TaskRender::attachDrawImpl()
{
    sead::CriticalSection* criticalSection = &getMethodTreeMgr()->mCriticalSection;
    criticalSection->lock();
    attachMethod(7, getMethodTreeNode(7));
    attachMethod(16, getMethodTreeNode(16));
    attachMethod(0xA, getMethodTreeNode(0xA));
    criticalSection->unlock();
}

void sead::CriticalSection::unlock()
{
    ((nn::os::CriticalSection*)&unk10)->leave();
}

void nn::math::MTX34Mult(sead::Matrix34f* out, sead::Matrix34f* a, sead::Matrix34f* b)
{
    f32 m = b->m[0][0];
    f32 m2 = b->m[0][1];
    f32 m3 = b->m[0][2];
    f32 m4 = b->m[0][3];
    f32 m5 = a->m[0][0];
    f32 m6 = a->m[1][0];
    f32 m7 = a->m[2][0];
    f32 m8 = b->m[1][0];
    f32 m9 = b->m[1][1];
    f32 m10 = b->m[1][2];
    f32 m11 = b->m[1][3];
    f32 m12 = a->m[0][1];
    f32 m13 = b->m[2][0];
    f32 m14 = b->m[2][1];
    f32 m15 = b->m[2][2];
    f32 m16 = b->m[2][3];
    f32 m17 = a->m[1][1];
    f32 m18 = a->m[2][1];
    f32 m19 = a->m[0][2];
    f32 m20 = a->m[1][2];
    f32 x = a->m[0][3] + m4 * m5 + m11 * m12 + m16 * m19;
    f32 m21 = a->m[2][2];
    f32 x2 = a->m[1][3] + m4 * m6 + m11 * m17 + m16 * m20;
    f32 x3 = a->m[2][3] + m4 * m7 + m11 * m18 + m16 * m21;
    out->m[0][0] = m * m5 + m8 * m12 + m13 * m19;
    out->m[0][1] = m2 * m5 + m9 * m12 + m14 * m19;
    out->m[0][2] = m3 * m5 + m10 * m12 + m15 * m19;
    out->m[0][3] = x;
    out->m[1][0] = m * m6 + m8 * m17 + m13 * m20;
    out->m[1][1] = m2 * m6 + m9 * m17 + m14 * m20;
    out->m[1][2] = m3 * m6 + m10 * m17 + m15 * m20;
    out->m[1][3] = x2;
    out->m[2][0] = m * m7 + m8 * m18 + m13 * m21;
    out->m[2][1] = m2 * m7 + m9 * m18 + m14 * m21;
    out->m[2][2] = m3 * m7 + m10 * m18 + m15 * m21;
    out->m[2][3] = x3;
}

void nn::math::VEC3Transform(sead::Vector3f* out, sead::Matrix34f* matrix, sead::Vector3f* vector)
{
    f32 x = vector->x;
    f32 y = vector->y;
    f32 z = vector->z;
    f32 x2 = matrix->m[1][3] + matrix->m[1][0] * x + matrix->m[1][1] * y + matrix->m[1][2] * z;
    f32 x3 = matrix->m[2][3] + matrix->m[2][0] * x + matrix->m[2][1] * y + matrix->m[2][2] * z;
    out->x = matrix->m[0][3] + matrix->m[0][0] * x + matrix->m[0][1] * y + matrix->m[0][2] * z;
    out->y = x2;
    out->z = x3;
}

void nw::lyt::DrawInfo::setProjectionMtx(sead::Matrix44f* mtx)
{
    nn::math::MTX44Copy(&mProjectionMtx, mtx);
}

void writeMatrixUniform(u32* commands, sead::Matrix34f* matrix, u32 header)
{
    f32 m = matrix->m[0][0];
    f32 m2 = matrix->m[0][1];
    f32 m5 = matrix->m[0][2];
    f32 m6 = matrix->m[0][3];
    f32 m7 = matrix->m[1][0];
    f32 m8 = matrix->m[1][1];
    f32 m9 = matrix->m[1][2];
    f32 m10 = matrix->m[1][3];
    f32 m11 = matrix->m[2][0];
    f32 m12 = matrix->m[2][1];
    f32 m3 = matrix->m[2][2];
    f32 m4 = matrix->m[2][3];
    commands[1] = header;
    (f32&)commands[4] = m;
    (f32&)commands[3] = m2;
    (f32&)commands[2] = m5;
    (f32&)*commands = m6;
    (f32&)commands[8] = m7;
    (f32&)commands[7] = m8;
    (f32&)commands[6] = m9;
    (f32&)commands[5] = m10;
    (f32&)commands[12] = m11;
    (f32&)commands[11] = m12;
    (f32&)commands[10] = m3;
    (f32&)commands[9] = m4;
}

void writeMatrixUniform(u32* commands, sead::Matrix44f* matrix, u32 header)
{
    f32 m = matrix->m[0][0];
    f32 m2 = matrix->m[0][1];
    f32 m9 = matrix->m[0][2];
    f32 m10 = matrix->m[0][3];
    f32 m11 = matrix->m[1][0];
    f32 m12 = matrix->m[1][1];
    f32 m13 = matrix->m[1][2];
    f32 m14 = matrix->m[1][3];
    f32 m15 = matrix->m[2][0];
    f32 m16 = matrix->m[2][1];
    f32 m3 = matrix->m[2][2];
    f32 m4 = matrix->m[2][3];
    f32 m5 = matrix->m[3][0];
    f32 m6 = matrix->m[3][1];
    f32 m7 = matrix->m[3][2];
    f32 m8 = matrix->m[3][3];
    commands[1] = header;
    (f32&)commands[4] = m;
    (f32&)commands[3] = m2;
    (f32&)commands[2] = m9;
    (f32&)*commands = m10;
    (f32&)commands[8] = m11;
    (f32&)commands[7] = m12;
    (f32&)commands[6] = m13;
    (f32&)commands[5] = m14;
    (f32&)commands[12] = m15;
    (f32&)commands[11] = m16;
    (f32&)commands[10] = m3;
    (f32&)commands[9] = m4;
    (f32&)commands[16] = m5;
    (f32&)commands[15] = m6;
    (f32&)commands[14] = m7;
    (f32&)commands[13] = m8;
}

void LayoutMgr::initialize()
{
    s32 state[289];
    RenderViewport* bottomViewport;
    f32 m;
    mWindows.mPtrNum = 0;
    CommandList* worldCommandList = new CommandList();
    mWorldCommandList = worldCommandList;
    (worldCommandList)->initialize(0x4000, 4);
    CommandList* topCommandList = new CommandList();
    mTopCommandList = topCommandList;
    (topCommandList)->initialize(0x18000, 4);
    mDrawer.initialize(&sLayoutArchiveMgr->mRectDrawer);
    unk77C.initialize(&sLayoutArchiveMgr->mRectDrawer);
    field<s32>(this, 0x760) = (s32)&sLayoutArchiveMgr->mRectDrawer;
    mDrawInfo.mDrawer = &mDrawer;
    field<u8>(this, 0x778) &= ~2;
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard) != 0) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    copy<8>(&mDrawInfo.mViewMtx, (void*)&sIdentityMtx34);
    m = sIdentityMtx34.m[2][0];
    f32 m2 = sIdentityMtx34.m[2][1];
    f32 m3 = sIdentityMtx34.m[2][2];
    mDrawInfo.mViewMtx.m[2][3] = sIdentityMtx34.m[2][3];
    mDrawInfo.mViewMtx.m[2][0] = m;
    mDrawInfo.mViewMtx.m[2][1] = m2;
    mDrawInfo.mViewMtx.m[2][2] = m3;
    new (state) nn::gr::RenderState();
    field<u8>(state, 0x10) = 0;
    field<u8>(state, 0x5C) = 0;
    field<u8>(state, 0x30) = 0;
    field<u8>(state, 0x0) = 1;
    field<u8>(state, 0x38) = 0;
    field<f32>(state, 0x64) = 0.0f;
    s32 i = 0;
    do {
        if (i == 0) {
            field<u8>(state, 0x54) = 1;
            field<u8>(state, 0x56) = 4;
            field<u8>(state, 0x55) = 1;
        } else {
            field<u8>(state, 0x54) = 0;
            field<u8>(state, 0x55) = 1;
            if (i == 2) {
                bottomViewport = sTaskRender->mBottomViewport;
                goto L6E;
            }
        }
        bottomViewport = sTaskRender->mTopViewport;
    L6E:;
        u32* end = writeRenderState((nn::gr::RenderState*)state, bottomViewport->mScissor.makeCommand(bottomViewport->mViewport.makeCommand((u32*)((s32)state + 128))), true);
        s32 v15 = (s32)((u8*)end + -(s32)state - 0x80) & ~3;
        if ((v15 & 0xF) != 0) {
            s32 v16 = 4 - ((u32)(v15 << 0x1C) >> 0x1E);
            if (v16 > 0) {
                u32* p5 = &end[-1];
                if ((v16 & 1) != 0) {
                    p5[1] = 0;
                    p5 = &p5[1];
                }
                s32 v17 = v16 >> 1;
                if (v17 != 0) {
                    do {
                        p5[1] = 0;
                        v17--;
                        p5[2] = 0;
                        p5 = &p5[2];
                    } while (v17 != 0);
                }
                end = &end[v16];
            }
        }
        s32 v18 = (s32)((u8*)end + -(s32)state - 0x80) >> 2;
        void* p6 = allocateAligned(v18 << 2, 16);
        memcpy(p6, (void*)((s32)state + 128), v18 << 2);
        s32 v22 = (s32)((u8*)this + safeIndex(i, 3) * 8 + 0x182C);
        i++;
        field<s32>(v22, 0x4) = v18;
        field<s32>(v22, 0x0) = (s32)p6;
    } while (i < 3);
    for (s32 j = 0; j < 3; j++) {
        sead::Matrix44f* matrix44f = &mWorldViewProjections[j * 2];
        for (s32 k = 0; k < 2; k++) {
            copyMatrix(&matrix44f[k], &sIdentityMatrix44);
        }
    }
    setupCameras();
    f32 cameraDistances = mCameraDistances[0];
    f32 x45 = 0.1f / cameraDistances;
    nn::math::MTX44FrustumPivot(&mBottomProjection, 1, -(160.0f * x45), 160.0f * x45, -(120.0f * x45), 120.0f * x45, 0.1f, cameraDistances * 2.0f);
    multiplyMatrix(&mBottomViewProjections[0], &mBottomProjection, &mViewMatrices[0]);
    HomeButtonIcon* homeButtonIcon_ = new HomeButtonIcon();
    mHomeButtonIcon = homeButtonIcon_;
    ((LayoutWindow*)homeButtonIcon_)->addToDrawList(16);
    LoadIcon* loadIcon = mLoadIcon;
    if (!loadIcon) {
        sLayoutArchiveMgr->load(0, NULL);
        LoadIcon* loadIcon_ = new LoadIcon();
        mLoadIcon = loadIcon_;
        ((LayoutWindow*)loadIcon_)->addToDrawList(8);
        loadIcon = mLoadIcon;
        if (!loadIcon) return;
    }
    loadIcon->mNextState = 1;
}

void LayoutMgr::setupCameras()
{
    f32 b40;
    f32 b3c;
    mCameraDistances[0] = 1505.2083f;
    f32 x = 0.0f - sead::Vector3f::zero.x;
    f32 x2 = 0.0f - sead::Vector3f::zero.y;
    f32 x3 = 1505.2083f - sead::Vector3f::zero.z;
    f32 x4 = flt((s32)data_007A9240);
    f32 x5 = sead::Vector3f::ey.x;
    f32 x6 = flt((s32)data_007A9244);
    f32 x7 = 1.0f / __builtin_sqrtf(x * x + x2 * x2 + x3 * x3);
    f32 x8 = x4 * (x3 * x7) - x6 * (x2 * x7);
    f32 x9 = x6 * (x * x7) - x5 * (x3 * x7);
    f32 x10 = x5 * (x2 * x7) - x4 * (x * x7);
    f32 x11 = 1.0f / __builtin_sqrtf(x8 * x8 + x9 * x9 + x10 * x10);
    mViewMatrices[0].m[0][0] = x8 * x11;
    mViewMatrices[0].m[0][1] = x9 * x11;
    mViewMatrices[0].m[0][2] = x10 * x11;
    f32 x12 = x2 * x7 * (x10 * x11) - x3 * x7 * (x9 * x11);
    f32 x13 = x3 * x7 * (x8 * x11) - x * x7 * (x10 * x11);
    f32 x14 = x * x7 * (x9 * x11) - x2 * x7 * (x8 * x11);
    mViewMatrices[0].m[1][0] = x12;
    mViewMatrices[0].m[2][0] = x * x7;
    mViewMatrices[0].m[2][1] = x2 * x7;
    mViewMatrices[0].m[2][2] = x3 * x7;
    mViewMatrices[0].m[1][1] = x13;
    mViewMatrices[0].m[1][2] = x14;
    mViewMatrices[0].m[0][3] = -(0.0f * (x8 * x11) + 0.0f * (x9 * x11) + 1505.2083f * (x10 * x11));
    mViewMatrices[0].m[1][3] = -(0.0f * x12 + 0.0f * x13 + 1505.2083f * x14);
    mViewMatrices[0].m[2][3] = -(0.0f * (x * x7) + 0.0f * (x2 * x7) + 1505.2083f * (x3 * x7));
    nn::math::MTX44FrustumPivot(&mProjections[0], 0, -(200.0f * 0.0006643599f), 0.13287199f, -(120.0f * 0.0006643599f), 0.07972319f, 1.0f, 10000.0f);
    f32 x22 = 120.0f / tanF(sLayoutCameraFovy * 0.5f);
    mCameraDistances[1] = x22;
    f32 x23 = flt((s32)data_007A9244);
    f32 x24 = x22 - sead::Vector3f::zero.z;
    f32 x25 = sead::Vector3f::ey.x;
    f32 x26 = flt((s32)data_007A9240);
    f32 x27 = 1.0f / __builtin_sqrtf(x * x + x2 * x2 + x24 * x24);
    f32 x28 = x26 * (x24 * x27) - x23 * (x2 * x27);
    f32 x29 = x23 * (x * x27) - x25 * (x24 * x27);
    f32 x30 = x25 * (x2 * x27) - x26 * (x * x27);
    f32 x31 = 1.0f / __builtin_sqrtf(x28 * x28 + x29 * x29 + x30 * x30);
    mViewMatrices[1].m[0][2] = x30 * x31;
    mViewMatrices[1].m[0][0] = x28 * x31;
    mViewMatrices[1].m[0][1] = x29 * x31;
    f32 x32 = x2 * x27 * (x30 * x31) - x24 * x27 * (x29 * x31);
    f32 x33 = x * x27 * (x29 * x31) - x2 * x27 * (x28 * x31);
    f32 x34 = x24 * x27 * (x28 * x31) - x * x27 * (x30 * x31);
    mViewMatrices[1].m[1][0] = x32;
    mViewMatrices[1].m[2][2] = x24 * x27;
    mViewMatrices[1].m[1][1] = x34;
    mViewMatrices[1].m[1][2] = x33;
    mViewMatrices[1].m[0][3] = -(0.0f * (x28 * x31) + 0.0f * (x29 * x31) + x22 * (x30 * x31));
    mViewMatrices[1].m[1][3] = -(0.0f * x32 + 0.0f * x34 + x22 * x33);
    mViewMatrices[1].m[2][3] = -(0.0f * (x * x27) + 0.0f * (x2 * x27) + x22 * (x24 * x27));
    mViewMatrices[1].m[2][0] = x * x27;
    mViewMatrices[1].m[2][1] = x2 * x27;
    nn::math::SinCosFIdx(&b40, &b3c, sLayoutCameraFovy * 0.5f * 40.743664f);
    f32 x39 = b3c;
    f32 x40 = b40;
    mProjections[1].m[0][1] = 0.0f;
    mProjections[1].m[0][2] = 0.0f;
    f32 x41 = x39 / x40;
    mProjections[1].m[0][3] = 0.0f;
    mProjections[1].m[1][0] = 0.0f;
    mProjections[1].m[1][2] = 0.0f;
    mProjections[1].m[1][3] = 0.0f;
    mProjections[1].m[2][0] = 0.0f;
    mProjections[1].m[2][1] = 0.0f;
    mProjections[1].m[3][0] = 0.0f;
    mProjections[1].m[3][1] = 0.0f;
    mProjections[1].m[3][2] = -1.0f;
    mProjections[1].m[3][3] = 0.0f;
    mProjections[1].m[0][0] = x41 / 1.6666666f;
    mProjections[1].m[1][1] = x41;
    mProjections[1].m[2][2] = 1.0001f;
    mProjections[1].m[2][3] = 1.0001f;
    nn::math::MTX44Pivot(&mProjections[1], 0);
}

void LayoutMgr::updateStereoMatrices()
{
    u8 viewIndex = mViewIndex;
    mStereoCamera.calculateMatricesBase(&mEyeProjections[0], &mEyeViewMatrices[0], &mEyeProjections[1], mCameraDistances[viewIndex], 1.0f, &mEyeViewMatrices[1], &mProjections[viewIndex], &mViewMatrices[viewIndex], false);
    multiplyMatrix(&mViewProjections[0], &mEyeProjections[0], &mEyeViewMatrices[0]);
    multiplyMatrix(&mViewProjections[1], &mEyeProjections[1], &mEyeViewMatrices[1]);
}

void LayoutMgr::drawBottomOverlay()
{
    sead::PtrArrayImpl windows;
    s32 b11c[64];
    s32 b1c;
    s32 b18;
    mDrawInfo.setProjectionMtx(&mBottomViewProjections[0]);
    windows.mPtrNum = 0;
    windows.mPtrNumMax = 0;
    windows.mPtrs = NULL;
    windows.setBuffer(64, b11c);
    LayoutWindow** it = mWindows.ptrs();
    LayoutWindow** end = &it[mWindows.mPtrNum];
    while (it != end) {
        LayoutWindow* window = *it;
        if ((window->mDrawLayer & 16) != 0 && window->mPriority != 0 && windows.mPtrNumMax > windows.mPtrNum) {
            windows.mPtrs[windows.mPtrNum] = window;
            windows.mPtrNum++;
        }
        it = &it[1];
    }
    if (windows.mPtrNum != 0) {
        nngxFlush3DCommandNoCacheFlush();
        nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &b1c);
        mCommandStart = (u32*)b1c;
        nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &b18);
        s32 v9 = mBottomStateCommandNum << 2;
        memcpy((void*)b18, mBottomStateCommands, v9);
        nngxMoveCommandbufferPointer(v9);
        setCurrentCommand(mDrawer.drawBegin(getCurrentCommand(), &mDrawInfo, 0));
        s32 ptrNum = windows.mPtrNum;
        for (s32 i = 0; i < ptrNum; i++) {
            void* p4 = (u32)windows.mPtrNum > (u32)i ? windows.mPtrs[i] : NULL;
            if ((field<s32>(p4, 0x18) & 2) != 0) vcall<void>(p4, 0x10, (s32)&mDrawer, (s32)&mDrawInfo);
        }
        setCurrentCommand(mDrawer.drawEnd(getCurrentCommand(), &mDrawInfo, 0));
        nngxFlush3DCommandNoCacheFlush();
    }
}

void LayoutMgr::drawTopWindow(LayoutWidget* window)
{
    sead::PtrArrayImpl windows;
    s32 b11c[64];
    s32 b1c;
    s32 b18;
    mDrawInfo.setProjectionMtx(&mViewProjections[0]);
    windows.mPtrNum = 0;
    windows.mPtrNumMax = 0;
    windows.mPtrs = NULL;
    windows.setBuffer(64, b11c);
    if (windows.mPtrNum < windows.mPtrNumMax) {
        windows.mPtrs[windows.mPtrNum] = window;
        windows.mPtrNum++;
    }
    nngxFlush3DCommandNoCacheFlush();
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &b1c);
    mCommandStart = (u32*)b1c;
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &b18);
    s32 v9 = mTopStateCommandNum << 2;
    memcpy((void*)b18, mTopStateCommands, v9);
    nngxMoveCommandbufferPointer(v9);
    setCurrentCommand(mDrawer.drawBegin(getCurrentCommand(), &mDrawInfo, 0));
    s32 ptrNum = windows.mPtrNum;
    for (s32 i = 0; i < ptrNum; i++) {
        void* p = (u32)windows.mPtrNum > (u32)i ? windows.mPtrs[i] : NULL;
        if ((field<s32>(p, 0x18) & 2) != 0) vcall<void>(p, 0x10, (s32)&mDrawer, (s32)&mDrawInfo);
    }
    setCurrentCommand(mDrawer.drawEnd(getCurrentCommand(), &mDrawInfo, 0));
    nngxFlush3DCommandNoCacheFlush();
}

void LayoutMgr::drawTopOverlay()
{
    sead::PtrArrayImpl windows;
    s32 b11c[64];
    s32 b1c;
    s32 b18;
    mDrawInfo.setProjectionMtx(&mViewProjections[0]);
    windows.mPtrNum = 0;
    windows.mPtrNumMax = 0;
    windows.mPtrs = NULL;
    windows.setBuffer(64, b11c);
    LayoutWindow** it = mWindows.ptrs();
    LayoutWindow** end = &it[mWindows.mPtrNum];
    while (it != end) {
        LayoutWindow* window = *it;
        if ((window->mDrawLayer & 8) != 0 && window->mPriority != 0 && windows.mPtrNumMax > windows.mPtrNum) {
            windows.mPtrs[windows.mPtrNum] = window;
            windows.mPtrNum++;
        }
        it = &it[1];
    }
    if (windows.mPtrNum != 0) {
        updateStereoMatrices();
        nngxFlush3DCommandNoCacheFlush();
        nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &b1c);
        mCommandStart = (u32*)b1c;
        nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &b18);
        s32 v11 = mTopStateCommandNum << 2;
        memcpy((void*)b18, mTopStateCommands, v11);
        nngxMoveCommandbufferPointer(v11);
        setCurrentCommand(mDrawer.drawBegin(getCurrentCommand(), &mDrawInfo, 0));
        s32 ptrNum = windows.mPtrNum;
        for (s32 i = 0; i < ptrNum; i++) {
            void* p4 = (u32)windows.mPtrNum > (u32)i ? windows.mPtrs[i] : NULL;
            if ((field<s32>(p4, 0x18) & 2) != 0) vcall<void>(p4, 0x10, (s32)&mDrawer, (s32)&mDrawInfo);
        }
        setCurrentCommand(mDrawer.drawEnd(getCurrentCommand(), &mDrawInfo, 0));
        nngxFlush3DCommandNoCacheFlush();
    }
}

void LayoutMgr::createInstance(sead::Heap* heap)
{
    void* p3;
    if (!sLayoutMgr) {
        void* p = operator new[](0x1850, heap, 4);
        sead::IDisposer* iDisposer = (sead::IDisposer*)((u8*)p + 0x10);
        if (iDisposer) new (iDisposer) LayoutMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
        sLayoutMgrDisposer = iDisposer;
        if (p) {
            new (p) LayoutMgr();
            p3 = p;
        } else {
            p3 = NULL;
        }
        sLayoutMgr = (LayoutMgr*)p3;
    }
}

void LayoutMgr::drawHomeButtonIcon()
{
    HomeButtonIcon* homeButtonIcon = mHomeButtonIcon;
    if (homeButtonIcon) {
        s32 v = (u8)homeButtonIcon->mState != 0 || (u8)homeButtonIcon->mNextState != 0 ? 0 : 1;
        if ((v ^ 1) != 0) drawBottomWindow(homeButtonIcon);
    }
}

void LayoutMgr::recordTop()
{
    sead::PtrArrayImpl topWindows;
    s32 b244[64];
    sead::PtrArrayImpl worldWindows;
    s32 b138[64];
    s32 hasTopWindows[2];
    s32 b30[3];
    topWindows.mPtrNum = 0;
    topWindows.mPtrNumMax = 0;
    topWindows.mPtrs = NULL;
    topWindows.setBuffer(64, b244);
    worldWindows.mPtrNum = 0;
    worldWindows.mPtrNumMax = 0;
    worldWindows.mPtrs = NULL;
    worldWindows.setBuffer(64, b138);
    LayoutWindow** it = mWindows.ptrs();
    LayoutWindow** end = &it[mWindows.mPtrNum];
    while (it != end) {
        LayoutWindow* window = *it;
        s32 drawLayer = window->mDrawLayer;
        if ((drawLayer & 3) != 0) {
            if ((drawLayer & 1) != 0 && worldWindows.mPtrNumMax > worldWindows.mPtrNum) {
                worldWindows.mPtrs[worldWindows.mPtrNum] = window;
                worldWindows.mPtrNum++;
            }
            LayoutWindow* p4 = *it;
            if ((p4->mDrawLayer & 2) != 0 && topWindows.mPtrNumMax > topWindows.mPtrNum) {
                topWindows.mPtrs[topWindows.mPtrNum] = p4;
                topWindows.mPtrNum++;
            }
        }
        it = &it[1];
    }
    s32 ptrNum = topWindows.mPtrNum;
    s32 ptrNum2 = worldWindows.mPtrNum;
    if (ptrNum != 0) ptrNum = 1;
    hasTopWindows[0] = ptrNum;
    s32 hasWorldWindows = ptrNum2 != 0 ? 1 : 0;
    mWorldCommandList->clear();
    mTopCommandList->clear();
    if ((hasTopWindows[0] | hasWorldWindows) != 0) {
        hasTopWindows[1] = (s32)&mDrawInfo;
        if (hasWorldWindows != 0) {
            StereoRenderCamera* camera = sWorldRenderer->getCamera();
            b30[0] = (s32)&camera->getCamera(true)->mMatrix;
            b30[1] = (s32)&camera->getCamera(false)->mMatrix;
            sead::Matrix44f* matrix44f = camera->getProjection(true)->getDeviceProjectionMatrix();
            sead::Matrix44f* matrix44f2 = camera->getProjection(false)->getDeviceProjectionMatrix();
            multiplyMatrix(&mWorldViewProjections[0], matrix44f, (sead::Matrix34f*)b30[0]);
            multiplyMatrix(&mWorldViewProjections[1], matrix44f2, (sead::Matrix34f*)b30[1]);
            u32** p5 = mWorldCommandList->begin();
            mCommandStart = *p5;
            nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, (s32*)b30);
            s32 v13 = mWorldStateCommandNum << 2;
            memcpy((void*)b30[0], mWorldStateCommands, v13);
            nngxMoveCommandbufferPointer(v13);
            nngx::Command* currentCommand = getCurrentCommand();
            nw::lyt::DrawInfo* hasTopWindows2 = (nw::lyt::DrawInfo*)hasTopWindows[1];
            setCurrentCommand(mDrawer.drawBegin(currentCommand, hasTopWindows2, 1));
            s32 ptrNum3 = worldWindows.mPtrNum;
            for (s32 i = 0; i < ptrNum3; i++) {
                void* p6 = (u32)worldWindows.mPtrNum > (u32)i ? worldWindows.mPtrs[i] : NULL;
                if ((field<s32>(p6, 0x18) & 2) != 0) vcall<void>(p6, 0x10, (s32)&mDrawer, (s32)hasTopWindows2);
            }
            setCurrentCommand(mDrawer.drawEnd(getCurrentCommand(), hasTopWindows2, 1));
            mWorldCommandList->end(0);
        }
        if (hasTopWindows[0] != 0) {
            updateStereoMatrices();
            u32** p7 = mTopCommandList->begin();
            mCommandStart = *p7;
            nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, (s32*)hasTopWindows);
            s32 v31 = mTopStateCommandNum << 2;
            memcpy((void*)hasTopWindows[0], mTopStateCommands, v31);
            nngxMoveCommandbufferPointer(v31);
            nngx::Command* currentCommand2 = getCurrentCommand();
            nw::lyt::DrawInfo* hasTopWindows3 = (nw::lyt::DrawInfo*)hasTopWindows[1];
            setCurrentCommand(mDrawer.drawBegin(currentCommand2, hasTopWindows3, 1));
            s32 ptrNum4 = topWindows.mPtrNum;
            for (s32 j = 0; j < ptrNum4; j++) {
                void* p8 = (u32)topWindows.mPtrNum > (u32)j ? topWindows.mPtrs[j] : NULL;
                if ((field<s32>(p8, 0x18) & 2) != 0) vcall<void>(p8, 0x10, (s32)&mDrawer, (s32)hasTopWindows3);
            }
            setCurrentCommand(mDrawer.drawEnd(getCurrentCommand(), hasTopWindows3, 1));
            mTopCommandList->end(0);
        }
    }
}

void LayoutMgr::drawBottomWindow(LayoutWidget* window)
{
    sead::PtrArrayImpl windows;
    s32 b11c[64];
    s32 b1c;
    s32 b18;
    mDrawInfo.setProjectionMtx(&mBottomViewProjections[0]);
    windows.mPtrNum = 0;
    windows.mPtrNumMax = 0;
    windows.mPtrs = NULL;
    windows.setBuffer(64, b11c);
    if (windows.mPtrNum < windows.mPtrNumMax) {
        windows.mPtrs[windows.mPtrNum] = window;
        windows.mPtrNum++;
    }
    nngxFlush3DCommandNoCacheFlush();
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &b1c);
    mCommandStart = (u32*)b1c;
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &b18);
    s32 v9 = mBottomStateCommandNum << 2;
    memcpy((void*)b18, mBottomStateCommands, v9);
    nngxMoveCommandbufferPointer(v9);
    setCurrentCommand(mDrawer.drawBegin(getCurrentCommand(), &mDrawInfo, 0));
    s32 ptrNum = windows.mPtrNum;
    for (s32 i = 0; i < ptrNum; i++) {
        void* p = (u32)windows.mPtrNum > (u32)i ? windows.mPtrs[i] : NULL;
        if ((field<s32>(p, 0x18) & 2) != 0) vcall<void>(p, 0x10, (s32)&mDrawer, (s32)&mDrawInfo);
    }
    setCurrentCommand(mDrawer.drawEnd(getCurrentCommand(), &mDrawInfo, 0));
    nngxFlush3DCommandNoCacheFlush();
}

// Lets the picture of the world disappear without its animation.
void LayoutMgr::skipCaptureOut(bool isAtOnce)
{
    CaptureWindow* captureWindow = mCaptureWindow;
    if ((u8)captureWindow->mState == 3 && (u8)captureWindow->mNextState == 3) {
        captureWindow->requestClose();
        mCaptureWindow->skipOut();
        if (isAtOnce) {
            CaptureWindow* captureWindow2 = mCaptureWindow;
            if (captureWindow2->isActive()) captureWindow2->update();
            CaptureWindow* captureWindow3 = mCaptureWindow;
            if (captureWindow3->isActive()) captureWindow3->update();
            CaptureWindow* captureWindow4 = mCaptureWindow;
            if (captureWindow4->isActive()) captureWindow4->update();
            CaptureWindow* captureWindow5 = mCaptureWindow;
            if (captureWindow5->isActive()) captureWindow5->update();
        }
    }
}

void LayoutMgr::drawLoadIcon()
{
    LoadIcon* loadIcon = mLoadIcon;
    if (!loadIcon) return;
    drawTopWindow(loadIcon);
}

u32* LayoutMgr::writeEffectCamera(u32* commands, nw::eft::System* effectSystem, bool isTop, bool isLeftEye)
{
    sead::Matrix34f* matrix34f;
    sead::Matrix44f* matrix44f;
    if (!isTop) {
        matrix44f = &mBottomProjection;
        u8 viewIndex = mViewIndex;
        matrix34f = &mViewMatrices[viewIndex];
    } else {
        matrix34f = &mEyeViewMatrices[0];
        matrix44f = &mEyeProjections[0];
        if (!isLeftEye) {
            matrix34f = (sead::Matrix34f*)((u8*)matrix34f + 0x30);
            matrix44f = (sead::Matrix44f*)((u8*)matrix44f + 0x40);
        }
    }
    return effectSystem->writeCamera(commands, matrix44f, matrix34f, (sead::Vector3f*)&sead::Vector3f::zero);
}

// Those above the fades are updated by updateOverlayWindows, also while a fade hides everything.
void LayoutMgr::updateWindows()
{
    s32 v12;
    s32 v13;
    bool isPaused = sSceneMgr->mIsPaused;
    CaptureWindow* captureWindow = mCaptureWindow;
    bool v = captureWindow->isActive();
    if (v) captureWindow->update();
    LayoutWindow** it = mWindows.ptrs();
    LayoutWindow** end = &it[mWindows.mPtrNum];
    while (it != end) {
        LayoutWindow* window = *it;
        if ((window->mDrawLayer & 0x18) == 0 && (!isPaused || (window->mFlags & 64) != 0) && window->isActive()) window->update();
        it = &it[1];
    }
    LayoutWindow** it2 = mWindows.ptrs();
    while (it2 != end) {
        LayoutWindow* window2 = *it2;
        if ((window2->mDrawLayer & 0x18) == 0 && (!isPaused || (window2->mFlags & 64) != 0)) window2->updateLayout();
        it2 = &it2[1];
    }
    s32 ptrNum = mDirtyLayouts.mPtrNum;
    for (s32 v9 = 0; v9 < ptrNum; v9++) {
        void* layout = (u32)mDirtyLayouts.mPtrNum > (u32)v9 ? mDirtyLayouts.mPtrs[v9] : NULL;
        if (field<s32>(layout, 0x10) == 0) {
            s32 parent = field<s32>(layout, 0x4);
            u8 flags = field<u8>(layout, 0x70);
            if (parent == 0) {
                if ((flags & 4) == 0) goto L62;
                v12 = field<s32>(layout, 0x0);
                if ((flags & 2) != 0) goto L5B;
            } else {
                if ((flags & 4) == 0 || (field<u8>(parent, 0x70) & 4) != 0) goto L62;
                v12 = field<s32>(layout, 0x0);
                if ((flags & 2) != 0) goto L5B;
            }
            v13 = 0;
            goto L5E;
        L5B:;
            v13 = 1;
        L5E:;
            vcall<void>(v12, 0x30, (s32)&mDrawInfo, v13);
        L62:;
            field<u8>(layout, 0x70) &= ~6;
        }
    }
    mDirtyLayouts.mPtrNum = 0;
}

void LayoutMgr::drawBottom()
{
    sead::PtrArrayImpl windows;
    s32 b11c[64];
    s32 b1c;
    s32 b18;
    mDrawInfo.setProjectionMtx(&mBottomViewProjections[0]);
    windows.mPtrNum = 0;
    windows.mPtrNumMax = 0;
    windows.mPtrs = NULL;
    windows.setBuffer(64, b11c);
    LayoutWindow** it = mWindows.ptrs();
    LayoutWindow** end = &it[mWindows.mPtrNum];
    while (it != end) {
        LayoutWindow* window = *it;
        if ((window->mDrawLayer & 4) != 0) {
            s32 ptrNum = windows.mPtrNum;
            if (windows.mPtrNumMax > ptrNum) {
                windows.mPtrs[ptrNum] = window;
                windows.mPtrNum++;
            }
        }
        it = &it[1];
    }
    if (windows.mPtrNum != 0) {
        nngxFlush3DCommandNoCacheFlush();
        nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &b1c);
        mCommandStart = (u32*)b1c;
        nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &b18);
        s32 v9 = mBottomStateCommandNum << 2;
        memcpy((void*)b18, mBottomStateCommands, v9);
        nngxMoveCommandbufferPointer(v9);
        setCurrentCommand(mDrawer.drawBegin(getCurrentCommand(), &mDrawInfo, 0));
        s32 ptrNum2 = windows.mPtrNum;
        for (s32 i = 0; i < ptrNum2; i++) {
            void* p4 = (u32)windows.mPtrNum > (u32)i ? windows.mPtrs[i] : NULL;
            if ((field<s32>(p4, 0x18) & 2) != 0) vcall<void>(p4, 0x10, (s32)&mDrawer, (s32)&mDrawInfo);
        }
        setCurrentCommand(mDrawer.drawEnd(getCurrentCommand(), &mDrawInfo, 0));
        nngxFlush3DCommandNoCacheFlush();
    }
}

void LayoutMgr::drawTop(bool isRightEye)
{
    nngxFlush3DCommandNoCacheFlush();
    sead::Matrix44f* matrix44f = &mWorldViewProjections[0];
    if (isRightEye) matrix44f = (sead::Matrix44f*)((u8*)matrix44f + 0x40);
    mDrawInfo.setProjectionMtx(matrix44f);
    setCurrentCommand(mDrawer.drawBegin(getCurrentCommand(), &mDrawInfo, 0));
    mWorldCommandList->draw();
    setCurrentCommand(mDrawer.drawEnd(getCurrentCommand(), &mDrawInfo, 0));
    mCaptureWindow->drawPicture(!isRightEye ? 1 : 0);
    sead::Matrix44f* matrix44f2 = &mViewProjections[0];
    if (isRightEye) matrix44f2 = (sead::Matrix44f*)((u8*)matrix44f2 + 0x40);
    mDrawInfo.setProjectionMtx(matrix44f2);
    setCurrentCommand(mDrawer.drawBegin(getCurrentCommand(), &mDrawInfo, 0));
    mTopCommandList->draw();
    setCurrentCommand(mDrawer.drawEnd(getCurrentCommand(), &mDrawInfo, 0));
}

void LayoutMgr::updateOverlayWindows()
{
    s32 v7;
    s32 v8;
    LayoutWindow** it = mWindows.ptrs();
    LayoutWindow** end = &it[mWindows.mPtrNum];
    while (it != end) {
        LayoutWindow* window = *it;
        if ((window->mDrawLayer & 0x18) != 0 && window->isActive()) window->update();
        it = &it[1];
    }
    LayoutWindow** it2 = mWindows.ptrs();
    while (it2 != end) {
        LayoutWindow* window2 = *it2;
        if ((window2->mDrawLayer & 0x18) != 0) window2->updateLayout();
        it2 = &it2[1];
    }
    s32 ptrNum = mDirtyOverlayLayouts.mPtrNum;
    for (s32 i = 0; i < ptrNum; i++) {
        void* layout = (u32)mDirtyOverlayLayouts.mPtrNum > (u32)i ? mDirtyOverlayLayouts.mPtrs[i] : NULL;
        if (field<s32>(layout, 0x10) == 0) {
            s32 parent = field<s32>(layout, 0x4);
            u8 flags = field<u8>(layout, 0x70);
            if (parent == 0) {
                if ((flags & 4) == 0) goto L4C;
                v7 = field<s32>(layout, 0x0);
                v8 = flags & 2;
                if (v8 == 0) goto L49;
            } else {
                if ((flags & 4) == 0) goto L4C;
                s32 v9 = field<u8>(parent, 0x70) & 4;
                s32 v10 = (((u32)parent >= 0) != 0);
                if (v9 != 0) goto L4C;
                v7 = field<s32>(layout, 0x0);
                v8 = flags & 2;
                if (v8 == 0) goto L49;
            }
            v8 = 1;
        L49:;
            vcall<void>(v7, 0x30, (s32)&mDrawInfo, v8);
        L4C:;
            field<u8>(layout, 0x70) &= ~6;
        }
    }
    mDirtyOverlayLayouts.mPtrNum = 0;
}

void WorldRenderer::createInstance(sead::Heap* heap)
{
    void* p3;
    if (!sWorldRenderer) {
        void* p = operator new[](0x2C34, heap, 4);
        sead::IDisposer* iDisposer = (sead::IDisposer*)((u8*)p + 0x4);
        if (iDisposer) new (iDisposer) WorldRendererDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
        sWorldRendererDisposer = iDisposer;
        if (p) {
            new (p) WorldRenderer();
            p3 = p;
        } else {
            p3 = NULL;
        }
        sWorldRenderer = (WorldRenderer*)p3;
    }
}

// Unless it is all of them, only those with a priority above 0xF0, which the stencil needs.
void WorldRenderer::drawCurrentList(u32** commands, s32 pass, bool isAll)
{
    s32 b2c[2];
    func_0049F434(mCurrentList, -8, (s32)&compareListedDrawables);
    sead::ListImpl* currentList = mCurrentList;
    sead::ListNode* next = currentList->mStartEnd.mNext;
    if ((s32)next != (s32)currentList) {
        for (;;) {
            if (isAll || field<u8>(field<s32>(next, 0x8), 0x87) > 0xF0) {
                s32 v3 = field<s32>(next, 0x8);
                if (vcall<s32>(v3, 0x8, (u8)pass, (s32)commands) != 0) {
                    s32 v5 = field<s32>(next, 0x8);
                    mRenderContext.mLastDrawable = (Drawable*)v5;
                    next = next->mNext;
                    sead::ListNode* listNode = next;
                    if (field<u8>(v5, 0x87) <= 0xF0 || (s32)listNode == (s32)currentList || field<u8>(field<s32>(next, 0x8), 0x87) > 0xF0) goto L58;
                    mRenderContext.mShaderBinary = NULL;
                    mRenderContext.mVertexProgram = -1;
                    mRenderContext.mGeometryProgram = -1;
                    u32* vertexResetCommands = mVertexResetCommands;
                    s32 v6 = mVertexResetCommandNum << 2;
                    if (!vertexResetCommands) goto L5A;
                    u32* commands2 = *commands;
                    u32* p = padCommands(commands2, ((s32)((u8*)commands2 + -(s32)commands[2]) & ~3) + 0x18);
                    *commands = p;
                    u32* p2 = writeCommandCall(p, (u32**)b2c, vertexResetCommands, v6);
                    u32* commands3 = commands[3];
                    *commands = p2;
                    if (commands3) *commands3 = (u32)(s32)((u8*)p2 + -(s32)commands[2]) >> 3;
                    u32* commands4 = *commands;
                    s32 v9 = field<s32>(b2c, 0x0);
                    u32* p3 = commands[4];
                    commands[2] = commands4;
                    commands[3] = (u32*)v9;
                    if (p3) goto L5A;
                    commands[4] = (u32*)((s32)((u8*)commands4 + -(s32)commands[1]) & ~3);
                    goto L5A;
                }
            }
            next = next->mNext;
        L58:;
            if ((s32)next != (s32)currentList) continue;
        L5A:;
            if ((s32)next == (s32)currentList) break;
        }
    }
}

void WorldRenderer::recordWorld()
{
    selectList(0);
    if (mCurrentDrawables->mPtrNum == 0 || (mListSkipFlags & 1) != 0) {
        mCurrentCommandList->clear();
        return;
    }
    u32** p = mCurrentCommandList->begin();
    drawPass(p, mCameras[0], 0);
    mCurrentCommandList->end();
}

void WorldRenderer::drawPass(u32** commands, StereoRenderCamera* camera, s32 pass)
{
    if ((s32)(sIsDrawPassDisabled & 1) != 0) return;
    mRenderContext.mShaderBinary = NULL;
    mRenderContext.mVertexProgram = -1;
    mRenderContext.mGeometryProgram = -1;
    mRenderContext.mLastDrawable = NULL;
    mRenderContext.mHasMaterialChanges = false;
    mRenderContext.mFogIndex = -1;
    mRenderContext.mLightSetIndex = -1;
    mRenderContext.mMaterialId = 0;
    mRenderContext.mEnvironment = &sLightMgr->mEnvironment;
    mDrawableLock.lock();
    if (pass != 0) {
        if (pass != 2) {
            drawCurrentList(commands, pass, pass == 1 && !unk2C19 ? 0 : 1);
            goto L37;
        }
        mCurrentDrawables = (sead::PtrArrayImpl*)&mOffscreenDrawables;
    }
    drawDrawables(commands, pass);
L37:;
    mDrawableLock.unlock();
}

void WorldRenderer::recordAfterEffects()
{
    selectList(1);
    if (mCurrentList->mCount == 0 || (mListSkipFlags & 8) != 0) {
        mCurrentCommandList->clear();
        return;
    }
    if ((mFlags & 1) != 0) {
        StereoRenderCamera* cameras = mCameras[1];
        sead::Camera* camera6 = cameras->getCamera(false);
        StereoRenderCamera* cameras2 = mCameras[1];
        sead::Camera* camera7 = cameras2->getCamera(true);
        sLightMgr->updateFrontLights(&camera7->mMatrix, &camera6->mMatrix);
    }
    u32** p = mCurrentCommandList->begin();
    drawPass(p, mCameras[0], 3);
    mCurrentCommandList->end();
}

// These are drawn in every frame, without having to be added again.
void WorldRenderer::registerDrawable(Drawable* drawable, bool isLocked)
{
    DrawableListNode* prev = &drawable->mNodes[0];
    if (!drawable->mNodes[0].mNode.mNext) {
        prev = (DrawableListNode*)prev->mNode.mPrev;
        if (!prev) {
            sead::CriticalSection* criticalSection = NULL;
            if (isLocked) {
                criticalSection = &mDrawableLock;
                mDrawableLock.lock();
            }
            void* list = drawable->mNodes[0].mList;
            if (list) {
                drawable->mNodes[0].mList = NULL;
                ((sead::ListNode*)drawable->mNodes)->erase();
                field<s32>(list, 0x8)--;
            }
            drawable->mNodes[0].mList = &mRegisteredDrawables;
            mRegisteredDrawables.mStartEnd.insertFront((sead::ListNode*)drawable->mNodes);
            prev = (DrawableListNode*)(mRegisteredDrawables.mCount + 1);
            mRegisteredDrawables.mCount = (s32)prev;
            if (criticalSection) criticalSection->unlock();
        }
    }
}

void WorldRenderer::writeCamera(sead::Matrix34f* view, sead::Matrix44f* projection, u32** commands)
{
    u32* b58[13];
    if (commands) {
        u32* stateCommands2 = mStateCommands;
        b58[3] = (u32*)(mStateCommandNum << 2);
        if (stateCommands2) {
            u32* commands3 = *commands;
            u32* p7 = padCommands(commands3, ((s32)((u8*)commands3 + -(s32)commands[2]) & ~3) + 0x18);
            *commands = p7;
            u32* p8 = writeCommandCall(p7, (u32**)b58, stateCommands2, (s32)b58[3]);
            u32* commands4 = commands[3];
            *commands = p8;
            if (commands4) *commands4 = (u32)(s32)((u8*)p8 + -(s32)commands[2]) >> 3;
            s32 v29 = (s32)b58[0];
            u32* p9 = commands[4];
            commands[2] = *commands;
            commands[3] = (u32*)v29;
            if (!p9) commands[4] = (u32*)((s32)((u8*)*commands + -(s32)commands[1]) & ~3);
        }
        u32* vertexResetCommands2 = mVertexResetCommands;
        s32 v30 = mVertexResetCommandNum << 2;
        if (vertexResetCommands2) {
            u32* commands5 = *commands;
            u32* p10 = padCommands(commands5, ((s32)((u8*)commands5 + -(s32)commands[2]) & ~3) + 0x18);
            *commands = p10;
            u32* p11 = writeCommandCall(p10, &b58[3], vertexResetCommands2, v30);
            u32* commands6 = commands[3];
            *commands = p11;
            if (commands6) *commands6 = (u32)(s32)((u8*)p11 + -(s32)commands[2]) >> 3;
            s32 v33 = (s32)b58[3];
            u32* p12 = commands[4];
            commands[2] = *commands;
            commands[3] = (u32*)v33;
            if (!p12) commands[4] = (u32*)((s32)((u8*)*commands + -(s32)commands[1]) & ~3);
        }
        RenderViewport* viewport2 = sTaskRender->mViewport;
        u32* commands7 = viewport2->mCommands;
        s32 v34 = viewport2->mCommandNum << 2;
        if (commands7) {
            u32* commands8 = *commands;
            u32* p13 = padCommands(commands8, ((s32)((u8*)commands8 + -(s32)commands[2]) & ~3) + 0x18);
            *commands = p13;
            u32* p14 = writeCommandCall(p13, &b58[3], commands7, v34);
            u32* commands9 = commands[3];
            *commands = p14;
            if (commands9) *commands9 = (u32)(s32)((u8*)p14 + -(s32)commands[2]) >> 3;
            s32 v37 = (s32)b58[3];
            u32* p15 = commands[4];
            commands[2] = *commands;
            commands[3] = (u32*)v37;
            if (!p15) commands[4] = (u32*)((s32)((u8*)*commands + -(s32)commands[1]) & ~3);
        }
        u32* commands10 = *commands;
        *commands10 = mProjectionSymbol.mStart | (s32)0x80000000;
        commands10[1] = 0xF02C0;
        writeMatrixUniform(&commands10[2], projection, 0xFF02C1);
        commands10[20] = mViewSymbol.mStart | (s32)0x80000000;
        commands10[21] = 0xF02C0;
        writeMatrixUniform(&commands10[22], view, 0xBF02C1);
        *commands = &commands10[36];
        return;
    }
    nngxFlush3DCommandNoCacheFlush();
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, (s32*)&b58[10]);
    beginCommands((u32**)b58, b58[10]);
    u32* stateCommands = mStateCommands;
    s32 v5 = mStateCommandNum << 2;
    if (stateCommands) {
        u32* p = b58[0];
        u32* p2 = padCommands(p, ((s32)((u8*)p + -(s32)b58[2]) & ~3) + 0x18);
        b58[0] = p2;
        b58[0] = writeCommandCall(p2, &b58[12], stateCommands, v5);
        if (b58[3]) *b58[3] = (u32)(s32)((u8*)b58[0] + -(s32)b58[2]) >> 3;
        b58[3] = b58[12];
        b58[2] = b58[0];
        if (!b58[4]) b58[4] = (u32*)((s32)((u8*)b58[0] + -(s32)b58[1]) & ~3);
    }
    u32* vertexResetCommands = mVertexResetCommands;
    s32 v8 = mVertexResetCommandNum << 2;
    if (vertexResetCommands) {
        u32* p3 = b58[0];
        u32* p4 = padCommands(p3, ((s32)((u8*)p3 + -(s32)b58[2]) & ~3) + 0x18);
        b58[0] = p4;
        b58[0] = writeCommandCall(p4, &b58[11], vertexResetCommands, v8);
        if (b58[3]) *b58[3] = (u32)(s32)((u8*)b58[0] + -(s32)b58[2]) >> 3;
        b58[3] = b58[11];
        b58[2] = b58[0];
        if (!b58[4]) b58[4] = (u32*)((s32)((u8*)b58[0] + -(s32)b58[1]) & ~3);
    }
    RenderViewport* viewport = sTaskRender->mViewport;
    u32* commands2 = viewport->mCommands;
    s32 v11 = viewport->mCommandNum << 2;
    if (commands2) {
        u32* p5 = b58[0];
        u32* p6 = padCommands(p5, ((s32)((u8*)p5 + -(s32)b58[2]) & ~3) + 0x18);
        b58[0] = p6;
        b58[0] = writeCommandCall(p6, &b58[11], commands2, v11);
        if (b58[3]) *b58[3] = (u32)(s32)((u8*)b58[0] + -(s32)b58[2]) >> 3;
        b58[3] = b58[11];
        b58[2] = b58[0];
        if (!b58[4]) b58[4] = (u32*)((s32)((u8*)b58[0] + -(s32)b58[1]) & ~3);
    }
    s32 v14 = (s32)b58[0];
    field<s32>(v14, 0x0) = mProjectionSymbol.mStart | (s32)0x80000000;
    field<s32>(v14, 0x4) = 0xF02C0;
    writeMatrixUniform((u32*)(v14 + 8), projection, 0xFF02C1);
    field<s32>(v14, 0x50) = mViewSymbol.mStart | (s32)0x80000000;
    field<s32>(v14, 0x54) = 0xF02C0;
    writeMatrixUniform((u32*)(v14 + 0x58), view, 0xBF02C1);
    b58[0] = (u32*)(v14 + 0x90);
    s32 v17 = (s32)((u8*)b58[0] + -(s32)b58[1]) & ~3;
    if (v17 != 0) {
        nngxMoveCommandbufferPointer(v17);
        s32 v20 = (s32)b58[4];
        if (v20 != 0) nngxFlush3DCommandPartially(v20);
        nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, (s32*)&b58[5]);
        restartCommands((u32**)b58, b58[5]);
    }
}

void WorldRenderer::unregisterDrawable(Drawable* drawable, bool isLocked)
{
    sead::ListNode* prev;
    if (!drawable->mNodes[0].mNode.mNext) {
        prev = drawable->mNodes[0].mNode.mPrev;
        if (!prev) return;
    }
    sead::CriticalSection* criticalSection = NULL;
    if (isLocked) {
        criticalSection = &mDrawableLock;
        mDrawableLock.lock();
    }
    prev = (sead::ListNode*)drawable->mNodes;
    if (drawable->mNodes[0].mList) {
        field<s32>(prev, 0xC) = 0;
        prev->erase();
        prev = (sead::ListNode*)(mRegisteredDrawables.mCount - 1);
        mRegisteredDrawables.mCount = (s32)prev;
    }
    if (criticalSection) criticalSection->unlock();
}

void WorldRenderer::recordAfterLayouts()
{
    selectList(2);
    if (mCurrentList->mCount == 0 || (mListSkipFlags & 16) != 0) {
        mCurrentCommandList->clear();
        return;
    }
    u32** p = mCurrentCommandList->begin();
    StereoRenderCamera* cameras = mCameras[2];
    sead::Camera* camera6 = cameras->getCamera(false);
    StereoRenderCamera* cameras2 = mCameras[2];
    sead::Camera* camera7 = cameras2->getCamera(true);
    sLightMgr->updateFrontLights(&camera7->mMatrix, &camera6->mMatrix);
    drawPass(p, mCameras[0], 4);
    mCurrentCommandList->end();
}

u32* WorldRenderer::writeCameraUniforms(u32* commands, sead::Matrix34f* view, sead::Matrix44f* projection)
{
    *commands = mProjectionSymbol.mStart | (s32)0x80000000;
    commands[1] = 0xF02C0;
    writeMatrixUniform(&commands[2], projection, 0xFF02C1);
    commands[20] = mViewSymbol.mStart | (s32)0x80000000;
    commands[21] = 0xF02C0;
    writeMatrixUniform(&commands[22], view, 0xBF02C1);
    return &commands[36];
}

// Culling is done by another thread while the camera moves little; the planes then get a margin, wider the faster it moves.
void WorldRenderer::calc(bool isCovered)
{
    sead::Matrix34f rightInverseView2;
    sead::Vector3f direction2;
    sead::Vector3f shift2;
    sead::Matrix34f leftInverseView;
    f32 b110c;
    sead::Matrix34f matrix2;
    sead::Vector3f direction;
    sead::Vector3f shift;
    sead::Vector3f vector3;
    sead::Vector3f planeNum2;
    f32 rightInverseView;
    sead::Vector3f vector2;
    sead::Vector3f lookPosition;
    sead::Vector3f lookOffset;
    sead::Matrix34f matrix;
    sead::Vector3f vector;
    sead::Vector3f planeNum;
    f32 x;
    f32 y;
    f32 z;
    s32 v70;
    s32 v71;
    sead::CriticalSection* criticalSection2;
    s32 v53;
    s32 v54;
    s32 m;
    s32 v35;
    s32 v36;
    sead::CriticalSection* criticalSection;
    s32 v23;
    s32 v24;
    mIsPaused = sSceneMgr->mIsPaused;
    if (isCovered || (mFlags & 2) != 0) {
        s32 cameraSet = 0;
        s32 cameraIndex = cameraSet;
    L29:;
        for (;;) {
            StereoRenderCamera** p9 = &mCameras[cameraSet * 3];
            for (;;) {
                StereoRenderCamera** p10 = (u32)cameraSet < 2 ? p9 : &mCameras[0];
                if ((u32)cameraIndex < 3) p10 = &p10[cameraIndex];
                StereoRenderCamera* p102 = *p10;
                p102->updateMatrices();
                cameraIndex++;
                if (cameraIndex >= 3) break;
                if (cameraIndex != 1) goto L29;
                if ((mFlags & 1) == 0) {
                    StereoRenderCamera** p11 = &mCameras[0];
                    StereoRenderCamera* p12 = *((u32)cameraSet < 2 ? p9 : &mCameras[0]);
                    if ((u32)cameraSet < 2) p11 = p9;
                    p12->copyFrom(p11[1]);
                }
            }
            cameraSet++;
            if (cameraSet >= 2) break;
            cameraIndex = 0;
        }
        StereoRenderCamera* cameras7 = mCameras[0];
        sead::Matrix44f* matrix44f3 = cameras7->getProjection(true)->getDeviceProjectionMatrix();
        sead::Matrix44f* matrix44f4 = cameras7->getProjection(false)->getDeviceProjectionMatrix();
        invertMatrix(&leftInverseView, &cameras7->getCamera(true)->mMatrix);
        invertMatrix(&rightInverseView2, &cameras7->getCamera(false)->mMatrix);
        mFrustum.mPlaneNum = 4;
        mFrustum.set(matrix44f3, matrix44f4, &leftInverseView, mNear, mFar, &rightInverseView2);
        direction.x = leftInverseView.m[0][2];
        direction.y = leftInverseView.m[1][2];
        direction.z = leftInverseView.m[2][2];
        shift.setMul(direction, mCullingMargin);
        f32 z4 = shift.z;
        f32 y4 = shift.y;
        leftInverseView.m[0][3] += shift.x;
        leftInverseView.m[1][3] += y4;
        leftInverseView.m[2][3] += z4;
        direction2.x = rightInverseView2.m[0][2];
        direction2.y = rightInverseView2.m[1][2];
        direction2.z = rightInverseView2.m[2][2];
        shift2.setMul(direction2, mCullingMargin);
        f32 y5 = shift2.y;
        f32 z5 = shift2.z;
        rightInverseView2.m[0][3] += shift2.x;
        rightInverseView2.m[1][3] += y5;
        rightInverseView2.m[2][3] += z5;
        mCullingFrustum.mPlaneNum = 4;
        mCullingFrustum.set(matrix44f3, matrix44f4, &leftInverseView, mNear, mFar, &rightInverseView2);
        StereoRenderCamera* cameras8 = mCameras[0];
        sead::Camera* camera38 = cameras8->getCamera(false);
        StereoRenderCamera* cameras9 = mCameras[0];
        sead::Camera* camera39 = cameras9->getCamera(true);
        sLightMgr->calc(&camera39->mMatrix, &camera38->mMatrix);
        return;
    }
    bool wasUpdated = mCanUseCullingThread;
    s32 i = 0;
    if (wasUpdated) wasUpdated = true;
    s32 j = i;
    s32 canThread = wasUpdated;
LCC:;
    for (;;) {
        StereoRenderCamera** p = &mCameras[i * 3];
        for (;;) {
            StereoRenderCamera** p2 = (u32)i < 2 ? p : &mCameras[0];
            if ((u32)j < 3) p2 = &p2[j];
            StereoRenderCamera* p22 = *p2;
            p22->updateMatrices();
            j++;
            if (j >= 3) break;
            if (j != 1) goto LCC;
            if ((mFlags & 1) == 0) {
                StereoRenderCamera** p3 = &mCameras[0];
                StereoRenderCamera* p4 = *((u32)i < 2 ? p : &mCameras[0]);
                if ((u32)i < 2) p3 = p;
                p4->copyFrom(p3[1]);
            }
        }
        i++;
        if (i >= 2) break;
        j = 0;
    }
    sead::Matrix34f* matrix34f = &mCameras[0]->mInverseViewMatrix;
    lookOffset.setMul(sead::Vector3f::ez, 30.0f);
    y = lookOffset.y;
    z = lookOffset.z;
    vector2.x = lookOffset.x;
    vector2.y = y;
    vector2.z = z;
    transformPoint(&lookPosition, matrix34f, &vector2);
    f32 x16 = lookPosition.x;
    f32 x17 = x16 - mLastLookPosition.x;
    f32 x18 = lookPosition.z - mLastLookPosition.z;
    s32 isCalm = 1;
    f32 moveY = lookPosition.y - mLastLookPosition.y;
    f32 lookDistance = __builtin_sqrtf(x17 * x17 + moveY * moveY + x18 * x18);
    if (lookDistance > 0.5f) {
        isCalm = 0;
    } else {
        f32 margin = 2.0f;
        if (!(lookDistance <= 0.12f)) margin = lookDistance >= 0.5f ? 15.0f : 13.0f * (lookDistance - 0.12f) / 0.38f + margin;
        mCullingMargin = margin;
    }
    mLastLookPosition.x = x16;
    mLastLookPosition.y = lookPosition.y;
    mLastLookPosition.z = lookPosition.z;
    StereoRenderCamera* cameras = mCameras[0];
    s32 isThreaded = isCalm & canThread;
    sead::Matrix44f* matrix44f = cameras->getProjection(true)->getDeviceProjectionMatrix();
    sead::Matrix44f* matrix44f2 = cameras->getProjection(false)->getDeviceProjectionMatrix();
    invertMatrix(&matrix2, &cameras->getCamera(true)->mMatrix);
    invertMatrix(&matrix, &cameras->getCamera(false)->mMatrix);
    mFrustum.mPlaneNum = 4;
    mFrustum.set(matrix44f, matrix44f2, &matrix2, mNear, mFar, &matrix);
    vector.x = matrix2.m[0][2];
    vector.y = matrix2.m[1][2];
    vector.z = matrix2.m[2][2];
    planeNum.setMul(vector, mCullingMargin);
    f32 y2 = planeNum.y;
    f32 z2 = planeNum.z;
    matrix2.m[0][3] += planeNum.x;
    matrix2.m[1][3] += y2;
    matrix2.m[2][3] += z2;
    vector3.x = matrix.m[0][2];
    vector3.y = matrix.m[1][2];
    vector3.z = matrix.m[2][2];
    planeNum2.setMul(vector3, mCullingMargin);
    f32 y3 = planeNum2.y;
    f32 z3 = planeNum2.z;
    matrix.m[0][3] += planeNum2.x;
    matrix.m[1][3] += y3;
    matrix.m[2][3] += z3;
    mCullingFrustum.mPlaneNum = 4;
    mCullingFrustum.set(matrix44f, matrix44f2, &matrix2, mNear, mFar, &matrix);
    if (!mIsCullingEnabled) mCullingFrustum.mPlaneNum = 0;
    bool isStarted = sCullingMgr->beginFrame(&mCullingFrustum, isThreaded);
    if (isStarted) isStarted = true;
    s32 v16 = isStarted;
    mCullingThread->mIsEnabled = isThreaded;
    StereoRenderCamera* cameras2 = mCameras[0];
    u32 flags = cameras2->mFlags;
    mFrame++;
    sead::Matrix34f* matrix34f2 = &((s32)(flags & 1) != 0 ? &cameras2->mDirectCamera : (sead::DirectCamera*)&cameras2->mLookAtCamera)->mMatrix;
    if (v16 == 0) {
        if (isThreaded == 0) {
            mDrawables.mPtrNum = 0;
            mModelLock.lock();
            s32 k = 0;
            if (mModels.mPtrNum > 0) {
                do {
                    VisibleModel* visibleModel = mModels.at(k);
                    ActorModel* model = visibleModel->mModel;
                    if (!visibleModel->mIsRemoved) {
                        if (model) {
                            model->updateVisibility(mFrame);
                            model->updateDrawables(matrix34f2, &cameras2->mInverseViewMatrix, !mIsPaused ? 1 : 0);
                            k++;
                            goto L33E;
                        }
                    } else if (model) {
                        model->mVisibleModel = NULL;
                    }
                    v23 = k + 1;
                    v24 = k;
                    if (mModels.mPtrNum >= v23) {
                        s32 v25 = k;
                        do {
                            VisibleModel* p5 = mModels.unsafeAt(v25);
                            v25++;
                            (f32&)p5->mModel = flt((s32)mFreeModels);
                            mFreeModels = p5;
                        } while (v23 > v25);
                    }
                    ((sead::PtrArrayImpl*)&mModels)->erase(v24, 1);
                L33E:;
                } while (mModels.mPtrNum > k);
            }
            sead::ListNode* next = mRegisteredDrawables.mStartEnd.mNext;
            while ((s32)next != (s32)&mRegisteredDrawables) {
                s32 ptrNum = mDrawables.mPtrNum;
                s32 v28 = field<s32>(next, 0x8);
                if (ptrNum < mDrawables.mPtrNumMax) {
                    mDrawables.ptrs()[ptrNum] = (Drawable*)v28;
                    mDrawables.mPtrNum++;
                }
                next = next->mNext;
            }
            criticalSection = &mModelLock;
        } else {
            mDrawables.mPtrNum = 0;
            mModelLock.lock();
            m = 0;
            if (mModels.mPtrNum > 0) {
                do {
                    VisibleModel* visibleModel2 = mModels.at(m);
                    ActorModel* model2 = visibleModel2->mModel;
                    if (!visibleModel2->mIsRemoved) {
                        if (model2) {
                            model2->updateVisibility(mFrame);
                            model2->updateDrawables(matrix34f2, &cameras2->mInverseViewMatrix, !mIsPaused ? 1 : 0);
                            m++;
                            goto L2E7;
                        }
                    } else if (model2) {
                        model2->mVisibleModel = NULL;
                    }
                    v35 = m + 1;
                    v36 = m;
                    if (mModels.mPtrNum >= v35) {
                        s32 v37 = m;
                        do {
                            VisibleModel* p6 = mModels.unsafeAt(v37);
                            v37++;
                            (f32&)p6->mModel = flt((s32)mFreeModels);
                            mFreeModels = p6;
                        } while (v35 > v37);
                    }
                    ((sead::PtrArrayImpl*)&mModels)->erase(v36, 1);
                L2E7:;
                } while (mModels.mPtrNum > m);
            }
            sead::ListNode* next2 = mRegisteredDrawables.mStartEnd.mNext;
            while ((s32)next2 != (s32)&mRegisteredDrawables) {
                s32 ptrNum2 = mDrawables.mPtrNum;
                s32 v40 = field<s32>(next2, 0x8);
                if (ptrNum2 < mDrawables.mPtrNumMax) {
                    mDrawables.ptrs()[ptrNum2] = (Drawable*)v40;
                    mDrawables.mPtrNum++;
                }
                next2 = next2->mNext;
            }
            criticalSection = &mModelLock;
        }
        criticalSection->unlock();
    } else {
        if (isThreaded == 0) {
            mDrawables.mPtrNum = 0;
            criticalSection2 = &mModelLock;
            CullingMgr* cullingMgr = sCullingMgr;
            mModelLock.lock();
            s32 n = 0;
            if (mModels.mPtrNum > 0) {
                do {
                    VisibleModel* visibleModel3 = mModels.at(n);
                    ActorModel* model3 = visibleModel3->mModel;
                    if (!visibleModel3->mIsRemoved) {
                        if (model3) {
                            bool v45 = model3->updateVisibility(mFrame);
                            if (v45) {
                                s32 cullingIndex = model3->mCullingIndex;
                                if (cullingIndex >= 0) {
                                    u32 flags2 = model3->mFlags;
                                    if ((s32)(flags2 & 0x1000) == 0) {
                                        if ((s32)(flags2 & 0x2000000) == 0) {
                                            if ((s32)(flags2 & 0x4000000) != 0) cullingMgr->cullModel(model3, cullingIndex);
                                        } else {
                                            cullingMgr->cullParts(model3, cullingIndex);
                                        }
                                    }
                                }
                            }
                            model3->updateDrawables(matrix34f2, &cameras2->mInverseViewMatrix, !mIsPaused ? 1 : 0);
                            n++;
                            goto L28E;
                        }
                    } else if (model3) {
                        model3->mVisibleModel = NULL;
                    }
                    v53 = n + 1;
                    v54 = n;
                    if (mModels.mPtrNum >= v53) {
                        s32 v55 = n;
                        do {
                            VisibleModel* p7 = mModels.unsafeAt(v55);
                            v55++;
                            (f32&)p7->mModel = flt((s32)mFreeModels);
                            mFreeModels = p7;
                        } while (v53 > v55);
                    }
                    ((sead::PtrArrayImpl*)&mModels)->erase(v54, 1);
                L28E:;
                } while (mModels.mPtrNum > n);
            }
            sead::ListNode* next3 = mRegisteredDrawables.mStartEnd.mNext;
            while ((s32)next3 != (s32)&mRegisteredDrawables) {
                s32 ptrNum3 = mDrawables.mPtrNum;
                s32 v58 = field<s32>(next3, 0x8);
                if (ptrNum3 < mDrawables.mPtrNumMax) {
                    mDrawables.ptrs()[ptrNum3] = (Drawable*)v58;
                    mDrawables.mPtrNum++;
                }
                next3 = next3->mNext;
            }
        } else {
            mDrawables.mPtrNum = 0;
            criticalSection2 = &mModelLock;
            CullingMgr* lookPosition3 = sCullingMgr;
            mModelLock.lock();
            s32 v61 = 0;
            if (mModels.mPtrNum > 0) {
                do {
                    VisibleModel* visibleModel4 = mModels.at(v61);
                    ActorModel* model4 = visibleModel4->mModel;
                    if (!visibleModel4->mIsRemoved) {
                        if (model4) {
                            bool v62 = model4->updateVisibility(mFrame);
                            if (v62) {
                                s32 cullingIndex2 = model4->mCullingIndex;
                                if (cullingIndex2 >= 0) {
                                    u32 flags3 = model4->mFlags;
                                    if ((s32)(flags3 & 0x1000) == 0) {
                                        if ((s32)(flags3 & 0x2000000) == 0) {
                                            if ((s32)(flags3 & 0x4000000) != 0) lookPosition3->submitModel(model4, cullingIndex2);
                                        } else {
                                            lookPosition3->submitParts(model4, cullingIndex2);
                                        }
                                    }
                                }
                            }
                            model4->updateDrawables(matrix34f2, &cameras2->mInverseViewMatrix, !mIsPaused ? 1 : 0);
                            v61++;
                            goto L21B;
                        }
                    } else if (model4) {
                        model4->mVisibleModel = NULL;
                    }
                    v70 = v61;
                    v71 = v61 + 1;
                    if (mModels.mPtrNum >= v71) {
                        s32 v72 = v61;
                        do {
                            VisibleModel* p8 = mModels.unsafeAt(v72);
                            v72++;
                            (f32&)p8->mModel = flt((s32)mFreeModels);
                            mFreeModels = p8;
                        } while (v71 > v72);
                    }
                    ((sead::PtrArrayImpl*)&mModels)->erase(v70, 1);
                L21B:;
                } while (mModels.mPtrNum > v61);
            }
            sead::ListNode* next4 = mRegisteredDrawables.mStartEnd.mNext;
            while ((s32)next4 != (s32)&mRegisteredDrawables) {
                s32 ptrNum4 = mDrawables.mPtrNum;
                s32 v75 = field<s32>(next4, 0x8);
                if (ptrNum4 < mDrawables.mPtrNumMax) {
                    mDrawables.ptrs()[ptrNum4] = (Drawable*)v75;
                    mDrawables.mPtrNum++;
                }
                next4 = next4->mNext;
            }
        }
        criticalSection2->unlock();
    }
    if ((v16 & isThreaded) != 0) sCullingMgr->request();
    mCanUseCullingThread = true;
    RenderEnvironmentCamera* cameras3 = sLightMgr->mEnvironment.mCameras;
    cameras3->mNear = mNear;
    cameras3->mFar = mFar;
    cameras3->mFlags |= 1;
    cameras3->mProjectionKind = 0;
    StereoRenderCamera* cameras4 = mCameras[0];
    sead::DirectCamera* directCamera = (s32)(cameras4->mFlags & 1) != 0 ? &cameras4->mDirectCamera : (sead::DirectCamera*)&cameras4->mLookAtCamera;
    copy<8>(&cameras3->mView, &directCamera->mMatrix);
    f32 m2 = directCamera->mMatrix.m[2][0];
    f32 m3 = directCamera->mMatrix.m[2][1];
    f32 m4 = directCamera->mMatrix.m[2][2];
    cameras3->mView.m[2][3] = directCamera->mMatrix.m[2][3];
    cameras3->mView.m[2][0] = m2;
    cameras3->mView.m[2][1] = m3;
    cameras3->mView.m[2][2] = m4;
    f32 sTexProjectionScaleS2 = sTexProjectionScaleS;
    f32 sTexProjectionScaleT2 = sTexProjectionScaleT;
    f32 sTexProjectionTransS2 = sTexProjectionTransS;
    f32 sTexProjectionTransT2 = sTexProjectionTransT;
    nn::math::SinCosFIdx(&rightInverseView, &b110c, sTexProjectionFovy * 0.5f * 40.743664f);
    f32 x116 = 1.0f / (rightInverseView / b110c);
    cameras3->mProjection.m[0][0] = x116 / 1.6666666f * sTexProjectionScaleS2;
    cameras3->mProjection.m[0][1] = 0.0f;
    cameras3->mProjection.m[0][2] = -sTexProjectionTransS2;
    cameras3->mProjection.m[0][3] = 0.0f;
    cameras3->mProjection.m[1][0] = 0.0f;
    cameras3->mProjection.m[1][1] = x116 * sTexProjectionScaleT2;
    cameras3->mProjection.m[1][2] = -sTexProjectionTransT2;
    cameras3->mProjection.m[1][3] = 0.0f;
    cameras3->mProjection.m[2][0] = 0.0f;
    cameras3->mProjection.m[2][1] = 0.0f;
    cameras3->mProjection.m[2][2] = -1.0f;
    cameras3->mProjection.m[2][3] = 0.0f;
    StereoRenderCamera* cameras5 = mCameras[0];
    sead::Camera* camera16 = cameras5->getCamera(false);
    StereoRenderCamera* cameras6 = mCameras[0];
    sead::Camera* camera17 = cameras6->getCamera(true);
    sLightMgr->calc(&camera17->mMatrix, &camera16->mMatrix);
    sFogMgr->calc();
    sFilterMgr->calc();
}

// Screen 0 is the top one for the left eye, 1 the top one for the right eye and 2 the bottom one.
void WorldRenderer::drawWorld(s32 screen)
{
    u32* b38[5];
    s32 b24;
    s32 b20;
    s32 count;
    UraTexture* r0_2 = NULL;
    UraTexture** p = &mUraTextures[0];
    if (screen != 0) {
        if (screen != 1) {
            if (screen != 2) goto L11;
            mCurrentCommandList = NULL;
            RenderCamera* bottomCameras = mBottomCameras[0];
            mRenderContext.mViewMatrix = &((s32)(bottomCameras->mFlags & 1) != 0 ? &bottomCameras->mDirectCamera : (sead::DirectCamera*)&bottomCameras->mLookAtCamera)->mMatrix;
            mCurrentList = &mBottomDrawables;
            count = mBottomDrawables.mCount;
            if (count == 0) return;
            count = mListSkipFlags;
            if ((count & 2) != 0) return;
            nngxFlush3DCommandNoCacheFlush();
            nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &b24);
            beginCommands((u32**)b38, (u32*)b24);
            selectCamera(screen, 0);
            sead::Matrix44f* deviceProjectionMatrix = mProjection->getDeviceProjectionMatrix();
            writeCamera(&mViewCamera->mMatrix, deviceProjectionMatrix, (u32**)b38);
            drawPass((u32**)b38, (StereoRenderCamera*)mBottomCameras[0], 1);
            s32 v11 = (s32)((u8*)b38[0] + -(s32)b38[1]) & ~3;
            if (v11 != 0) {
                nngxMoveCommandbufferPointer(v11);
                s32 v14 = (s32)b38[4];
                if (v14 != 0) nngxFlush3DCommandPartially(v14);
                nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &b20);
                restartCommands((u32**)b38, (u32*)b20);
            }
            count = (s32)b38;
            return;
        }
        p = &p[1];
    }
    r0_2 = *p;
    mCurrentCommandList = mCommandLists[0];
L11:;
    selectCamera(screen, 0);
    sead::Matrix44f* deviceProjectionMatrix7 = mProjection->getDeviceProjectionMatrix();
    writeCamera(&mViewCamera->mMatrix, deviceProjectionMatrix7, NULL);
    count = mCurrentCommandList->mIsRecorded;
    if (count != 0) {
        if (r0_2) r0_2->copyToFrameBuffer();
        mCurrentCommandList->draw();
    }
}

void WorldRenderer::createModels()
{
    s32 bb8[20];
    s32 modelCreateArg[15];
    mListSkipFlags = 0;
    if (!mWorldModel) {
        field<s32>(bb8, 0x8) = 0;
        field<s32>(bb8, 0xC) = 0;
        field<s32>(bb8, 0x10) = 32;
        field<s32>(bb8, 0x14) = 0;
        field<s32>(bb8, 0x18) = 0;
        field<s32>(bb8, 0x1C) = 0;
        field<s32>(bb8, 0x20) = 0;
        field<s32>(bb8, 0x24) = 0;
        field<s32>(bb8, 0x28) = 0;
        new (bb8) sead::SafeString((const char*)data_006C57E0);
        field<s32>(bb8, 0x30) = (s32)"World";
        field<u8>(bb8, 0x34) = 7;
        field<s32>(bb8, 0x2C) = (s32)data_006F5988;
        field<u8>(bb8, 0x37) = 0;
        field<u8>(bb8, 0x38) = 0;
        new ((void*)((s32)bb8 + 0x3C)) sead::SafeString("Actor/ZSurface.bch");
        field<s32>(bb8, 0x44) = 0;
        field<s32>(bb8, 0x48) = 0;
        field<u8>(bb8, 0x35) = 2;
        field<u8>(bb8, 0x36) = 0xF;
        field<u8>(bb8, 0x4C) = 1;
        ModelResource* p = sModelResourceMgr->load((ModelLoadArg*)bb8);
        s32 v2 = p->mModels.mPtrNum;
        if (v2 != 0) p = *p->mModels.ptrs();
        new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
        if (v2 == 0) p = NULL;
        ((ModelCreateArg*)modelCreateArg)->mModelData = (ModelData*)p;
        ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
        ((ModelCreateArg*)modelCreateArg)->mFlags = 0;
        new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
        ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
        ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
        ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
        ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
        ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
        ((ModelCreateArg*)modelCreateArg)->unk1D = 1;
        ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
        ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
        ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
        ((ModelCreateArg*)modelCreateArg)->mModelKind = 1;
        ActorModel* actorModel = createActorModel(((ModelCreateArg*)modelCreateArg));
        mWorldModel = actorModel;
        actorModel->setVisible(false);
        ActorModel* worldModel = mWorldModel;
        worldModel->mFlags |= 1;
    }
    for (s32 i = 0; i < 3; i++) {
        mCameras[safeIndex(i, 3)]->setDefault();
        mBottomCameras[safeIndex(i, 3)]->setDefault();
    }
    if (!mStencilSphere) {
        ActorProfile* actorProfile = ActorProfile::get(cActorId_AreaChangeScene);
        ModelResource* modelResources = actorProfile->mModelResources[0];
        ModelData* modelData = modelResources->findModel("StencilSphere");
        new (bb8) sead::SafeString((const char*)data_006C57E0);
        field<s32>(bb8, 0x10) = (s32)modelData;
        field<s32>(bb8, 0x14) = 0;
        field<s32>(bb8, 0x18) = 0;
        new ((void*)((s32)bb8 + 8)) sead::SafeString((const char*)data_006C57E0);
        field<u8>(bb8, 0x38) = 1;
        field<s32>(bb8, 0x30) = 0;
        field<s32>(bb8, 0x34) = 0;
        field<s32>(bb8, 0x24) = 0;
        field<u8>(bb8, 0x1D) = 1;
        field<s32>(bb8, 0x20) = 0;
        field<s32>(bb8, 0x2C) = 0;
        field<s32>(bb8, 0x28) = 0;
        field<u8>(bb8, 0x39) = 0xC4;
        field<u8>(bb8, 0x1C) = 1;
        ActorModel* actorModel2 = createActorModel((ModelCreateArg*)bb8);
        mStencilSphere = actorModel2;
        actorModel2->mTiltBackRate = 0.0f;
        ActorModel* stencilSphere = mStencilSphere;
        stencilSphere->mFlags |= 1;
        mStencilSphere->setVisible(false);
        ActorModel* stencilSphere2 = mStencilSphere;
        stencilSphere2->setPriority(0xF1);
        ModelData* modelData2 = modelResources->findModel("StencilPlane");
        new (bb8) sead::SafeString((const char*)data_006C57E0);
        field<s32>(bb8, 0x10) = (s32)modelData2;
        field<s32>(bb8, 0x14) = 0;
        field<s32>(bb8, 0x18) = 0;
        new ((void*)((s32)bb8 + 8)) sead::SafeString((const char*)data_006C57E0);
        field<u8>(bb8, 0x38) = 1;
        field<s32>(bb8, 0x30) = 0;
        field<s32>(bb8, 0x34) = 0;
        field<s32>(bb8, 0x24) = 0;
        field<u8>(bb8, 0x1D) = 1;
        field<s32>(bb8, 0x20) = 0;
        field<s32>(bb8, 0x2C) = 0;
        field<s32>(bb8, 0x28) = 0;
        field<u8>(bb8, 0x39) = 0xC4;
        field<u8>(bb8, 0x1C) = 1;
        ActorModel* actorModel3 = createActorModel((ModelCreateArg*)bb8);
        mStencilPlane = actorModel3;
        actorModel3->mTiltBackRate = 0.0f;
        ActorModel* stencilPlane = mStencilPlane;
        stencilPlane->mFlags |= 1;
        mStencilPlane->setVisible(false);
        ActorModel* stencilPlane2 = mStencilPlane;
        stencilPlane2->setPriority(0xF2);
    }
}

void WorldRenderer::drawAfterEffects(s32 screen)
{
    s32 b18;
    bool isWorldHidden = mIsWorldHidden;
    CommandList* commandLists = mCommandLists[1];
    mCurrentCommandList = commandLists;
    if (commandLists->mIsRecorded) {
        nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &b18);
        selectCamera(screen, 1);
        sead::Matrix44f* deviceProjectionMatrix = mProjection->getDeviceProjectionMatrix();
        writeCamera(&mViewCamera->mMatrix, deviceProjectionMatrix, NULL);
        if (isWorldHidden) clearFrameBuffer(sSceneMgr->mFramework, 2, 0);
        mCurrentCommandList->draw();
    }
}

void WorldRenderer::drawAfterLayouts(s32 screen)
{
    s32 b40[5];
    s32 b2c;
    s32 b28[2];
    if (screen != 2) {
        CommandList* commandLists = mCommandLists[2];
        mCurrentCommandList = commandLists;
        if (commandLists->mIsRecorded) {
            nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, (s32*)b40);
            selectCamera(screen, 2);
            sead::Matrix44f* deviceProjectionMatrix7 = mProjection->getDeviceProjectionMatrix();
            writeCamera(&mViewCamera->mMatrix, deviceProjectionMatrix7, NULL);
            mCurrentCommandList->draw();
        }
        if (screen == 0) {
            nngxGetCmdlistParameteri(cCmdlistParameter_UsedRequestCount, (s32*)b40);
            LightCommandBuffer* lightCommandBuffer = &sLightMgr->mEnvironment.mLightCommands->mBuffers[0];
            lightCommandBuffer[field<s32>(lightCommandBuffer, 0x40)].unk18 = field<s32>(b40, 0x0);
            nngxEnableCmdlistCallback(field<s32>(b40, 0x0));
        }
        return;
    }
    mCurrentCommandList = NULL;
    RenderCamera* bottomCameras = mBottomCameras[2];
    mRenderContext.mViewMatrix = &((s32)(bottomCameras->mFlags & 1) != 0 ? &bottomCameras->mDirectCamera : (sead::DirectCamera*)&bottomCameras->mLookAtCamera)->mMatrix;
    mCurrentList = &mBottomAfterLayoutDrawables;
    if (mBottomAfterLayoutDrawables.mCount == 0 || (mListSkipFlags & 32) != 0) {
        sLightMgr->endFrame();
        return;
    }
    sead::Camera* camera = bottomCameras->getCamera(true);
    sLightMgr->updateFrontLights(&camera->mMatrix);
    nngxFlush3DCommandNoCacheFlush();
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &b2c);
    beginCommands((u32**)b40, (u32*)b2c);
    selectCamera(screen, 2);
    sead::Matrix44f* deviceProjectionMatrix = mProjection->getDeviceProjectionMatrix();
    writeCamera(&mViewCamera->mMatrix, deviceProjectionMatrix, (u32**)b40);
    drawPass((u32**)b40, (StereoRenderCamera*)mBottomCameras[0], 5);
    s32 v13 = field<s32>(b40, 0x0) - field<s32>(b40, 0x4) & ~3;
    if (v13 != 0) {
        nngxMoveCommandbufferPointer(v13);
        s32 v16 = field<s32>(b40, 0x10);
        if (v16 != 0) nngxFlush3DCommandPartially(v16);
        nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, (s32*)b28);
        restartCommands((u32**)b40, (u32*)field<s32>(b28, 0x0));
    }
    sLightMgr->endFrame();
}

StereoRenderCamera* WorldRenderer::getCamera()
{
    return mCameras[0];
}

void FontMgr::load(sead::Heap* heap)
{
    GameLoadArg gameLoadArg;
    if ((data_0070D788 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070D788) != 0) {
        new ((void*)data_0076F090) sead::SafeString("");
        new ((void*)data_0076F098) sead::SafeString("MessageFont.bffnt");
        new ((void*)data_0076F0A0) sead::SafeString("");
        new ((void*)data_0076F0A8) sead::SafeString("HyliaFont.bffnt");
    }
    sead::FixedSafeString<64> string;
    for (s32 v = 0; v < 2; v++) {
        sead::SafeString* safeString = (sead::SafeString*)((v << 4) + (s32)data_0076F090);
        bool v2 = ((sead::SafeString*)((u8*)safeString + 0x8))->isEqual("");
        s32 v3 = v2 ? 1 : 0;
        if (v3 == 0) {
            bool v4 = safeString->isEqual("");
            s32 v5 = v4 ? 1 : 0;
            if (v5 == 0) {
                string.copy(*safeString);
            } else {
                string.format("%s/Font", ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(sSceneMgr->mSettings.mRegionName.mStringTop))->cstr());
            }
            gameLoadArg.mInstanceHeap = NULL;
            gameLoadArg.mLoadDataHeap = NULL;
            gameLoadArg.mInstanceAlignment = 32;
            gameLoadArg.mLoadDataAlignment = 0;
            gameLoadArg.mLoadDataBuffer = NULL;
            gameLoadArg.mLoadDataBufferSize = 0;
            gameLoadArg.mFactory = NULL;
            gameLoadArg.mDevice = NULL;
            gameLoadArg.mDivSize = 0;
            new (&gameLoadArg) sead::SafeString((const char*)data_006C57E0);
            gameLoadArg.mIsUnlisted = false;
            const char* stringTop = string.mStringTop;
            gameLoadArg.mLevel = 7;
            gameLoadArg.unk36 = 0;
            gameLoadArg.mCopiesData = false;
            new (&gameLoadArg.mFolder) sead::SafeString(stringTop);
            gameLoadArg.mArchive = 0;
            s32 v8 = field<s32>(safeString, 0xC);
            gameLoadArg.mIsUnlisted = true;
            gameLoadArg.mLoadDataHeap = heap;
            gameLoadArg.mCopiesData = true;
            gameLoadArg.mLoadDataAlignment = 128;
            gameLoadArg.mPath.mStringTop = (const char*)v8;
            gameLoadArg.unk36 = 0xE;
            GameResource* gameResource = sGameResourceMgr->load(&gameLoadArg);
            u8* rawData = gameResource->mRawData;
            if (rawData) {
                void* p = operator new(0x50, heap, 4);
                if (p) {
                    new (p) nw::font::ResFont();
                    new ((u8*)p + 0x48) sead::SafeString((const char*)data_006C57E0);
                }
                mFonts[safeIndex(v, 2)] = (nw::font::ResFont*)p;
                ((nw::font::ResFont*)p)->setResource(rawData);
                field<s32>(p, 0x4C) = field<s32>(safeString, 0xC);
            }
        }
    }
}

FontMgr* FontMgr::createInstance(sead::Heap* heap)
{
    if (!sFontMgr) {
        void* p = operator new[](0x18, heap, 4);
        void* p2 = p;
        if (!p2) {
            sFontMgrDisposer = (sead::IDisposer*)p2;
            p2 = NULL;
        } else {
            new (p) FontMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sFontMgrDisposer = (sead::IDisposer*)p;
        }
        sFontMgr = (FontMgr*)p2;
    }
    return sFontMgr;
}

void FaderMgr::createFaders(TaskRender* parent, sead::TaskMgr* taskMgr)
{
    sead::TaskCreateArg taskCreateArg;
    s32 sRootHeapNum2 = sRootHeapNum;
    if (sRootHeapNum2 > 0) {
        s32 i = 0;
        do {
            sRootHeapNum2--;
            sead::HeapPolicy* heapPolicy = &taskCreateArg.mHeapPolicies[i];
            i++;
            heapPolicy->mIsAdjusted = true;
        } while (sRootHeapNum2 != 0);
    }
    taskCreateArg.mParent = parent;
    s32 j = 0;
    do {
        sead::FaderTaskBase** p2 = &mFaders[j];
        taskCreateArg.mClassId = sFaderClassIds[j];
        j++;
        *p2 = (sead::FaderTaskBase*)taskMgr->createTaskSync(&taskCreateArg);
    } while ((u32)j < 0xF);
}

FaderMgr* FaderMgr::createInstance(sead::Heap* heap)
{
    if (!sFaderMgr) {
        void* p = operator new[](0x60, heap, 4);
        void* p2 = p;
        if (!p2) {
            p2 = NULL;
            sFaderMgrDisposer = NULL;
        } else {
            new (p) FaderMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sFaderMgrDisposer = (sead::IDisposer*)p;
            field<s32>(p2, 0x50) = (s32)((u8*)p2 + 0x4C);
            field<s32>(p2, 0x54) = 0;
            field<s32>(p2, 0x4C) = (s32)((u8*)p2 + 0x4C);
            field<s32>(p2, 0x58) = -1;
            field<u8>(p2, 0x5C) = 0;
            field<s32>(p2, 0x10) = 0;
            s32 v3 = 1;
            s32 v4 = (s32)((u8*)p2 + 0x10);
            s32 v5 = v3;
            do {
                field<s32>(v4, v3 * 4) = 0;
                v5 += 2;
                field<s32>(v4, v3 * 4 + 0x4) = 0;
                v3 += 2;
            } while (v5 < 0xF);
            field<s32>(p2, 0x58) = 0x30;
        }
        sFaderMgr = (FaderMgr*)p2;
    }
    return sFaderMgr;
}

void FaderMgr::draw(FaderDrawInfo* info)
{
    s32 v = 0;
    LayoutMgr* sLayoutMgr2 = sLayoutMgr;
    if (sLayoutMgr2) {
        if (info->mScreen == 2) {
            sLayoutMgr2->drawBottomOverlay();
        } else {
            sLayoutMgr2->drawTopOverlay();
        }
    }
    for (s32 i = 0; (u32)i < 0xF; i++) {
        if (mFaders[i]->mFadeState != 0) {
            if (v == 0) {
                RenderViewport* viewport = info->mViewport;
                sead::PrimitiveRenderer* sPrimitiveRenderer2 = sPrimitiveRenderer;
                sPrimitiveRenderer2->setViewport(viewport);
                sead::OrthoProjection orthoProjection(viewport, 0.0f, 1.0f);
                sPrimitiveRenderer2->setProjection(orthoProjection);
                sead::OrthoCamera orthoCamera(&orthoProjection);
                sPrimitiveRenderer2->setCamera(orthoCamera);
                sPrimitiveRenderer2->setModelMatrix(&sIdentityMatrix);
                sead::Graphics* sGraphics2 = sGraphics;
                sGraphics2->setDepthTestEnableImpl(false);
                sGraphics2->setDepthWriteEnableImpl(true);
                sead::Graphics* sGraphics3 = sGraphics;
                sGraphics3->setBlendEnableImpl(true);
                v = 1;
            }
            sead::FaderTaskBase* faders = mFaders[i];
            vcall<void>(faders, 0x6C, (s32)info);
        }
    }
    if (v == 0) return;
    sead::Graphics* sGraphics4 = sGraphics;
    sGraphics4->setDepthTestEnableImpl(true);
    sGraphics4->setDepthWriteEnableImpl(true);
}

void FaderMgr::updateOverlayWindows()
{
    LayoutMgr* sLayoutMgr2 = sLayoutMgr;
    if (!sLayoutMgr2) return;
    sLayoutMgr2->updateOverlayWindows();
}

void TaskRender::drawSceneFade()
{
    s32 b1044[2];
    sead::QuadArg quad;
    f32 x;
    DemoMgr* sDemoMgr2 = sDemoMgr;
    if (sDemoMgr2 && sDemoMgr2->mIsScreenFading) {
        setup2DDraw(mViewport);
        sead::PrimitiveRenderer* sPrimitiveRenderer2 = sPrimitiveRenderer;
        sGraphics->lockDrawContext();
        mViewport->apply();
        sPrimitiveRenderer2->begin();
        f32 x17 = sead::Vector3f::zero.x;
        f32 y = sead::Vector3f::zero.y;
        quad.mCenter.z = sead::Vector3f::zero.z;
        quad.mCenter.x = x17;
        quad.mCenter.y = y;
        copy<2>(b1044, (void*)&sead::Vector3f::ones);
        f32 x18 = flt((s32)data_0079DFD0);
        f32 x19 = data_0079DFD4;
        f32 x20 = data_0079DFD8;
        quad.mColor0.r = sWhite.r;
        quad.mColor0.g = x18;
        quad.mColor0.b = x19;
        quad.mColor0.a = x20;
        f32 x21 = flt((s32)data_0079DFD0);
        f32 x22 = data_0079DFD4;
        f32 x23 = data_0079DFD8;
        quad.mColor1.r = sWhite.r;
        quad.mColor1.g = x21;
        quad.mColor1.b = x22;
        quad.mColor1.a = x23;
        quad.mIsHorizontal = false;
        RenderViewport* viewport = mViewport;
        f32 x24 = viewport->mMax.y - viewport->mMin.y;
        quad.mSize.x = viewport->mMax.x - viewport->mMin.x;
        quad.mSize.y = x24;
        quad.setColorVertical(&sDemoMgr2->mScreenColor, &sDemoMgr2->mScreenColor);
        sPrimitiveRenderer2->drawQuad(&quad);
        sPrimitiveRenderer2->end();
        sGraphics->unlockDrawContext();
    }
}

void TaskRender::drawColorFades(bool isTop)
{
    s32 b3054[2];
    sead::QuadArg quad2;
    s32 b1054[2];
    sead::QuadArg quad;
    f32 x;
    FaderMgr* sFaderMgr2 = sFaderMgr;
    if (sFaderMgr2->mColorFades.mCount <= 0) return;
    setup2DDraw(mViewport);
    sead::Graphics* sGraphics2 = sGraphics;
    sGraphics2->setDepthTestEnableImpl(false);
    sGraphics2->setDepthWriteEnableImpl(true);
    sead::Graphics* sGraphics3 = sGraphics;
    sGraphics3->setBlendEnableImpl(true);
    sead::PrimitiveRenderer* primitiveRenderer = sPrimitiveRenderer;
    sGraphics->lockDrawContext();
    primitiveRenderer->begin();
    s32 colorFadesOffset = sFaderMgr2->mColorFadesOffset;
    s32 fade = (s32)((u8*)sFaderMgr2->mColorFades.mStartEnd.mNext + -colorFadesOffset);
    s32 end = (s32)((u8*)sFaderMgr2 + -colorFadesOffset + 0x4C);
    if (!isTop) {
        while (fade != end) {
            if ((field<u8>(fade, 0x17) & 2) != 0) {
                quad.mCenter = *&sead::Vector3f::zero;
                copy<2>(b1054, (void*)&sead::Vector3f::ones);
                quad.mColor0 = *&sWhite;
                quad.mColor1 = *&sWhite;
                quad.mIsHorizontal = false;
                RenderViewport* viewport = mViewport;
                f32 x25 = viewport->mMax.y - viewport->mMin.y;
                quad.mSize.x = viewport->mMax.x - viewport->mMin.x;
                quad.mSize.y = x25;
                quad.setColorVertical((sead::Color4f*)(fade + 32), (sead::Color4f*)(fade + 32));
                primitiveRenderer->drawQuad(&quad);
            }
            fade = field<s32>(fade, colorFadesOffset + 0x4) - colorFadesOffset;
        }
    } else {
        while (fade != end) {
            if ((field<u8>(fade, 0x17) & 1) != 0) {
                quad2.mCenter = *&sead::Vector3f::zero;
                copy<2>(b3054, (void*)&sead::Vector3f::ones);
                quad2.mColor0 = *&sWhite;
                quad2.mColor1 = *&sWhite;
                quad2.mIsHorizontal = false;
                RenderViewport* viewport2 = mViewport;
                f32 x34 = viewport2->mMax.y - viewport2->mMin.y;
                quad2.mSize.x = viewport2->mMax.x - viewport2->mMin.x;
                quad2.mSize.y = x34;
                quad2.setColorVertical((sead::Color4f*)(fade + 32), (sead::Color4f*)(fade + 32));
                primitiveRenderer->drawQuad(&quad2);
            }
            fade = field<s32>(fade, colorFadesOffset + 0x4) - colorFadesOffset;
        }
    }
    primitiveRenderer->end();
    sGraphics->unlockDrawContext();
}

void TaskRender::calc()
{
    mIsCovered = mFaderMgr->isCovering();
    sEffectMgr->beginFrame();
    if ((mCalcSkipFlags & 1) == 0) sWorldRenderer->calc(mIsCovered);
    if (mIsCovered) {
        if ((mCalcSkipFlags & 32) != 0) goto L33;
    } else {
        if ((mCalcSkipFlags & 4) == 0) sEffectMgr->calc();
        if ((mCalcSkipFlags & 4) == 0) sEffectSystem->calc();
        if ((mCalcSkipFlags & 1) == 0) sShadowMgr->calc();
        if ((mCalcSkipFlags & 1) == 0) sOffscreenMgr->calc();
        if ((mCalcSkipFlags & 2) != 0) {
            if ((mCalcSkipFlags & 32) != 0) goto L33;
        } else {
            sPauseMenuMgr->calc();
            if ((mCalcSkipFlags & 32) != 0) goto L33;
        }
    }
    FaderMgr::updateOverlayWindows();
L33:;
    FaderMgr* sFaderMgr2 = sFaderMgr;
    s32 colorFadesOffset = sFaderMgr2->mColorFadesOffset;
    s32 v18 = (s32)((u8*)sFaderMgr2->mColorFades.mStartEnd.mNext + -colorFadesOffset);
    s32 v19 = (s32)((u8*)sFaderMgr2 + -colorFadesOffset + 0x4C);
    s32 v20 = field<s32>(v18, colorFadesOffset + 0x4);
    while (v18 != v19) {
        if (vcall<s32>(v18, 0x8) != 0) {
            ((sead::ListNode*)(sFaderMgr2->mColorFadesOffset + v18))->erase();
            sFaderMgr2->mColorFades.mCount--;
        }
        v18 = v20 - colorFadesOffset;
        v20 = field<s32>(v20, 0x4);
    }
}

void TaskRender::enter()
{
    mFaderMgr = sFaderMgr;
    sWorldRenderer->createModels();
}

// Pictures of the screen that others asked for are taken twice: before the layouts and after them.
void TaskRender::drawBottom()
{
    FaderDrawInfo faderDrawInfo;
    s32 earlyStride;
    s32 earlyGap;
    s32 earlySize;
    s32 earlyLeft;
    CaptureRequest** earlyList;
    s32 earlyIndex;
    s32 j;
    CaptureRequest* late;
    CaptureRequest** lateList;
    CaptureRequest* early;
    s32 lateStride;
    s32 lateGap;
    s32 lateSize;
    s32 lateLeft;
    s32 lateIndex;
    u32* p = &mCaptureBuffer[2].mConvertedAddress;
    mViewport = mBottomViewport;
    if (!mIsCovered) {
        WorldRenderer* worldRenderer = sWorldRenderer;
        if ((s32)(mDrawSkipFlags[2].mBits & 1) == 0) worldRenderer->drawWorld(2);
        s32 earlyNum = mCaptureNum;
        if (earlyNum != 0) {
            s32 i = 0;
            if (earlyNum > 0) {
                do {
                    if ((u32)mCaptureNum <= (u32)i) {
                        early = mCaptures;
                    } else {
                        s32 captureNumMax = mCaptureNumMax;
                        CaptureRequest* earlyRing = mCaptures;
                        s32 earlySlot = mCaptureHead + i;
                        if (captureNumMax <= earlySlot) earlySlot -= captureNumMax;
                        early = &earlyRing[earlySlot];
                    }
                    if (early->mTiming != 0 || early->mScreen != 2) {
                        i++;
                    } else {
                        *early->mIsDone = 1;
                        sead::RenderBuffer* renderBuffer = &sCurrentFrameBuffer->unk1C;
                        if (early->mIsConverted) {
                            s32 width = renderBuffer->mWidth;
                            u16 width2 = early->mWidth;
                            if (width2 <= width) {
                                u16 v17 = early->mHeight;
                                field<s32>(&faderDrawInfo, 0x0) = early->mAddress;
                                nngxAddB2LTransferCommand((void*)renderBuffer->mColorAddress, width, renderBuffer->mHeight, 0x8D62, (void*)field<s32>(&faderDrawInfo, 0x0), width2, v17, 0x8D62, 0x500, false, 8);
                                s32 captureNum2 = mCaptureNum;
                                s32 v20 = i;
                                earlyList = &mCaptures;
                                if (captureNum2 <= 0 || v20 < 0 || v20 >= captureNum2) goto LAC;
                                if (captureNum2 - 1 <= v20) goto LA9;
                                for (;;) {
                                    s32 v21 = v20 + 1;
                                    CaptureRequest* p25 = earlyList[1];
                                    CaptureRequest* p26 = earlyList[2];
                                    s32 v22 = (s32)((u8*)p26 + v20);
                                    if ((s32)p25 <= v22) v22 -= (s32)p25;
                                    s32 v23 = (s32)((u8*)p26 + v21);
                                    if ((s32)p25 <= v23) v23 -= (s32)p25;
                                    CaptureRequest* p27 = *earlyList;
                                    CaptureRequest* captureRequest3 = &p27[v23];
                                    CaptureRequest* captureRequest4 = &p27[v22];
                                    f32 convertedAddress2 = flt(captureRequest3->mConvertedAddress);
                                    f32 x7 = field<f32>(captureRequest3, 0x8);
                                    f32 x8 = field<f32>(captureRequest3, 0xC);
                                    f32 isDone2 = flt((s32)captureRequest3->mIsDone);
                                    v20++;
                                    (f32&)captureRequest4->mAddress = flt(captureRequest3->mAddress);
                                    (f32&)captureRequest4->mConvertedAddress = convertedAddress2;
                                    field<f32>(captureRequest4, 0x8) = x7;
                                    field<f32>(captureRequest4, 0xC) = x8;
                                    (f32&)captureRequest4->mIsDone = isDone2;
                                    if ((s32)((u8*)earlyList[3] + -0x1) <= v20) goto LA9;
                                }
                            }
                        }
                        earlyStride = renderBuffer->mColorWidth;
                        earlyGap = early->mWidth - earlyStride;
                        earlySize = earlyStride * renderBuffer->mColorHeight << 1;
                        if (earlyGap << 4 == 0) {
                            field<s32>(&faderDrawInfo, 0x0) = earlySize;
                            nngxAddBlockImageCopyCommand((void*)renderBuffer->mColorAddress, earlySize, 0, (void*)early->mAddress, field<s32>(&faderDrawInfo, 0x0), 0, earlySize);
                        } else {
                            field<s32>(&faderDrawInfo, 0x0) = earlyStride << 4;
                            nngxAddBlockImageCopyCommand((void*)renderBuffer->mColorAddress, earlySize, 0, (void*)early->mAddress, field<s32>(&faderDrawInfo, 0x0), earlyGap << 4, earlySize);
                        }
                        if (early->mIsConverted) {
                            u16 height = early->mHeight;
                            u16 width3 = early->mWidth;
                            field<s32>(&faderDrawInfo, 0x0) = early->mConvertedAddress;
                            nngxAddB2LTransferCommand((void*)early->mAddress, width3, height, 0x8D62, (void*)field<s32>(&faderDrawInfo, 0x0), width3, height, 0x8D62, 0x500, false, 8);
                        }
                        earlyLeft = mCaptureNum;
                        earlyList = &mCaptures;
                        earlyIndex = i;
                        if (earlyLeft <= 0 || earlyIndex < 0 || earlyIndex >= earlyLeft) goto LAC;
                        if (earlyLeft - 1 > earlyIndex) {
                            do {
                                s32 v14 = earlyIndex + 1;
                                CaptureRequest* p22 = earlyList[1];
                                CaptureRequest* p23 = earlyList[2];
                                s32 v15 = (s32)((u8*)p23 + earlyIndex);
                                if ((s32)p22 <= v15) v15 -= (s32)p22;
                                s32 v16 = (s32)((u8*)p23 + v14);
                                if ((s32)p22 <= v16) v16 -= (s32)p22;
                                CaptureRequest* p24 = *earlyList;
                                CaptureRequest* captureRequest = &p24[v16];
                                CaptureRequest* captureRequest2 = &p24[v15];
                                f32 convertedAddress = flt(captureRequest->mConvertedAddress);
                                f32 x5 = field<f32>(captureRequest, 0x8);
                                f32 x6 = field<f32>(captureRequest, 0xC);
                                f32 isDone = flt((s32)captureRequest->mIsDone);
                                earlyIndex++;
                                (f32&)captureRequest2->mAddress = flt(captureRequest->mAddress);
                                (f32&)captureRequest2->mConvertedAddress = convertedAddress;
                                field<f32>(captureRequest2, 0x8) = x5;
                                field<f32>(captureRequest2, 0xC) = x6;
                                (f32&)captureRequest2->mIsDone = isDone;
                            } while ((s32)((u8*)earlyList[3] + -0x1) > earlyIndex);
                        }
                    LA9:;
                        earlyList[3] = (CaptureRequest*)((u8*)earlyList[3] + -0x1);
                    }
                LAC:;
                } while (i < mCaptureNum);
            }
        }
        if (field<u8>(p, 0x11) != 0) {
            if ((s32)(mDrawSkipFlags[0].mBits & 2) != 0) goto LC8;
        } else if ((s32)(mDrawSkipFlags[2].mBits & 2) != 0) {
            if ((s32)(mDrawSkipFlags[0].mBits & 2) != 0) goto LC8;
        } else {
            sLayoutMgr->drawBottom();
            if ((s32)(mDrawSkipFlags[0].mBits & 2) != 0) goto LC8;
        }
    LC8:;
        if ((s32)(mDrawSkipFlags[2].mBits & 2) == 0) worldRenderer->drawAfterLayouts(2);
        if ((s32)(mDrawSkipFlags[0].mBits & 4) == 0) sEffectSystem->draw(3, true);
        s32 lateNum = mCaptureNum;
        if (lateNum > 0) {
            p = (u32*)&sCurrentFrameBuffer;
        } else if (lateNum == 0) {
            goto L171;
        }
        j = 0;
        if (lateNum > 0) {
            do {
                if ((u32)mCaptureNum <= (u32)j) {
                    late = mCaptures;
                } else {
                    s32 captureNumMax2 = mCaptureNumMax;
                    CaptureRequest* lateRing = mCaptures;
                    s32 lateSlot = mCaptureHead + j;
                    if (captureNumMax2 <= lateSlot) lateSlot -= captureNumMax2;
                    late = &lateRing[lateSlot];
                }
                if (late->mTiming != 1 || late->mScreen != 2) {
                    j++;
                } else {
                    *late->mIsDone = 1;
                    s32 lateBuffer = (s32)*p + 0x1C;
                    if (late->mIsConverted) {
                        s32 lateBufferWidth = field<s32>(lateBuffer, 0x40);
                        u16 width4 = late->mWidth;
                        if (width4 <= lateBufferWidth) {
                            u16 v47 = late->mHeight;
                            field<s32>(&faderDrawInfo, 0x0) = late->mAddress;
                            nngxAddB2LTransferCommand((void*)field<s32>(lateBuffer, 0x0), lateBufferWidth, field<s32>(lateBuffer, 0x44), 0x8D62, (void*)field<s32>(&faderDrawInfo, 0x0), width4, v47, 0x8D62, 0x500, false, 8);
                            s32 captureNum4 = mCaptureNum;
                            s32 v50 = j;
                            lateList = &mCaptures;
                            if (captureNum4 <= 0 || v50 < 0 || v50 >= captureNum4) goto L16E;
                            if (captureNum4 - 1 <= v50) goto L16B;
                            for (;;) {
                                s32 v51 = v50 + 1;
                                CaptureRequest* p35 = lateList[1];
                                CaptureRequest* p36 = lateList[2];
                                s32 v52 = (s32)((u8*)p36 + v50);
                                if ((s32)p35 <= v52) v52 -= (s32)p35;
                                s32 v53 = (s32)((u8*)p36 + v51);
                                if ((s32)p35 <= v53) v53 -= (s32)p35;
                                CaptureRequest* p37 = *lateList;
                                CaptureRequest* captureRequest7 = &p37[v53];
                                CaptureRequest* captureRequest8 = &p37[v52];
                                f32 convertedAddress4 = flt(captureRequest7->mConvertedAddress);
                                f32 x23 = field<f32>(captureRequest7, 0x8);
                                f32 x24 = field<f32>(captureRequest7, 0xC);
                                f32 isDone4 = flt((s32)captureRequest7->mIsDone);
                                v50++;
                                (f32&)captureRequest8->mAddress = flt(captureRequest7->mAddress);
                                (f32&)captureRequest8->mConvertedAddress = convertedAddress4;
                                field<f32>(captureRequest8, 0x8) = x23;
                                field<f32>(captureRequest8, 0xC) = x24;
                                (f32&)captureRequest8->mIsDone = isDone4;
                                if ((s32)((u8*)lateList[3] + -0x1) <= v50) goto L16B;
                            }
                        }
                    }
                    lateStride = field<s32>(lateBuffer, 0x8);
                    lateGap = late->mWidth - lateStride;
                    lateSize = lateStride * field<s32>(lateBuffer, 0xC) << 1;
                    if (lateGap << 4 == 0) {
                        field<s32>(&faderDrawInfo, 0x0) = lateSize;
                        nngxAddBlockImageCopyCommand((void*)field<s32>(lateBuffer, 0x0), lateSize, 0, (void*)late->mAddress, field<s32>(&faderDrawInfo, 0x0), 0, lateSize);
                    } else {
                        field<s32>(&faderDrawInfo, 0x0) = lateStride << 4;
                        nngxAddBlockImageCopyCommand((void*)field<s32>(lateBuffer, 0x0), lateSize, 0, (void*)late->mAddress, field<s32>(&faderDrawInfo, 0x0), lateGap << 4, lateSize);
                    }
                    if (late->mIsConverted) {
                        u16 height2 = late->mHeight;
                        u16 width5 = late->mWidth;
                        field<s32>(&faderDrawInfo, 0x0) = late->mConvertedAddress;
                        nngxAddB2LTransferCommand((void*)late->mAddress, width5, height2, 0x8D62, (void*)field<s32>(&faderDrawInfo, 0x0), width5, height2, 0x8D62, 0x500, false, 8);
                    }
                    lateLeft = mCaptureNum;
                    lateList = &mCaptures;
                    if (lateLeft <= 0) goto L16E;
                    lateIndex = j;
                    if (j < 0 || j >= lateLeft) goto L16E;
                    if (lateLeft - 1 > lateIndex) {
                        do {
                            s32 v44 = lateIndex + 1;
                            CaptureRequest* p32 = lateList[1];
                            CaptureRequest* p33 = lateList[2];
                            s32 v45 = (s32)((u8*)p33 + lateIndex);
                            if ((s32)p32 <= v45) v45 -= (s32)p32;
                            s32 v46 = (s32)((u8*)p33 + v44);
                            if ((s32)p32 <= v46) v46 -= (s32)p32;
                            CaptureRequest* p34 = *lateList;
                            CaptureRequest* captureRequest5 = &p34[v46];
                            CaptureRequest* captureRequest6 = &p34[v45];
                            f32 convertedAddress3 = flt(captureRequest5->mConvertedAddress);
                            f32 x21 = field<f32>(captureRequest5, 0x8);
                            f32 x22 = field<f32>(captureRequest5, 0xC);
                            f32 isDone3 = flt((s32)captureRequest5->mIsDone);
                            lateIndex++;
                            (f32&)captureRequest6->mAddress = flt(captureRequest5->mAddress);
                            (f32&)captureRequest6->mConvertedAddress = convertedAddress3;
                            field<f32>(captureRequest6, 0x8) = x21;
                            field<f32>(captureRequest6, 0xC) = x22;
                            (f32&)captureRequest6->mIsDone = isDone3;
                        } while ((s32)((u8*)lateList[3] + -0x1) > lateIndex);
                    }
                L16B:;
                    lateList[3] = (CaptureRequest*)((u8*)lateList[3] + -0x1);
                }
            L16E:;
            } while (j < mCaptureNum);
        }
    L171:;
        mCaptureNum = 0;
        mCaptureHead = 0;
    }
    if ((s32)(mDrawSkipFlags[2].mBits & 32) == 0) {
        RenderViewport* viewport = mViewport;
        faderDrawInfo.mScreen = 2;
        faderDrawInfo.mViewport = viewport;
        mFaderMgr->draw(&faderDrawInfo);
    }
    drawColorFades(false);
    sLayoutMgr->drawHomeButtonIcon();
    mViewport = NULL;
}

void TaskRender::prepare()
{
    s32 v;
    sead::Heap* heaps = mHeapArray.mHeaps[0];
    unk224 = 0;
    if (!heaps) {
        v = 1;
    } else {
        v = (s32)sHeapMgr->setCurrentHeap(heaps);
    }
    ModelResourceMgr::createInstance(NULL);
    void* p = operator new(0x4C);
    void* p2 = p;
    if (p2) {
        sead::Framework* framework = getFramework();
        new (p2) RenderViewport(framework->getMethodFrameBuffer(6), true);
        p = p2;
    }
    mTopViewport = (RenderViewport*)p;
    void* p3 = operator new(0x4C);
    void* p4 = p3;
    if (p4) {
        sead::Framework* framework2 = getFramework();
        new (p4) RenderViewport(framework2->getMethodFrameBuffer(9), true);
        p3 = p4;
    }
    mBottomViewport = (RenderViewport*)p3;
    sModelResourceMgr->loadShaders();
    CullingMgr::createInstance(NULL);
    sCullingMgr->initialize((u32)sRootHeapNum > 1 ? mHeapArray.mHeaps[1] : mHeapArray.mHeaps[0]);
    WorldRenderer::createInstance(NULL);
    EffectSystem::createInstance(NULL);
    sEffectSystem->initialize(mHeapArray.mHeaps[0]);
    SceneEnvMgr::createInstance(NULL);
    LightMgr::createInstance(NULL);
    FogMgr::createInstance(NULL);
    sFogMgr->mEnvironment = &sLightMgr->mEnvironment;
    DefaultShaderMgr::createInstance(NULL);
    sGameResourceMgr->loadArchive(2, sead::SafeString("ActorCommon.szs"));
    loadModelsOfProfiles(0);
    ShadowMgr::createInstance(NULL);
    OffscreenMgr::createInstance(NULL);
    MessageMgr::createInstance(NULL);
    FontMgr::createInstance(NULL);
    sFontMgr->load(mHeapArray.mHeaps[0]);
    PauseMenuMgr::createInstance(NULL);
    createWindowFocusMgr(NULL);
    LayoutArchiveMgr::createInstance(NULL);
    sLayoutArchiveMgr->initialize();
    LayoutMgr::createInstance(NULL);
    sLayoutMgr->initialize();
    EffectMgr::createInstance(NULL);
    sEffectMgr->initialize(mHeapArray.mHeaps[0]);
    mCaptureHeap = sead::ExpHeap::tryCreate(getCaptureHeapSize(), sead::SafeString("CaptureFader"), heaps, 1, false);
    FaderMgr::createInstance(NULL);
    sFaderMgr->createFaders(this, mTaskMgr);
    mCalcSkipFlags = 0;
    mDrawSkipFlags[0].mBits = 0;
    mDrawSkipFlags[1].mBits = 0;
    mDrawSkipFlags[2].mBits = 0;
    sead::Heap* heap = (sead::Heap*)v;
    if (v != 1) sHeapMgr->setCurrentHeap(heap);
}

void TaskRender::drawTopLeft()
{
    FaderDrawInfo faderDrawInfo;
    s32 earlyStride;
    s32 earlyGap;
    s32 earlySize;
    s32 earlyLeft;
    CaptureRequest** earlyList;
    s32 earlyIndex;
    CaptureRequest* late;
    CaptureRequest** lateList;
    s32 lateStride;
    s32 lateGap;
    s32 lateSize;
    s32 lateLeft;
    s32 lateIndex;
    CaptureRequest* early;
    mViewport = mTopViewport;
    if (!mIsCovered) {
        if ((s32)(mDrawSkipFlags[0].mBits & 1) == 0) sOffscreenMgr->draw(0);
        WorldRenderer* worldRenderer = sWorldRenderer;
        if ((mCalcSkipFlags & 1) == 0) worldRenderer->recordWorld();
        if ((s32)(mDrawSkipFlags[0].mBits & 1) == 0) worldRenderer->drawWorld(0);
        EffectSystem** p = &sEffectSystem;
        if ((s32)(mDrawSkipFlags[0].mBits & 4) == 0) (*p)->draw(0, true);
        if ((mCalcSkipFlags & 1) == 0) worldRenderer->recordAfterEffects();
        if ((s32)(mDrawSkipFlags[0].mBits & 1) == 0) worldRenderer->drawAfterEffects(0);
        if ((s32)(mDrawSkipFlags[0].mBits & 4) == 0) (*p)->draw(1, true);
        s32 earlyNum = mCaptureNum;
        if (earlyNum != 0) {
            s32 i = 0;
            if (earlyNum > 0) {
                do {
                    if ((u32)mCaptureNum <= (u32)i) {
                        early = mCaptures;
                    } else {
                        s32 captureNumMax = mCaptureNumMax;
                        CaptureRequest* earlyRing = mCaptures;
                        s32 earlySlot = mCaptureHead + i;
                        if (captureNumMax <= earlySlot) earlySlot -= captureNumMax;
                        early = &earlyRing[earlySlot];
                    }
                    if (early->mTiming != 0 || early->mScreen != 0) {
                        i++;
                    } else {
                        *early->mIsDone = 1;
                        sead::RenderBuffer* renderBuffer = &sCurrentFrameBuffer->unk1C;
                        if (early->mIsConverted) {
                            s32 width = renderBuffer->mWidth;
                            u16 width2 = early->mWidth;
                            if (width >= width2) {
                                u16 v29 = early->mHeight;
                                field<s32>(&faderDrawInfo, 0x0) = early->mAddress;
                                nngxAddB2LTransferCommand((void*)renderBuffer->mColorAddress, width, renderBuffer->mHeight, 0x8D62, (void*)field<s32>(&faderDrawInfo, 0x0), width2, v29, 0x8D62, 0x500, false, 8);
                                s32 captureNum2 = mCaptureNum;
                                s32 v32 = i;
                                earlyList = &mCaptures;
                                if (captureNum2 <= 0 || v32 < 0 || v32 >= captureNum2) goto LCF;
                                if (captureNum2 - 1 <= v32) goto LCC;
                                for (;;) {
                                    s32 v33 = v32 + 1;
                                    CaptureRequest* p25 = earlyList[1];
                                    CaptureRequest* p26 = earlyList[2];
                                    s32 v34 = (s32)((u8*)p26 + v32);
                                    if ((s32)p25 <= v34) v34 -= (s32)p25;
                                    s32 v35 = (s32)((u8*)p26 + v33);
                                    if ((s32)p25 <= v35) v35 -= (s32)p25;
                                    CaptureRequest* p27 = *earlyList;
                                    CaptureRequest* captureRequest3 = &p27[v35];
                                    CaptureRequest* captureRequest4 = &p27[v34];
                                    f32 convertedAddress2 = flt(captureRequest3->mConvertedAddress);
                                    f32 x31 = field<f32>(captureRequest3, 0x8);
                                    f32 x32 = field<f32>(captureRequest3, 0xC);
                                    f32 isDone2 = flt((s32)captureRequest3->mIsDone);
                                    v32++;
                                    (f32&)captureRequest4->mAddress = flt(captureRequest3->mAddress);
                                    (f32&)captureRequest4->mConvertedAddress = convertedAddress2;
                                    field<f32>(captureRequest4, 0x8) = x31;
                                    field<f32>(captureRequest4, 0xC) = x32;
                                    (f32&)captureRequest4->mIsDone = isDone2;
                                    if ((s32)((u8*)earlyList[3] + -0x1) <= v32) goto LCC;
                                }
                            }
                        }
                        earlyStride = renderBuffer->mColorWidth;
                        earlyGap = early->mWidth - earlyStride;
                        earlySize = earlyStride * renderBuffer->mColorHeight << 1;
                        if (earlyGap << 4 == 0) {
                            field<s32>(&faderDrawInfo, 0x0) = earlySize;
                            nngxAddBlockImageCopyCommand((void*)renderBuffer->mColorAddress, earlySize, 0, (void*)early->mAddress, field<s32>(&faderDrawInfo, 0x0), 0, earlySize);
                        } else {
                            field<s32>(&faderDrawInfo, 0x0) = earlyStride << 4;
                            nngxAddBlockImageCopyCommand((void*)renderBuffer->mColorAddress, earlySize, 0, (void*)early->mAddress, field<s32>(&faderDrawInfo, 0x0), earlyGap << 4, earlySize);
                        }
                        if (early->mIsConverted) {
                            u16 height = early->mHeight;
                            u16 width3 = early->mWidth;
                            field<s32>(&faderDrawInfo, 0x0) = early->mConvertedAddress;
                            nngxAddB2LTransferCommand((void*)early->mAddress, width3, height, 0x8D62, (void*)field<s32>(&faderDrawInfo, 0x0), width3, height, 0x8D62, 0x500, false, 8);
                        }
                        earlyLeft = mCaptureNum;
                        earlyList = &mCaptures;
                        if (earlyLeft <= 0) goto LCF;
                        earlyIndex = i;
                        if (i < 0 || i >= earlyLeft) goto LCF;
                        if (earlyLeft - 1 > earlyIndex) {
                            do {
                                s32 v26 = earlyIndex + 1;
                                CaptureRequest* p22 = earlyList[1];
                                CaptureRequest* p23 = earlyList[2];
                                s32 v27 = (s32)((u8*)p23 + earlyIndex);
                                if ((s32)p22 <= v27) v27 -= (s32)p22;
                                s32 v28 = (s32)((u8*)p23 + v26);
                                if ((s32)p22 <= v28) v28 -= (s32)p22;
                                CaptureRequest* p24 = *earlyList;
                                CaptureRequest* captureRequest = &p24[v28];
                                CaptureRequest* captureRequest2 = &p24[v27];
                                f32 convertedAddress = flt(captureRequest->mConvertedAddress);
                                f32 x29 = field<f32>(captureRequest, 0x8);
                                f32 x30 = field<f32>(captureRequest, 0xC);
                                f32 isDone = flt((s32)captureRequest->mIsDone);
                                earlyIndex++;
                                (f32&)captureRequest2->mAddress = flt(captureRequest->mAddress);
                                (f32&)captureRequest2->mConvertedAddress = convertedAddress;
                                field<f32>(captureRequest2, 0x8) = x29;
                                field<f32>(captureRequest2, 0xC) = x30;
                                (f32&)captureRequest2->mIsDone = isDone;
                            } while ((s32)((u8*)earlyList[3] + -0x1) > earlyIndex);
                        }
                    LCC:;
                        earlyList[3] = (CaptureRequest*)((u8*)earlyList[3] + -0x1);
                    }
                LCF:;
                } while (i < mCaptureNum);
            }
        }
        if ((mCalcSkipFlags & 2) == 0) sLayoutMgr->recordTop();
        if ((s32)(mDrawSkipFlags[0].mBits & 2) == 0) sLayoutMgr->drawTop(false);
        if ((s32)(mDrawSkipFlags[0].mBits & 2) == 0) sPauseMenuMgr->draw();
        if ((mCalcSkipFlags & 2) == 0) worldRenderer->recordAfterLayouts();
        if ((s32)(mDrawSkipFlags[0].mBits & 2) == 0) worldRenderer->drawAfterLayouts(0);
        if ((s32)(mDrawSkipFlags[0].mBits & 4) == 0) (*p)->draw(2, true);
        s32 lateNum = mCaptureNum;
        if (lateNum > 0) {
            p = (EffectSystem**)&sCurrentFrameBuffer;
        } else if (lateNum == 0) {
            goto L199;
        }
        s32 j = 0;
        if (lateNum > 0) {
            do {
                if ((u32)mCaptureNum <= (u32)j) {
                    late = mCaptures;
                } else {
                    s32 captureNumMax2 = mCaptureNumMax;
                    CaptureRequest* lateRing = mCaptures;
                    s32 lateSlot = mCaptureHead + j;
                    if (captureNumMax2 <= lateSlot) lateSlot -= captureNumMax2;
                    late = &lateRing[lateSlot];
                }
                if (late->mTiming != 1 || late->mScreen != 0) {
                    j++;
                } else {
                    *late->mIsDone = 1;
                    s32 lateBuffer = (s32)((u8*)*p + 0x1C);
                    if (late->mIsConverted) {
                        s32 lateBufferWidth = field<s32>(lateBuffer, 0x40);
                        u16 width4 = late->mWidth;
                        if (lateBufferWidth >= width4) {
                            u16 v65 = late->mHeight;
                            field<s32>(&faderDrawInfo, 0x0) = late->mAddress;
                            nngxAddB2LTransferCommand((void*)field<s32>(lateBuffer, 0x0), lateBufferWidth, field<s32>(lateBuffer, 0x44), 0x8D62, (void*)field<s32>(&faderDrawInfo, 0x0), width4, v65, 0x8D62, 0x500, false, 8);
                            s32 captureNum4 = mCaptureNum;
                            lateList = &mCaptures;
                            if (captureNum4 <= 0 || j < 0 || j >= captureNum4) goto L196;
                            s32 v68 = j;
                            if (captureNum4 - 1 <= v68) goto L193;
                            for (;;) {
                                s32 v69 = v68 + 1;
                                CaptureRequest* p35 = lateList[1];
                                CaptureRequest* p36 = lateList[2];
                                s32 v70 = (s32)((u8*)p36 + v68);
                                if ((s32)p35 <= v70) v70 -= (s32)p35;
                                s32 v71 = (s32)((u8*)p36 + v69);
                                if ((s32)p35 <= v71) v71 -= (s32)p35;
                                CaptureRequest* p37 = *lateList;
                                CaptureRequest* captureRequest7 = &p37[v71];
                                CaptureRequest* captureRequest8 = &p37[v70];
                                f32 convertedAddress4 = flt(captureRequest7->mConvertedAddress);
                                f32 x59 = field<f32>(captureRequest7, 0x8);
                                f32 x60 = field<f32>(captureRequest7, 0xC);
                                f32 isDone4 = flt((s32)captureRequest7->mIsDone);
                                v68++;
                                (f32&)captureRequest8->mAddress = flt(captureRequest7->mAddress);
                                (f32&)captureRequest8->mConvertedAddress = convertedAddress4;
                                field<f32>(captureRequest8, 0x8) = x59;
                                field<f32>(captureRequest8, 0xC) = x60;
                                (f32&)captureRequest8->mIsDone = isDone4;
                                if ((s32)((u8*)lateList[3] + -0x1) <= v68) goto L193;
                            }
                        }
                    }
                    lateStride = field<s32>(lateBuffer, 0x8);
                    lateGap = late->mWidth - lateStride;
                    lateSize = lateStride * field<s32>(lateBuffer, 0xC) << 1;
                    if (lateGap << 4 == 0) {
                        field<s32>(&faderDrawInfo, 0x0) = lateSize;
                        nngxAddBlockImageCopyCommand((void*)field<s32>(lateBuffer, 0x0), lateSize, 0, (void*)late->mAddress, field<s32>(&faderDrawInfo, 0x0), 0, lateSize);
                    } else {
                        field<s32>(&faderDrawInfo, 0x0) = lateStride << 4;
                        nngxAddBlockImageCopyCommand((void*)field<s32>(lateBuffer, 0x0), lateSize, 0, (void*)late->mAddress, field<s32>(&faderDrawInfo, 0x0), lateGap << 4, lateSize);
                    }
                    if (late->mIsConverted) {
                        u16 height2 = late->mHeight;
                        u16 width5 = late->mWidth;
                        field<s32>(&faderDrawInfo, 0x0) = late->mConvertedAddress;
                        nngxAddB2LTransferCommand((void*)late->mAddress, width5, height2, 0x8D62, (void*)field<s32>(&faderDrawInfo, 0x0), width5, height2, 0x8D62, 0x500, false, 8);
                    }
                    lateLeft = mCaptureNum;
                    lateList = &mCaptures;
                    lateIndex = j;
                    if (lateLeft <= 0 || lateIndex < 0 || lateIndex >= lateLeft) goto L196;
                    if (lateLeft - 1 > lateIndex) {
                        do {
                            s32 v62 = lateIndex + 1;
                            CaptureRequest* p32 = lateList[1];
                            CaptureRequest* p33 = lateList[2];
                            s32 v63 = (s32)((u8*)p33 + lateIndex);
                            if ((s32)p32 <= v63) v63 -= (s32)p32;
                            s32 v64 = (s32)((u8*)p33 + v62);
                            if ((s32)p32 <= v64) v64 -= (s32)p32;
                            CaptureRequest* p34 = *lateList;
                            CaptureRequest* captureRequest5 = &p34[v64];
                            CaptureRequest* captureRequest6 = &p34[v63];
                            f32 convertedAddress3 = flt(captureRequest5->mConvertedAddress);
                            f32 x57 = field<f32>(captureRequest5, 0x8);
                            f32 x58 = field<f32>(captureRequest5, 0xC);
                            f32 isDone3 = flt((s32)captureRequest5->mIsDone);
                            lateIndex++;
                            (f32&)captureRequest6->mAddress = flt(captureRequest5->mAddress);
                            (f32&)captureRequest6->mConvertedAddress = convertedAddress3;
                            field<f32>(captureRequest6, 0x8) = x57;
                            field<f32>(captureRequest6, 0xC) = x58;
                            (f32&)captureRequest6->mIsDone = isDone3;
                        } while ((s32)((u8*)lateList[3] + -0x1) > lateIndex);
                    }
                L193:;
                    lateList[3] = (CaptureRequest*)((u8*)lateList[3] + -0x1);
                }
            L196:;
            } while (j < mCaptureNum);
        }
    }
L199:;
    if ((s32)(mDrawSkipFlags[0].mBits & 32) == 0) {
        RenderViewport* viewport = mViewport;
        faderDrawInfo.mScreen = 0;
        faderDrawInfo.mViewport = viewport;
        mFaderMgr->draw(&faderDrawInfo);
    }
    drawSceneFade();
    drawColorFades(true);
    sLayoutMgr->drawLoadIcon();
    mViewport = NULL;
}

void TaskRender::drawTopRight(s32 a1, s32 a2, s32 a3)
{
    FaderDrawInfo faderDrawInfo;
    s32 earlyStride;
    s32 earlyGap;
    s32 earlySize;
    s32 earlyLeft;
    CaptureRequest** earlyList;
    s32 earlyIndex;
    CaptureRequest* late;
    CaptureRequest** lateList;
    s32 lateStride;
    s32 lateGap;
    s32 lateSize;
    s32 lateLeft;
    s32 lateIndex;
    CaptureRequest* early;
    mViewport = mTopViewport;
    if (!mIsCovered) {
        WorldRenderer* worldRenderer = sWorldRenderer;
        if ((s32)(mDrawSkipFlags[1].mBits & 1) == 0) worldRenderer->drawWorld(1);
        EffectSystem** p = &sEffectSystem;
        if ((s32)(mDrawSkipFlags[1].mBits & 4) == 0) (*p)->draw(0, false);
        if ((s32)(mDrawSkipFlags[0].mBits & 1) == 0) worldRenderer->drawAfterEffects(1);
        if ((s32)(mDrawSkipFlags[1].mBits & 4) == 0) (*p)->draw(1, false);
        s32 earlyNum = mCaptureNum;
        if (earlyNum != 0) {
            s32 i = 0;
            if (earlyNum > 0) {
                do {
                    if ((u32)mCaptureNum <= (u32)i) {
                        early = mCaptures;
                    } else {
                        s32 captureNumMax = mCaptureNumMax;
                        CaptureRequest* earlyRing = mCaptures;
                        s32 earlySlot = mCaptureHead + i;
                        if (captureNumMax <= earlySlot) earlySlot -= captureNumMax;
                        early = &earlyRing[earlySlot];
                    }
                    if (early->mTiming != 0 || early->mScreen != 1) {
                        i++;
                    } else {
                        *early->mIsDone = 1;
                        sead::RenderBuffer* renderBuffer = &sCurrentFrameBuffer->unk1C;
                        if (early->mIsConverted) {
                            s32 width = renderBuffer->mWidth;
                            u16 width2 = early->mWidth;
                            if (width >= width2) {
                                u16 v23 = early->mHeight;
                                field<s32>(&faderDrawInfo, 0x0) = early->mAddress;
                                nngxAddB2LTransferCommand((void*)renderBuffer->mColorAddress, width, renderBuffer->mHeight, 0x8D62, (void*)field<s32>(&faderDrawInfo, 0x0), width2, v23, 0x8D62, 0x500, false, 8);
                                s32 captureNum2 = mCaptureNum;
                                s32 v26 = i;
                                earlyList = &mCaptures;
                                if (captureNum2 <= 0 || v26 < 0 || v26 >= captureNum2) goto LC0;
                                if (captureNum2 - 1 <= v26) goto LBD;
                                for (;;) {
                                    s32 v27 = v26 + 1;
                                    CaptureRequest* p25 = earlyList[1];
                                    CaptureRequest* p26 = earlyList[2];
                                    s32 v28 = (s32)((u8*)p26 + v26);
                                    if ((s32)p25 <= v28) v28 -= (s32)p25;
                                    s32 v29 = (s32)((u8*)p26 + v27);
                                    if ((s32)p25 <= v29) v29 -= (s32)p25;
                                    CaptureRequest* p27 = *earlyList;
                                    CaptureRequest* captureRequest3 = &p27[v29];
                                    CaptureRequest* captureRequest4 = &p27[v28];
                                    f32 convertedAddress2 = flt(captureRequest3->mConvertedAddress);
                                    f32 x19 = field<f32>(captureRequest3, 0x8);
                                    f32 x20 = field<f32>(captureRequest3, 0xC);
                                    f32 isDone2 = flt((s32)captureRequest3->mIsDone);
                                    v26++;
                                    (f32&)captureRequest4->mAddress = flt(captureRequest3->mAddress);
                                    (f32&)captureRequest4->mConvertedAddress = convertedAddress2;
                                    field<f32>(captureRequest4, 0x8) = x19;
                                    field<f32>(captureRequest4, 0xC) = x20;
                                    (f32&)captureRequest4->mIsDone = isDone2;
                                    if ((s32)((u8*)earlyList[3] + -0x1) <= v26) goto LBD;
                                }
                            }
                        }
                        earlyStride = renderBuffer->mColorWidth;
                        earlyGap = early->mWidth - earlyStride;
                        earlySize = earlyStride * renderBuffer->mColorHeight << 1;
                        if (earlyGap << 4 == 0) {
                            field<s32>(&faderDrawInfo, 0x0) = earlySize;
                            nngxAddBlockImageCopyCommand((void*)renderBuffer->mColorAddress, earlySize, 0, (void*)early->mAddress, field<s32>(&faderDrawInfo, 0x0), 0, earlySize);
                        } else {
                            field<s32>(&faderDrawInfo, 0x0) = earlyStride << 4;
                            nngxAddBlockImageCopyCommand((void*)renderBuffer->mColorAddress, earlySize, 0, (void*)early->mAddress, field<s32>(&faderDrawInfo, 0x0), earlyGap << 4, earlySize);
                        }
                        if (early->mIsConverted) {
                            u16 height = early->mHeight;
                            u16 width3 = early->mWidth;
                            field<s32>(&faderDrawInfo, 0x0) = early->mConvertedAddress;
                            nngxAddB2LTransferCommand((void*)early->mAddress, width3, height, 0x8D62, (void*)field<s32>(&faderDrawInfo, 0x0), width3, height, 0x8D62, 0x500, false, 8);
                        }
                        earlyLeft = mCaptureNum;
                        earlyList = &mCaptures;
                        earlyIndex = i;
                        if (earlyLeft <= 0 || earlyIndex < 0 || earlyIndex >= earlyLeft) goto LC0;
                        if (earlyLeft - 1 > earlyIndex) {
                            do {
                                s32 v20 = earlyIndex + 1;
                                CaptureRequest* p22 = earlyList[1];
                                CaptureRequest* p23 = earlyList[2];
                                s32 v21 = (s32)((u8*)p23 + earlyIndex);
                                if ((s32)p22 <= v21) v21 -= (s32)p22;
                                s32 v22 = (s32)((u8*)p23 + v20);
                                if ((s32)p22 <= v22) v22 -= (s32)p22;
                                CaptureRequest* p24 = *earlyList;
                                CaptureRequest* captureRequest = &p24[v22];
                                CaptureRequest* captureRequest2 = &p24[v21];
                                f32 convertedAddress = flt(captureRequest->mConvertedAddress);
                                f32 x17 = field<f32>(captureRequest, 0x8);
                                f32 x18 = field<f32>(captureRequest, 0xC);
                                f32 isDone = flt((s32)captureRequest->mIsDone);
                                earlyIndex++;
                                (f32&)captureRequest2->mAddress = flt(captureRequest->mAddress);
                                (f32&)captureRequest2->mConvertedAddress = convertedAddress;
                                field<f32>(captureRequest2, 0x8) = x17;
                                field<f32>(captureRequest2, 0xC) = x18;
                                (f32&)captureRequest2->mIsDone = isDone;
                            } while ((s32)((u8*)earlyList[3] + -0x1) > earlyIndex);
                        }
                    LBD:;
                        earlyList[3] = (CaptureRequest*)((u8*)earlyList[3] + -0x1);
                    }
                LC0:;
                } while (i < mCaptureNum);
            }
        }
        if ((s32)(mDrawSkipFlags[1].mBits & 2) == 0) sLayoutMgr->drawTop(true);
        if ((s32)(mDrawSkipFlags[1].mBits & 2) == 0) sPauseMenuMgr->drawRight();
        if ((s32)(mDrawSkipFlags[0].mBits & 2) == 0) worldRenderer->drawAfterLayouts(1);
        if ((s32)(mDrawSkipFlags[0].mBits & 4) == 0) (*p)->draw(2, false);
        s32 lateNum = mCaptureNum;
        if (lateNum > 0) {
            p = (EffectSystem**)&sCurrentFrameBuffer;
        } else if (lateNum == 0) {
            goto L183;
        }
        s32 j = 0;
        if (lateNum > 0) {
            do {
                if ((u32)mCaptureNum <= (u32)j) {
                    late = mCaptures;
                } else {
                    s32 captureNumMax2 = mCaptureNumMax;
                    CaptureRequest* lateRing = mCaptures;
                    s32 lateSlot = mCaptureHead + j;
                    if (captureNumMax2 <= lateSlot) lateSlot -= captureNumMax2;
                    late = &lateRing[lateSlot];
                }
                if (late->mTiming != 1 || late->mScreen != 1) {
                    j++;
                } else {
                    *late->mIsDone = 1;
                    s32 lateBuffer = (s32)((u8*)*p + 0x1C);
                    if (late->mIsConverted) {
                        s32 lateBufferWidth = field<s32>(lateBuffer, 0x40);
                        u16 width4 = late->mWidth;
                        if (lateBufferWidth >= width4) {
                            u16 v55 = late->mHeight;
                            field<s32>(&faderDrawInfo, 0x0) = late->mAddress;
                            nngxAddB2LTransferCommand((void*)field<s32>(lateBuffer, 0x0), lateBufferWidth, field<s32>(lateBuffer, 0x44), 0x8D62, (void*)field<s32>(&faderDrawInfo, 0x0), width4, v55, 0x8D62, 0x500, false, 8);
                            s32 captureNum4 = mCaptureNum;
                            s32 v58 = j;
                            lateList = &mCaptures;
                            if (captureNum4 <= 0 || v58 < 0 || v58 >= captureNum4) goto L180;
                            if (captureNum4 - 1 <= v58) goto L17D;
                            for (;;) {
                                s32 v59 = v58 + 1;
                                CaptureRequest* p35 = lateList[1];
                                CaptureRequest* p36 = lateList[2];
                                s32 v60 = (s32)((u8*)p36 + v58);
                                if ((s32)p35 <= v60) v60 -= (s32)p35;
                                s32 v61 = (s32)((u8*)p36 + v59);
                                if ((s32)p35 <= v61) v61 -= (s32)p35;
                                CaptureRequest* p37 = *lateList;
                                CaptureRequest* captureRequest7 = &p37[v61];
                                CaptureRequest* captureRequest8 = &p37[v60];
                                f32 convertedAddress4 = flt(captureRequest7->mConvertedAddress);
                                f32 x39 = field<f32>(captureRequest7, 0x8);
                                f32 x40 = field<f32>(captureRequest7, 0xC);
                                f32 isDone4 = flt((s32)captureRequest7->mIsDone);
                                v58++;
                                (f32&)captureRequest8->mAddress = flt(captureRequest7->mAddress);
                                (f32&)captureRequest8->mConvertedAddress = convertedAddress4;
                                field<f32>(captureRequest8, 0x8) = x39;
                                field<f32>(captureRequest8, 0xC) = x40;
                                (f32&)captureRequest8->mIsDone = isDone4;
                                if ((s32)((u8*)lateList[3] + -0x1) <= v58) goto L17D;
                            }
                        }
                    }
                    lateStride = field<s32>(lateBuffer, 0x8);
                    lateGap = late->mWidth - lateStride;
                    lateSize = lateStride * field<s32>(lateBuffer, 0xC) << 1;
                    if (lateGap << 4 == 0) {
                        field<s32>(&faderDrawInfo, 0x0) = lateSize;
                        nngxAddBlockImageCopyCommand((void*)field<s32>(lateBuffer, 0x0), lateSize, 0, (void*)late->mAddress, field<s32>(&faderDrawInfo, 0x0), 0, lateSize);
                    } else {
                        field<s32>(&faderDrawInfo, 0x0) = lateStride << 4;
                        nngxAddBlockImageCopyCommand((void*)field<s32>(lateBuffer, 0x0), lateSize, 0, (void*)late->mAddress, field<s32>(&faderDrawInfo, 0x0), lateGap << 4, lateSize);
                    }
                    if (late->mIsConverted) {
                        u16 height2 = late->mHeight;
                        u16 width5 = late->mWidth;
                        field<s32>(&faderDrawInfo, 0x0) = late->mConvertedAddress;
                        nngxAddB2LTransferCommand((void*)late->mAddress, width5, height2, 0x8D62, (void*)field<s32>(&faderDrawInfo, 0x0), width5, height2, 0x8D62, 0x500, false, 8);
                    }
                    lateLeft = mCaptureNum;
                    lateList = &mCaptures;
                    lateIndex = j;
                    if (lateLeft <= 0 || lateIndex < 0 || lateIndex >= lateLeft) goto L180;
                    if (lateLeft - 1 > lateIndex) {
                        do {
                            s32 v52 = lateIndex + 1;
                            CaptureRequest* p32 = lateList[1];
                            CaptureRequest* p33 = lateList[2];
                            s32 v53 = (s32)((u8*)p33 + lateIndex);
                            if ((s32)p32 <= v53) v53 -= (s32)p32;
                            s32 v54 = (s32)((u8*)p33 + v52);
                            if ((s32)p32 <= v54) v54 -= (s32)p32;
                            CaptureRequest* p34 = *lateList;
                            CaptureRequest* captureRequest5 = &p34[v54];
                            CaptureRequest* captureRequest6 = &p34[v53];
                            f32 convertedAddress3 = flt(captureRequest5->mConvertedAddress);
                            f32 x37 = field<f32>(captureRequest5, 0x8);
                            f32 x38 = field<f32>(captureRequest5, 0xC);
                            f32 isDone3 = flt((s32)captureRequest5->mIsDone);
                            lateIndex++;
                            (f32&)captureRequest6->mAddress = flt(captureRequest5->mAddress);
                            (f32&)captureRequest6->mConvertedAddress = convertedAddress3;
                            field<f32>(captureRequest6, 0x8) = x37;
                            field<f32>(captureRequest6, 0xC) = x38;
                            (f32&)captureRequest6->mIsDone = isDone3;
                        } while ((s32)((u8*)lateList[3] + -0x1) > lateIndex);
                    }
                L17D:;
                    lateList[3] = (CaptureRequest*)((u8*)lateList[3] + -0x1);
                }
            L180:;
            } while (j < mCaptureNum);
        }
    }
L183:;
    if ((s32)(mDrawSkipFlags[1].mBits & 32) == 0) {
        RenderViewport* viewport = mViewport;
        faderDrawInfo.mScreen = 1;
        faderDrawInfo.mViewport = viewport;
        mFaderMgr->draw(&faderDrawInfo);
    }
    drawSceneFade();
    drawColorFades(true);
    sLayoutMgr->drawLoadIcon();
    mViewport = NULL;
}

TaskRender::TaskRender(sead::TaskConstructArg* arg)
    : sead::TaskCtrStereo(arg, "TaskRender")
{
    mIsInstance = false;
    mTopViewport = NULL;
    mBottomViewport = NULL;
    mViewport = NULL;
    mFaderMgr = NULL;
    mCaptureHeap = NULL;
    mCaptures = NULL;
    mCaptureNumMax = 0;
    mCaptureHead = 0;
    mCaptureNum = 0;
    if (mCaptureBuffer) {
        mCaptures = &mCaptureBuffer[0];
        mCaptureNumMax = 3;
    }
    mIsCovered = false;
    mIsBottomLayoutHidden = false;
    mCalcSkipFlags = 0;
    unk224 = 0;
}

TaskRender::~TaskRender()
{
    if (mIsInstance) sTaskRender = NULL;
}

void requestTouchReset(void* windowFocusMgr, s32 padIndex)
{
    s32 v = field<s32>(windowFocusMgr, 0x18);
    if (v != 0 && (u32)v > (u32)(v - 1)) {
        s32 v2 = field<s32>(field<s32>(windowFocusMgr, 0x20), v * 4 - 0x4);
        if (v2 != 0 && field<u8>(v2, 0x70) == padIndex && (field<s32>(v2, 0x18) & 0x100) != 0) field<u8>(windowFocusMgr, 0xA5) = 1;
    }
}

void* createWindowFocusMgr(sead::Heap* heap)
{
    if (!sWindowFocusMgr) {
        void* p = operator new[](0xA8, heap, 4);
        void* p2 = p;
        if (!p2) {
            sWindowFocusMgrDisposer = (sead::IDisposer*)p2;
            p2 = NULL;
        } else {
            new (p) WindowFocusMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sWindowFocusMgrDisposer = (sead::IDisposer*)p;
            copy<2>((u8*)p2 + 0x10, (void*)&sVector2Zero);
            field<s32>(p2, 0x18) = 0;
            field<s32>(p2, 0x1C) = 0;
            field<s32>(p2, 0x20) = 0;
            ((sead::PtrArrayImpl*)((u8*)p2 + 0x18))->setBuffer(32, (u8*)p2 + 0x24);
            field<u8>(p2, 0xA4) = 1;
            field<u8>(p2, 0xA5) = 0;
        }
        sWindowFocusMgr = p2;
    }
    return sWindowFocusMgr;
}

// Only the last opened window gets the touches and buttons.
void updateWindowFocus(void* windowFocusMgr)
{
    f32 x;
    s32 v19;
    s32 v20;
    s32 v21;
    s32 v22;
    TouchArea* touchArea3;
    s32 v27;
    s32 v28;
    PadMgr* sPadMgr3;
    u8 v29;
    s32 v30;
    s32 v31;
    u8 v32;
    s32 v33;
    s32 v34;
    s32 v35;
    s32 v47;
    s32 v48;
    if (field<u8>(windowFocusMgr, 0xA4) != 0) {
        s32 v = field<s32>(windowFocusMgr, 0x18);
        if (v != 0) {
            s32 v2 = (u32)v > (u32)(v - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), v * 4 - 0x4) : 0;
            if ((field<s32>(v2, 0x18) & 128) == 0) {
                vcall<void>(v2, 0x48, v2);
                return;
            }
            PadMgr* sPadMgr2 = sPadMgr;
            u8 v5 = field<u8>((u32)v > (u32)(v - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), v * 4 - 0x4) : 0, 0x70);
            if ((s32)(sPadMgr2->mPads[v5].mBase.mPointerFlag & 1) != 0) {
                u8 v6 = field<u8>((u32)v > (u32)(v - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), v * 4 - 0x4) : 0, 0x70);
                sead::ControllerBase* controllerBase = &sPadMgr2->mPads[v6].mBase;
                sead::Vector2f* vector2f = (s32)(controllerBase->mPointerFlag & 1) != 0 ? &controllerBase->mPointer : &sIdlePointer;
                field<f32>(windowFocusMgr, 0x10) = vector2f->x - 160.0f;
                field<f32>(windowFocusMgr, 0x14) = 120.0f - vector2f->y;
            }
            GridCursor* gridCursor = (GridCursor*)field<s32>(v2, 0x6C);
            if (field<u8>(windowFocusMgr, 0xA5) != 0) {
                s32 v7 = field<s32>(v2, 0x64);
                s32 v8 = v2 - field<s32>(v2, 0x64) + 0x58;
                TouchArea* touchArea = (TouchArea*)(field<s32>(v2, 0x5C) - v7);
                while ((u32)(s32)touchArea != (u32)v8) {
                    touchArea->reset();
                    touchArea = (TouchArea*)(field<s32>(touchArea, v7 + 0x4) - v7);
                }
                if (gridCursor) {
                    gridCursor->mColumn = (u16)gridCursor->mFirstColumn;
                    gridCursor->mRow = (u16)gridCursor->mFirstRow;
                }
            }
            field<u8>(windowFocusMgr, 0xA5) = 0;
            s32 v10 = field<s32>(windowFocusMgr, 0x18);
            s32 priority = -1;
            Pad* pad = &sPadMgr->mPads[0];
            u8 v11 = field<u8>((u32)v10 > (u32)(v10 - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), v10 * 4 - 0x4) : 0, 0x70);
            if (pad[v11].mController) {
                s32 v12 = ((u32)v10 > (u32)(v10 - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), v10 * 4 - 0x4) : 0) + 0x58;
                s32 v13 = v12 - field<s32>(v12, 0xC);
                s32 v14 = field<s32>(v12, 0xC);
                TouchArea* touchArea2 = (TouchArea*)(field<s32>(v12, 0x4) - v14);
                if ((u32)(s32)touchArea2 != (u32)v13) {
                    for (;;) {
                        s32 v15 = field<s32>(windowFocusMgr, 0x18);
                        u8 v16 = field<u8>((u32)v15 > (u32)(v15 - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), v15 * 4 - 0x4) : 0, 0x70);
                        bool v17 = touchArea2->updateShortcutButtons(&sPadMgr->mPads[v16].mBase);
                        if (v17) break;
                        touchArea2 = (TouchArea*)(field<s32>(touchArea2, v14 + 0x4) - v14);
                        if ((u32)(s32)touchArea2 == (u32)v13) goto L90;
                    }
                    priority = (s8)touchArea2->mPriority;
                    touchArea2->mFlags |= 2;
                    goto LF6;
                }
            }
        L90:;
            v19 = field<s32>(windowFocusMgr, 0x18);
            v20 = ((u32)v19 > (u32)(v19 - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), v19 * 4 - 0x4) : 0) + 0x58;
            v21 = v20 - field<s32>(v20, 0xC);
            v22 = field<s32>(v20, 0xC);
            touchArea3 = (TouchArea*)(field<s32>(v20, 0x4) - v22);
            while ((u32)(s32)touchArea3 != (u32)v21) {
                s32 v23 = field<s32>(windowFocusMgr, 0x18);
                u8 v24 = field<u8>((u32)v23 > (u32)(v23 - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), v23 * 4 - 0x4) : 0, 0x70);
                bool v25 = touchArea3->updateButtons(&sPadMgr->mPads[v24].mBase);
                if (v25) goto LEB;
                touchArea3 = (TouchArea*)(field<s32>(touchArea3, v22 + 0x4) - v22);
            }
            v27 = field<s32>(windowFocusMgr, 0x18);
            v28 = (u32)v27 > (u32)(v27 - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), v27 * 4 - 0x4) : 0;
            if ((field<s32>(v28, 0x68) & 4) == 0) goto LF6;
            sPadMgr3 = sPadMgr;
            v29 = field<u8>((u32)v27 > (u32)(v27 - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), v27 * 4 - 0x4) : 0, 0x70);
            v30 = sPadMgr3->mPads[v29].mBase.mPointerFlag & 1;
            if (v30 != 0) v30 = 1;
            v31 = v30;
            v32 = field<u8>((u32)v27 > (u32)(v27 - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), v27 * 4 - 0x4) : 0, 0x70);
            v33 = (s32)(sPadMgr3->mPads[v32].mBase.mPointerFlag & 2) != 0 ? 1 : 0;
            v34 = v28 - field<s32>(v28, 0x64) + 0x58;
            v35 = field<s32>(v28, 0x64);
            touchArea3 = (TouchArea*)(field<s32>(v28, 0x5C) - v35);
            if ((u32)(s32)touchArea3 == (u32)v34) goto LF6;
            for (;;) {
                bool v36 = touchArea3->updateTouch(v31, v33, (sead::Vector2f*)((u8*)windowFocusMgr + 0x10));
                if (v36) break;
                touchArea3 = (TouchArea*)(field<s32>(touchArea3, v35 + 0x4) - v35);
                if ((u32)(s32)touchArea3 == (u32)v34) goto LF6;
            }
        LEB:;
            priority = (s8)touchArea3->mPriority;
        LF6:;
            if (gridCursor) {
                s32 v38 = (s8)priority;
                if (v38 < 0) {
                    s32 v39 = field<s32>(windowFocusMgr, 0x18);
                    u8 v40 = field<u8>((u32)v39 > (u32)(v39 - 1) ? field<s32>(field<s32>(windowFocusMgr, 0x20), v39 * 4 - 0x4) : 0, 0x70);
                    gridCursor->move(&sPadMgr->mPads[v40].mBase);
                } else {
                    gridCursor->mColumn = (u8)v38 % gridCursor->mColumnNum;
                    gridCursor->mRow = (u8)v38 / gridCursor->mColumnNum;
                }
                s32 v43 = (u16)((s16)(u16)gridCursor->mRow * (s16)gridCursor->mColumnNum + gridCursor->mColumn);
                s32 v44 = v2 - field<s32>(v2, 0x64) + 0x58;
                s32 v45 = field<s32>(v2, 0x64);
                s32 v46 = field<s32>(v2, 0x5C) - v45;
                while (v46 != v44) {
                    if (field<s8>(v46, 0x14) != v43 || !((TouchArea*)v46)->canBeTouched()) {
                        v47 = v46 + 0x16;
                        v48 = field<u16>(v46, 0x16) & ~2;
                    } else {
                        v47 = v46 + 0x16;
                        v48 = field<u16>(v46, 0x16) | 2;
                    }
                    field<u16>(v47, 0x0) = v48;
                    v46 = field<s32>(v46, v45 + 0x4) - v45;
                }
            }
        }
    }
}

// Whether it is in another place now.
bool GridCursor::move(sead::ControllerBase* pad)
{
    s16* p3;
    s32 v13;
    s16* p2;
    s32 v12;
    s16* p;
    s32 v5;
    s32 v4;
    u32 padTrig = pad->mPadTrig;
    s32 v = field<s32>(this, 0x8);
    s32 v2 = padTrig | pad->mPadRepeat;
    if (((v2 & 0x440000) != 0 && (mFlags & 1) != 0) || ((s32)(padTrig & 0x440000) != 0 && (mFlags & 1) == 0)) {
        p = &mRow;
        s32 v3 = (s16)((u16)mColumn - 1);
        mColumn = v3;
        p2 = &mColumn;
        v4 = mColumnNum - 1;
        v5 = mRowNum - 1;
        if (v3 >= 0) {
            if (v4 >= v3) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
            CursorEdge edgeX = mEdgeX;
            if (edgeX == cCursorEdge_Wrap) goto L10D;
            if (edgeX != cCursorEdge_Stop) {
                if (edgeX != cCursorEdge_NextLine) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                *p2 = 0;
                s32 v6 = (s16)((u16)*p + 1);
                *p = v6;
                if (v6 < v5) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                CursorEdge edgeY = mEdgeY;
                if (edgeY == cCursorEdge_Wrap) goto L80;
                if (edgeY == cCursorEdge_Stop) goto L82;
                if (edgeY != cCursorEdge_NextLine) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                goto L80;
            }
        } else {
            CursorEdge edgeX2 = mEdgeX;
            if (edgeX2 != cCursorEdge_Wrap) {
                if (edgeX2 == cCursorEdge_Stop) goto L10D;
                if (edgeX2 != cCursorEdge_NextLine) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                *p2 = v4;
                s32 v7 = (s16)((u16)*p - 1);
                *p = v7;
                if (v7 >= 0) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                CursorEdge edgeY2 = mEdgeY;
                if (edgeY2 == cCursorEdge_Wrap) goto L82;
                if (edgeY2 == cCursorEdge_Stop) goto L80;
                if (edgeY2 != cCursorEdge_NextLine) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                goto L82;
            }
        }
    } else {
        if (((v2 & 0x880000) == 0 || (mFlags & 1) == 0) && ((s32)(padTrig & 0x880000) == 0 || (mFlags & 1) != 0)) {
            if (((v2 & 0x110000) != 0 && (mFlags & 1) != 0) || ((s32)(padTrig & 0x110000) != 0 && (mFlags & 1) == 0)) {
                p3 = &mRow;
                s32 v11 = (s16)((u16)mRow + 1);
                mRow = v11;
                p2 = &mColumn;
                v12 = mRowNum - 1;
                v13 = mColumnNum - 1;
                if (v11 >= 0) {
                    if (v12 >= v11) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                    CursorEdge edgeY5 = mEdgeY;
                    if (edgeY5 == cCursorEdge_Wrap) goto LFA;
                    if (edgeY5 != cCursorEdge_Stop) {
                        if (edgeY5 != cCursorEdge_NextLine) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                        *p3 = 0;
                        s32 v14 = (s16)((u16)*p2 + 1);
                        *p2 = v14;
                        if (v14 < v13) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                        CursorEdge edgeX5 = mEdgeX;
                        if (edgeX5 == cCursorEdge_Wrap) goto L10D;
                        if (edgeX5 == cCursorEdge_Stop) goto L10F;
                        if (edgeX5 != cCursorEdge_NextLine) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                        goto L10D;
                    }
                } else {
                    CursorEdge edgeY6 = mEdgeY;
                    if (edgeY6 != cCursorEdge_Wrap) {
                        if (edgeY6 == cCursorEdge_Stop) goto LFA;
                        if (edgeY6 != cCursorEdge_NextLine) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                        *p3 = v12;
                        s32 v15 = (s16)((u16)*p2 - 1);
                        *p2 = v15;
                        if (v15 >= 0) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                        CursorEdge edgeX6 = mEdgeX;
                        if (edgeX6 == cCursorEdge_Wrap) goto L10F;
                        if (edgeX6 == cCursorEdge_Stop) goto L10D;
                        if (edgeX6 != cCursorEdge_NextLine) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                        goto L10F;
                    }
                }
            } else {
                if (((v2 & 0x220000) == 0 || (mFlags & 1) == 0) && ((s32)(padTrig & 0x220000) == 0 || (mFlags & 1) != 0)) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                p3 = &mRow;
                s32 v16 = (s16)((u16)mRow - 1);
                mRow = v16;
                p2 = &mColumn;
                v12 = mRowNum - 1;
                v13 = mColumnNum - 1;
                if (v16 >= 0) {
                    if (v12 >= v16) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                    CursorEdge edgeY7 = mEdgeY;
                    if (edgeY7 == cCursorEdge_Wrap) goto LFA;
                    if (edgeY7 != cCursorEdge_Stop) {
                        if (edgeY7 != cCursorEdge_NextLine) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                        *p3 = 0;
                        s32 v17 = (s16)((u16)*p2 + 1);
                        *p2 = v17;
                        if (v17 < v13) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                        CursorEdge edgeX7 = mEdgeX;
                        if (edgeX7 == cCursorEdge_Wrap) goto L10D;
                        if (edgeX7 == cCursorEdge_Stop) goto L10F;
                        if (edgeX7 == cCursorEdge_NextLine) goto L10D;
                        return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                    }
                } else {
                    CursorEdge edgeY8 = mEdgeY;
                    if (edgeY8 != cCursorEdge_Wrap) {
                        if (edgeY8 == cCursorEdge_Stop) goto LFA;
                        if (edgeY8 != cCursorEdge_NextLine) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                        *p3 = v12;
                        s32 v18 = (s16)((u16)*p2 - 1);
                        *p2 = v18;
                        if (v18 >= 0) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                        CursorEdge edgeX8 = mEdgeX;
                        if (edgeX8 == cCursorEdge_Wrap) goto L10F;
                        if (edgeX8 == cCursorEdge_Stop) goto L10D;
                        if (edgeX8 != cCursorEdge_NextLine) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                        goto L10F;
                    }
                }
            }
            *p3 = v12;
            return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
        LFA:;
            *p3 = 0;
            return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
        L10F:;
            *p2 = v13;
            return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
        }
        p = &mRow;
        s32 v8 = (s16)((u16)mColumn + 1);
        mColumn = v8;
        p2 = &mColumn;
        v4 = mColumnNum - 1;
        v5 = mRowNum - 1;
        if (v8 >= 0) {
            if (v4 >= v8) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
            CursorEdge edgeX3 = mEdgeX;
            if (edgeX3 == cCursorEdge_Wrap) goto L10D;
            if (edgeX3 != cCursorEdge_Stop) {
                if (edgeX3 != cCursorEdge_NextLine) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                *p2 = 0;
                s32 v9 = (s16)((u16)*p + 1);
                *p = v9;
                if (v9 < v5) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                CursorEdge edgeY3 = mEdgeY;
                if (edgeY3 == cCursorEdge_Wrap) goto L80;
                if (edgeY3 == cCursorEdge_Stop) goto L82;
                if (edgeY3 != cCursorEdge_NextLine) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                goto L80;
            }
        } else {
            CursorEdge edgeX4 = mEdgeX;
            if (edgeX4 != cCursorEdge_Wrap) {
                if (edgeX4 == cCursorEdge_Stop) goto L10D;
                if (edgeX4 != cCursorEdge_NextLine) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                *p2 = v4;
                s32 v10 = (s16)((u16)*p - 1);
                *p = v10;
                if (v10 >= 0) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                CursorEdge edgeY4 = mEdgeY;
                if (edgeY4 == cCursorEdge_Wrap) goto L82;
                if (edgeY4 == cCursorEdge_Stop) goto L80;
                if (edgeY4 != cCursorEdge_NextLine) return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
                goto L82;
            }
        }
    }
    *p2 = v4;
    return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
L80:;
    *p = 0;
    return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
L82:;
    *p = v5;
    return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
L10D:;
    *p2 = 0;
    return ((s16)v == mColumn && v >> 16 == mRow ? 1 : 0) ^ 1;
}

void LightMgr::endFrame()
{
    for (s32 i = 0; i < 0x33; i++) {
        RenderLightSet* renderLightSet = &mEnvironment.mLightSets[(u16)i];
        renderLightSet->mFlags &= ~1;
        LightSlot* lightSlot = &mSlots[safeIndex(i, 0x33)];
        if (lightSlot->mLightSet) {
            LightSet* lightSet = mSlots[safeIndex(i, 0x33)].mLightSet;
            lightSet->mFlags &= ~2;
            lightSet->unk51 = 0;
        }
    }
    mIsAllForced = false;
}

void LightMgr::calc(sead::Matrix34f* leftView, sead::Matrix34f* rightView)
{
    s32 m;
    mIsEffectLightOff = false;
    if (mIsStopped || mIsDisabled || !mTransition || !sSceneMgr->mScene) {
        mIsUpdated = false;
    } else {
        sSceneEnvMgr->updateSwitches(true);
        s32 i = 0;
        do {
            LightSlot* dirtySlot = &mSlots[safeIndex(i, 0x33)];
            i++;
            dirtySlot->mIsDirty = true;
        } while (i < 0x33);
        if (!sSceneMgr->mIsPaused) {
            s32 j = 0;
            do {
                ((EffectLight*)field<s32>(this, safeIndex(j, 2) * 4 + 0xF9C))->calc();
                s32 effectLight = (s32)((u8*)this + safeIndex(j, 2) * 4 + 0xF9C);
                j++;
                if (field<u8>(field<s32>(effectLight, 0x0), 0x71) != 0) mIsEffectLightOff = true;
            } while (j < 2);
            for (s32 k = 0; mTransitions.mPtrNum > k; k++) {
                ((u32)mTransitions.mPtrNum > (u32)k ? (LightTransition*)mTransitions.mPtrs[k] : NULL)->calc();
            }
        }
        LightCommands* lightCommands = mEnvironment.mLightCommands;
        for (m = 0; m < 0x33; m++) {
            LightSlot* slot = &mSlots[safeIndex(m, 0x33)];
            s32 n = 0;
            do {
                RecordedLight* light = &lightCommands->mLights[(u16)m * 8 + n];
                n++;
                light->mIsEnabled = false;
            } while (n < 8);
            if (slot->mLightSet && slot->mIsDirty) {
                if (!slot->mHasColor) {
                    mEnvironment.mLightSets[(u16)m].mAmbientColor = (s32)(s32)0xFF000000;
                } else {
                    mEnvironment.mLightSets[(u16)m].mAmbientColor = ((toUInt(slot->mColor.g * 255.0f) << 8 & 0xFF00 | ((u8)toUInt(slot->mColor.r * 255.0f) | (-0x100)) & ~0xFF00) & ~0xFF0000 | toUInt(slot->mColor.b * 255.0f) << 16 & 0xFF0000) & 0xFFFFFF | toUInt(slot->mColor.a * 255.0f) << 0x18;
                }
                if ((slot->mLightSet->mFlags & 2) != 0 || slot->mIsForced || mIsAllForced) {
                    RenderLightSet* forcedLightSet = &mEnvironment.mLightSets[(u16)m];
                    forcedLightSet->mFlags |= 1;
                }
                RenderLightSet* lightSetData = &mEnvironment.mLightSets[(u16)m];
                field<s32>(lightSetData, 0x168) = 0;
                field<s32>(lightSetData, 0x16C) = 0;
                s32 effectLightNum = 0;
                if (slot->mUsesEffectLights) {
                    for (s32 effectLightIndex = 0; effectLightIndex < 2; effectLightIndex++) {
                        bool isApplied = ((EffectLight*)field<s32>(this, safeIndex(effectLightIndex, 2) * 4 + 0xF9C))->apply(&mEnvironment, (u16)m, (u16)effectLightNum, leftView, rightView);
                        if (isApplied) effectLightNum++;
                    }
                }
                slot->mLightSet->apply(m, effectLightNum, &mEnvironment, &slot->mPosition, leftView, rightView, slot->mHasColor);
                slot->mIsDirty = false;
                slot->mIsForced = false;
            }
        }
        mEnvironment.mLightCommands->record();
        mIsJumpingToPlayer = false;
        mIsBlendingToPlayer = false;
        mIsUpdated = true;
        mLitNum = 0;
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2 && !sPlayerMgr2->isPlayerScaled() && !sPlayerMgr2->isEnteringWall() && !sPlayerMgr2->isPreparingWallOut()) {
            sead::Matrix34f* viewMatrix = sWorldRenderer->getViewMatrix();
            f32 m2 = viewMatrix->m[0][2];
            f32 m3 = viewMatrix->m[1][2];
            f32 m4 = viewMatrix->m[2][2];
            s32 mainIndex = getMainSlotIndex();
            LightSet* mainLightSet = mSlots[safeIndex(mainIndex, 0x33)].mLightSet;
            LightSet* mainLight = mainLightSet->mLights.at(0);
            mMainLightFacing = m2 * flt((s32)mainLight->mLightBuffer[13]) + m3 * flt((s32)mainLight->mLightBuffer[14]) + m4 * flt((s32)mainLight->mLightBuffer[15]);
        }
    }
}

void LightMgr::createInstance(sead::Heap* heap)
{
    if (!sLightMgr) {
        void* p = operator new[](0xFAC, heap, 4);
        void* p2 = p;
        if (!p2) {
            sLightMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) LightMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sLightMgrDisposer = (sead::IDisposer*)p;
            new (p2) LightMgr();
            p = p2;
        }
        sLightMgr = (LightMgr*)p;
    }
}

// The last three sets of lights are for what is drawn after the world with cameras of its own.
void LightMgr::updateFrontLights(sead::Matrix34f* leftView, sead::Matrix34f* rightView)
{
    if (mIsDisabled) {
        mIsUpdated = false;
    } else {
        LightCommands* lightCommands = mEnvironment.mLightCommands;
        s32 i = 0x30;
        do {
            LightSlot* lightSlot = &mSlots[safeIndex(i, 0x33)];
            lightSlot->mIsDirty = true;
            s32 j = 0;
            do {
                RecordedLight* recordedLight = &lightCommands->mLights[(u16)i * 8 + j];
                j++;
                recordedLight->mIsEnabled = false;
            } while (j < 8);
            if (lightSlot->mLightSet) {
                RenderLightSet* renderLightSet = &mEnvironment.mLightSets[(u16)i];
                field<s32>(renderLightSet, 0x168) = 0;
                field<s32>(renderLightSet, 0x16C) = 0;
                s32 v = 0;
                if (lightSlot->mUsesEffectLights) {
                    for (s32 k = 0; k < 2; k++) {
                        bool v2 = ((EffectLight*)field<s32>(this, safeIndex(k, 2) * 4 + 0xF9C))->apply(&mEnvironment, (u16)i, (u16)v, leftView, rightView);
                        if (v2) v++;
                    }
                }
                lightSlot->mLightSet->apply(i, v, &mEnvironment, &lightSlot->mPosition, leftView, rightView, lightSlot->mHasColor);
            }
            i++;
            lightSlot->mIsDirty = false;
            lightSlot->mIsForced = false;
        } while (i < 0x33);
        mEnvironment.mLightCommands->record();
        mIsUpdated = true;
    }
}

void LightMgr::updateFrontLights(sead::Matrix34f* view)
{
    if (!mIsDisabled) {
        s32 i = 0x30;
        do {
            LightSlot* lightSlot = &mSlots[safeIndex(i, 0x33)];
            LightSet* lightSet = lightSlot->mLightSet;
            lightSlot->mIsDirty = true;
            if (lightSet) {
                RenderLightSet* renderLightSet = &mEnvironment.mLightSets[(u16)i];
                field<s32>(renderLightSet, 0x168) = 0;
                field<s32>(renderLightSet, 0x16C) = 0;
                lightSlot->mLightSet->apply(i, 0, &mEnvironment, &lightSlot->mPosition, view, lightSlot->mHasColor);
            }
            i++;
            lightSlot->mIsDirty = false;
            lightSlot->mIsForced = false;
        } while (i < 0x33);
    }
}

// Outside of the light that a dark room has around the player, effects are darkened; those with a flag less.
bool LightMgr::darkenEffect(sead::Color4f* color, sead::Vector3f* position, nw::eft::EmitterSet* emitterSet)
{
    s32 color2[4];
    f32 r;
    f32 b;
    f32 g;
    LightTransition* transition = mTransition;
    if (transition) {
        DarkLightFollower* darkLights = transition->mDarkLights;
        if (darkLights && darkLights->mEntryNum != 0) {
            f32 x = darkLights->mPositions[0].x - position->x;
            f32 x2 = darkLights->mPositions[0].z - position->z;
            f32 x3 = x * x + x2 * x2;
            s32 mainSlotIndex = getMainSlotIndex();
            LightSet* lightSet = mSlots[safeIndex(mainSlotIndex, 0x33)].mLightSet;
            s32 v = (s32)((u8*)(lightSet->mLights.at(0)) + 0x54);
            f32 x4 = field<f32>(v, 0x0) * 0.8f;
            f32 x5 = field<f32>(v, 0x4) * 0.5f;
            if (!(x5 * x5 >= x3)) {
                s32 mainSlotIndex2 = getMainSlotIndex();
                sead::Color4f* color4f = &mSlots[safeIndex(mainSlotIndex2, 0x33)].mColor;
                s32 userData = emitterSet->mSystem->mResources[emitterSet->mResourceId]->mEmitterSets[emitterSet->mEmitterSetId].mUserData;
                if ((s32)((u32)userData >> 16 & 0x8000) == 0) {
                    if ((s32)((u32)userData >> 16 & 0x4000) == 0) {
                        if ((s32)((u32)userData >> 16 & 0x2000) == 0) {
                            (*(sead::Color4f*)color2) = *color4f;
                        } else {
                            ((sead::Color4f*)color2)->setLerp(*color4f, sDarkEffectColor2000, (f32)(u32)(u8)userData * 0.003921569f);
                        }
                    } else {
                        ((sead::Color4f*)color2)->setLerp(*color4f, sDarkEffectColor4000, (f32)(u32)(u8)userData * 0.003921569f);
                    }
                } else {
                    ((sead::Color4f*)color2)->setLerp(*color4f, sDarkEffectColor8000, (f32)(u32)(u8)userData * 0.003921569f);
                }
                if (x4 * x4 < x3) {
                    f32 g2 = color->g;
                    f32 b2 = color->b;
                    color->r *= ((sead::Color4f*)color2)->r;
                    color->g = g2 * ((sead::Color4f*)color2)->g;
                    color->b = b2 * ((sead::Color4f*)color2)->b;
                    return true;
                }
                if (x5 * x5 < x3) {
                    f32 x15 = 0.0f;
                    if (x5 - x4 != x15) x15 = 1.0f * (__builtin_sqrtf(x3) - x4) / (x5 - x4) + x15;
                    r = ((sead::Color4f*)color2)->r;
                    color->r = (r + (1.0f - r) * x15) * color->r;
                    g = ((sead::Color4f*)color2)->g;
                    color->g = (g + (1.0f - g) * x15) * color->g;
                    b = ((sead::Color4f*)color2)->b;
                    color->b = (b + (1.0f - b) * x15) * color->b;
                    return true;
                }
            }
        }
    }
    return false;
}

LightMgr::LightMgr()
{
    s32 name[20];
    RenderEnvironmentArg environmentArg;
    s32 m;
    f32 x;
    mEnvironment.mLightSets = NULL;
    mEnvironment.mLightSetNum = 0;
    mEnvironment.mFogs = NULL;
    mEnvironment.mFogNum = 0;
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard) != 0) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    nn::math::MTX34Copy((sead::Matrix34f*)((u8*)this + 0x20), &sIdentityMtx34);
    mEnvironment.mCameras = NULL;
    mEnvironment.mCameraNum = 0;
    field<f32>(this, 0x58) = 240.0f;
    field<f32>(this, 0x5C) = 400.0f;
    mEnvironment.mDepthRange.mFormat = 0x18000000;
    mEnvironment.mDepthRange.mNear = 0.0f;
    mEnvironment.mDepthRange.mFar = 1.0f;
    mEnvironment.mDefaults = NULL;
    mEnvironment.mLightCommands = NULL;
    field<s32>(this, 0x78) = 0;
    mLightSets.mPtrNum = 0;
    mLightSets.mPtrNumMax = 0;
    mLightSets.mPtrs = NULL;
    mFreeLightSets = NULL;
    mLightSetWork = NULL;
    mTransitions.mPtrNum = 0;
    mTransitions.mPtrNumMax = 0;
    mTransitions.mPtrs = NULL;
    mFreeTransitions = NULL;
    mTransitionWork = NULL;
    if (&unkA4) {
        s32 v2 = 0;
        s32 i = 7;
        mFreeTransitions = (LightTransition*)&unkA4;
        do {
            i--;
            field<s32>(this, v2 * 4 + 0xA4) = (s32)((u8*)this + v2 * 4 + 0xDC);
            v2 += 0xE;
        } while (i != 0);
        field<s32>(this, 0x22C) = 0;
        mTransitionWork = &unkA4;
        mTransitions.setBuffer(8, (u8*)this + 0x264);
    }
    field<s32>(this, 0xEFC) = (s32)data_006CEEEC;
    field<u16>(this, 0xF00) = -1;
    field<u16>(this, 0xF02) = -1;
    field<s32>(this, 0xF1C) = 0;
    field<s32>(this, 0xF20) = 0;
    field<s32>(this, 0xF24) = 0;
    field<s32>(this, 0xF28) = 0;
    field<f32>(this, 0xF2C) = 1.0f;
    field<u8>(this, 0xF30) = 0;
    field<u8>(this, 0xF31) = 0;
    field<s32>(this, 0xF04) = 0;
    field<s32>(this, 0xF08) = 0;
    field<s32>(this, 0xF0C) = 0;
    field<s32>(this, 0xF10) = 0;
    field<s32>(this, 0xF14) = 0;
    field<s32>(this, 0xF18) = 0;
    mCommonTransition.mIndex = -1;
    mCommonTransition.mEnvIndex = -1;
    mCommonTransition.mDarkLights = NULL;
    mCommonTransition.mPlayerLights = NULL;
    mCommonTransition.mFrame = 0;
    mCommonTransition.mFrameNum = 0;
    mCommonTransition.mRate = 1.0f;
    mCommonTransition.mIsActive = false;
    field<u8>(this, 0xF69) = 0;
    mCommonTransition.mSlots[0] = NULL;
    mCommonTransition.mSlots[1] = NULL;
    mCommonTransition.mSlots[2] = NULL;
    mCommonTransition.mSlots[3] = NULL;
    mCommonTransition.mSlots[4] = NULL;
    mCommonTransition.mSlots[5] = NULL;
    mTransition = NULL;
    mLitNum = 0;
    mEffectLightParams.x = 1.0f;
    mEffectLightParams.y = 0.5f;
    mEffectLightParams.z = 1.0f;
    mMainLightFacing = 0.85f;
    mAppliedRoom = -1;
    mAppliedTransition = NULL;
    mIsAllForced = true;
    mRoom = -1;
    mIsEffectLightOff = false;
    mIsDisabled = true;
    mIsStopped = true;
    s32 j = 0;
    mIsUpdated = false;
    do {
        s32 v7 = (s32)((u8*)this + j * 4);
        j++;
        field<s32>(v7, 0xF8C) = (s32)sead::ExpHeap::tryCreate(0x2800, sead::SafeString("LightHeap"), sGameResourceMgr->mCurrentHeap, 1, false);
    } while (j < 2);
    mHeapIndex = 1;
    environmentArg.mHasDefaults = false;
    environmentArg.mCameraNum = 2;
    environmentArg.mIsBlendEnabled = false;
    environmentArg.mFogNum = 4;
    environmentArg.mIsRightEye = false;
    environmentArg.mLightSetNum = 0x33;
    environmentArg.mExtraCommandSize = 0;
    environmentArg.mHasLightCommands = true;
    mEnvironment.initialize(allocateAligned(environmentArg.calcBufferSize(), 16), &environmentArg);
    mEnvironment.mLightCommands->record();
    new (name) sead::SafeString((const char*)data_006C57E0);
    field<s32>(name, 0x8) = 0;
    field<s32>(name, 0xC) = 0;
    field<s32>(name, 0x10) = 32;
    field<s32>(name, 0x14) = 0;
    field<s32>(name, 0x20) = 0;
    field<u8>(name, 0x34) = 7;
    field<s32>(name, 0x18) = 0;
    field<s32>(name, 0x28) = 0;
    field<s32>(name, 0x1C) = 0;
    field<s32>(name, 0x24) = 0;
    field<s32>(name, 0x2C) = (s32)data_006F5988;
    field<u8>(name, 0x35) = 4;
    new ((void*)((s32)name + 0x3C)) sead::SafeString("cmn_eflight.bch");
    field<s32>(name, 0x44) = 0;
    field<s32>(name, 0x30) = (s32)"World/Environment/LightSet";
    field<s32>(name, 0x48) = 0;
    field<u8>(name, 0x37) = 1;
    field<u8>(name, 0x36) = 0xF;
    field<u8>(name, 0x4C) = 0;
    field<u8>(name, 0x38) = 1;
    ModelResource* modelResource = sModelResourceMgr->load((ModelLoadArg*)name);
    for (s32 k = 0; k < 2; k++) {
        EffectLight* effectLight_ = new EffectLight();
        field<s32>(this, safeIndex(k, 2) * 4 + 0xF9C) = (s32)effectLight_;
        ((EffectLight*)field<s32>(this, safeIndex(k, 2) * 4 + 0xF9C))->initialize(modelResource, NULL, 0);
    }
    void* transitions = operator new[](0xB00, NULL, 4);
    if (transitions) {
        s32 v19 = 0;
        m = 0x1F;
        mFreeLightSets = transitions;
        do {
            m--;
            field<s32>(transitions, v19 * 4) = (s32)((u8*)transitions + v19 * 4 + 0x54);
            v19 += 0x15;
        } while (m != 0);
        field<s32>(transitions, 0xA2C) = 0;
        mLightSetWork = transitions;
        mLightSets.setBuffer(32, (u8*)transitions + 0xA80);
    }
}

void Drawable::update(bool isForced)
{
    s32 isInView;
    s32 changeCount;
    u8 v = field<u8>(this, 0x9C);
    field<u8>(this, 0x9C) = 0;
    s32 v2 = field<s32>(this, 0x8C);
    if ((field<s32>(v2, 0x164) & 0x2000000) != 0) {
        s32 v3 = field<s32>(this, 0xA0);
        CullingMgr* sCullingMgr2 = sCullingMgr;
        s32 v4 = field<s32>(v2, 0x13C);
        u8 bufferIndex = sCullingMgr2->mBufferIndex;
        CullingBuffer* cullingBuffer = (CullingBuffer*)((u8*)sCullingMgr2 + (s16)bufferIndex * (s16)0x1707 * 4 + 0x10);
        if (!cullingBuffer->mParts.mIsDone) cullingBuffer = &sCullingMgr2->mBuffers[bufferIndex * -1 + 1];
        s32 num = cullingBuffer->mParts.mNum;
        PartCullingEntry* partCullingEntry = (u32)num > (u32)v4 ? &cullingBuffer->mParts.mEntries[v4] : cullingBuffer->mParts.mEntries;
        if (partCullingEntry->mIsUsed) {
            PartCullingEntry* partCullingEntry2 = (u32)num <= (u32)v4 ? cullingBuffer->mParts.mEntries : &cullingBuffer->mParts.mEntries[v4];
            bool* isPartHidden = partCullingEntry2->mIsPartHidden;
            if ((u32)partCullingEntry2->mPartNum > (u32)v3) isPartHidden = &isPartHidden[v3];
            if (*isPartHidden) {
                isInView = 0;
                goto L33;
            }
        }
    }
    isInView = 1;
L33:;
    s32 indices = field<s32>(this, 0x90);
    u16 v7 = field<u16>(indices, 0x0);
    s32 materialOffset = v7 * 0x11;
    s32 material = field<s32>(field<s32>(v2, 0x20), 0x0) + materialOffset * 0x14;
    if (isInView == 0) {
        if ((field<u16>(material, 0x0) & 128) == 0) goto L65;
    } else {
        u16 v10 = field<u16>(indices, 0x4);
        if ((field<u8>(field<s32>(v2, 0x28), (v10 >> 3)) & lsl(1, v10 & 7)) == 0) {
            if ((field<u16>(material, 0x0) & 128) == 0) goto L65;
        } else {
            field<u8>(this, 0x9C) = 1;
            s16 shaderIndex = field<s16>(material, 0x20);
            if ((s8)mLightSetIndex == shaderIndex) {
                if ((field<u16>(material, 0x0) & 128) == 0) goto L65;
            } else {
                mLightSetIndex = shaderIndex;
                bool isTranslucent = mIsTranslucent;
                s32 materialId = mMaterialId;
                mSortKey = shaderIndex & 0x1F | mShaderIndex << 5 | mMeshKey << 0xD | mPriority << 0x13 | (!isTranslucent ? isTranslucent : 1) << 0x1B | (mLayer & 3) << 0x1C;
                mMaterialSortKey = materialId;
                if ((field<u16>(material, 0x0) & 128) == 0) goto L65;
            }
        }
    }
    changeCount = field<s32>(material, 0x1C) + 1;
    field<s32>(material, 0x1C) = changeCount;
    if ((u32)changeCount >= 2) field<s32>(material, 0x1C) = 0;
    field<u16>(material, 0x0) &= ~128;
L65:;
    if (isForced || ((v == 0 ? 1 : 0) != 0 && field<u8>(this, 0x9C) != 0)) {
        u16 v13 = field<u16>(material, 0x0);
        if ((v13 & 1) != 0) field<u16>(material, 0x0) = v13 | 0x100;
    }
    vcall<void>(this, 0x14);
}

// While the screen fades, an event runs or the game stands still, the player's pad stays empty.
void PadMgr::update(s32 index)
{
    s32 v = (s32)((u8*)this + index * 4);
    if (index != 3) {
        bool v2 = sFaderMgr->isFading();
        if (!v2) {
            if (index != 1) {
                EventMgr* sEventMgr2 = sEventMgr;
                if (sEventMgr2 && sEventMgr2->mCurrent) goto L2E;
            }
            if (!sSceneMgr->mIsPaused || (index != 0 && index != 1)) goto L1B;
        }
    L2E:;
        s32 v4 = index * 0x19;
        sead::ControllerWrapperBase* controllerWrapperBase = (sead::ControllerWrapperBase*)((u8*)this + v4 * 16 + 0x10);
        controllerWrapperBase->unregister();
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (!sPlayerMgr2 || !sPlayerMgr2->keepsHeldButtons()) {
            controllerWrapperBase->setIdle();
        } else {
            s32 v9 = (s32)((u8*)this + v4 * 16 + 0x10);
            field<f32>(v9, 0x128) = 0.0f;
            field<f32>(v9, 0x12C) = 0.0f;
        }
        requestTouchReset(sWindowFocusMgr, index);
        goto L45;
    }
L1B:;
    if (field<s32>(v, 0x650) <= 1) {
        sead::ControllerMgr* sControllerMgr2 = sControllerMgr;
        mPads[index].registerWith(sControllerMgr2->mControllers.mPtrNum != 0 ? (sead::Controller*)*sControllerMgr2->mControllers.mPtrs : NULL, true);
    }
L45:;
    if (field<s32>(v, 0x650) > 0) mPauseFrames[index]--;
}

ActorProfile* ActorProfile::get(s32 id)
{
    return sActorProfiles[safeIndex(id, 0x280)];
}

void ActorProfile::loadModels(bool isAtOnce, s32 a2)
{
    s32 b1b8[20];
    s32 b50[11];
    sead::SafeString* safeString = getActorModelFileNames(mId);
    if (safeString) {
        s32 actorModelNum = getActorModelNum(mId);
        field<s32>(b50, 0x1C) = actorModelNum;
        if (actorModelNum != 0) {
            field<s32>(b1b8, 0x8) = 0;
            new (b1b8) sead::SafeString((const char*)data_006C57E0);
            field<s32>(b1b8, 0xC) = 0;
            field<s32>(b1b8, 0x10) = 32;
            field<s32>(b1b8, 0x14) = 0;
            field<s32>(b1b8, 0x1C) = 0;
            field<s32>(b1b8, 0x18) = 0;
            field<s32>(b1b8, 0x20) = 0;
            field<s32>(b1b8, 0x24) = 0;
            field<s32>(b1b8, 0x28) = 0;
            new ((void*)((s32)b1b8 + 0x2C)) sead::SafeString("World");
            field<u8>(b1b8, 0x34) = 7;
            field<u8>(b1b8, 0x35) = 4;
            field<s32>(b1b8, 0x40) = 0x19B38C;
            field<u8>(b1b8, 0x36) = 0;
            field<u8>(b1b8, 0x38) = 0;
            field<u8>(b1b8, 0x37) = 0;
            field<u8>(b1b8, 0x4C) = 1;
            field<s32>(b1b8, 0x44) = 0;
            field<s32>(b1b8, 0x3C) = (s32)data_006F5988;
            field<s32>(b1b8, 0x48) = 0;
            sead::FixedSafeString<256> string;
            s32 actorModelKind = getActorModelKind(mId);
            if (actorModelKind == 0) {
                field<u8>(b1b8, 0x35) = 2;
            } else if (actorModelKind == 1) {
                field<u8>(b1b8, 0x35) = 4;
            }
            if (isAtOnce) field<u8>(b1b8, 0x35) = 0xFF;
            field<s32>(b1b8, 0x44) = a2;
            s32 v = field<s32>(b50, 0x1C);
            s32 i = 0;
            field<u8>(b1b8, 0x37) = 0;
            if (v != 0) {
                do {
                    ModelResource** p = &mModelResources[i];
                    if (!*p) {
                        string.copy("Actor/");
                        const char* p2 = safeString->cstr();
                        const char* p3 = string.mStringTop;
                        s32 v2 = string.calcLength();
                        field<s32>(b50, 0x14) = v2;
                        s32 v3 = v2;
                        if (v3 < 0) v3 = 0;
                        s32 v4 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(p2))->calcLength();
                        s32 v5 = string.mBufferSize - v3;
                        if (v5 <= v4) v4 = v5 - 1;
                        if (v4 > 0) {
                            field<s32>(b50, 0x20) = (s32)&p3[v3];
                            const char* p4 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(p2))->cstr();
                            memcpy((void*)field<s32>(b50, 0x20), (void*)p4, v4);
                            s32 v8 = v3 + v4;
                            if (v8 > field<s32>(b50, 0x14)) ((char*)p3)[v8] = 0;
                        }
                        field<s32>(b50, 0x10) = (s32)string.mStringTop;
                        s32 v9 = string.calcLength();
                        field<s32>(b50, 0x14) = v9;
                        s32 v10 = v9;
                        if (v10 < 0) v10 = 0;
                        s32 v11 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(".bch"))->calcLength();
                        s32 v12 = string.mBufferSize - v10;
                        if (v12 <= v11) v11 = v12 - 1;
                        if (v11 > 0) {
                            field<s32>(b50, 0xC) = field<s32>(b50, 0x10) + v10;
                            const char* p5 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(".bch"))->cstr();
                            memcpy((void*)field<s32>(b50, 0xC), (void*)p5, v11);
                            s32 v15 = v10 + v11;
                            if (v15 > field<s32>(b50, 0x14)) field<u8>(field<s32>(b50, 0x10), v15) = 0;
                        }
                        s8 v16 = field<s8>(b1b8, 0x35);
                        field<s32>(b1b8, 0x40) = (s32)string.mStringTop;
                        if (v16 != -1) field<s32>(b1b8, 0x48) = (s32)sGameResourceMgr->findWorldFileDevice(string, v16);
                        *p = sModelResourceMgr->load((ModelLoadArg*)b1b8);
                    }
                    i++;
                    safeString = (sead::SafeString*)((u8*)safeString + 0x8);
                } while ((u32)i < (u32)field<s32>(b50, 0x1C));
            }
        }
    }
}

void LightTransition::calc()
{
    f32 x;
    if (mIsActive) {
        s32 frame = mFrame;
        s32 frameNum = mFrameNum;
        if ((u32)frameNum <= (u32)frame) {
            mIsActive = false;
        } else {
            s32 v = frameNum;
            s32 v2 = 0;
            if (v != v2) {
                v = frame + 1;
                v2 = 0;
            }
            mFrame = frame + 1;
            if (v == v2) {
                x = 0.0f;
            } else {
                if ((u32)frameNum > (u32)(frame + 1)) {
                    f32 rate = mRate;
                    x = rate / (1.0f - ((f32)(u32)(frame + 1) * rate - rate));
                    if (!(x > 1.0f)) goto L1F;
                }
                x = 1.0f;
            }
        L1F:;
            for (s32 i = 0; i < 6; i++) {
                LightSlot* slots = mSlots[safeIndex(i, 6)];
                if (slots && slots->mHasColor) {
                    LightSet* lightSet = slots->mLightSet;
                    if (lightSet) {
                        for (s32 j = 0; lightSet->mLights.mPtrNum > j; j++) {
                            ((u32)lightSet->mLights.mPtrNum > (u16)j ? (Light*)lightSet->mLights.unsafeAt((u16)j) : NULL)->lerp((Light*)field<s32>(lightSet->mLights.at(j), 0x6C), false, x);
                        }
                        slots->mColor.setLerp(slots->mColor, slots->mSecondColor, x);
                        LightSet* lightSet2 = slots->mLightSet;
                        lightSet2->mFlags |= 2;
                    }
                }
            }
        }
    }
    LightFollower* playerLights = mPlayerLights;
    if (playerLights) playerLights->calc();
    DarkLightFollower* darkLights = mDarkLights;
    if (darkLights) {
        darkLights->calc();
        if (field<u8>(this, 0x35) != 0) {
            LightSlot* slots2 = mSlots[3];
            if (slots2) {
                s32 level = darkLights->mLevel;
                if (level != 0) level = 1;
                slots2->mHasColor = level;
            }
        }
    }
}

void PartCuller::cull(ActorModel* model, s32 index)
{
    submit(model, index);
    PartCullingEntry* entry = (u32)mNum <= (u32)index ? mEntries : &mEntries[index];
    if (!entry->mIsUsed || !entry->mModel || entry->mIsReleased) return;
    entry->mLock.lock();
    entry->mModel->cullParts(&entry->mBounds, &entry->mVisibleRuns, &entry->mMatrix, this);
    for (s32 i = 0; entry->mPartNum > i; i++) {
        u8 isInView = entry->mVisibleRuns.mParts[i].mNum;
        *((u32)entry->mPartNum > (u32)i ? &entry->mIsPartHidden[i] : entry->mIsPartHidden) = isInView == 0 ? 1 : 0;
    }
    entry->mLock.unlock();
}

ShadowMgr* ShadowMgr::createInstance(sead::Heap* heap)
{
    ShadowMgr* shadowMgr;
    if (!sShadowMgr) {
        void* p = operator new[](0x154, heap, 4);
        if (!p) {
            sShadowMgrDisposer = (sead::IDisposer*)p;
            shadowMgr = NULL;
        } else {
            new (p) ShadowMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sShadowMgrDisposer = (sead::IDisposer*)p;
            field<s32>(p, 0x30) = 0;
            field<s32>(p, 0x34) = 0;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p + 0x38, (void*)&func_001B8DC4, 0x1C, 8);
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p + 0x118, (void*)&func_006874D4, 16, 2);
            field<s32>(p, 0x138) = 0;
            field<s32>(p, 0x13C) = 0;
            field<s32>(p, 0x140) = 0;
            field<s32>(p, 0x144) = 0;
            field<s32>(p, 0x148) = 0;
            field<s32>(p, 0x14C) = 0;
            field<u8>(p, 0x150) = 0;
            field<u8>(p, 0x151) = 0;
            field<s32>(p, 0x10) = 0;
            field<s32>(p, 0x14) = 0;
            field<s32>(p, 0x18) = 0;
            field<s32>(p, 0x1C) = 0;
            field<s32>(p, 0x20) = 0;
            field<s32>(p, 0x24) = 0;
            field<s32>(p, 0x28) = 0;
            shadowMgr = (ShadowMgr*)p;
            field<s32>(p, 0x2C) = 0;
            s32 i = 0;
            do {
                sead::OffsetListHead* offsetListHead = &shadowMgr->mVolumeLists[0];
                if ((u32)i < 2) offsetListHead = &offsetListHead[i];
                i++;
                offsetListHead->mOffset = 16;
            } while (i < 2);
            shadowMgr->initialize();
        }
        sShadowMgr = shadowMgr;
    }
    return sShadowMgr;
}

void ShadowMgr::initialize()
{
    s32 modelCreateArg[15];
    s32 bc8[20];
    f32 x;
    ActorModel* plane;
    field<s32>(bc8, 0x8) = 0;
    field<s32>(bc8, 0xC) = 0;
    field<s32>(bc8, 0x10) = 32;
    field<s32>(bc8, 0x14) = 0;
    field<s32>(bc8, 0x18) = 0;
    field<s32>(bc8, 0x1C) = 0;
    field<s32>(bc8, 0x20) = 0;
    field<s32>(bc8, 0x24) = 0;
    field<s32>(bc8, 0x28) = 0;
    new (bc8) sead::SafeString((const char*)data_006C57E0);
    field<s32>(bc8, 0x30) = (s32)"World";
    field<u8>(bc8, 0x34) = 7;
    field<s32>(bc8, 0x2C) = (s32)data_006F5988;
    field<u8>(bc8, 0x37) = 0;
    field<u8>(bc8, 0x38) = 0;
    new ((void*)((s32)bc8 + 0x3C)) sead::SafeString("Actor/ShadowCmn.bch");
    field<s32>(bc8, 0x44) = 0;
    field<s32>(bc8, 0x48) = 0;
    field<u8>(bc8, 0x35) = 2;
    field<u8>(bc8, 0x36) = 0xF;
    field<u8>(bc8, 0x4C) = 1;
    s32 i = 0;
    ModelResource* modelResource = sModelResourceMgr->load((ModelLoadArg*)bc8);
    do {
        if (i == 0) {
            sead::FormatFixedSafeString<32> string("%s_f", sShadowModelNames[0].cstr());
            mFrontModel = modelResource->findModel(string);
            new (((ModelCreateArg*)modelCreateArg)) sead::FormatFixedSafeString<32>("%s_b", sShadowModelNames[0].cstr());
            mBackModel = modelResource->findModel(*(sead::SafeString*)((ModelCreateArg*)modelCreateArg));
            mModels[0] = mFrontModel;
        } else {
            new (((ModelCreateArg*)modelCreateArg)) sead::FormatFixedSafeString<32>("%s", sShadowModelNames[i].cstr());
            mModels[safeIndex(i, 8)] = modelResource->findModel(*(sead::SafeString*)((ModelCreateArg*)modelCreateArg));
        }
        ShadowModelBounds* shadowModelBounds = &mModelBounds[safeIndex(i, 8)];
        ModelData* models = mModels[safeIndex(i, 8)];
        i++;
        shadowModelBounds->mBox = (sead::BoundBox3f*)&models->mBoundMin;
        f32 x29 = (models->mBoundMin.y + models->mBoundMax.y) * 0.5f;
        f32 x30 = (models->mBoundMin.z + models->mBoundMax.z) * 0.5f;
        shadowModelBounds->mCenter.x = (models->mBoundMin.x + models->mBoundMax.x) * 0.5f;
        shadowModelBounds->mCenter.y = x29;
        shadowModelBounds->mCenter.z = x30;
        sead::BoundBox3f* box = shadowModelBounds->mBox;
        f32 x31 = (box->mMax.y - box->mMin.y) * 0.5f;
        f32 x32 = (box->mMax.z - box->mMin.z) * 0.5f;
        shadowModelBounds->mHalfSize.x = (box->mMax.x - box->mMin.x) * 0.5f;
        shadowModelBounds->mHalfSize.y = x31;
        shadowModelBounds->mHalfSize.z = x32;
    } while (i < 5);
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelData = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 0;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 1;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelCreateArg)->mModelData = modelResource->findModel("plane");
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 1;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 1;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)modelCreateArg));
    mPlane = actorModel;
    actorModel->setPriority(0x72);
    mPlane->setVisible(false);
    H3dMaterialState* states = mPlane->mMaterialStates->mStates;
    states->mFlags |= 0x800;
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelData = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 0;
    new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 0;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 0;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    plane = mPlane;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 1;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 1;
    ((ModelCreateArg*)modelCreateArg)->mSource = plane;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 1;
    ActorModel* actorModel2 = createActorModel(((ModelCreateArg*)modelCreateArg));
    mPlane2 = actorModel2;
    actorModel2->setPriority(0x72);
    mPlane2->setMeshLayer(1);
    mPlane2->setVisible(false);
    H3dMaterialState* states2 = mPlane2->mMaterialStates->mStates;
    states2->mFlags |= 0x800;
    mFrontDrawable = new ShadowVolumeDrawable(this, mFrontModel, true, 0);
    mBackDrawable = new ShadowVolumeDrawable(this, mBackModel, false, 0);
    mFrontDrawable2 = new ShadowVolumeDrawable(this, mFrontModel, true, 1);
    mBackDrawable2 = new ShadowVolumeDrawable(this, mBackModel, false, 1);
    mIsInitialized = true;
}

void ShadowMgr::calc()
{
    if (mIsInitialized) {
        if ((data_0070BCD8 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070BCD8) != 0) {
            data_0074F7B8 = 16.0f;
            data_0074F7BC = 0.0f;
            data_0074F7C0 = 0.0f;
            data_0074F7C4 = 0.0f;
            data_0074F7C8 = 0.0f;
            data_0074F7CC = 16.0f;
            data_0074F7D0 = 0.0f;
            data_0074F7D4 = 0.0f;
            data_0074F7D8 = 0.0f;
            data_0074F7DC = 0.0f;
            data_0074F7E0 = 16.0f;
            data_0074F7E4 = -1.0f;
        }
        s32 i = 0;
        for (;;) {
            sead::OffsetListHead* offsetListHead = &mVolumeLists[safeIndex(i, 2)];
            s32 v = offsetListHead->mCount != 0 && !mIsHidden ? 1 : 0;
            ActorModel* actorModel = i == 0 ? mPlane : mPlane2;
            actorModel->setVisible(v);
            if (v != 0) {
                sead::Matrix34f* matrix34f = &sWorldRenderer->getCamera()->mInverseViewMatrix;
                actorModel->mFlags |= 0x40000000;
                multiplyMatrix(&actorModel->mMatrix, matrix34f, (sead::Matrix34f*)&data_0074F7B8);
                actorModel->updateMatrix();
            }
            if (i == 0) {
                Drawable* frontDrawable = mFrontDrawable;
                field<u8>(frontDrawable, 0x95) = v;
                WorldRenderer* sWorldRenderer2 = sWorldRenderer;
                if (v == 0) {
                    sWorldRenderer2->unregisterDrawable(frontDrawable, false);
                } else {
                    sWorldRenderer2->registerDrawable(frontDrawable, false);
                }
                Drawable* backDrawable = mBackDrawable;
                field<u8>(backDrawable, 0x95) = v;
                WorldRenderer* sWorldRenderer3 = sWorldRenderer;
                if (v == 0) {
                    sWorldRenderer3->unregisterDrawable(backDrawable, false);
                } else {
                    sWorldRenderer3->registerDrawable(backDrawable, false);
                }
                i = 1;
            } else {
                Drawable* frontDrawable2 = mFrontDrawable2;
                field<u8>(frontDrawable2, 0x95) = v;
                WorldRenderer* sWorldRenderer4 = sWorldRenderer;
                if (v == 0) {
                    sWorldRenderer4->unregisterDrawable(frontDrawable2, false);
                } else {
                    sWorldRenderer4->registerDrawable(frontDrawable2, false);
                }
                Drawable* backDrawable2 = mBackDrawable2;
                field<u8>(backDrawable2, 0x95) = v;
                WorldRenderer* sWorldRenderer5 = sWorldRenderer;
                if (v == 0) {
                    sWorldRenderer5->unregisterDrawable(backDrawable2, false);
                } else {
                    sWorldRenderer5->registerDrawable(backDrawable2, false);
                }
                i++;
                if (i >= 2) break;
            }
        }
        ColorSet* colorSet = &sSceneEnvMgr->mColorSet;
        mPlane->mMaterialStates->mStates->mBlendColor = field<s32>(colorSet->mShadowColors, 0x0);
        sead::Color4u8* shadowColors = colorSet->mShadowColors;
        H3dMaterialStates* materialStates = mPlane2->mMaterialStates;
        if ((u32)colorSet->mShadowColorNum > 1) shadowColors = (sead::Color4u8*)((u8*)shadowColors + 0x4);
        materialStates->mStates->mBlendColor = field<s32>(shadowColors, 0x0);
    }
}

void CullingMgr::initialize(sead::Heap* heap)
{
    sead::Heap* heap2;
    if (!heap) {
        heap2 = (sead::Heap*)1;
    } else {
        heap2 = sHeapMgr->setCurrentHeap(heap);
    }
    s32 i = 0;
    do {
        s32 v2 = i * 0x1707;
        i++;
        s32 v3 = (s32)((u8*)this + v2 * 4 + 0x10);
        field<s32>(v3, 0x80) = 0;
        field<u8>(v3, 0x7C) = 1;
        field<u8>(v3, 0x7D) = 0;
        field<s32>(v3, 0x160C) = 0;
        field<u8>(v3, 0x1608) = 1;
        field<u8>(v3, 0x1609) = 0;
    } while (i < 2);
    if ((u32)(s32)heap2 == (u32)1) return;
    sHeapMgr->setCurrentHeap(heap2);
}

// Whether the other thread is done with its buffer, so that a new frame can be given to it.
bool CullingMgr::beginFrame(Frustum* frustum, bool isThreaded)
{
    mFrame = (s32)mFrame + 1;
    memcpy(&mFrustum, frustum, 0x7C);
    mIsThreaded = isThreaded;
    if (!isThreaded) {
        field<s32>(this, (s16)mBufferIndex * (s16)0x1707 * 4 + 0x5C28) = mFrame;
        void* buffer = (u8*)this + (s16)mBufferIndex * (s16)0x1707 * 4 + 0x10;
        memcpy(buffer, frustum, 0x7C);
        s32 i = 0;
        if (field<s32>(buffer, 0x80) > 0) {
            do {
                s32 v5 = field<s32>(buffer, 0x80);
                s32 v6 = (s32)((u8*)buffer + 0x80);
                s32 num = v5;
                s32 v8 = i;
                if ((u32)num > (u32)v8) {
                    v5 = field<s32>(v6, 0x8);
                    v6 = i * 7;
                }
                i++;
                field<s32>((u32)num > (u32)v8 ? v5 + (v6 << 4) : field<s32>(v6, 0x8), 0x4C) = 0;
            } while (field<s32>(buffer, 0x80) > i);
        }
        memcpy((u8*)buffer + 0x158C, frustum, 0x7C);
        return true;
    }
    mIndexLock.lock();
    if (mBuffers[0].mFrame <= mBuffers[1].mFrame) {
        mBufferIndex = 1;
    } else {
        mBufferIndex = 0;
    }
    mIndexLock.unlock();
    s32 v15 = (s16)(1 - mBufferIndex) * (s16)0x1707;
    s32 v16 = (s32)((u8*)this + v15 * 4 + 0x10);
    if (field<u8>(v16, 0x7C) == 0 || field<u8>(v16, 0x1608) == 0) return false;
    void* otherBuffer = (u8*)this + v15 * 4 + 0x10;
    memcpy(otherBuffer, frustum, 0x7C);
    if (&mEntryLock) mEntryLock.lock();
    s32 j = 0;
    if (field<s32>(otherBuffer, 0x80) > 0) {
        do {
            s32 v21 = field<s32>(otherBuffer, 0x80);
            s32 v22 = (s32)((u8*)otherBuffer + 0x80);
            s32 v23 = v21;
            s32 otherNum = j;
            if ((u32)v23 > (u32)otherNum) {
                v21 = field<s32>(v22, 0x8);
                v22 = j * 7;
            }
            j++;
            field<s32>((u32)v23 > (u32)otherNum ? v21 + (v22 << 4) : field<s32>(v22, 0x8), 0x4C) = 0;
        } while (field<s32>(otherBuffer, 0x80) > j);
    }
    if (&mEntryLock) mEntryLock.unlock();
    memcpy((u8*)otherBuffer + 0x158C, frustum, 0x7C);
    return true;
}

// For the other thread; cullParts does the work at once.
void CullingMgr::submitParts(ActorModel* model, s32 index)
{
    s32 bufferIndex = mBufferIndex;
    if (mIsThreaded) bufferIndex = 1 - bufferIndex;
    CullingBuffer* cullingBuffer = &mBuffers[bufferIndex];
    if (!cullingBuffer->mParts.mIsDone || !cullingBuffer->mModels.mIsDone) return;
    cullingBuffer->mParts.submit(model, index);
}

void CullingMgr::createInstance(sead::Heap* heap)
{
    if (!sCullingMgr) {
        void* p = operator new[](0xB908, heap, 4);
        void* p2 = p;
        if (!p2) {
            sCullingMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) CullingMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sCullingMgrDisposer = (sead::IDisposer*)p;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p2 + 0x10, (void*)&func_002334E0, 0x5C1C, 2);
            field<u8>(p2, 0xB848) = 1;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p2 + 0xB864, (void*)&func_00421450, 16, 6);
            field<u8>(p2, 0xB8C4) = 1;
            field<u8>(p2, 0xB8C5) = 4;
            field<s32>(p2, 0xB8C8) = 0;
            new ((u8*)p2 + 0xB8CC) sead::CriticalSection();
            new ((u8*)p2 + 0xB8E8) sead::CriticalSection();
            p = p2;
            field<u8>(p, 0xB904) = 1;
        }
        sCullingMgr = (CullingMgr*)p;
    }
}

void CullingMgr::cullParts(ActorModel* model, s32 index)
{
    ((PartCuller*)((u8*)this + (s16)mBufferIndex * (s16)0x1707 * 4 + 0x10))->cull(model, index);
}

// For the other thread; cullModel does the work at once.
void CullingMgr::submitModel(ActorModel* model, s32 index)
{
    s32 bufferIndex = mBufferIndex;
    if (mIsThreaded) bufferIndex = 1 - bufferIndex;
    CullingBuffer* cullingBuffer = &mBuffers[bufferIndex];
    if (!cullingBuffer->mParts.mIsDone || !cullingBuffer->mModels.mIsDone) return;
    cullingBuffer->mModels.submit(model, index);
}

void CullingMgr::cullModel(ActorModel* model, s32 index)
{
    ModelCuller* culler = &mBuffers[mBufferIndex].mModels;
    culler->submit(model, index);
    ModelCullingEntry* entry = (u32)culler->mNum > (u32)index ? &culler->mEntries[index] : culler->mEntries;
    if (entry->mIsUsed && entry->mModel && !entry->mIsReleased) {
        (u8&)entry->mIsHidden = entry->mModel->isInFrustum(&entry->mMatrix, &culler->mFrustum) ^ 1;
    }
}

CullingBuffer::CullingBuffer()
{
    __aeabi_vec_ctor_nocookie_nodtor((void*)mParts.mFrustum.mPlanes, (void*)&func_00421450, 16, 6);
    mParts.mFrustum.mHasBox = true;
    mParts.mFrustum.mPlaneNum = 4;
    mParts.mNum = 0;
    mParts.mMax = 0x30;
    mParts.mEntries = NULL;
    if ((s32)((u8*)this + 0x8C) != 0) mParts.mEntries = (PartCullingEntry*)((u8*)this + 0x8C);
    __aeabi_vec_ctor_nocookie_nodtor((u8*)this + 0x8C, (void*)&func_001B80C0, 0x70, 0x30);
    __aeabi_vec_ctor_nocookie_nodtor((void*)mModels.mFrustum.mPlanes, (void*)&func_00421450, 16, 6);
    mModels.mFrustum.mHasBox = true;
    mModels.mFrustum.mPlaneNum = 4;
    mModels.mNum = 0;
    mModels.mMax = 0x140;
    mModels.mEntries = NULL;
    if ((s32)((u8*)this + 0x1618) != 0) mModels.mEntries = (ModelCullingEntry*)((u8*)this + 0x1618);
    __aeabi_vec_ctor_nocookie_nodtor((u8*)this + 0x1618, (void*)&func_003A40D0, 0x38, 0x140);
    mFrame = 0;
}

CullingBuffer::~CullingBuffer()
{
    __aeabi_vec_dtor((u8*)this + 0x8C, (void*)&func_001B8100, 0x70, 0x30);
}

s32 CullingMgr::registerParts(ActorModel* model, sead::Heap* heap, sead::Heap* secondHeap)
{
    sead::Heap* restoredHeap;
    sead::Heap* heap3;
    s32 max;
    s32 newNum;
    sead::Heap* previousHeap;
    s32 index = -1;
    if (!heap) {
        previousHeap = (sead::Heap*)1;
    } else {
        previousHeap = sHeapMgr->setCurrentHeap(heap);
    }
    s32 i = 0;
L2E:;
    for (;;) {
        heap3 = heap;
        for (;;) {
            s32 j = 0;
            CullingBuffer* cullingBuffer = &mBuffers[i];
            s32 num = cullingBuffer->mParts.mNum;
            if (num > 0) {
                PartCullingEntry* entries = cullingBuffer->mParts.mEntries;
                s32 num2 = cullingBuffer->mParts.mNum;
                for (;;) {
                    PartCullingEntry* partCullingEntry = (u32)num2 > (u32)j ? &entries[j] : entries;
                    if (!partCullingEntry->mIsUsed) break;
                    j++;
                    if (num2 <= j) goto L27;
                }
                if (j != -1) goto L32;
            }
        L27:;
            max = cullingBuffer->mParts.mMax;
            newNum = num < max ? num + 1 : num;
            j = newNum - 1;
            if (num < max) cullingBuffer->mParts.mNum = newNum;
        L32:;
            PartCullingEntry* partCullingEntry2 = (u32)cullingBuffer->mParts.mNum <= (u32)j ? cullingBuffer->mParts.mEntries : &cullingBuffer->mParts.mEntries[j];
            partCullingEntry2->mLock.lock();
            if (partCullingEntry2->mIsReleased) {
                partCullingEntry2->mIsReleased = false;
                partCullingEntry2->mModel = NULL;
                if (partCullingEntry2->mIsPartHidden) {
                    partCullingEntry2->mPartNum = 0;
                    partCullingEntry2->mIsPartHidden = NULL;
                    partCullingEntry2->mPartNumMax = 0;
                }
                partCullingEntry2->mBounds.mParts = NULL;
                partCullingEntry2->mBounds.mPartNum = 0;
                partCullingEntry2->mVisibleRuns.mParts = NULL;
                partCullingEntry2->mVisibleRuns.mPartNum = 0;
            }
            createPartArrays(model->mModelData, &partCullingEntry2->mBounds, &partCullingEntry2->mVisibleRuns, heap3, heap3);
            s32 partNum2_ = partCullingEntry2->mVisibleRuns.mPartNum;
            void* isPartHidden = operator new[](partNum2_, heap3, 4);
            if (partNum2_ > 0 && isPartHidden) {
                partCullingEntry2->mIsPartHidden = (bool*)isPartHidden;
                partCullingEntry2->mPartNum = 0;
                partCullingEntry2->mPartNumMax = partNum2_;
            }
            if ((u32)partCullingEntry2->mPartNumMax >= (u32)partNum2_) partCullingEntry2->mPartNum = partNum2_;
            s32 partNum2 = partCullingEntry2->mPartNum;
            if (partNum2 > 0) {
                s32 v10 = partNum2 & 1;
                s32 v11 = 0;
                if (v10 == 1) {
                    v11 = 1;
                    *partCullingEntry2->mIsPartHidden = false;
                }
                while (partCullingEntry2->mPartNum > v10) {
                    v10 += 2;
                    partCullingEntry2->mIsPartHidden[v11] = false;
                    partCullingEntry2->mIsPartHidden[v11 + 1] = false;
                    v11 += 2;
                }
            }
            partCullingEntry2->mIsUsed = true;
            partCullingEntry2->mModel = model;
            partCullingEntry2->mIsReleased = false;
            partCullingEntry2->mLock.unlock();
            if (index < 0) index = j;
            i++;
            if (i >= 2) break;
            if (i == 0) goto L2E;
            heap3 = secondHeap;
        }
        restoredHeap = previousHeap;
        if ((u32)(s32)restoredHeap != (u32)1) {
        L8A:;
            sHeapMgr->setCurrentHeap(restoredHeap);
        }
        return index;
    }
    restoredHeap = previousHeap;
    if ((u32)(s32)restoredHeap != (u32)1) goto L8A;
    return index;
}

void CullingMgr::request()
{
    s32 bufferIndex = mBufferIndex;
    if (mIsThreaded) bufferIndex = 1 - bufferIndex;
    CullingBuffer* cullingBuffer = &mBuffers[bufferIndex];
    cullingBuffer->mParts.mIsDone = false;
    cullingBuffer->mParts.mIsRequested = true;
    cullingBuffer->mModels.mIsDone = false;
    cullingBuffer->mModels.mIsRequested = true;
}

void loadModelsOfProfiles(s32 kind)
{
    sead::TickSpan tickSpan;
    sead::TickTime tickTime;
    for (s32 i = 0; i < 0x280; i++) {
        if (getActorModelKind(i) == kind) {
            ActorProfile* actorProfile = ActorProfile::get(i);
            if (actorProfile) actorProfile->loadModels(false, 0);
        }
    }
    getTimeSince(&tickSpan, &tickTime);
}

u32* writeCameraFog(StereoRenderCamera* camera, u32* commands)
{
    if (camera->mIsFogDirty) camera->mIsFogDirty = false;
    s32 isFogEnabled = camera->mIsFogEnabled;
    bool isFogZFlipped = camera->mIsFogZFlipped;
    if (isFogEnabled != 0) isFogEnabled = 5;
    if (isFogZFlipped) isFogZFlipped = true;
    *commands = isFogEnabled | isFogZFlipped << 16;
    commands[1] = 0x500E0;
    commands[2] = field<s32>(camera, 0x2CE) & 0xFFFFFF;
    commands[3] = 0xF00E1;
    u32* p = &commands[4];
    if (camera->mIsFogEnabled) {
        memcpy(p, (void*)camera->mFogTableCommands, 0x210);
        p = &p[132];
    }
    return p;
}

bool ModelGroundColors::update(bool isAtOnce)
{
    sead::Color4u8* materialColors;
    sead::Color4u8* materialColors2;
    f32 x;
    s32 v = 0;
    s32 v2 = v;
    SceneEnvMgr* sSceneEnvMgr2 = sSceneEnvMgr;
    s32 v3 = v;
    do {
        ModelColorTransition* modelColorTransition = &mColors[safeIndex(v2, 2)];
        s8 nextColor = modelColorTransition->mNextColor;
        if (modelColorTransition->mColor != nextColor && nextColor >= 0) {
            modelColorTransition->mColor = nextColor;
            modelColorTransition->mNextColor = -1;
            s32 sModelColorTransitionFrames2 = sModelColorTransitionFrames;
            modelColorTransition->mTimer.mDuration = sModelColorTransitionFrames2;
            if (sModelColorTransitionFrames2 == 0) {
                modelColorTransition->mTimer.mRate = 0.0f;
            } else {
                modelColorTransition->mTimer.mRate = 1.0f / (f32)(u32)sModelColorTransitionFrames2;
            }
            modelColorTransition->mTimer.mTime = 0;
        }
        if (isAtOnce) {
            modelColorTransition->mTimer.mDuration = 1;
            modelColorTransition->mTimer.mRate = 1.0f;
            modelColorTransition->mTimer.mTime = 0;
        }
        u32 time = modelColorTransition->mTimer.mTime;
        u32 duration = modelColorTransition->mTimer.mDuration;
        if (duration <= time) {
            if ((u8)modelColorTransition->mColor == 0) modelColorTransition->mIsDefault = true;
        } else {
            u32 v4 = duration;
            s32 v5 = 0;
            if ((s32)v4 != v5) {
                v4 = (s32)time + 1;
                v5 = 0;
            }
            modelColorTransition->mTimer.mTime = (s32)time + 1;
            if ((s32)v4 == v5) {
                x = 0.0f;
            } else {
                if (duration > (s32)time + 1) {
                    f32 rate = modelColorTransition->mTimer.mRate;
                    x = rate / (1.0f - ((f32)(u32)((s32)time + 1) * rate - rate));
                    if (x <= 1.0f) goto L45;
                }
                x = 1.0f;
            }
        L45:;
            s8 color = modelColorTransition->mColor;
            if (v2 == 0) {
                if ((u32)sSceneEnvMgr2->mColorSet.mMaterialColorNum <= (u32)color) {
                    materialColors2 = sSceneEnvMgr2->mColorSet.mMaterialColors;
                    goto L4E;
                }
                materialColors = sSceneEnvMgr2->mColorSet.mMaterialColors;
            } else {
                if ((u32)sSceneEnvMgr2->mColorSet.mShadeColorNum <= (u32)color) {
                    materialColors2 = sSceneEnvMgr2->mColorSet.mShadeColors;
                    goto L4E;
                }
                materialColors = sSceneEnvMgr2->mColorSet.mShadeColors;
            }
            materialColors2 = &materialColors[color];
        L4E:;
            u8 r = modelColorTransition->mValue.r;
            v = 1;
            modelColorTransition->mValue.r = toInt((f32)r + (f32)(materialColors2->r - r) * x);
            u8 g = modelColorTransition->mValue.g;
            modelColorTransition->mValue.g = toInt((f32)g + (f32)(materialColors2->g - g) * x);
            u8 b = modelColorTransition->mValue.b;
            modelColorTransition->mValue.b = toInt((f32)b + (f32)(materialColors2->b - b) * x);
            modelColorTransition->mIsDefault = v3;
        }
        v2++;
    } while (v2 < 2);
    return v;
}

void EffectLight::initialize(ModelResource* resource, sead::Heap* heap, s32 a3)
{
    LightSet* sources;
    LightSet** ptrNum;
    LightSet** p;
    s32 v5;
    mSources->load(resource, heap, a3);
    s32 v3 = 0;
    s32 v4 = v3;
    do {
        mLightIndices[v3] = -1;
        v4 += 2;
        mLightIndices[v3 + 1] = -1;
        v3 += 2;
    } while (v4 < 16);
    s32 i = 0;
L13:;
    for (;;) {
        s32 j = 0;
        EffectLightInfo* effectLightInfo = &sEffectLightInfos[i];
        for (;;) {
            sources = mSources;
            ptrNum = (LightSet**)sources->mLights.mPtrNum;
            p = ptrNum;
            v5 = j;
            if ((s32)p > v5) {
                if ((u32)(s32)p > (u32)v5) ptrNum = sources->mLights.ptrs();
                bool v6 = effectLightInfo->mName.isEqual((const char*)((u32)(s32)p > (u32)v5 ? ptrNum[j] : NULL)->mLights.mPtrNum);
                s32 v7 = v6 ? 1 : 0;
                if (v7 != 0) break;
                j++;
                continue;
            }
            mLightIndices[safeIndex(i, 16)] = 0;
        L4F:;
            i++;
            if (i < 16) goto L13;
            goto L52;
        }
        mLightIndices[safeIndex(i, 16)] = j;
        goto L4F;
    }
L52:;
    LightSet* sources2 = mSources;
    s8 lightIndices = mLightIndices[7];
    LightSet* lightSet = sources2->mLights.at(lightIndices);
    sFireLightAttenuationStart = field<f32>(lightSet, 0x54);
    sFireLightAttenuationEnd = field<f32>(lightSet, 0x58);
    mLights->clear();
    LightSet* sources3 = mSources;
    mLights->add(heap, a3, sources3->mLights.mPtrNum != 0 ? (Light*)*sources3->mLights.ptrs() : NULL)->mIsEnabled = true;
    LightSet* lights = mLights;
    lights->mFlags &= ~1;
    mStateMachine.change(0);
    mIsInitialized = true;
}

// Only if it began in this frame or the one before.
void EffectLight::turnOffIfNew()
{
    if ((s32)mStateMachine.mTimer <= 1) mIsOff = true;
}

void EffectLight::enterSleep()
{
    mKind = (EffectLightKind)255;
    mOwnerId = 0;
    LightSet* lights = mLights;
    field<u8>(lights->mLights.at(0), 0x29) = 0;
    LightSet* sources = mSources;
    LightSet* lights2 = mLights;
    s8 lightIndices = mLightIndices[0];
    (lights2->mLights.mPtrNum != 0 ? (Light*)*lights2->mLights.ptrs() : NULL)->fadeOut((Light*)field<s32>(sources->mLights.at(lightIndices), 0x6C), true, 1.0f);
    mIsOff = true;
    mSpread = 0.0f;
}

// With several targets the light goes to the middle of them and reaches farther the more they are apart.
void EffectLight::calc()
{
    sead::Vector3f center;
    f32 x;
    f32 z;
    f32 y;
    if (mIsInitialized) {
        if (mIsApplied) mIsOff = false;
        mStateMachine.execute();
        EffectLightKind kind = mKind;
        if ((kind == cEffectLightKind_RodFire || kind == cEffectLightKind_RodFireSnow) && mStateMachine.mState >= 1) {
            s32 targetNum = mTargets.mPtrNum;
            if (targetNum != 0) {
                f32 distance = 0.0f;
                center = *&sead::Vector3f::zero;
                for (s32 i = 0; i < targetNum; i++) {
                    center.setAdd(center, *((u32)mTargets.mPtrNum > (u32)i ? (sead::Vector3f*)mTargets.mPtrs[i] : NULL));
                }
                if (targetNum > 1) {
                    center.setMul(center, 1.0f / (f32)targetNum);
                    void* p = mTargets.mPtrNum != 0 ? *mTargets.mPtrs : NULL;
                    f32 x14 = center.x - field<f32>(p, 0x0);
                    f32 x15 = center.y - field<f32>(p, 0x4);
                    f32 x16 = center.z - field<f32>(p, 0x8);
                    distance = __builtin_sqrtf(x14 * x14 + x15 * x15 + x16 * x16);
                }
                f32 x17 = mPosition.x;
                mPosition.x = x17 + (center.x - x17) * 0.07f;
                y = mPosition.y;
                mPosition.y = y + (center.y - y) * 0.07f;
                z = mPosition.z;
                mPosition.z = z + (center.z - z) * 0.07f;
                f32 spread = mSpread;
                f32 x18 = spread + (distance - spread) * 0.07f;
                mSpread = x18;
                LightSet* lights = mLights;
                LightSet* lightSet = lights->mLights.at(0);
                field<f32>(lightSet, 0x54) = x18 + sFireLightAttenuationStart;
                field<f32>(lightSet, 0x58) = mSpread + sFireLightAttenuationEnd;
            }
        }
        mIsSetByEffect = false;
        mTargets.mPtrNum = 0;
    }
}

bool EffectLight::apply(RenderEnvironment* environment, s32 lightSetIndex, s32 lightIndex, sead::Matrix34f* leftView, sead::Matrix34f* rightView)
{
    s32 b1c[4];
    s32 isInitialized = mIsInitialized;
    if (isInitialized != 0) {
        if (mIsOff || (u8)mStateMachine.mState != 0) {
            RenderLightSet* lightSets = environment->mLightSets;
            s32 v = lightSetIndex * 0xF + (lightSetIndex << 6);
            field<u8>(lightSets, v * 8) |= 1;
            LightSet* lights = mLights;
            s32 v2 = lights->mLights.mPtrNum;
            if (v2 != 0) lights = *lights->mLights.ptrs();
            if (v2 == 0) lights = NULL;
            field<s32>(b1c, 0x0) = (s32)leftView;
            field<s32>(b1c, 0x4) = (s32)rightView;
            field<s32>(b1c, 0x8) = 1;
            ((Light*)lights)->apply(lightSetIndex, environment, lightIndex, &mPosition, (sead::Matrix34f*)field<s32>(b1c, 0x0), (sead::Matrix34f*)field<s32>(b1c, 0x4), field<s32>(b1c, 0x8));
            mIsApplied = true;
        }
        LightSet* lights2 = mLights;
        isInitialized = field<u8>(lights2->mLights.at(0), 0x29);
        if (isInitialized != 0) isInitialized = 1;
    }
    return isInitialized;
}

// Its states: sleep, fade in, loop, fade out and manual.
EffectLight::EffectLight()
    : mSources(new LightSet()), mLights(new LightSet())
{
    mKind = (EffectLightKind)255;
    mStateMachine.mOwner = NULL;
    mOwnerId = 0;
    mPosition = *&sead::Vector3f::zero;
    mTargets.mPtrNum = 0;
    mTargets.mPtrNumMax = 0;
    mTargets.mPtrs = NULL;
    mTargets.setBuffer(4, (void*)mTargetBuffer);
    mSpread = 0.0f;
    mIsInitialized = false;
    mIsOff = true;
    mIsSetByEffect = false;
    mIsApplied = false;
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(0, "cState_Sleep", &EffectLight::enterSleep, &EffectLight::turnOffIfNew, NULL);
    mStateMachine.registerState(1, "cState_FadeIn", &EffectLight::enterFadeIn, &EffectLight::executeFadeIn, NULL);
    mStateMachine.registerState(2, "cState_Loop", &EffectLight::enterLoop, &EffectLight::executeLoop, NULL);
    mStateMachine.registerState(3, "cState_FadeOut", &EffectLight::enterFadeOut, &EffectLight::executeFadeOut, NULL);
    mStateMachine.registerState(4, "cState_Manual", &EffectLight::enterManual, &EffectLight::executeManual, NULL);
}

FilterMgr* FilterMgr::createInstance(sead::Heap* heap)
{
    if (!sFilterMgr) {
        void* p = operator new[](0x60, heap, 4);
        void* p2 = p;
        if (!p2) {
            sFilterMgrDisposer = (sead::IDisposer*)p2;
            p2 = NULL;
        } else {
            new (p) FilterMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sFilterMgrDisposer = (sead::IDisposer*)p;
            field<s32>(p2, 0x10) = 0;
            field<s32>(p2, 0x1C) = 0;
            field<s32>(p2, 0x20) = 0;
            field<u8>(p2, 0x5C) = 0;
            field<u8>(p2, 0x5D) = 0;
            field<s32>(p2, 0x10) = (s32)new GlassFilter();
            ((GlassFilter*)field<s32>(p2, 0x10))->load("Environment/GlassFilter.bch", NULL);
            s32 v6 = field<s32>(p2, 0x10);
            field<u8>(v6, 0x14) = sGlassFilterColor[3];
            field<u8>(v6, 0x15) = sGlassFilterColor[2];
            field<u8>(v6, 0x16) = sGlassFilterColor[1];
            field<u8>(v6, 0x17) = sGlassFilterColor[0];
            field<s32>(p2, 0x58) = (s32)sead::ExpHeap::tryCreate(0x1E000, sead::SafeString("PEFilter"), NULL, 1, false);
            field<s32>(p2, 0x14) = 0;
            field<s32>(p2, 0x18) = 0;
        }
        sFilterMgr = (FilterMgr*)p2;
    }
    return sFilterMgr;
}

void FilterMgr::calc()
{
    if (mIsGlassFilterOff) hideGlassFilter();
    mGlassFilter->calc();
    for (s32 i = 0; i < 2; i++) {
        GlassFilter** p = &mExtraFilters[safeIndex(i, 2)];
        if (*p) mExtraFilters[safeIndex(i, 2)]->calc();
    }
}

void LightSet::apply(s32 lightSetIndex, s32 firstLight, RenderEnvironment* environment, sead::Vector3f* position, sead::Matrix34f* view, bool isEnabled)
{
    s32 v2;
    s32 v = firstLight;
    for (s32 i = 0; mLights.mPtrNum > i; i++) {
        if (!isEnabled) {
            v2 = 0;
        } else {
            v2 = mFlags & 1;
            if (v2 != 0) v2 = 1;
        }
        s32 v3 = mLights.mPtrNum;
        s32 v4 = i;
        if ((u32)v3 > (u32)v4) firstLight = (s32)mLights.ptrs();
        Light* light = (u32)v3 > (u32)v4 ? (Light*)field<s32>(firstLight, i * 4) : NULL;
        s32 v5 = light->mIsEnabled ? 1 : 0;
        s32 v6 = (u16)(v + i);
        light->mIsEnabled = (v2 != 0 ? 1 : 0) & v5;
        light->mPosition = *position;
        light->writeSettings(environment, (u16)lightSetIndex, v6);
        light->writePosition(environment, (u16)lightSetIndex, v6, view);
        light->mIsEnabled = v5;
    }
}

Light* LightSet::add(sead::Heap* heap, s32 a2, Light* source)
{
    Light* p2;
    p2 = new (heap, 4) Light();
    mLights.pushBack((LightSet*)p2);
    field<s32>(p2, 0x6C) = (s32)source;
    memcpy(p2, source, 0x6C);
    LightType type = source->mType;
    if (type == cLightType_Point || type == cLightType_Spot) mFlags |= 4;
    return p2;
}

void LightSet::clear()
{
    mFlags &= ~1;
    mResource = NULL;
    mLights.mPtrNum = 0;
}

void LightSet::load(ModelResource* resource, sead::Heap* heap, s32 a3)
{
    mResource = resource;
    u16 lightNum = resource->mH3dResource->mContents->mLightNum;
    for (s32 i = 0; i < lightNum; i++) {
        Light* lights = resource->mH3dResource->mContents->mLights[i];
        if ((lights->mType & 8) != 0) {
            bindLightLuts(lights, sModelResourceMgr->mSecondResource->mH3dResource);
            Light* p = new (heap, 4) Light();
            mLights.pushBack((LightSet*)p);
            field<s32>(p, 0x6C) = (s32)lights;
            memcpy(p, lights, 0x6C);
            LightType type = lights->mType;
            if (type == cLightType_Point || type == cLightType_Spot) mFlags |= 4;
        }
    }
    mFlags |= 1;
}

void LightSet::apply(s32 lightSetIndex, s32 firstLight, RenderEnvironment* environment, sead::Vector3f* position, sead::Matrix34f* leftView, sead::Matrix34f* rightView, bool isEnabled)
{
    s32 v;
    for (s32 i = 0; mLights.mPtrNum > i; i++) {
        if (!isEnabled) {
            v = 0;
        } else {
            v = mFlags & 1;
            if (v != 0) v = 1;
        }
        LightSet* lightSet = mLights.at(i);
        u8 v2 = field<u8>(lightSet, 0x29);
        s32 v3 = v2 != 0 ? 1 : 0;
        s32 v4 = (u16)(firstLight + i);
        field<u8>(lightSet, 0x29) = (v != 0 ? 1 : 0) & v3;
        copy<3>(&lightSet->mLightBuffer[4], position);
        ((Light*)lightSet)->writeSettings(environment, (u16)lightSetIndex, v4);
        ((Light*)lightSet)->writePositions(environment, (u16)lightSetIndex, v4, leftView, rightView);
        field<u8>(lightSet, 0x29) = v3;
    }
}

LightSet::LightSet()
{
    mLights.mPtrNum = 0;
    mLights.mPtrNumMax = 0;
    mLights.ptrs() = NULL;
    ((sead::PtrArrayImpl*)this)->setBuffer(16, (void*)mLightBuffer);
    mResource = NULL;
    mFlags = 2;
    unk51 = 0;
}

void SceneEnvMgr::loadCommon()
{
    GameLoadArg gameLoadArg;
    gameLoadArg.mInstanceHeap = NULL;
    new (&gameLoadArg) sead::SafeString((const char*)data_006C57E0);
    gameLoadArg.mLoadDataHeap = NULL;
    gameLoadArg.mInstanceAlignment = 32;
    gameLoadArg.mLoadDataBufferSize = 0;
    gameLoadArg.mLoadDataAlignment = 0;
    gameLoadArg.mLoadDataBuffer = NULL;
    gameLoadArg.mFactory = NULL;
    gameLoadArg.mDevice = NULL;
    gameLoadArg.mDivSize = 0;
    new (&gameLoadArg.mFolder) sead::SafeString("World");
    gameLoadArg.mLevel = 7;
    gameLoadArg.mArchive = 4;
    gameLoadArg.unk36 = 0;
    gameLoadArg.mCopiesData = false;
    gameLoadArg.mArchive = 0xFF;
    gameLoadArg.mPath.mStringTop = "Byaml/SceneEnv.byaml";
    gameLoadArg.mIsUnlisted = true;
    mByaml = sGameResourceMgr->load(&gameLoadArg);
    loadScopeEnv(cSceneEnvScope_Common, "Common");
    loadEnvs(cSceneEnvScope_Common, "Common_SW");
}

void SceneEnvMgr::createInstance(sead::Heap* heap)
{
    if (!sSceneEnvMgr) {
        void* p = operator new[](0x7CDC, heap, 4);
        void* p2 = p;
        if (!p2) {
            sSceneEnvMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) SceneEnvMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sSceneEnvMgrDisposer = (sead::IDisposer*)p;
            new (p2) SceneEnvMgr();
            p = p2;
        }
        sSceneEnvMgr = (SceneEnvMgr*)p;
    }
}

SceneEnvMgr::SceneEnvMgr()
    : mAreaEnvNum(0),
      mAreaEnvNumMax(10),
      mAreaEnvs(mAreaEnvBuffer),
      mSwitchedEnvNum(0),
      mSwitchedEnvNumMax(10),
      mSwitchedEnvs(mSwitchedEnvBuffer),
      mByaml(NULL),
      mAreaEnvIndex(-1),
      mChangeFrameNum(1),
      mOrderNum(0),
      mOrderNumMax(10),
      mOrder(mOrderBuffer),
      mDarkEnv(NULL)
{
    mScopeEnvs[0] = new SceneEnv();
    mScopeEnvs[1] = new SceneEnv();
    mScopeEnvs[2] = new StageSceneEnv;
    for (s32 i = 0; i < 3; i++) mActiveEnvs[i] = NULL;
    FilterMgr::createInstance(NULL);
    loadCommon();
}

void DefaultShaderMgr::createInstance(sead::Heap* heap)
{
    if (!sDefaultShaderMgr) {
        void* p = operator new[](0x37CA0, heap, 4);
        void* p2 = p;
        if (!p2) {
            sDefaultShaderMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) DefaultShaderMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sDefaultShaderMgrDisposer = (sead::IDisposer*)p;
            new (p2) DefaultShaderMgr();
            p = p2;
        }
        sDefaultShaderMgr = (DefaultShaderMgr*)p;
    }
}

static void initSymbol(nn::gr::BindSymbol* symbol)
{
    symbol->mShaderType = 0;
    symbol->mSymbolType = 2;
    symbol->mStart = 0xFF;
    symbol->mEnd = 0xFF;
    symbol->mName = NULL;
}

static void initDrawable(Drawable* drawable)
{
    drawable->mMaterialSortKey = 0;
    drawable->mSortKey = 0;
    drawable->mMaterialId = 0;
    drawable->mLightSetIndex = 0xFF;
    drawable->mShaderIndex = 0;
    drawable->mMeshKey = 0;
    drawable->mPriority = 0xFF;
    drawable->mIsTranslucent = false;
    drawable->mLayer = 0;
    for (s32 i = 0; i < 7; i++) drawable->mNodes[i].mDrawable = drawable;
    drawable->mMaterialSortKey = drawable->mMaterialId;
    drawable->mSortKey = drawable->mLightSetIndex & 0x1F | drawable->mShaderIndex << 5 | drawable->mMeshKey << 13 | drawable->mPriority << 19 |
                         (drawable->mIsTranslucent ? 1 : 0) << 27 | (drawable->mLayer & 3) << 28;
}

static void setPriority(Drawable* drawable, u8 priority)
{
    drawable->mPriority = priority;
    drawable->mSortKey = drawable->mSortKey & ~(0xFF << 19) | priority << 19;
}

static void setLayer(Drawable* drawable, u8 layer)
{
    drawable->mLayer = layer;
    drawable->mSortKey = drawable->mSortKey & ~(3 << 28) | (layer & 3) << 28;
}

static void setTranslucent(Drawable* drawable, bool isTranslucent)
{
    drawable->mIsTranslucent = isTranslucent;
    drawable->mSortKey = drawable->mSortKey & ~(1 << 27) | (isTranslucent ? 1 : 0) << 27;
}

static s32 countWords(const u32* start, const u32* end)
{
    return (u8*)end - (u8*)start >> 2;
}

// Commands come in blocks of four words, and the jump behind these takes two.
static u32* alignCommands(u32* end, const u32* start)
{
    while ((countWords(start, end) + 2 & 3) != 0) *end++ = 0;
    return end;
}

static u32* takeCommands(u8** memory, s32 num)
{
    s32 size = num * sizeof(u32);
    if (size == 0) return NULL;
    u8* commands = (u8*)((u32)(*memory + 15) & ~15);
    *memory = commands + size;
    return (u32*)commands;
}

DefaultShaderMgr::DefaultShaderMgr()
    : mBinary(NULL), mStateCommands(NULL), mStateCommandNum(0)
{
    mScreen[0] = 0;
    mScreen[1] = 0;
    mScreen[2] = 240;
    mScreen[3] = 320;
    initSymbol(&mUserSymbol);
    initSymbol(&mProjSymbol);
    initSymbol(&mViewSymbol);
    initDrawable(&mDrawable0);
    setPriority(&mDrawable0, 0xF1);
    initDrawable(&mDrawable1);
    setPriority(&mDrawable1, 0xF1);
    setLayer(&mDrawable1, 1);
    setTranslucent(&mDrawable1, false);

    GameLoadArg loadArg;
    loadArg.mPath = "Shader/gr_default_shader.shbin";
    loadArg.mArchive = 0;
    loadArg.unk36 = 15;
    GameResource* resource = sGameResourceMgr->load(&loadArg);
    mBinary = new u8[resource->mRawSize];
    memcpy(mBinary, resource->mRawData, resource->mRawSize);
    mShaders[0].setupBinary(mBinary, 0, -1);
    mShaders[1].setupBinary(mBinary, 1, -1);
    mShaders[2].setupBinary(mBinary, 2, -1);
    mShaders[1].searchBindSymbol(&mUserSymbol, "user");
    mShaders[1].searchBindSymbol(&mProjSymbol, "proj");
    mShaders[1].searchBindSymbol(&mViewSymbol, "view");
    for (s32 i = 0; i < 3; i++) mDrawLists[i].mPtrNum = 0;
    for (s32 i = 0; i < 18; i++) mIsUsedInPass[i] = 0;

    CommandBlock programs[3];
    u32 commands[1024];
    u32* end = mShaders[0].makeFullCommand(writeDefaultState(commands));
    end = writeCommandJump(alignCommands(end, commands), true);
    s32 stateNum = countWords(commands, end);
    s32 size = stateNum * sizeof(u32);
    for (s32 i = 0; i < 3; i++) {
        u32* start = end;
        end = mShaders[i].makeProgramCommand(start, true);
        end = writeCommandJump(alignCommands(end, start), true);
        programs[i].mCommands = start;
        programs[i].mCommandNum = countWords(start, end);
        size += programs[i].mCommandNum * sizeof(u32);
    }

    u8* vram = (u8*)sGfxMemoryMgr->allocateVram(size, 16, 2);
    u8* memory = vram;
    mStateCommands = takeCommands(&memory, stateNum);
    mStateCommandNum = stateNum;
    for (s32 i = 0; i < 3; i++) {
        mProgramCommands[i].mCommandNum = programs[i].mCommandNum;
        mProgramCommands[i].mCommands = takeCommands(&memory, programs[i].mCommandNum);
    }
    ModelResourceMgr::copyToVram(commands, vram, size);
}

void OffscreenMgr::createInstance(sead::Heap* heap)
{
    if (!sOffscreenMgr) {
        void* p = operator new[](0x28, heap, 4);
        void* p2 = p;
        if (!p2) {
            sOffscreenMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) OffscreenMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sOffscreenMgrDisposer = (sead::IDisposer*)p;
            new (p2) OffscreenMgr();
            p = p2;
        }
        sOffscreenMgr = (OffscreenMgr*)p;
    }
}

void OffscreenMgr::draw(s32 screen)
{
    u32* b60[5];
    s32 b4c[6];
    u32* b34;
    s32 b30;
    if (mRenderers.mCount != 0) {
        nngxSplitDrawCmdlist();
        sead::ListNode* next = mRenderers.mStartEnd.mNext;
        sead::ListNode* next2 = next->mNext;
        while ((s32)next != (s32)&mRenderers) {
            nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &b30);
            beginCommands((u32**)b60, (u32*)b30);
            s32 v5 = field<s32>(next, 0x8);
            vcall<void>(v5, 0x10, 0);
            b60[0] = writeCameraFog(sWorldRenderer->getCamera(), b60[0]);
            u32* stateCommands = mStateCommands;
            s32 v9 = mStateCommandNum << 2;
            if (stateCommands) {
                u32* p = b60[0];
                u32* p2 = padCommands(p, ((s32)((u8*)p + -(s32)b60[2]) & ~3) + 0x18);
                b60[0] = p2;
                b60[0] = writeCommandCall(p2, &b34, stateCommands, v9);
                s32 v12 = (s32)b60[3];
                if (v12 != 0) field<s32>(v12, 0x0) = (u32)(s32)((u8*)b60[0] + -(s32)b60[2]) >> 3;
                b60[3] = b34;
                b60[2] = b60[0];
                if (!b60[4]) b60[4] = (u32*)((s32)((u8*)b60[0] + -(s32)b60[1]) & ~3);
            }
            s32 v13 = field<s32>(next, 0x8);
            vcall<void>(v13, 0x14, (s32)b60);
            b60[0] = writeRenderTarget(sSceneMgr->mFramework, b60[0], screen);
            s32 v17 = (s32)((u8*)b60[0] + -(s32)b60[1]) & ~3;
            if (v17 != 0) {
                nngxMoveCommandbufferPointer(v17);
                s32 v20 = (s32)b60[4];
                if (v20 != 0) nngxFlush3DCommandPartially(v20);
                nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, (s32*)b4c);
                restartCommands((u32**)b60, (u32*)field<s32>(b4c, 0x0));
            }
            next = next2;
            next2 = next2->mNext;
        }
        nngxFlush3DCommandNoCacheFlush();
        sWorldRenderer->mOffscreenDrawables.mPtrNum = 0;
    }
}

void OffscreenMgr::calc()
{
    sead::ListNode* next = mRenderers.mStartEnd.mNext;
    while ((s32)next != (s32)&mRenderers) {
        updateOffscreenCamera((S_002FFDE8*)field<s32>(next, 0x8));
        next = next->mNext;
    }
}

void OffscreenMgr::remove(UraTexture* renderer)
{
    sead::ListNode* listNode = renderer ? &renderer->mNode : NULL;
    if (field<s32>(listNode, 0xC) != 0) {
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        mRenderers.mCount--;
    }
}

OffscreenMgr::OffscreenMgr()
{
    s32 b590[351];
    mRenderers.mStartEnd.mNext = &mRenderers.mStartEnd;
    mRenderers.mCount = 0;
    mRenderers.mStartEnd.mPrev = &mRenderers.mStartEnd;
    mDepthBuffer = NULL;
    mStateCommands = NULL;
    mStateCommandNum = 0;
    GfxMemoryMgr* sGfxMemoryMgr2 = sGfxMemoryMgr;
    mDepthBuffer = sGfxMemoryMgr2->allocate(0x30000, 0x101, 0, (sOffscreenWidth << 1) * sOffscreenHeight);
    u32* p = writeDefaultShaderPrologue((u32*)b590);
    p[3] = 0xF0202;
    *p = 0;
    p[1] = 0xF0201;
    p[2] = 0;
    __aeabi_memclr(&p[4], 0x98);
    p[5] = (s32)(s32)0x823F0203;
    u32* p2 = &p[42];
    s32 i = 0;
    s32 j = 0xC;
    do {
        p2[2] = 0;
        p2[3] = 0;
        p2[4] = 0;
        p2[5] = 0;
        *p2 = i;
        p2[1] = (s32)(s32)0x803F0232;
        j--;
        p2 = &p2[6];
        i++;
    } while (j != 0);
    u32* p3 = &p[114];
    s32 v5 = ((s32)((u8*)p3 + -(s32)b590) & ~3) + 8;
    if ((v5 & 0xF) != 0) {
        s32 v6 = 4 - ((u32)(v5 << 0x1C) >> 0x1E);
        if (v6 > 0) {
            u32* p4 = &p3[-1];
            if ((v6 & 1) != 0) {
                p4[1] = 0;
                p4 = &p4[1];
            }
            s32 v7 = v6 >> 1;
            if (v7 != 0) {
                do {
                    p4[1] = 0;
                    v7--;
                    p4[2] = 0;
                    p4 = &p4[2];
                } while (v7 != 0);
            }
            p3 = &p3[v6];
        }
    }
    s32 v9 = (s32)((u8*)writeCommandJump(p3, true) + -(s32)b590) >> 2;
    mStateCommandNum = v9;
    mStateCommands = (u32*)b590;
    void* p5 = allocateAligned(v9 << 2, 16);
    s32 stateCommandNum = mStateCommandNum;
    mStateCommands = (u32*)p5;
    memcpy(p5, b590, stateCommandNum << 2);
}

void EffectSystem::initialize(sead::Heap* heap)
{
    nw::eft::Config config;
    sead::Heap* heap2;
    sead::ExpHeap* expHeap = sead::ExpHeap::tryCreate(0xA0000, sead::SafeString("nw::eft::System"), heap, 1, false);
    sead::Heap* current = sead::Heap::getCurrent();
    current->getFreeSize();
    field<s32>(&config, 0x0) = (s32)data_006EFE5C;
    config.mEmitterSetNum = 32;
    config.mResourceNum = 8;
    config.mStripeNum = 32;
    config.mEmitterNum = 64;
    config.mParticleNum = 0x400;
    config.mTextureVramPlace = 0;
    config.mPrimitiveVramPlace = 0;
    config.mBufferVramPlace = 1;
    config.mCmdlist = NULL;
    mHeap = expHeap;
    config.mHeap = (nw::eft::Heap*)((u8*)this + 0x1C);
    s32 i = 0x1F;
    s32 v2 = (s32)(s32)0x80000000;
    while ((128 & v2) == 0) {
        s32 v3 = v2 & 1;
        v2 = (u32)v2 >> 1;
        i--;
        if (v2 == 0) break;
    }
    if (lsl(1, i) == 128) {
        config.mEmitterNum = 128;
    } else {
        config.mEmitterNum = lsl(1, i + 1);
    }
    s32 j = 0x1F;
    s32 v4 = (s32)(s32)0x80000000;
    if ((0x100 & v4) == 0) {
        do {
            s32 v5 = v4 & 1;
            v4 = (u32)v4 >> 1;
            j--;
        } while (v4 != 0 && (0x100 & v4) == 0);
    }
    if (lsl(1, j) == 0x100) {
        config.mParticleNum = 0x100;
    } else {
        config.mParticleNum = lsl(1, j + 1);
    }
    s32 k = 0x1F;
    s32 v6 = (s32)(s32)0x80000000;
    if ((128 & v6) == 0) {
        do {
            s32 v7 = v6 & 1;
            v6 = (u32)v6 >> 1;
            k--;
        } while (v6 != 0 && (128 & v6) == 0);
    }
    if (lsl(1, k) == 128) {
        config.mEmitterSetNum = 128;
    } else {
        config.mEmitterSetNum = lsl(1, k + 1);
    }
    config.mResourceNum = 2;
    s32 m = 0x1F;
    s32 v8 = (s32)(s32)0x80000000;
    if ((6 & v8) == 0) {
        do {
            s32 v9 = v8 & 1;
            v8 = (u32)v8 >> 1;
            m--;
        } while (v8 != 0 && (6 & v8) == 0);
    }
    if (lsl(1, m) == 6) {
        config.mStripeNum = 6;
    } else {
        config.mStripeNum = lsl(1, m + 1);
    }
    nw::eft::System* p = new (expHeap, 4) nw::eft::System(&config);
    mSystem = p;
    (p)->setCallback((s32)&wrapParticlesOnScreen, 0, 0, (void*)&wrapParticlesOnScreen);
    if (!heap) {
        heap2 = (sead::Heap*)1;
    } else {
        heap2 = sHeapMgr->setCurrentHeap(heap);
    }
    s32 n = 0;
    do {
        s32 v16 = (s32)((u8*)this + n * 4);
        n++;
        field<s32>(v16, 0x94) = (s32)allocateAligned(0x80000, 16);
    } while (n < 2);
    s32 v17 = 0;
    mCommandBufferIndex = 0;
    do {
        s32 v18 = (s32)((u8*)this + safeIndex(v17, 0xC) * 8 + 0x34);
        v17++;
        field<u8>(v18, 0x4) = 1;
    } while (v17 < 0xC);
    if ((u32)(s32)heap2 != (u32)1) sHeapMgr->setCurrentHeap(heap2);
    void* p3 = operator new[](0x18, NULL, 4);
    if (p3) {
        field<s32>(p3, 0x4) = 2;
        field<s32>(p3, 0x0) = 8;
        __aeabi_vec_ctor_nocookie_nodtor((u8*)p3 + 0x8, (void*)&func_001DB504, 8, 2);
        if ((s32)((u8*)p3 + 0x8) != 0) {
            field<s32>(this, 0x30) = (s32)((u8*)p3 + 0x8);
            mResourceNum = 2;
        }
    }
    for (s32 v22 = 0; v22 < 4; v22++) {
        EffectDrawList* effectDrawList = &mDrawLists[safeIndex(v22, 4)];
        s32 v23 = v22 == 0 ? 0x90 : 32;
        void* p5 = operator new[](v23 << 3, NULL, 4);
        if (v23 > 0 && p5) {
            effectDrawList->mEntries = (EffectDrawEntry*)p5;
            effectDrawList->mMax = v23;
            effectDrawList->mNum = 0;
        }
    }
    s32 v25 = 0;
    do {
        s32 v26 = data_00694FC0[v25];
        s32 v27 = (s32)((u8*)this + safeIndex(v25, 0xC) * 8 + 0x34);
        v25++;
        field<s32>(v27, 0x0) = (s32)&mDrawLists[safeIndex(v26, 4)];
    } while (v25 < 0xC);
    loadResource();
}

// Effect/JackAll.ptcl holds the effects of the whole game.
void EffectSystem::loadResource()
{
    GameLoadArg gameLoadArg;
    if ((data_0070A520 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070A520) != 0) new ((void*)sEffectFileNames) sead::SafeString("Effect/JackAll");
    if (!*mSystem->mResources) {
        gameLoadArg.mInstanceHeap = NULL;
        gameLoadArg.mLoadDataBufferSize = 0;
        gameLoadArg.mPath.mStringTop = (const char*)data_006C57E0;
        gameLoadArg.mInstanceAlignment = 32;
        gameLoadArg.mLoadDataHeap = NULL;
        gameLoadArg.mFactory = NULL;
        gameLoadArg.mFolder.mStringTop = "World";
        gameLoadArg.mLevel = 7;
        gameLoadArg.mArchive = 4;
        field<s32>(&gameLoadArg, 0x0) = (s32)data_006F5988;
        gameLoadArg.mLoadDataBuffer = NULL;
        gameLoadArg.mDevice = NULL;
        gameLoadArg.mDivSize = 0;
        gameLoadArg.mCopiesData = false;
        field<s32>(&gameLoadArg, 0x2C) = (s32)data_006F5988;
        gameLoadArg.mLoadDataAlignment = 128;
        gameLoadArg.mIsUnlisted = true;
        gameLoadArg.unk36 = 0xB;
        sead::FormatFixedSafeString<64> string("%s.ptcl", sEffectFileNames[0].cstr());
        const char* stringTop = string.mStringTop;
        gameLoadArg.mFolder.mStringTop = "World";
        gameLoadArg.mPath.mStringTop = stringTop;
        GameResource* gameResource = sGameResourceMgr->load(&gameLoadArg);
        field<s32>(field<s32>(this, 0x30), 0x4) = (s32)sGameResourceMgr->mCurrentHeap;
        mSystem->entryResource((nw::eft::Heap*)field<s32>(this, 0x30), gameResource->mRawData, 0, 0);
    }
    s32 i = 0;
    do {
        s32 v5 = (s32)((u8*)this + safeIndex(i, 0xC) * 8 + 0x34);
        i++;
        field<u8>(v5, 0x4) = 1;
    } while (i < 0xC);
}

void EffectSystem::setGroupVisible(bool isVisible, s32 group)
{
    field<u8>(this, safeIndex(group, 0xC) * 8 + 0x38) = isVisible;
}

// Particles that leave the screen on one side come back on the other one.
s32 wrapParticlesOnScreen(S_002E361C* arg)
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x14;
    f32 x15;
    f32 x13;
    WorldRenderer* sWorldRenderer2 = sWorldRenderer;
    S_002E361C_0* s_002E361C_0 = arg->unk0;
    sead::Matrix34f* matrix34f = sWorldRenderer2->getViewMatrix();
    sead::Matrix34f* matrix34f2 = sWorldRenderer2->getInverseViewMatrix();
    sead::Matrix44f* matrix44f = sWorldRenderer2->getMainProjection()->getDeviceProjectionMatrix();
    sead::Matrix44f* matrix44f2 = sWorldRenderer2->getInverseProjectionMatrix();
    S_002E361C_0_DC* s_002E361C_0_DC = s_002E361C_0->unkDC;
    f32 x = s_002E361C_0->unkD8->unk14 * 20.0f;
    if (x == 0.0f) x = 20.0f;
    while (s_002E361C_0_DC) {
        transformPoint(&vector, matrix34f, &s_002E361C_0_DC->unk2C);
        f32 y = vector.y;
        f32 x6 = vector.x;
        f32 z = vector.z;
        s32 v = 0;
        f32 x7 = 1.0f / (matrix44f->m[3][1] * y + matrix44f->m[3][2] * z + (matrix44f->m[3][3] + matrix44f->m[3][0] * x6));
        f32 x8 = (matrix44f->m[0][3] + matrix44f->m[0][0] * x6 + (matrix44f->m[0][1] * y + matrix44f->m[0][2] * z)) * x7;
        f32 x9 = x8;
        f32 x10 = (matrix44f->m[1][3] + matrix44f->m[1][0] * x6 + (matrix44f->m[1][1] * y + matrix44f->m[1][2] * z)) * x7;
        f32 x11 = x10;
        f32 x12 = (matrix44f->m[2][3] + matrix44f->m[2][0] * x6 + (matrix44f->m[2][1] * y + matrix44f->m[2][2] * z)) * x7;
        vector.z = x12;
        if (x8 + x >= -200.0f) {
            if (x8 - x <= 200.0f) goto L63;
            v = 1;
            x13 = x8 - (x + 400.0f);
        } else {
            v = 1;
            x13 = x8 + (x + 400.0f);
        }
        x9 = x13;
    L63:;
        if (x10 + x < -120.0f) {
            x14 = x10 + (x + 240.0f);
        } else {
            if (bits(x10 - x) <= ((s32)0xC2F00000 & 0x5BFFFFFF)) {
                if (v == 0) goto LA3;
                goto L73;
            }
            x14 = x10 - (x + 240.0f);
        }
        x11 = x14;
    L73:;
        x15 = 1.0f / (matrix44f2->m[3][1] * x11 + matrix44f2->m[3][2] * x12 + (matrix44f2->m[3][3] + matrix44f2->m[3][0] * x9));
        vector2.x = (matrix44f2->m[0][3] + matrix44f2->m[0][0] * x9 + (matrix44f2->m[0][1] * x11 + matrix44f2->m[0][2] * x12)) * x15;
        vector2.y = (matrix44f2->m[1][3] + matrix44f2->m[1][0] * x9 + (matrix44f2->m[1][1] * x11 + matrix44f2->m[1][2] * x12)) * x15;
        vector2.z = (matrix44f2->m[2][3] + matrix44f2->m[2][0] * x9 + (matrix44f2->m[2][1] * x11 + matrix44f2->m[2][2] * x12)) * x15;
        transformPoint(&vector2, matrix34f2, &vector2);
        s_002E361C_0_DC->unk2C = vector2;
    LA3:;
        s_002E361C_0_DC = s_002E361C_0_DC->unk140;
    }
    return arg->unk4;
}

void EffectSystem::createInstance(sead::Heap* heap)
{
    if (!sEffectSystem) {
        void* p = operator new[](0xF4, heap, 4);
        void* p2 = p;
        if (!p2) {
            sEffectSystemDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) EffectSystemDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sEffectSystemDisposer = (sead::IDisposer*)p;
            field<s32>(p2, 0x10) = 0;
            field<s32>(p2, 0x14) = 0;
            field<s32>(p2, 0x18) = 0;
            field<s32>(p2, 0x1C) = (s32)data_006D1A70;
            field<s32>(p2, 0x20) = 0;
            field<s32>(p2, 0x24) = (s32)data_006D1A70;
            field<s32>(p2, 0x28) = 0;
            field<s32>(p2, 0x2C) = 0;
            field<s32>(p2, 0x30) = 0;
            field<u8>(p2, 0xA0) = 0;
            field<u8>(p2, 0xA1) = 0;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p2 + 0xA4, (void*)&func_002E3DD8, 0x14, 4);
            p = p2;
        }
        sEffectSystem = (EffectSystem*)p;
    }
}

// The layers: 0 the world, 1 above the world, 2 the layouts of the top screen, 3 those of the bottom screen. The last one is recorded here, the others in calc.
void EffectSystem::draw(s32 layer, bool isLeftEye)
{
    s32 b68[2];
    u32* b60;
    u32* b5c[5];
    s32 b48[3];
    s32 b3c[7];
    u32* p5;
    s32 v14;
    s32 sEffectDebugFlags2 = sEffectDebugFlags;
    if ((sEffectDebugFlags2 & 2) == 0) {
        sEffectDebugFlags2 = mDrawLists[safeIndex(layer, 4)].mNum;
        if (sEffectDebugFlags2 != 0) {
            if (layer == 2 || layer == 3) nngxFlush3DCommandNoCacheFlush();
            nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, (s32*)b3c);
            beginCommands((u32**)b5c, (u32*)field<s32>(b3c, 0x0));
            s32 v5 = 0;
            if (layer != v5) v5 = 1;
            if (layer == v5) {
                WorldRenderer* sWorldRenderer2 = sWorldRenderer;
                sead::Matrix34f* inverseViewMatrix = sWorldRenderer2->getInverseViewMatrix();
                field<s32>(b48, 0x0) = bits(inverseViewMatrix->m[0][3]);
                field<s32>(b48, 0x4) = bits(inverseViewMatrix->m[1][3]);
                field<s32>(b48, 0x8) = bits(inverseViewMatrix->m[2][3]);
                sead::Matrix44f* matrix44f = sWorldRenderer2->mProjection->getDeviceProjectionMatrix();
                sead::Camera* viewCamera = sWorldRenderer2->mViewCamera;
                field<s32>(b68, 0x0) = (s32)b48;
                b5c[0] = mSystem->writeCamera(b5c[0], matrix44f, &viewCamera->mMatrix, (sead::Vector3f*)field<s32>(b68, 0x0));
                if (layer == 0) {
                    LightMgr* sLightMgr2 = sLightMgr;
                    if (sLightMgr2) {
                        RenderFog* fogs = sLightMgr2->mEnvironment.mFogs;
                        s32 v7 = (s32)b5c[0];
                        s32 isEnabled = fogs->mIsEnabled;
                        bool isDepthFlipped = fogs->mIsDepthFlipped;
                        if (isEnabled != 0) isEnabled = 5;
                        if (isDepthFlipped) isDepthFlipped = true;
                        field<s32>(v7, 0x0) = isEnabled | isDepthFlipped << 16;
                        field<s32>(v7, 0x4) = 0x500E0;
                        field<s32>(v7, 0x8) = field<s32>(fogs, 0x2) & 0xFFFFFF;
                        field<s32>(v7, 0xC) = 0xF00E1;
                        void* p = (void*)(v7 + 16);
                        if (fogs->mIsEnabled) {
                            memcpy(p, (void*)fogs->mTableCommands, 0x210);
                            p = (u8*)p + 0x210;
                        }
                        b5c[0] = (u32*)p;
                    }
                }
            } else if (layer == 2 || layer == 3) {
                nngxFlush3DCommandNoCacheFlush();
                u32* p3 = b5c[0];
                LayoutMgr* sLayoutMgr2 = sLayoutMgr;
                field<s32>(b68, 0x0) = isLeftEye;
                b5c[0] = sLayoutMgr2->writeEffectCamera(p3, mSystem, layer == 2 ? 1 : 0, field<s32>(b68, 0x0));
            }
            b5c[0] = writeStencilOff(b5c[0], true);
            if (layer == 3) {
                s32 v13 = (s8)unk70;
                unk70 = sSceneMgr->mIsPaused || mIsPaused ? 0 : 1;
                u32* p4 = b5c[0];
                p5 = (u32*)mDrawLists[3].mNum;
                v14 = 0;
                if ((u32)(s32)p5 != (u32)v14) {
                    field<s32>(b68, 0x0) = 0;
                    field<s32>(b68, 0x4) = 0;
                    s32 num = mDrawLists[3].mNum;
                    EffectDrawEntry* entries = mDrawLists[3].mEntries;
                    if (num > 0 && entries) {
                        field<s32>(b68, 0x4) = (s32)entries;
                        field<s32>(b68, 0x0) = num;
                    }
                    heapSort(b68, (s32)&compareEffectDepth, 0, mDrawLists[3].mNum - 1);
                    s32 v17 = field<s32>(b68, 0x0);
                    s32 i = 0;
                    p5 = (u32*)v17;
                    v14 = 0;
                    while ((s32)p5 > v14) {
                        s32 v18 = field<s32>(b68, 0x4);
                        if ((u32)v17 > (u32)i) v18 = v18 + (i << 3);
                        nw::eft::EmitterSet* emitterSet = (nw::eft::EmitterSet*)field<s32>(v18, 0x0);
                        s32 v19 = (u8)emitterSet->mGroupId;
                        s32 v20 = field<s8>(this, safeIndex(v19, 0xC) * 8 + 0x38);
                        if (mIsPausedInEvents) {
                            s32 userData = emitterSet->mSystem->mResources[emitterSet->mResourceId]->mEmitterSets[emitterSet->mEmitterSetId].mUserData;
                            if ((s32)(4 & (u32)userData >> 16) == 0) v20 = 1;
                        }
                        p4 = mSystem->calcAndDrawEmitterSet(p4, emitterSet, v20 ^ 1);
                        v17 = field<s32>(b68, 0x0);
                        i++;
                        p5 = (u32*)v17;
                        v14 = i;
                    }
                }
                b5c[0] = p4;
                unk70 = v13;
            } else {
                EffectDrawList* effectDrawList = &mDrawLists[safeIndex(layer, 4)];
                u32* commands = effectDrawList->mCommands;
                p5 = commands;
                v14 = 0;
                s32 v22 = effectDrawList->mCommandNum << 2;
                if ((u32)(s32)p5 != (u32)v14) {
                    u32* p6 = b5c[0];
                    u32* p7 = padCommands(p6, ((s32)((u8*)p6 + -(s32)b5c[2]) & ~3) + 0x18);
                    b5c[0] = p7;
                    b5c[0] = writeCommandCall(p7, &b60, commands, v22);
                    s32 v25 = (s32)b5c[3];
                    if (v25 != 0) field<s32>(v25, 0x0) = (u32)(s32)((u8*)b5c[0] + -(s32)b5c[2]) >> 3;
                    b5c[3] = b60;
                    b5c[2] = b5c[0];
                    p5 = b5c[4];
                    v14 = 0;
                    if ((u32)(s32)p5 == (u32)v14) b5c[4] = (u32*)((s32)((u8*)b5c[0] + -(s32)b5c[1]) & ~3);
                }
            }
            s32 v26 = (s32)((u8*)b5c[0] + -(s32)b5c[1]) & ~3;
            if (v26 != 0) {
                nngxMoveCommandbufferPointer(v26);
                s32 v29 = (s32)b5c[4];
                if (v29 != 0) nngxFlush3DCommandPartially(v29);
                nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, (s32*)b68);
                restartCommands((u32**)b5c, (u32*)field<s32>(b68, 0x0));
            }
            sEffectDebugFlags2 = (s32)b5c;
        }
    }
}

EffectDrawList::EffectDrawList()
{
    mNum = 0;
    mMax = 0;
    mEntries = NULL;
    mCommands = NULL;
    mCommandNum = 0;
}

void EffectSystem::calc()
{
    EffectDrawEntry effectDrawEntry2;
    EffectDrawEntry effectDrawEntry;
    s32 m;
    u32* p3;
    if ((s32)(sEffectDebugFlags & 1) == 0) {
        mSystem->beginFrame();
        bool isPaused = sSceneMgr->mIsPaused;
        s32 v3 = 0;
        if (isPaused == v3) {
            isPaused = mIsPaused;
            v3 = 0;
        }
        s32 v4 = isPaused != v3 ? 1 : 0;
        if (sSleepMgr->mIsScenePreparing) {
            s32 layer = 0;
            do {
                s32 v5 = layer;
                EffectDrawList* effectDrawList = &mDrawLists[((u32)v5 < 4 ? layer : 0)];
                EffectDrawList* effectDrawList2 = &mDrawLists[0];
                effectDrawList->mNum = 0;
                if ((u32)v5 < 4) effectDrawList = (EffectDrawList*)(layer * 5);
                layer++;
                if ((u32)v5 < 4) effectDrawList2 = (EffectDrawList*)((u8*)effectDrawList2 + (s32)effectDrawList * 4);
                effectDrawList2->mCommands = NULL;
                effectDrawList2->mCommandNum = 0;
            } while (layer < 4);
        } else if (v4 == 0) {
            s32 v6 = 1 - mCommandBufferIndex;
            mCommandBufferIndex = v6;
            u32* commands = mCommandBuffers[v6];
            s32 layer2 = 0;
            do {
                EffectDrawList* effectDrawList3 = &mDrawLists[safeIndex(layer2, 4)];
                layer2++;
                effectDrawList3->mNum = 0;
            } while (layer2 < 4);
            sead::Matrix34f* viewMatrix_ = sWorldRenderer->getViewMatrix();
            for (s32 group = 0; group < 0xC; group++) {
                nw::eft::EmitterSet* emitterSet_ = mSystem->mEmitterSetGroupHeads[(u8)group];
                if (emitterSet_) {
                    s32 v7 = (s32)((u8*)this + group * 8 + 0x34);
                    do {
                        nw::eft::EmitterSet* next = emitterSet_->mNext;
                        s32 v8 = field<s32>((u32)group < 0xC ? (u8*)(void*)v7 : (u8*)this + 0x34, 0x0);
                        s32 num_ = field<s32>(v8, 0x0);
                        s32 v10 = field<s32>(v8, 0x4);
                        f32 depth = viewMatrix_->m[2][1] * emitterSet_->mMatrixSRT.m[1][3] + viewMatrix_->m[2][2] * emitterSet_->mMatrixSRT.m[2][3] + (viewMatrix_->m[2][3] + viewMatrix_->m[2][0] * emitterSet_->mMatrixSRT.m[0][3]);
                        if (num_ < v10) {
                            s32 v11 = field<s32>(v8, 0x8);
                            field<s32>(v8, 0x0) = num_ + 1;
                            s32 v12 = v11 + (num_ << 3);
                            field<s32>(v12, 0x0) = (s32)emitterSet_;
                            field<f32>(v12, 0x4) = depth;
                        }
                        emitterSet_ = next;
                    } while (emitterSet_);
                }
            }
            s32 v13 = 0;
            s32 v14 = v13;
            do {
                EffectDrawList* effectDrawList4 = &mDrawLists[((u32)v13 < 4 ? v14 : 0)];
                u32** p = &mDrawLists[safeIndex(v13, 4)].mCommands;
                u32* p2 = commands;
                if (effectDrawList4->mNum == 0) {
                    if (p) {
                        *p = NULL;
                        p[1] = NULL;
                    }
                    p3 = p2;
                } else {
                    s32 num = effectDrawList4->mNum;
                    EffectDrawEntry* entries = effectDrawList4->mEntries;
                    u32* p4 = commands;
                    EffectDrawEntry* effectDrawEntry3 = NULL;
                    EffectDrawEntry* effectDrawEntry4 = effectDrawEntry3;
                    if (num > 0 && entries) {
                        effectDrawEntry3 = entries;
                        effectDrawEntry4 = (EffectDrawEntry*)num;
                    }
                    s32 v15 = effectDrawList4->mNum - 1;
                    if (effectDrawEntry4 && (u32)(s32)effectDrawEntry4 > (u32)v15) {
                        s32 v16 = v15 + 1;
                        if (v16 > 1) {
                            s32 v17 = (s32)(v16 + ((u32)v16 >> 0x1F)) >> 1;
                            if (v17 >= 1) {
                                do {
                                    s32 v18 = v17;
                                    s32 v19 = v17 << 1;
                                    s32 v20 = v19;
                                    s32 v21 = v16;
                                    effectDrawEntry = effectDrawEntry3[v18 - 1];
                                    while (v20 <= v21) {
                                        if (v20 < v21) {
                                            EffectDrawEntry* effectDrawEntry5 = &effectDrawEntry3[v19];
                                            s32 v22 = compareEffectDepth((EffectDrawEntry*)((u8*)effectDrawEntry5 + -0x8), effectDrawEntry5);
                                            if (v22 < 0) v19++;
                                        }
                                        EffectDrawEntry* effectDrawEntry6 = &effectDrawEntry3[v19];
                                        s32 v23 = compareEffectDepth(&effectDrawEntry, (EffectDrawEntry*)((u8*)effectDrawEntry6 + -0x8));
                                        if (v23 >= 0) break;
                                        EffectDrawEntry* effectDrawEntry7 = &effectDrawEntry3[v18 - 1];
                                        v18 = v19;
                                        v19 <<= 1;
                                        copy<2>(effectDrawEntry7, (u8*)effectDrawEntry6 + -0x8);
                                        v20 = v19;
                                        v21 = v16;
                                    }
                                    v17--;
                                    effectDrawEntry3[v18 - 1] = effectDrawEntry;
                                } while (v17 >= 1);
                                if (v16 <= 1) goto LE1;
                            }
                            do {
                                EffectDrawEntry* effectDrawEntry8 = &effectDrawEntry3[v16];
                                v16--;
                                s32 v24 = 1;
                                copy<2>(&effectDrawEntry2, (u8*)effectDrawEntry8 + -0x8);
                                m = 2;
                                nw::eft::EmitterSet* emitterSet = effectDrawEntry3->mEmitterSet;
                                field<s32>(effectDrawEntry8, -0x4) = bits(effectDrawEntry3->mDepth);
                                field<s32>(effectDrawEntry8, -0x8) = (s32)emitterSet;
                                if (v16 >= 2) {
                                    do {
                                        if (m < v16) {
                                            EffectDrawEntry* effectDrawEntry9 = &effectDrawEntry3[m];
                                            s32 v25 = compareEffectDepth((EffectDrawEntry*)((u8*)effectDrawEntry9 + -0x8), effectDrawEntry9);
                                            if (v25 < 0) m++;
                                        }
                                        EffectDrawEntry* effectDrawEntry10 = &effectDrawEntry3[m];
                                        s32 v26 = compareEffectDepth(&effectDrawEntry2, (EffectDrawEntry*)((u8*)effectDrawEntry10 + -0x8));
                                        if (v26 >= 0) break;
                                        EffectDrawEntry* effectDrawEntry11 = &effectDrawEntry3[v24 - 1];
                                        v24 = m;
                                        m <<= 1;
                                        copy<2>(effectDrawEntry11, (u8*)effectDrawEntry10 + -0x8);
                                    } while (v16 >= m);
                                }
                                effectDrawEntry3[v24 - 1] = effectDrawEntry2;
                            } while (v16 > 1);
                        }
                    }
                LE1:;
                    EffectDrawEntry* effectDrawEntry12 = effectDrawEntry4;
                    for (s32 n = 0; (s32)effectDrawEntry12 > n; n++) {
                        nw::eft::EmitterSet* emitterSet2 = ((u32)(s32)effectDrawEntry12 > (u32)n ? &effectDrawEntry3[n] : effectDrawEntry3)->mEmitterSet;
                        s32 v27 = (u8)emitterSet2->mGroupId;
                        s32 v28 = field<s8>(this, safeIndex(v27, 0xC) * 8 + 0x38);
                        if (mIsPausedInEvents) {
                            s32 userData = emitterSet2->mSystem->mResources[emitterSet2->mResourceId]->mEmitterSets[emitterSet2->mEmitterSetId].mUserData;
                            if ((s32)(4 & (u32)userData >> 16) == 0) v28 = 1;
                        }
                        p4 = mSystem->calcAndDrawEmitterSet(p4, emitterSet2, v28 ^ 1);
                        effectDrawEntry12 = effectDrawEntry4;
                    }
                    if (!p) {
                        p3 = p4;
                    } else {
                        u32* p5 = p4;
                        s32 v30 = ((s32)((u8*)p5 + -(s32)p2) & ~3) + 8;
                        if ((v30 & 0xF) != 0) {
                            s32 v31 = 4 - ((u32)(v30 << 0x1C) >> 0x1E);
                            if (v31 > 0) {
                                u32* p6 = &p5[-1];
                                if ((v31 & 1) != 0) {
                                    p6[1] = 0;
                                    p6 = &p6[1];
                                }
                                s32 v32 = v31 >> 1;
                                if (v32 != 0) {
                                    do {
                                        p6[1] = 0;
                                        v32--;
                                        p6[2] = 0;
                                        p6 = &p6[2];
                                    } while (v32 != 0);
                                }
                                p5 = &p5[v31];
                            }
                        }
                        p3 = writeCommandJump(p5, true);
                        p[1] = (u32*)((s32)((u8*)p3 + -(s32)p2) >> 2);
                        *p = p2;
                    }
                }
                commands = p3;
                if (0x20000 <= (s32)((u8*)commands + -(s32)mCommandBuffers[mCommandBufferIndex]) >> 2) break;
                v13 = v14 + 1;
                v14 = v13;
            } while (v13 < 4 && v13 != 3);
        }
        mFrame++;
    }
}

void CommandList::initialize(s32 size, s32 requestNum)
{
    s32 b30[3];
    s32 b24;
    sGraphics->lockDrawContext();
    nngxGetCmdlistParameteri(cCmdlistParameter_Binding, &b24);
    for (s32 i = 0; i < 2; i++) {
        nngxGenCmdlists(1, &b30[i]);
        nngxBindCmdlist(b30[i]);
        nngxCmdlistStorage(size, requestNum);
        nngxGetCmdlistParameteri(cCmdlistParameter_TopBufferAddress, (s32*)&mStarts[i]);
    }
    nngxBindCmdlist(b24);
    sGraphics->unlockDrawContext();
    copy<2>((void*)mLists, b30);
    mIsInitialized = true;
    mIndex = 0;
}

void CommandList::end()
{
    s32 b18;
    mJumpSize = 0;
    s32 v = (s32)((u8*)mCurrent + -(s32)mStart) & ~3;
    if (v != 0) {
        nngxMoveCommandbufferPointer(v);
        s32 firstBlockSize = mFirstBlockSize;
        if (firstBlockSize != 0) {
            nngxFlush3DCommandPartially(firstBlockSize);
            mJumpSize = firstBlockSize;
        }
        nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &b18);
        restartCommands(&mCurrent, (u32*)b18);
    }
    if (mJumpSize == 0) nngxFlush3DCommandNoCacheFlush();
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, (s32*)&mEnds[mIndex]);
    nngxBindCmdlist(mPreviousList);
    sGraphics->unlockDrawContext();
    mIsRecording = false;
    mIsRecorded = true;
    mIndex = 1 - mIndex;
}

void CommandList::draw()
{
    s32 b18[2];
    s32 b10;
    if (mIsRecorded) {
        s32 v = 1 - mIndex;
        nngxGetCmdlistParameteri(cCmdlistParameter_Binding, &b10);
        s32 v4 = (s32)((u8*)this + v * 4);
        if (mJumpSize == 0) {
            void* p = (void*)field<s32>(v4, 0x38);
            s32 v5 = field<s32>(v4, 0x30) - (s32)p;
            if ((u32)v5 > 16) nngxAddJumpCommand(p, v5);
            return;
        }
        nngxBindCmdlist(field<s32>(v4, 0x28));
        nngxGetCmdlistParameteri(cCmdlistParameter_TopBufferAddress, (s32*)b18);
        nngxBindCmdlist(b10);
        nngxAdd3DCommandNoCacheFlush((void*)field<s32>(b18, 0x0), mJumpSize);
    }
}

void CommandList::clear()
{
    restartCommands(&mCurrent, NULL);
    mJumpSize = 0;
    mIsRecorded = false;
}

// Makes the list that isn't drawn at the moment the current one; the result is where the next command goes.
u32** CommandList::begin()
{
    s32 b10;
    sGraphics->lockDrawContext();
    mIsRecording = true;
    nngxGetCmdlistParameteri(cCmdlistParameter_Binding, (s32*)&mPreviousList);
    nngxBindCmdlist(mLists[mIndex]);
    nngxClearCmdlist();
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &b10);
    restartCommands(&mCurrent, (u32*)b10);
    mJumpSize = 0;
    mIsRecorded = false;
    return &mCurrent;
}

void CommandList::end(s32 jumpSize)
{
    mJumpSize = jumpSize;
    if (jumpSize == 0) nngxFlush3DCommandNoCacheFlush();
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, (s32*)&mEnds[mIndex]);
    nngxBindCmdlist(mPreviousList);
    sGraphics->unlockDrawContext();
    mIsRecording = false;
    mIsRecorded = true;
    mIndex = 1 - mIndex;
}

void Light::apply(s32 lightSetIndex, RenderEnvironment* environment, s32 lightIndex, sead::Vector3f* position, sead::Matrix34f* leftView, sead::Matrix34f* rightView, bool isEnabled)
{
    s32 v = mIsEnabled ? 1 : 0;
    mIsEnabled = isEnabled & v;
    f32 x = position->x;
    f32 y = position->y;
    mPosition.z = position->z;
    mPosition.x = x;
    mPosition.y = y;
    writeSettings(environment, lightSetIndex, lightIndex);
    writePositions(environment, lightSetIndex, lightIndex, leftView, rightView);
    mIsEnabled = v;
}

// Looks at the model from the front, so that the picture fits on it.
void updateOffscreenCamera(S_002FFDE8* renderer)
{
    sead::Vector3f vector3;
    sead::Vector3f vector2;
    sead::Matrix33f matrix;
    sead::Vector3f vector;
    f32 y;
    f32 z;
    f32 x;
    s32 v = field<s32>(renderer, 0x188);
    if (v << 1 >= 0) {
        s32 v2 = field<s32>(renderer, 0x184);
        if (v2 != 0) {
            makeRotationY(&matrix, field<s32>(renderer, 0x168));
            multiplyMatrix(&matrix, (sead::Matrix34f*)(v2 + 0x104), &matrix);
            transformPoint(&vector2, (sead::Matrix34f*)(v2 + 0x104), (sead::Vector3f*)((u8*)renderer + 0x16C));
            vector3.x = matrix.m[0][2];
            vector3.y = matrix.m[1][2];
            vector3.z = matrix.m[2][2];
            vector.setSub(vector2, vector3);
            f32 x17 = vector.x;
            y = vector.y;
            z = vector.z;
            vector3.x = x17;
            f32 x18 = field<f32>(v2, 0x108);
            f32 x19 = field<f32>(v2, 0x118);
            f32 x20 = field<f32>(v2, 0x128);
            field<f32>(renderer, 0x100) = x17;
            field<f32>(renderer, 0x104) = y;
            field<f32>(renderer, 0x108) = z;
            field<s32>(renderer, 0x10C) = bits(vector2.x);
            field<s32>(renderer, 0x110) = bits(vector2.y);
            field<s32>(renderer, 0x114) = bits(vector2.z);
            field<f32>(renderer, 0x118) = x18;
            field<f32>(renderer, 0x11C) = x19;
            field<f32>(renderer, 0x120) = x20;
            f32 x21 = ((sead::Vector3f*)((u8*)renderer + 0x118))->normalize();
            vcall<void>(((u8*)renderer + 0xCC), 0x10, (s32)((u8*)renderer + 0xD0), x21);
            invertMatrix(&renderer->unk9C, (sead::Matrix34f*)((u8*)renderer + 0xD0));
        }
        s32 v8 = field<s32>(renderer, 0x188);
        if (v8 << 0x1C < 0) {
            field<s32>(renderer, 0x188) = v8 & ~8;
            S_002FFDE8_98* s_002FFDE8_98 = renderer->unk98;
            f32 x33 = 1.0f / field<f32>(renderer, 0x164);
            f32 x34 = (s_002FFDE8_98->unkC - s_002FFDE8_98->unk4) / (s_002FFDE8_98->unk10 - s_002FFDE8_98->unk8);
            field<f32>(renderer, 0x128) = 0.0f;
            field<f32>(renderer, 0x12C) = 0.0f;
            field<f32>(renderer, 0x134) = 0.0f;
            f32 x35 = -(x34 * x33);
            field<f32>(renderer, 0x13C) = 0.0f;
            field<f32>(renderer, 0x144) = 0.0f;
            field<f32>(renderer, 0x148) = 0.0f;
            field<f32>(renderer, 0x154) = 0.0f;
            field<f32>(renderer, 0x158) = 0.0f;
            field<f32>(renderer, 0x15C) = 0.0f;
            field<f32>(renderer, 0x160) = 1.0f;
            f32 x36 = 1.0f / (x33 - -x33);
            f32 x37 = 1.0f / (x34 * x33 - x35);
            field<f32>(renderer, 0x124) = x37 * 2.0f;
            field<f32>(renderer, 0x130) = -((x34 * x33 + x35) * x37);
            field<f32>(renderer, 0x138) = x36 * 2.0f;
            field<f32>(renderer, 0x140) = -((x33 + -x33) * x36);
            field<f32>(renderer, 0x14C) = 0.025f;
            field<f32>(renderer, 0x150) = -0.25f;
        }
    }
}

s32 getCaptureHeapSize()
{
    return 0x140294;
}

void PauseMenuMgr::draw()
{
    mMenu->draw();
}

void PauseMenu::draw()
{
    if (!mIsVisible || !sSceneMgr->mIsPaused) return;
    mViewport.apply();
    mMenu.TextMenu::draw();
}

// Multiplies the color of an effect with the light of the place where it is.
void setEmitterLightColor(s32 a0, nw::eft::EmitterSet* emitterSet, S_00352034* color)
{
    s32 light[4];
    sead::Vector3f position;
    f32 x;
    s32 group = (u8)emitterSet->mGroupId;
    s32 emitterFlags = emitterSet->mSystem->mResources[emitterSet->mResourceId]->mEmitterSets[emitterSet->mEmitterSetId].mUserData;
    ((sead::Color4f*)light)->r = 1.0f;
    ((sead::Color4f*)light)->g = 1.0f;
    ((sead::Color4f*)light)->b = 1.0f;
    ((sead::Color4f*)light)->a = 1.0f;
    position.x = emitterSet->mMatrixSRT.m[0][3];
    s32 ignoresLights = emitterFlags << 0xF < 0 ? 1 : 0;
    position.y = emitterSet->mMatrixSRT.m[1][3];
    position.z = emitterSet->mMatrixSRT.m[2][3];
    if (ignoresLights == 0) sLightMgr->lightEffect(((sead::Color4f*)light), &position, emitterSet);
    if (group == 0 || group == 1 || group == 9) sLightMgr->darkenEffect(((sead::Color4f*)light), &position, emitterSet);
    f32 green = color->unk4 * ((sead::Color4f*)light)->g;
    f32 blue = color->unk8 * ((sead::Color4f*)light)->b;
    emitterSet->mColor.x = color->unk0 * ((sead::Color4f*)light)->r;
    emitterSet->mColor.y = green;
    emitterSet->mColor.z = blue;
}

void EventPlayer::calc()
{
    xlink::UserInstanceELink* effects = mEffects;
    if (!effects) return;
    Animator* animator = mAnimator;
    if (animator && animator->mTrackNum > 0) {
        f32 frame = animator->mTracks->mFrame;
        if (mFollowsEffectFrame) effects->setActionFrame(toInt(frame), 0);
        xlink::UserInstanceSLink* sounds = mSounds;
        if (sounds && mFollowsSoundFrame) sounds->setActionFrame(toInt(frame), 0);
    }
    ActorModel* model = mModel;
    if (model) mEffects->mIsClipped = model->mIsVisible && (model->mVisibleFlags & 1) != 0 ? 0 : 1;
    func_004A1F20(mEffects);
    xlink::UserInstanceSLink* sounds2 = mSounds;
    if (sounds2) {
        SoundMgr* sSoundMgr2 = sSoundMgr;
        if (!sSoundMgr2->mIsPaused && !sSoundMgr2->mAreSndObjsPaused) sounds2->calc();
    }
}

// Drawing with one unit for each pixel, without depth.
void setup2DDraw(RenderViewport* viewport)
{
    sead::PrimitiveRenderer* renderer = sPrimitiveRenderer;
    sead::OrthoProjection projection(viewport, 0.0f, 1.0f);
    sead::OrthoCamera camera(&projection);
    camera.doUpdateMatrix(&camera.mMatrix);
    viewport->apply();
    renderer->setProjection(projection);
    renderer->setCamera(camera);
    renderer->setModelMatrix(&sIdentityMatrix);
}

void ModelCuller::submit(ActorModel* model, s32 index)
{
    f32 m;
    ModelCullingEntry* entry = mEntries;
    if ((u32)mNum > (u32)index) entry = &entry[index];
    entry->mModel = model;
    entry->mIsUsed = true;
    if (!model->mUsesBoneMatrix) {
        m = model->mViewMatrix.m[0][1];
        f32 m2 = model->mViewMatrix.m[0][2];
        f32 m3 = model->mViewMatrix.m[0][3];
        f32 m4 = model->mViewMatrix.m[1][0];
        f32 m5 = model->mViewMatrix.m[1][1];
        f32 m6 = model->mViewMatrix.m[1][2];
        f32 m7 = model->mViewMatrix.m[1][3];
        entry->mMatrix.m[0][0] = model->mViewMatrix.m[0][0];
        entry->mMatrix.m[0][1] = m;
        entry->mMatrix.m[0][2] = m2;
        entry->mMatrix.m[0][3] = m3;
        entry->mMatrix.m[1][0] = m4;
        entry->mMatrix.m[1][1] = m5;
        entry->mMatrix.m[1][2] = m6;
        entry->mMatrix.m[1][3] = m7;
        f32 m8 = model->mViewMatrix.m[2][1];
        f32 m9 = model->mViewMatrix.m[2][2];
        f32 m10 = model->mViewMatrix.m[2][3];
        entry->mMatrix.m[2][0] = model->mViewMatrix.m[2][0];
        entry->mMatrix.m[2][1] = m8;
        entry->mMatrix.m[2][2] = m9;
        entry->mMatrix.m[2][3] = m10;
        return;
    }
    sead::Matrix34f* boneMatrix = model->mSkeletonState->mMatrices;
    f32 m11 = boneMatrix->m[0][1];
    f32 m12 = boneMatrix->m[0][2];
    f32 m13 = boneMatrix->m[0][3];
    f32 m14 = boneMatrix->m[1][0];
    f32 m15 = boneMatrix->m[1][1];
    f32 m16 = boneMatrix->m[1][2];
    f32 m17 = boneMatrix->m[1][3];
    entry->mMatrix.m[0][0] = boneMatrix->m[0][0];
    entry->mMatrix.m[0][1] = m11;
    entry->mMatrix.m[0][2] = m12;
    entry->mMatrix.m[0][3] = m13;
    entry->mMatrix.m[1][0] = m14;
    entry->mMatrix.m[1][1] = m15;
    entry->mMatrix.m[1][2] = m16;
    entry->mMatrix.m[1][3] = m17;
    f32 m18 = boneMatrix->m[2][1];
    f32 m19 = boneMatrix->m[2][2];
    f32 m20 = boneMatrix->m[2][3];
    entry->mMatrix.m[2][0] = boneMatrix->m[2][0];
    entry->mMatrix.m[2][1] = m18;
    entry->mMatrix.m[2][2] = m19;
    entry->mMatrix.m[2][3] = m20;
}

u32* writeDefaultShaderPrologue(u32* commands)
{
    return writeShaderPrologue(commands, false, 3);
}

u32* writeStencilOff(u32* commands, bool isFlushing)
{
    *commands = 0;
    commands[1] = 0x10105;
    u32* p = &commands[2];
    if (isFlushing) {
        *p = 1;
        p[1] = 0xF0111;
        p[2] = 1;
        p[3] = 0xF0111 & ~1;
        p = &p[4];
    }
    return p;
}

u32* writeDefaultPixelState(u32* commands, bool isFlushing)
{
    *commands = 0;
    commands[1] = 0x10040;
    commands[2] = 0xE40100;
    commands[3] = 0x30100;
    commands[4] = 0x1010000;
    commands[5] = 0xF0101;
    commands[6] = 0;
    commands[7] = 0x10104;
    commands[8] = 0;
    commands[9] = 0x10104 | 0x10104 >> 8;
    commands[10] = 0xF40;
    commands[11] = 0xF0107;
    u32* p = &commands[12];
    if (isFlushing) {
        *p = 1;
        p[1] = 0xF0111;
        p[2] = 1;
        p[3] = 0xF0111 & ~1;
        p = &p[4];
    }
    *p = 0xF;
    p[1] = (s32)(s32)0x80310112;
    p[2] = 0xF;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    return &p[6];
}

u32* writeDefaultState(u32* commands)
{
    u32* p = nn::gr::makeDefaultShaderPrologueCommand(commands);
    p[1] = 0xF0201;
    *p = 0;
    p[3] = 0xF0202;
    p[2] = 0;
    __aeabi_memclr(&p[4], 0x98);
    s32 i = 0;
    p[5] = (s32)(s32)0x823F0203;
    u32* p2 = &p[42];
    s32 j = 0xC;
    do {
        p2[2] = 0;
        p2[3] = 0;
        p2[4] = 0;
        p2[5] = 0;
        *p2 = i;
        p2[1] = (s32)(s32)0x803F0232;
        j--;
        p2 = &p2[6];
        i++;
    } while (j != 0);
    p[114] = 0;
    p[115] = 0x100E0;
    u32* p3 = nn::gr::makeDisableTextureCommand(nn::gr::FragmentLight::makeDisableCommand(&p[116], true), true);
    *p3 = 0;
    p3[1] = 0x10062;
    p3[2] = 0;
    p3[3] = 0x10118;
    p3[4] = 0;
    p3[5] = 0x10047;
    u32* p4 = writeDefaultPixelState(&p3[6], true);
    *p4 = 0;
    p4[1] = 0xF011B;
    return &p4[2];
}

// The GPU wants a value and the difference to the next one in 11 and 13 bits.
void packFogTable(S_003CC288_* commands, S_003CC288* table, f32 lastDifference)
{
    s32 v6;
    s32 v7;
    s32 v8;
    s32 v;
    s32 v3;
    commands->unk8 = 0;
    commands->unkC = 0xF00E6;
    f32 x = table->unk0;
    f32 x2 = table->unk4 - x;
    if (x2 == 0.0f || 0xFF == (s32)((u32)(bits(x2) << 1) >> 0x18)) {
        v = 0;
    } else {
        f32 x3 = (x2 + 2.0f) * 2048.0f;
        if (!(0.0f > x3)) {
            if (x3 < 8192.0f) {
                if (x3 < 4096.0f) goto L27;
            } else {
                x3 = 8191.0f;
            }
            v = toUInt(x3 - 4096.0f);
            goto L2A;
        }
        x3 = 0.0f;
    L27:;
        v = toUInt(x3 + 4096.0f);
    }
L2A:;
    s32 v2 = 0x7FF;
    if (!(x <= 0.0f) && 0xFF != (s32)((u32)(bits(x) << 1) >> 0x18)) {
        f32 x4 = x * 2048.0f;
        v3 = x4 < 2048.0f ? toUInt(x4) : v2;
    } else {
        v3 = 0;
    }
    commands->unk10 = v | v3 << 0xD;
    s32 i = 1;
    commands->unk14 = 0x7FF00E8;
    s32 v4 = (s32)((u8*)commands + 0x18);
    do {
        s32 v5 = (s32)((u8*)table + i * 4);
        f32 x5 = field<f32>(v5, 0x0);
        if (!(x5 <= 0.0f) && 0xFF != (s32)((u32)(bits(x5) << 1) >> 0x18)) {
            f32 x6 = x5 * 2048.0f;
            v6 = x6 < 2048.0f ? toUInt(x6) : v2;
        } else {
            v6 = 0;
        }
        f32 x7 = field<f32>(v5, 0x4) - x5;
        if (x7 == 0.0f || 0xFF == (s32)((u32)(bits(x7) << 1) >> 0x18)) {
            v7 = 0;
        } else {
            f32 x8 = (x7 + 2.0f) * 2048.0f;
            if (!(0.0f > x8)) {
                if (x8 < 8192.0f) {
                    if (x8 < 4096.0f) goto L6B;
                } else {
                    x8 = 8191.0f;
                }
                v7 = toUInt(x8 - 4096.0f);
                goto L6E;
            }
            x8 = 0.0f;
        L6B:;
            v7 = toUInt(x8 + 4096.0f);
        }
    L6E:;
        i++;
        field<s32>(v4, 0x0) = v7 | v6 << 0xD;
        v4 += 4;
    } while (i < 0x7F);
    if (lastDifference == 0.0f || 0xFF == (s32)((u32)(bits(lastDifference) << 1) >> 0x18)) {
        v8 = 0;
    } else {
        f32 x9 = (lastDifference + 2.0f) * 2048.0f;
        if (!(0.0f > x9)) {
            if (x9 < 8192.0f) {
                if (x9 < 4096.0f) goto L8A;
            } else {
                x9 = 8191.0f;
            }
            v8 = toUInt(x9 - 4096.0f);
            goto L8D;
        }
        x9 = 0.0f;
    L8A:;
        v8 = toUInt(x9 + 4096.0f);
    }
L8D:;
    f32 x10 = field<f32>(table, i * 4);
    if (!(x10 <= 0.0f) && 0xFF != (s32)((u32)(bits(x10) << 1) >> 0x18)) {
        f32 x11 = x10 * 2048.0f;
        if (x11 < 2048.0f) v2 = toUInt(x11);
    } else {
        v2 = 0;
    }
    field<s32>(v4, 0x0) = v8 | v2 << 0xD;
    field<s32>(v4, 0x4) = 0;
}

// 256 parts are a full circle.
void nn::math::SinCosFIdx(f32* sin, f32* cos, f32 angle)
{
    f32 x = __builtin_fabsf(angle);
    while (x >= 65536.0f) {
        x -= 65536.0f;
    }
    nn::math::SinCosSample* sinCosSample = &sMathSinCosTable[(u8)(u16)toUInt(x)];
    f32 x2 = x - (f32)(u32)(u16)toUInt(x);
    f32 x3 = sinCosSample->mSin + x2 * sinCosSample->mSinStep;
    f32 x4 = sinCosSample->mCos + x2 * sinCosSample->mCosStep;
    if (angle < 0.0f) x3 = -x3;
    *sin = x3;
    *cos = x4;
}

sead::Matrix44f* nn::math::MTX44FrustumPivot(sead::Matrix44f* out, s32 posture, f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far)
{
    out->m[3][2] = -1.0f;
    f32 x = near * 2.0f;
    f32 x2 = 1.0f / (right - left);
    out->m[0][1] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][3] = 0.0f;
    f32 x3 = 1.0f / (top - bottom);
    f32 x4 = 1.0f / (far - near);
    out->m[0][0] = x * x2;
    out->m[0][2] = (right + left) * x2;
    out->m[1][1] = x * x3;
    out->m[1][2] = (top + bottom) * x3;
    out->m[2][2] = far * x4;
    out->m[2][3] = far * near * x4;
    nn::math::MTX44Pivot(out, posture);
    return out;
}

sead::Matrix34f* nn::ulcd::StereoCamera::calculateMatricesBase(sead::Matrix44f* leftProjection, sead::Matrix34f* leftView, sead::Matrix44f* rightProjection, f32 levelDistance, f32 factor, sead::Matrix34f* rightView, sead::Matrix44f* projection, sead::Matrix34f* view, bool isReal)
{
    sead::Vector3f vector5;
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    nn::ulcd::CameraAxes cameraAxes;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x23;
    f32 x24;
    f32 x22;
    f32 x19;
    f32 x20;
    f32 x21;
    f32 x = 0.0f;
    if (factor < x || factor > 1.0f) nndbgPanic();
    f32 m = projection->m[2][2];
    f32 m2 = projection->m[2][3];
    f32 m3 = projection->m[0][2];
    f32 m4 = projection->m[1][2];
    f32 x6 = m2 / m;
    f32 x7 = m2 / (projection->m[0][0] * m);
    f32 x8 = (m3 - 1.0f) * x7;
    f32 x9 = (m3 + 1.0f) * x7;
    f32 x10 = m2 / (projection->m[1][1] * m);
    f32 x11 = x9 - x8;
    f32 x12 = (m4 + 1.0f) * x10;
    f32 x13 = (m4 - 1.0f) * x10;
    f32 x14 = levelDistance / x6;
    f32 x15 = x11 * x14;
    f32 x16 = m2 / (m - 1.0f);
    f32 x17 = (x12 - x13) * x14;
    f32 x18 = x17 / data_0079D148;
    if (!isReal) {
        x19 = x12;
        x20 = x13;
        x21 = x8;
        x22 = x9;
        x23 = x6;
        x24 = x16;
        f32 limitParallax = mLimitParallax;
        mLevelDistance = levelDistance;
        if (!(x16 > levelDistance)) {
            mEyeOffset = x;
        } else {
            mEyeOffset = x16 / (x16 - levelDistance) * (limitParallax * x18);
        }
    } else {
        f32 x25 = data_0079D140 * x18;
        mLevelDistance = x25;
        x23 = x25 - (levelDistance - x6);
        x24 = x25 + (x16 - levelDistance);
        if (x23 <= x) x23 = x25 * 0.01f;
        if (x24 <= x23) x24 = x23 * 2.0f;
        f32 x26 = x23 / x25;
        x11 = x15 * x26;
        mEyeOffset = data_0079D13C * x18;
        f32 x27 = x17 * x26 / (x12 - x13);
        x19 = x27 * x12;
        x20 = x27 * x13;
        x21 = x27 * x8;
        x22 = x27 * x9;
    }
    f32 x28 = mEyeOffset * factor;
    mEyeOffset = x28;
    f32 levelDistance2 = mLevelDistance;
    if ((*(u8*)0x1FF81084) == 0) x = (*(f32*)0x1FF81080);
    f32 x29 = x * x28 * 0.5f;
    mEyeOffset = x29;
    f32 x30 = (levelDistance2 - x23) / levelDistance2 * x29;
    f32 x31 = x21 - x30 + x29;
    f32 x32 = x22 + x30 - x29;
    nn::math::MTX44Frustum(leftProjection, x31, x31 + x11, x20, x19, x23, x24);
    nn::math::MTX44Pivot(leftProjection, 1);
    nn::math::MTX44Frustum(rightProjection, x32 - x11, x32, x20, x19, x23, x24);
    nn::math::MTX44Pivot(rightProjection, 1);
    nn::ulcd::StereoCamera::getCameraInfo(view, &vector3, &cameraAxes);
    mPosition = vector3;
    mRightDirection = cameraAxes.mRight;
    mUpDirection = cameraAxes.mUp;
    f32 z = cameraAxes.mTarget.z;
    f32 x49 = mLevelDistance - levelDistance;
    copy<2>(&mTargetDirection, &cameraAxes.mTarget);
    mTargetDirection.z = z;
    f32 x50 = cameraAxes.mTarget.x;
    f32 x51 = vector3.x - x49 * x50;
    f32 y = cameraAxes.mTarget.y;
    f32 x52 = vector3.y - x49 * y;
    f32 z2 = cameraAxes.mTarget.z;
    f32 x53 = vector3.z - x49 * z2;
    f32 eyeOffset = mEyeOffset;
    f32 x54 = x51 - eyeOffset * cameraAxes.mRight.x;
    vector2.x = x54;
    vector.x = x54 + x50;
    f32 x55 = x52 - eyeOffset * cameraAxes.mRight.y;
    vector2.y = x55;
    vector.y = x55 + y;
    f32 x56 = x53 - mEyeOffset * cameraAxes.mRight.z;
    vector2.z = x56;
    vector.z = x56 + z2;
    nn::math::MTX34LookAt(leftView, &vector2, &cameraAxes.mUp, &vector);
    f32 eyeOffset2 = mEyeOffset;
    f32 x61 = x51 + eyeOffset2 * cameraAxes.mRight.x;
    vector5.x = x61;
    vector4.x = x61 + cameraAxes.mTarget.x;
    f32 x62 = x52 + eyeOffset2 * cameraAxes.mRight.y;
    vector5.y = x62;
    vector4.y = x62 + cameraAxes.mTarget.y;
    f32 x63 = x53 + mEyeOffset * cameraAxes.mRight.z;
    vector5.z = x63;
    vector4.z = x63 + cameraAxes.mTarget.z;
    nn::math::MTX34LookAt(rightView, &vector5, &cameraAxes.mUp, &vector4);
    mNearDistance = x23;
    mFarDistance = x24;
    mBottom = x13;
    mTop = x12;
    mNear = x6;
    mFar = x16;
    mLeft = x8;
    mRight = x9;
    mLevelWidth = mLevelDistance / x23 * x11;
    return rightView;
}

u32* nw::eft::System::writeCamera(u32* commands, sead::Matrix44f* projection, sead::Matrix34f* view, sead::Vector3f* cameraPosition)
{
    commands[3] = 0x1FF02C1;
    *commands = (s32)(s32)0x80000055;
    commands[1] = 0xF02C0;
    commands[2] = 0;
    commands[4] = bits(cameraPosition->z);
    commands[5] = bits(cameraPosition->y);
    commands[6] = bits(cameraPosition->x);
    commands[7] = bits(projection->m[0][3]);
    commands[8] = bits(projection->m[0][2]);
    commands[9] = bits(projection->m[0][1]);
    commands[10] = bits(projection->m[0][0]);
    commands[11] = bits(projection->m[1][3]);
    commands[12] = bits(projection->m[1][2]);
    commands[13] = bits(projection->m[1][1]);
    commands[14] = bits(projection->m[1][0]);
    commands[15] = bits(projection->m[2][3]);
    commands[16] = bits(projection->m[2][2]);
    commands[17] = bits(projection->m[2][1]);
    commands[18] = bits(projection->m[2][0]);
    commands[19] = bits(projection->m[3][3]);
    commands[20] = bits(projection->m[3][2]);
    commands[21] = bits(projection->m[3][1]);
    commands[22] = bits(projection->m[3][0]);
    commands[23] = bits(view->m[0][3]);
    commands[24] = bits(view->m[0][2]);
    commands[25] = bits(view->m[0][1]);
    commands[26] = bits(view->m[0][0]);
    commands[27] = bits(view->m[1][3]);
    commands[28] = bits(view->m[1][2]);
    commands[29] = bits(view->m[1][1]);
    commands[30] = bits(view->m[1][0]);
    commands[31] = bits(view->m[2][3]);
    commands[32] = bits(view->m[2][2]);
    commands[33] = bits(view->m[2][1]);
    commands[34] = bits(view->m[2][0]);
    commands[35] = 0;
    return &commands[36];
}

// Sets the numbers of drawn emitters and particles back.
void nw::eft::System::beginFrame()
{
    mCalculatedEmitterNum = 0;
    unk470 = 0;
    mEmittedParticleNum = 0;
    mDrawnParticleNum = 0;
    mDrawnEmitterNum = 0;
    unk468 = 0;
    mDrawnStripeVertexNum = 0;
    unk47C = 0;
    mDrawnStripeNum = 0;
    field<s32>(this, 0x488) = 0;
    field<s32>(this, 0x48C) = 0;
}

u32* nw::eft::System::calcAndDrawEmitterSet(u32* commands, nw::eft::EmitterSet* emitterSet, bool isStopped)
{
    s32 v8;
    u32* p = commands;
    s32 emitterNum = emitterSet->mEmitterNum;
    if (emitterNum > 0 || emitterSet->mPrev || emitterSet->mNext) {
        bool v = emitterSet->mIsHidden;
        s32 v2 = 0;
        if (v != v2) {
            v = emitterSet->mIsCalcStopped;
            v2 = 0;
            if (v != v2) return p;
        }
        s32 v3 = (emitterSet->mIsCalcStopped | isStopped) != 0 ? 1 : 0;
        if (emitterNum > 0) {
            s32 createdEmitterNum = emitterSet->mCreatedEmitterNum;
            s32 v4 = createdEmitterNum - 1;
            if (createdEmitterNum - 1 < 0) return p;
            do {
                nw::eft::EmitterInstance* emitters = emitterSet->mEmitters[v4];
                if (emitters->mCreateId == emitterSet->mCreateId) {
                    nw::eft::EmitterCalc* calc = emitters->mCalc;
                    if (calc) {
                        if (v3 == 0) {
                            calc->calcEmitter(emitters);
                            mCalculatedEmitterNum++;
                            calc = emitters->mCalc;
                            if (!calc) goto L7D;
                        }
                        p = calc->calcParticles(p, emitters, v3);
                        if (emitters->mController->mVisibilityFlags != 0 && !emitterSet->mIsHidden) {
                            v8 = 1;
                            mDrawnEmitterNum++;
                            mDrawnParticleNum = field<s32>(emitters->mCalc, 0x8) + mDrawnParticleNum;
                            mDrawnStripeVertexNum = field<s32>(emitters->mCalc, 0x10) + mDrawnStripeVertexNum;
                            mDrawnStripeNum = field<s32>(emitters->mCalc, 0x14) + mDrawnStripeNum;
                        } else {
                            v8 = 0;
                        }
                        nw::eft::EmitterData* data = emitters->mData;
                        if (data->mType == 1 && (s32)(data->mChildFlags & 1) != 0) {
                            nw::eft::EmitterCalc* calc2 = emitters->mCalc;
                            p = calc2->calcChildParticles(p, emitters, v3);
                            if (v8 != 0) mDrawnParticleNum += field<s32>(emitters->mCalc, 0x8);
                        }
                    }
                }
            L7D:;
                v4--;
            } while (v4 >= 0);
            if (emitterSet->mEmitterNum > 0) return p;
        }
        removeEmitterSetFromDrawList(emitterSet);
    }
    return p;
}

nw::eft::EmitterSet* nw::eft::System::removeEmitterSetFromDrawList(nw::eft::EmitterSet* emitterSet)
{
    s32 v = (s32)((u8*)this + emitterSet->mGroupId * 4);
    nw::eft::EmitterSet* next = emitterSet->mNext;
    if ((u32)field<s32>(v, 0x120) != (u32)(s32)emitterSet) {
        if ((u32)field<s32>(v, 0x220) == (u32)(s32)emitterSet) field<s32>(v, 0x220) = (s32)emitterSet->mPrev;
        nw::eft::EmitterSet* next2 = emitterSet->mNext;
        if (next2) next2->mPrev = emitterSet->mPrev;
        nw::eft::EmitterSet* prev = emitterSet->mPrev;
        if (prev) prev->mNext = emitterSet->mNext;
    } else {
        field<s32>(v, 0x120) = (s32)next;
        if (next) next->mPrev = NULL;
        s32 v2 = (s32)((u8*)this + emitterSet->mGroupId * 4);
        if ((u32)field<s32>(v2, 0x220) == (u32)(s32)emitterSet) field<s32>(v2, 0x220) = 0;
    }
    emitterSet->mNext = NULL;
    emitterSet->mPrev = NULL;
    return next;
}

// The number has 64 bits.
void nw::eft::System::setCallback(s32 a1, u32 index, s32 indexHigh, void* function)
{
    if (indexHigh - ((index >= 8) ^ 1) < 0) mDrawCallbacks[index] = function;
}

static void initCamera(RenderEnvironmentCamera* camera)
{
    if (camera == NULL) return;
    camera->mFlags = 0;
    camera->mProjectionKind = 0;
    nn::math::MTX34Copy(&camera->mProjection, nn::math::MTX34Identity());
    nn::math::MTX34Copy(&camera->mView, nn::math::MTX34Identity());
    camera->mNear = 0.0f;
    camera->mFar = 0.0f;
}

static u32* writeRenderState(nn::gr::RenderState* state, u32* commands)
{
    commands = writeCullMode(&state->mCullingTest, commands, false);
    commands = writeBlend(state, commands, false);
    commands = writeLogicOp(&state->mLogicOp, commands, false);
    commands = writeShadowMap(&state->mShadowMap, commands, false, true);
    commands = writeAlphaTest(&state->mAlphaTest, commands, false);
    commands = writeStencilTest(&state->mStencilTest, commands, false);
    commands = writeDepthTest(&state->mDepthTest, commands, false);
    return writeBufferAccess(&state->mFrameBufferAccess, commands, true);
}

void RenderEnvironment::initialize(void* buffer, RenderEnvironmentArg* arg)
{
    u8* next = (u8*)buffer;
    if (arg->mHasLightCommands) {
        // Behind the commands of two buffers for both eyes, their ranges and the lights.
        s32 commandSize = arg->mLightSetNum * 0xD0 + ((arg->mExtraCommandSize + 15) & ~15);
        next += commandSize * 4 + arg->mLightSetNum * (2 * sizeof(LightCommandRange) + 8 * sizeof(RecordedLight));
        mLightCommands = new (next) LightCommands;
        next += sizeof(LightCommands);
        mLightCommands->initialize(buffer, arg->mLightSetNum, arg->mExtraCommandSize, arg->mIsRightEye);
    }

    u32 cameraSize = (arg->mCameraNum + 1) * sizeof(RenderEnvironmentCamera);
    mCameras = (RenderEnvironmentCamera*)next;
    mCameraNum = cameraSize / sizeof(RenderEnvironmentCamera);
    for (u32 i = 0; i < (u32)mCameraNum; i++) initCamera(&mCameras[i]);
    next += cameraSize;

    u32 lightSetSize = arg->mLightSetNum * sizeof(RenderLightSet);
    mLightSets = (RenderLightSet*)next;
    mLightSetNum = lightSetSize / sizeof(RenderLightSet);
    for (u32 i = 0; i < (u32)mLightSetNum; i++) new (&mLightSets[i]) RenderLightSet;
    next += lightSetSize;

    u32 fogSize = arg->mFogNum * sizeof(RenderFog);
    mFogs = (RenderFog*)next;
    mFogNum = fogSize / sizeof(RenderFog);
    for (u32 i = 0; i < (u32)mFogNum; i++) new (&mFogs[i]) RenderFog;
    next += fogSize;

    if (arg->mHasDefaults) {
        mDefaults = new (next) RenderDefaults;

        u32* commands = (u32*)((s32)(mDefaults + 1) + 15 & ~15);
        u32* end = nn::gr::makeDisableTextureCommand(commands, true);
        end = nn::gr::FragmentLight::makeDisableCommand(end, true);
        nn::gr::Combiner combiner;
        combiner.mUnits[5].mRgbSources[0] = 0;
        combiner.mUnits[5].mAlphaSources[0] = 0;
        end = combiner.makeCommand(end);
        nn::gr::RenderState renderState;
        renderState.mCullingTest.mIsEnabled = false;
        if (arg->mIsBlendEnabled) renderState.mIsBlendEnabled = true;
        end = writeRenderState(&renderState, end);

        // The jump at the end, two words, has to end at a multiple of four words.
        while ((end - commands + 2) % 4 != 0) *end++ = 0;
        end = writeCommandJump(end, true);
        mDefaults->mCommands = commands;
        mDefaults->mCommandNum = end - commands;
    }
}

s32 RenderEnvironmentArg::calcBufferSize()
{
    s32 size = 0;
    u16 lightSetNum = mLightSetNum;
    if (mHasLightCommands) size = ((lightSetNum * 0xD0 + (mExtraCommandSize + 0xF & ~0xF) << 1) + (lightSetNum << 2) << 1) + (lightSetNum << 8) + 0x64;
    u16 fogNum = mFogNum;
    s32 total = (mCameraNum + 1) * 0x6C + (lightSetNum * 0xF + (lightSetNum << 6)) * 8 + fogNum * 0x218 + size;
    if (mHasDefaults) total += 0x1D0;
    return total;
}

s32 AnimBinding::bindMaterials(H3dAnimation* animation, H3dModel* model)
{
    s32 v3;
    s32 v = 0;
    s32 elementNum = animation->mElementNum;
    s32 v2 = v;
    if ((u32)elementNum > (u32)mNum) {
        v3 = (s32)(s32)0x80000001;
    } else {
        for (s32 i = 0; (u32)elementNum > (u32)i; i++) {
            H3dAnimElement* elements = animation->mElements[i];
            if (elements->mTarget == (H3dAnimTarget)48) {
                v2 = 1;
                mIndices[i] = 0;
            } else {
                const char* name = elements->mName;
                s32 v4 = model->mMaterialNames.find(name, getStringLength(name));
                if (v4 != 0xFFFF) {
                    v2 = 1;
                    mIndices[i] = v4;
                } else {
                    v = 1;
                    mIndices[i] = 0xFFFF;
                }
            }
            elementNum = animation->mElementNum;
        }
        while ((u32)mNum > (u32)elementNum) {
            s32 v6 = elementNum;
            elementNum++;
            mIndices[v6] = 0xFFFF;
        }
        v3 = (s32)(v2 == 0 ? (void*)(s32)0x80008000 : v != 0 ? (void*)0x4000 : NULL);
    }
    return v3;
}

s32 AnimBinding::bindBones(H3dAnimation* animation, H3dModel* model)
{
    s32 v3;
    s32 v = 0;
    s32 elementNum = animation->mElementNum;
    s32 v2 = v;
    if ((u32)elementNum > (u32)mNum) {
        v3 = (s32)(s32)0x80000001;
    } else {
        for (s32 i = 0; (u32)elementNum > (u32)i; i++) {
            H3dAnimElement* elements = animation->mElements[i];
            if (elements->mTarget == (H3dAnimTarget)48) {
                v2 = 1;
                mIndices[i] = 0;
            } else {
                const char* name = elements->mName;
                s32 v4 = model->mBoneNames.find(name, getStringLength(name));
                if (v4 != 0xFFFF) {
                    v2 = 1;
                    mIndices[i] = v4;
                } else {
                    v = 1;
                    mIndices[i] = 0xFFFF;
                }
            }
            elementNum = animation->mElementNum;
        }
        while ((u32)mNum > (u32)elementNum) {
            s32 v6 = elementNum;
            elementNum++;
            mIndices[v6] = 0xFFFF;
        }
        v3 = (s32)(v2 == 0 ? (void*)(s32)0x80008000 : v != 0 ? (void*)0x4000 : NULL);
    }
    return v3;
}

s32 AnimBinding::bindMeshes(H3dAnimation* animation, H3dModel* model)
{
    s32 v3;
    s32 v = 0;
    s32 elementNum = animation->mElementNum;
    s32 v2 = v;
    if ((u32)elementNum > (u32)mNum) {
        v3 = (s32)(s32)0x80000001;
    } else {
        for (s32 i = 0; (u32)elementNum > (u32)i; i++) {
            H3dAnimElement* elements = animation->mElements[i];
            if (elements->mTarget == (H3dAnimTarget)48) {
                v2 = 1;
                mIndices[i] = 0;
            } else {
                const char* name = elements->mName;
                s32 v4 = model->mMeshNodeNames.find(name, getStringLength(name));
                if (v4 != 0xFFFF) {
                    v2 = 1;
                    mIndices[i] = v4;
                } else {
                    v = 1;
                    mIndices[i] = 0xFFFF;
                }
            }
            elementNum = animation->mElementNum;
        }
        while ((u32)elementNum < (u32)mNum) {
            s32 v6 = elementNum;
            elementNum++;
            mIndices[v6] = 0xFFFF;
        }
        v3 = (s32)(v2 == 0 ? (void*)(s32)0x80008000 : v != 0 ? (void*)0x4000 : NULL);
    }
    return v3;
}

void AnimBinding::initialize(u16* indices, s32 num)
{
    mIndices = indices;
    mNum = num;
    if (num != 0) {
        s32 i = 0;
        do {
            num--;
            u16* p = &mIndices[i];
            i++;
            *p = 0xFFFF;
        } while (num != 0);
    }
}

void updateBillboards(H3dSkeletonState* skeleton, sead::Matrix34f* view, sead::Matrix34f* inverseView)
{
    sead::Matrix34f matrix;
    s32 parentNum = skeleton->mParentNum;
    for (s32 i = 0; i < parentNum; i++) {
        H3dBoneTransform* h3dBoneTransform = &skeleton->mTransforms[i];
        u32 flags = h3dBoneTransform->mFlags;
        if ((s32)(flags & 0x70000) != 0) {
            sead::Matrix34f* matrix34f = &skeleton->mMatrices[i];
            makeBillboardMatrix(flags, &matrix, view, matrix34f, &h3dBoneTransform->mMatrix);
            nn::math::MTX34Mult(matrix34f, inverseView, &matrix);
            h3dBoneTransform->mFlags |= 2;
        }
    }
}

void LightCommands::initialize(void* buffer, s32 lightSetNum, s32 extraCommandSize, bool isRightEye)
{
    WorkBuffer workBuffer;
    WorkBlock workBlock;
    s32 v3;
    s32 v4;
    s32 v8;
    s32 v = extraCommandSize + 0xF & ~0xF;
    mExtraCommandSize = v;
    workBuffer.mPosition = (s32)buffer;
    s32 i = 0;
    workBuffer.mEnd = (s32)((u8*)buffer + lightSetNum * 1096 + (v + 0xF & ~0xF) * 4);
    s32 v2 = lightSetNum * 0xD0 + v;
    do {
        LightCommandBuffer* lightCommandBuffer = &mBuffers[i];
        if (v2 == 0) {
            v3 = 0;
        } else {
            v3 = workBuffer.mPosition + 3 & ~3;
            workBuffer.mPosition = v3 + v2;
        }
        lightCommandBuffer->mLeftCommands = (u32*)v3;
        if (v2 == 0) {
            v4 = 0;
        } else {
            v4 = workBuffer.mPosition + 3 & ~3;
            workBuffer.mPosition = v4 + v2;
        }
        i++;
        lightCommandBuffer->mRightCommands = (u32*)v4;
    } while (i < 2);
    takeWork(&workBlock, &workBuffer, lightSetNum << 8, 4);
    s32 j = 0;
    s32 v5 = (u32)workBlock.mSize >> 8;
    mLights = (RecordedLight*)workBlock.mAddress;
    mLightSetNum = v5;
    if (v5 != 0) {
        do {
            RecordedLight* lights = mLights;
            RecordedLight* recordedLight = &lights[j * 8];
            if (&lights[j * 8]) __aeabi_vec_ctor_nocookie_nodtor(recordedLight, (void*)&func_003FA678, 32, 8);
            j++;
        } while ((u32)mLightSetNum > (u32)j);
    }
    s32 k = 0;
    s32 v7 = k;
    do {
        LightCommandBuffer* lightCommandBuffer2 = &mBuffers[k];
        if (lightSetNum << 2 == 0) {
            v8 = 0;
        } else {
            v8 = workBuffer.mPosition + 3 & ~3;
            workBuffer.mPosition = v8 + (lightSetNum << 2);
        }
        lightCommandBuffer2->mRanges = (LightCommandRange*)v8;
        lightCommandBuffer2->mRangeNum = lightSetNum & 0x3FFFFFFF;
        s32 m = 0;
        if ((lightSetNum & 0x3FFFFFFF) != 0) {
            do {
                LightCommandRange* ranges = lightCommandBuffer2->mRanges;
                LightCommandRange* lightCommandRange = &ranges[m];
                s32 v9 = m << 2;
                m++;
                if ((s32)((u8*)ranges + v9) != 0) {
                    lightCommandRange->mOffset = v7;
                    lightCommandRange->mSize = v7;
                }
            } while ((u32)lightCommandBuffer2->mRangeNum > (u32)m);
        }
        k++;
    } while (k < 2);
    mIsRightEye = isRightEye;
}

void LightCommands::record()
{
    s32 v9;
    s32 v = 0;
    s32 v2 = v;
    s32 lightSetNum = mLightSetNum;
    s32 v3 = (s32)((u8*)this + mBufferIndex * 32);
    u32* p = (u32*)field<s32>(v3, 0x10);
    u32* p2 = (u32*)field<s32>(v3, 0x14);
    if (lightSetNum > 0) {
        do {
            s32 i = 0;
            u32* p3 = p;
            s32 v4 = i;
            do {
                s32 v5 = (i << 4) + 0x144;
                RecordedLight* recordedLight = &mLights[v2 * 8 + i];
                if (recordedLight->mIsEnabled) {
                    *p = recordedLight->mLeftPositionXY;
                    *p2 = recordedLight->mRightPositionXY;
                    p[1] = v5 | (!recordedLight->mIsSpot ? 1 : 4) << 0x14 | (s32)0x800F0000;
                    p2[1] = v5 | (recordedLight->mIsSpot ? 4 : 1) << 0x14 | (s32)0x800F0000;
                    p[2] = recordedLight->mLeftPositionZ;
                    u32* p4 = &p[3];
                    p2[2] = recordedLight->mRightPositionZ;
                    u32* p5 = &p2[3];
                    if (recordedLight->mIsSpot) {
                        *p4 = recordedLight->mLeftSpotDirectionXY;
                        *p5 = recordedLight->mRightSpotDirectionXY;
                        p4[1] = recordedLight->mLeftSpotDirectionZ;
                        p4 = &p4[2];
                        p5[1] = recordedLight->mRightSpotDirectionZ;
                        p5 = &p5[2];
                    }
                    *p4 = v4;
                    p = &p4[1];
                    *p5 = v4;
                    p2 = &p5[1];
                }
                i++;
            } while (i < 8);
            if (p != p3) {
                s32 v6 = ((s32)((u8*)p + -(s32)p3) & ~3) + 8;
                if ((v6 & 0xF) == 0) {
                    if ((v6 & 0xF) == 0) goto L70;
                } else {
                    s32 v7 = 4 - ((u32)(v6 << 0x1C) >> 0x1E);
                    if (v7 <= 0) {
                        if ((v6 & 0xF) == 0) goto L70;
                    } else {
                        u32* p6 = &p[-1];
                        if ((v7 & 1) != 0) {
                            p6[1] = v4;
                            p6 = &p6[1];
                        }
                        s32 v8 = v7 >> 1;
                        if (v8 == 0) {
                            p = &p[v7];
                            if ((v6 & 0xF) == 0) goto L70;
                        } else {
                            do {
                                p6[1] = v4;
                                v8--;
                                p6[2] = v4;
                                p6 = &p6[2];
                            } while (v8 != 0);
                            p = &p[v7];
                            if ((v6 & 0xF) == 0) goto L70;
                        }
                    }
                }
                v9 = 4 - ((u32)(v6 << 0x1C) >> 0x1E);
                if (v9 > 0) {
                    u32* p7 = &p2[-1];
                    if ((v9 & 1) != 0) {
                        p7[1] = v4;
                        p7 = &p7[1];
                    }
                    s32 v10 = v9 >> 1;
                    if (v10 != 0) {
                        do {
                            p7[1] = v4;
                            v10--;
                            p7[2] = v4;
                            p7 = &p7[2];
                        } while (v10 != 0);
                    }
                    p2 = &p2[v9];
                }
            L70:;
                p = writeCommandJump(p, true);
                p2 = writeCommandJump(p2, true);
                v4 = (s32)((u8*)p + -(s32)p3) & ~3;
                field<u16>(field<s32>(v3, 0x8), v2 * 4) = v;
                v += v4;
            }
            s32 v13 = field<s32>(v3, 0x8) + (v2 << 2);
            v2++;
            field<u16>(v13, 0x2) = v4;
        } while (v2 < lightSetNum);
    }
    field<s32>(v3, 0x18) = v;
    field<u8>(v3, 0x24) = 1;
}

void Frustum::set(sead::Matrix44f* leftProjection, sead::Matrix44f* rightProjection, sead::Matrix34f* leftInverseView, f32 near, f32 far, sead::Matrix34f* rightInverseView)
{
    s32 bb0[37];
    f32 m = rightProjection->m[1][2];
    f32 m2 = rightProjection->m[0][2];
    f32 m3 = leftProjection->m[1][2];
    f32 m4 = rightProjection->m[1][0];
    f32 m5 = leftProjection->m[1][0];
    f32 m6 = rightProjection->m[0][1];
    f32 x = (m - 1.0f) * near / m4;
    field<f32>(bb0, 0x0) = x;
    f32 x2 = (m3 + 1.0f) * near / m5;
    f32 x3 = (m2 + 1.0f) * near / m6;
    field<f32>(bb0, 0x4) = x3;
    f32 x4 = (m2 - 1.0f) * near / m6;
    f32 x5 = 1.0f / near * far;
    field<f32>(bb0, 0x8) = -near;
    field<f32>(bb0, 0xC) = x2;
    field<f32>(bb0, 0x10) = x3;
    field<f32>(bb0, 0x14) = -near;
    field<f32>(bb0, 0x18) = x2;
    field<f32>(bb0, 0x1C) = x4;
    field<f32>(bb0, 0x20) = -near;
    field<f32>(bb0, 0x24) = x;
    field<f32>(bb0, 0x28) = x4;
    f32 x6 = (m3 - 1.0f) * near / m5 * x5;
    f32 x7 = (m + 1.0f) * near / m4 * x5;
    field<f32>(bb0, 0x2C) = -near;
    field<f32>(bb0, 0x30) = x6;
    field<f32>(bb0, 0x34) = x3 * x5;
    field<f32>(bb0, 0x38) = -far;
    field<f32>(bb0, 0x3C) = x7;
    field<f32>(bb0, 0x40) = x3 * x5;
    field<f32>(bb0, 0x44) = -far;
    field<f32>(bb0, 0x48) = x7;
    field<f32>(bb0, 0x4C) = x4 * x5;
    field<f32>(bb0, 0x50) = -far;
    field<f32>(bb0, 0x54) = x6;
    field<f32>(bb0, 0x58) = x4 * x5;
    field<f32>(bb0, 0x5C) = -far;
    nn::math::VEC3Transform((sead::Vector3f*)bb0, rightInverseView, (sead::Vector3f*)bb0);
    nn::math::VEC3Transform((sead::Vector3f*)((s32)bb0 + 0xC), leftInverseView, (sead::Vector3f*)((s32)bb0 + 0xC));
    nn::math::VEC3Transform((sead::Vector3f*)((s32)bb0 + 0x18), leftInverseView, (sead::Vector3f*)((s32)bb0 + 0x18));
    nn::math::VEC3Transform((sead::Vector3f*)((s32)bb0 + 0x24), rightInverseView, (sead::Vector3f*)((s32)bb0 + 0x24));
    nn::math::VEC3Transform((sead::Vector3f*)((s32)bb0 + 0x30), leftInverseView, (sead::Vector3f*)((s32)bb0 + 0x30));
    nn::math::VEC3Transform((sead::Vector3f*)((s32)bb0 + 0x3C), rightInverseView, (sead::Vector3f*)((s32)bb0 + 0x3C));
    nn::math::VEC3Transform((sead::Vector3f*)((s32)bb0 + 0x48), rightInverseView, (sead::Vector3f*)((s32)bb0 + 0x48));
    nn::math::VEC3Transform((sead::Vector3f*)((s32)bb0 + 0x54), leftInverseView, (sead::Vector3f*)((s32)bb0 + 0x54));
    setBox((sead::Vector3f*)bb0, 8);
    f32 x43 = field<f32>(bb0, 0x0);
    f32 x44 = field<f32>(bb0, 0x4);
    f32 x45 = field<f32>(bb0, 0x8);
    f32 x46 = field<f32>(bb0, 0x30) - x43;
    f32 x47 = field<f32>(bb0, 0x34) - x44;
    f32 x48 = field<f32>(bb0, 0x38) - x45;
    f32 x51 = field<f32>(bb0, 0x18);
    f32 x49 = field<f32>(bb0, 0x1C);
    f32 x50 = field<f32>(bb0, 0x20);
    f32 x52 = 1.0f / __builtin_sqrtf(x46 * x46 + x47 * x47 + x48 * x48);
    f32 x53 = field<f32>(bb0, 0x48) - x51;
    f32 x54 = field<f32>(bb0, 0x4C) - x49;
    f32 x55 = field<f32>(bb0, 0x50) - x50;
    field<f32>(bb0, 0x78) = x43 + x46 * x52;
    field<f32>(bb0, 0x7C) = x44 + x47 * x52;
    field<f32>(bb0, 0x80) = x45 + x48 * x52;
    f32 x56 = 1.0f / __builtin_sqrtf(x53 * x53 + x54 * x54 + x55 * x55);
    field<f32>(bb0, 0x84) = x51 + x53 * x56;
    field<f32>(bb0, 0x88) = x49 + x54 * x56;
    field<f32>(bb0, 0x8C) = x50 + x55 * x56;
    mPlanes[0].set((sead::Vector3f*)((s32)bb0 + 0x78), (sead::Vector3f*)((s32)bb0 + 0x24), (sead::Vector3f*)bb0);
    mPlanes[1].set((sead::Vector3f*)((s32)bb0 + 0x84), (sead::Vector3f*)((s32)bb0 + 0xC), (sead::Vector3f*)((s32)bb0 + 0x18));
    mPlanes[2].set((sead::Vector3f*)((s32)bb0 + 0x84), (sead::Vector3f*)((s32)bb0 + 0x18), (sead::Vector3f*)((s32)bb0 + 0x24));
    mPlanes[3].set((sead::Vector3f*)((s32)bb0 + 0x78), (sead::Vector3f*)bb0, (sead::Vector3f*)((s32)bb0 + 0xC));
    mPlanes[4].set((sead::Vector3f*)((s32)bb0 + 0x48), (sead::Vector3f*)((s32)bb0 + 0x54), (sead::Vector3f*)((s32)bb0 + 0x30));
    mPlanes[5].set((sead::Vector3f*)((s32)bb0 + 0x18), (sead::Vector3f*)((s32)bb0 + 0xC), (sead::Vector3f*)bb0);
    s32 i = 0;
    do {
        Plane* plane = &mPlanes[i];
        i++;
        f32 x81 = plane->mNormal.x;
        f32 y = plane->mNormal.y;
        f32 z = plane->mNormal.z;
        f32 x82 = 1.0f / __builtin_sqrtf(x81 * x81 + y * y + z * z);
        plane->mNormal.x = x81 * x82;
        plane->mNormal.y *= x82;
        plane->mNormal.z *= x82;
        plane->mDistance *= x82;
    } while (i < 6);
}

void makeBillboardMatrix(s32 kind, sead::Matrix34f* out, sead::Matrix34f* view, sead::Matrix34f* world, void* bone)
{
    f32 m = world->m[0][1];
    f32 m2 = world->m[0][0];
    f32 m3 = world->m[0][2];
    f32 m4 = world->m[2][0];
    f32 m5 = world->m[2][1];
    f32 m6 = world->m[2][2];
    f32 m7 = world->m[1][1];
    f32 m8 = world->m[1][0];
    f32 m9 = world->m[1][2];
    sead::Matrix34f* matrix34f = (sead::Matrix34f*)(kind & 0x70000);
    sead::Matrix34f* matrix34f2 = matrix34f;
    f32 x = __builtin_sqrtf(m * m + m7 * m7 + m5 * m5);
    f32 x2 = __builtin_sqrtf(m2 * m2 + m8 * m8 + m4 * m4);
    f32 x3 = __builtin_sqrtf(m3 * m3 + m9 * m9 + m6 * m6);
    out->m[0][3] = view->m[0][1] * world->m[1][3] + view->m[0][2] * world->m[2][3] + (view->m[0][3] + view->m[0][0] * world->m[0][3]);
    out->m[1][3] = view->m[1][1] * world->m[1][3] + view->m[1][2] * world->m[2][3] + (view->m[1][3] + view->m[1][0] * world->m[0][3]);
    out->m[2][3] = view->m[2][1] * world->m[1][3] + view->m[2][2] * world->m[2][3] + (view->m[2][3] + view->m[2][0] * world->m[0][3]);
    if ((u32)(s32)matrix34f2 == (u32)0x50000) {
        makeScreenViewpointBillboard(out, (sead::Matrix34f*)bone);
    } else if ((s32)matrix34f2 > 0x50000) {
        if ((u32)(s32)matrix34f == (u32)0x60000) {
            makeYAxialBillboard(out, view, world);
        } else if ((u32)(s32)matrix34f == (u32)0x70000) {
            makeYAxialViewpointBillboard(out, view, world);
        }
    } else if ((u32)(s32)matrix34f == (u32)0x20000) {
        matrix34f = out;
        makeWorldBillboard(matrix34f, view, world);
    } else if ((u32)(s32)matrix34f == (u32)0x30000) {
        makeWorldViewpointBillboard(out, view, world);
    } else if ((u32)(s32)matrix34f == (u32)0x40000) {
        matrix34f = out;
        makeScreenBillboard(matrix34f, (sead::Matrix34f*)bone);
    }
    f32 x28 = out->m[0][1] * x;
    f32 x29 = out->m[0][2] * x3;
    f32 x30 = out->m[1][0] * x2;
    f32 x31 = out->m[1][1] * x;
    f32 x32 = out->m[1][2] * x3;
    f32 x33 = out->m[2][0] * x2;
    f32 x34 = out->m[2][1] * x;
    f32 x35 = out->m[2][2] * x3;
    out->m[0][0] *= x2;
    out->m[0][1] = x28;
    out->m[0][2] = x29;
    out->m[1][0] = x30;
    out->m[1][1] = x31;
    out->m[1][2] = x32;
    out->m[2][0] = x33;
    out->m[2][1] = x34;
    out->m[2][2] = x35;
}

// 128 values from the near to the far plane, as the GPU wants them; the result is the difference to the one after the last.
f32 makeFogTable(S_003CC288* table, s32 type, sead::Matrix44f* inverseProjection, f32 near, f32 far, f32 density, f32 cameraNear, f32 cameraFar)
{
    s32 j;
    f32 x13;
    s32 k;
    f32 x8;
    f32 x20;
    s32 m;
    f32 x26;
    s32 n;
    s32 i;
    f32 x5;
    f32 x6;
    f32 x = 1.0f / (cameraFar - cameraNear);
    f32 x2 = 0.0f;
    switch (type) {
    case 0:
        i = 0;
        for (;;) {
            f32 x3 = (cameraNear + (f32)(u32)i * -0.0078125f) * x;
            if (x3 > x2) {
                x3 = x2;
            } else if (x3 < -1.0f) {
                x3 = -1.0f;
            }
            f32 x4 = -(inverseProjection->m[2][2] * x3 + inverseProjection->m[2][3]) / (inverseProjection->m[3][3] + inverseProjection->m[3][2] * x3);
            x5 = x4 <= near ? 1.0f : (x4 > far ? x2 : (far - x4) / (far - near));
            if (i >= 128) break;
            s32 v = (s32)((u8*)table + i * 4);
            i++;
            field<f32>(v, 0x0) = x5;
        }
        x2 = x5 - table->unk1FC;
        return x2;
    case 1:
        x6 = x2;
        j = 0;
        for (;;) {
            f32 x7 = (cameraNear + (f32)(u32)j * -0.0078125f) * x;
            x8 = x6;
            if (x7 > x8) {
                x7 = x8;
            } else if (x7 < -1.0f) {
                x7 = -1.0f;
            }
            f32 x9 = -(inverseProjection->m[2][2] * x7 + inverseProjection->m[2][3]) / (inverseProjection->m[3][3] + inverseProjection->m[3][2] * x7);
            if (x9 <= near) {
                x8 = 1.0f;
            } else if (!(x9 > far)) {
                x8 = expF(-((x9 - near) * density / (far - near)));
            }
            if (j >= 128) break;
            s32 v4 = (s32)((u8*)table + j * 4);
            j++;
            field<f32>(v4, 0x0) = x8;
        }
        break;
    case 2:
        x13 = x2;
        k = 0;
        for (;;) {
            f32 x14 = (cameraNear + (f32)(u32)k * -0.0078125f) * x;
            x8 = x13;
            if (x14 > x8) {
                x14 = x8;
            } else if (x14 < -1.0f) {
                x14 = -1.0f;
            }
            f32 x15 = -(inverseProjection->m[2][2] * x14 + inverseProjection->m[2][3]) / (inverseProjection->m[3][3] + inverseProjection->m[3][2] * x14);
            if (x15 <= near) {
                x8 = 1.0f;
            } else if (!(x15 > far)) {
                f32 x16 = (x15 - near) * density / (far - near);
                x8 = expF(-(x16 * x16));
            }
            if (k >= 128) break;
            s32 v7 = (s32)((u8*)table + k * 4);
            k++;
            field<f32>(v7, 0x0) = x8;
        }
        break;
    case 3:
        x20 = x2;
        m = 0;
        for (;;) {
            f32 x21 = (cameraNear + (f32)(u32)m * -0.0078125f) * x;
            if (x21 > x20) {
                x21 = x20;
            } else if (x21 < -1.0f) {
                x21 = -1.0f;
            }
            f32 x22 = -(inverseProjection->m[2][2] * x21 + inverseProjection->m[2][3]) / (inverseProjection->m[3][3] + inverseProjection->m[3][2] * x21);
            if (x22 <= near) {
                x8 = 1.0f;
            } else {
                x8 = expF(-((x22 - near) * density / (far - near)));
            }
            if (m >= 128) break;
            s32 v10 = (s32)((u8*)table + m * 4);
            m++;
            field<f32>(v10, 0x0) = x8;
        }
        break;
    case 4:
        x26 = x2;
        n = 0;
        for (;;) {
            f32 x27 = (cameraNear + (f32)(u32)n * -0.0078125f) * x;
            if (x27 > x26) {
                x27 = x26;
            } else if (x27 < -1.0f) {
                x27 = -1.0f;
            }
            f32 x28 = -(inverseProjection->m[2][2] * x27 + inverseProjection->m[2][3]) / (inverseProjection->m[3][3] + inverseProjection->m[3][2] * x27);
            if (x28 <= near) {
                x8 = 1.0f;
            } else {
                f32 x29 = (x28 - near) * density / (far - near);
                x8 = expF(-(x29 * x29));
            }
            if (n >= 128) break;
            s32 v13 = (s32)((u8*)table + n * 4);
            n++;
            field<f32>(v13, 0x0) = x8;
        }
        break;
    default:
        return x2;
    }
    return x8 - table->unk1FC;
}

void nw::lyt::initialize(nw::os::IAllocator* allocator, nw::os::IAllocator* deviceAllocator)
{
    nw::lyt::setAllocator(allocator);
    sLayoutDeviceAllocator = deviceAllocator;
}

void nw::font::RectDrawer::initialize(void* shader, void* a2)
{
    if (!mIsOwnBuffer) {
        initializeWithBuffer(nw::lyt::allocateDeviceMemory(nw::font::RectDrawer::getBufferSize(shader), 4), shader);
        mIsOwnBuffer = true;
    }
}

nw::font::RectDrawer::RectDrawer()
{
    mBuffer = NULL;
    mIsInitialized = false;
    mIsBufferOwned = false;
    mIsOwnBuffer = false;
}

void nw::lyt::setAllocator(nw::os::IAllocator* allocator)
{
    sLayoutAllocator = allocator;
}

void* nw::lyt::allocateDeviceMemory(s32 size, s32 alignment)
{
    nw::os::IAllocator* sLayoutDeviceAllocator2 = sLayoutDeviceAllocator;
    return sLayoutDeviceAllocator2->alloc(size, (u8)alignment);
}

void nw::font::RectDrawer::initializeWithBuffer(void* buffer, void* shader)
{
    if (!mIsInitialized) {
        makeCommands(buffer, shader);
        mIsInitialized = true;
        mIsBufferOwned = false;
    }
}

void nw::font::RectDrawer::makeCommands(void* buffer, void* shader)
{
    s32 b98[29];
    s32 v24;
    s32 v40;
    s32 v81;
    s32 v101;
    s32 v = (s32)((u8*)shader + field<s32>(shader, 0x4) * 4 + 0x8);
    s32 v2 = field<s32>(shader, 0x8);
    mBuffer = buffer;
    s32 v3 = field<s32>(v, 0xC);
    s32 v4 = ((u32)v3 >> 7) * 0x84;
    if ((v3 & 0x7F) != 0) v4 = v4 + ((v3 & 0x7F) + 4 & ~1);
    s32 v5 = field<s32>(v, 0x14);
    s32 v6 = ((u32)v5 >> 7) * 0x84;
    if ((v5 & 0x7F) != 0) v6 = v6 + ((v5 & 0x7F) + 4 & ~1);
    s32 v7 = field<s32>(shader, v2 + 0x1C);
    s32 v8 = (v4 + v6 + v7 * 6) * 4 + 0x350;
    mSetupCommands.initialize(buffer, v8, 1);
    mFinishCommands.initialize((u8*)buffer + v8, 0x28, 1);
    void* p = (u8*)buffer + v8 + 0x28;
    field<s32>(b98, 0x28) = (s32)p;
    for (s32 i = 0; i < 0x17; i++) {
        s32 v13 = (s32)data_006A837C;
        s32 j = 0;
        s32 k = 6;
        s32 v14 = (s32)((u8*)p + i * 96);
        do {
            s32 v15 = field<s32>(v13, 0x0);
            v13 += 4;
            s32 v16 = v14 + (j << 4);
            j++;
            field<f32>(v16, 0x0) = (f32)i;
            field<f32>(v16, 0x4) = (f32)v15;
            field<f32>(v16, 0x8) = (v15 & 1) != 0 ? 1.0f : 0.0f;
            k--;
            field<f32>(v16, 0xC) = (u32)(v15 + 1) >= 3 ? -1.0f : 0.0f;
        } while (k != 0);
    }
    flushDataCache(p, 0x8A0);
    mSetupCommands.add((void*)data_006A81A4, 0x140);
    s32 v22 = field<s32>(v, 0x8) + v;
    s32 v23 = field<s32>(v, 0xC);
    for (s32 v21 = 0; (u32)v23 > (u32)v21; v21 += v24) {
        v24 = v23 - v21;
        s32 v25 = data_006A82E8;
        s32 v26 = data_006A82EC;
        s32 v27 = data_006A82F0;
        field<s32>(b98, 0x18) = v21;
        if ((u32)v24 >= 128) v24 = 128;
        field<s32>(b98, 0x1C) = v25;
        field<s32>(b98, 0x20) = v26;
        field<s32>(b98, 0x24) = v27;
        s32 v28 = field<s32>(v22, v21 * 4);
        field<s32>(b98, 0x24) = (v24 << 0x14) + (s32)(s32)0xFFF00000 | 0xF02CC;
        field<s32>(b98, 0x20) = v28;
        mSetupCommands.add((void*)((s32)b98 + 0x18), 16);
        mSetupCommands.add((void*)(v22 + (v21 << 2) + 4), (v24 << 2) - 4);
        mSetupCommands.align(8);
        v23 = field<s32>(v, 0xC);
    }
    mSetupCommands.add((void*)data_006A8024, 8);
    s32 v38 = field<s32>(v, 0x10) + v;
    s32 v39 = field<s32>(v, 0x14);
    for (s32 v37 = 0; (u32)v39 > (u32)v37; v37 += v40) {
        v40 = v39 - v37;
        s32 v41 = data_006A82F8;
        s32 v42 = data_006A82FC;
        s32 v43 = data_006A8300;
        if ((u32)v40 >= 128) v40 = 128;
        field<s32>(b98, 0x1C) = v41;
        field<s32>(b98, 0x18) = v37;
        field<s32>(b98, 0x20) = v42;
        field<s32>(b98, 0x24) = v43;
        field<s32>(b98, 0x20) = field<s32>(v38, v37 * 8);
        field<s32>(b98, 0x24) = 0xF02D6 | (v40 << 0x14) + (s32)(s32)0xFFF00000;
        mSetupCommands.add((void*)((s32)b98 + 0x18), 16);
        for (s32 m = 1; (u32)v40 > (u32)m; m++) {
            mSetupCommands.add((void*)(v38 + (v37 + m) * 8), 4);
        }
        mSetupCommands.align(8);
        v39 = field<s32>(v, 0x14);
    }
    s32 v50 = (s32)((u8*)shader + field<s32>(shader, v2 + 0x18) + v2);
    for (s32 n = 0; (u32)field<s32>(shader, v2 + 0x1C) > (u32)n; n++) {
        s32 v51 = v50 + n * 0x14;
        copy<6>(b98, (void*)data_006A8304);
        field<s32>(b98, 0x0) = (u8)field<u16>(v51, 0x2);
        field<s32>(b98, 0x8) = (u32)(field<s32>(v51, 0xC) << 8) >> 0x18 | field<s32>(v51, 0x10) << 8;
        field<s32>(b98, 0xC) = field<s32>(v51, 0xC) << 16 | (u32)(field<s32>(v51, 0x8) << 8) >> 16;
        field<s32>(b98, 0x10) = field<s32>(v51, 0x4) & 0xFFFFFF | field<s32>(v51, 0x8) << 0x18;
        mSetupCommands.add(b98, 0x18);
    }
    s32 v54 = nngxGetPhysicalAddr((void*)field<s32>(b98, 0x28));
    s32 v56 = data_006A843C;
    s32 v57 = data_006A842C;
    s32 v58 = data_006A8430;
    field<s32>(b98, 0x20) = data_006A8440;
    field<s32>(b98, 0x8) = (u32)(v54 & ~0xF) >> 4 << 1;
    field<s32>(b98, 0xC) = v57;
    field<s32>(b98, 0x10) = v58;
    field<s32>(b98, 0x14) = 0;
    field<s32>(b98, 0x18) = v54 - (v54 & ~0xF) & 0xFFFFFFF;
    field<s32>(b98, 0x1C) = v56;
    mSetupCommands.add((void*)((s32)b98 + 8), 0x1C);
    mSetupCommands.add((void*)data_006A8394, 0x94);
    s32 v63 = data_006A831C;
    s32 v65 = data_006A8320;
    s32 v66 = data_006A8324;
    s32 v64 = data_006A8328;
    s32 v67 = data_006A8330;
    field<s32>(b98, 0x10) = data_006A832C;
    field<s32>(b98, 0x14) = v67;
    field<s32>(b98, 0x0) = v63;
    field<s32>(b98, 0x4) = v65;
    field<s32>(b98, 0x8) = v66;
    field<s32>(b98, 0xC) = v64;
    field<s32>(b98, 0x10) = field<s32>(shader, v2 + 0x8) | 0x7FFF0000;
    mSetupCommands.add(b98, 0x18);
    s32 v70 = 0;
    field<s32>(b98, 0x60) = 0;
    field<s32>(b98, 0x64) = 0;
    do {
        s32 v71 = (s32)b98 + (v70 << 2) + 64;
        field<u8>(b98, v70 + 0x68) = 0;
        v70++;
        field<s32>(v71, 0x0) = 0x1F1F1F1F;
    } while ((u32)v70 < 7);
    s32 v72 = 0;
    s32 v73 = (s32)((u8*)shader + field<s32>(shader, v2 + 0x28) + v2);
    s32 v74 = field<s32>(shader, v2 + 0x2C);
    if ((u32)v74 > 7 || v74 != 0) {
        do {
            s32 v75 = v73 + (v72 << 3);
            if (field<u16>(v75, 0x0) != 9) {
                field<u8>(b98, field<u16>(v75, 0x2) + 0x68) = 1;
                u16 v76 = field<u16>(v75, 0x0);
                u16 v77 = field<u16>(v75, 0x4);
                u16 v78 = field<u16>(v75, 0x2);
                field<u8>(b98, v76 + 0x60) = v77;
                s32 v79 = data_006A802C[v76];
                s32 v80 = (s32)b98 + (v78 << 2) + 64;
                if ((v77 & 1) != 0) {
                    field<u8>(v80, 0x0) = v79;
                    v79 = (u8)(v79 + 1);
                }
                if ((field<u16>(v75, 0x4) & 2) != 0) {
                    field<u8>(v80, 0x1) = v79;
                    v79 = (u8)(v79 + 1);
                }
                if ((field<u16>(v75, 0x4) & 4) != 0) {
                    field<u8>(v80, 0x2) = v79;
                    v79 = (u8)(v79 + 1);
                }
                if ((field<u16>(v75, 0x4) & 8) != 0) field<u8>(v80, 0x3) = v79;
            }
            v81 = field<s32>(shader, v2 + 0x2C);
            v72++;
            if ((u32)v81 > 7) v81 = 7;
        } while ((u32)v81 > (u32)v72);
    }
    s32 v82 = (s32)b98 + 0x67;
    s8 v83 = field<s8>(b98, 0x68);
    s32 v84 = 0;
    s32 v85 = v84;
    for (s32 v86 = 3; v86 != 0; v86--) {
        s8 v87 = field<s8>(v82, 0x2);
        v82 += 2;
        if (v83 != 0) v84++;
        v83 = field<s8>(v82, 0x1);
        if (v87 != 0) v85++;
    }
    s32 v88 = v84 + v85;
    if (field<u8>(b98, 0x6E) != 0) v88++;
    copy<8>((void*)((s32)b98 + 8), (void*)data_006A8334);
    copy<6>((void*)((s32)b98 + 0x28), (void*)data_006A8354);
    u16 v89 = field<u16>(shader, v2 + 0x12);
    field<s32>(b98, 0x10) = v88 - 1;
    field<s32>(b98, 0x28) = v88 - 1;
    field<s32>(b98, 0x8) = v89;
    field<s32>(b98, 0x38) = v88;
    field<s32>(b98, 0x30) = v88 - 1;
    mSetupCommands.add((void*)((s32)b98 + 8), 0x38);
    field<s32>(b98, 0x4) = data_006A8038;
    field<s32>(b98, 0x0) = field<s32>(b98, 0x40);
    mSetupCommands.add(b98, 8);
    mSetupCommands.add((void*)((s32)b98 + 0x44), 0x18);
    u8 v96 = field<u8>(b98, 0x60);
    s32 v97 = 0;
    u8 v98 = field<u8>(b98, 0x62);
    if ((v96 & 1) != 0) v97 = 1;
    if ((v96 & 2) != 0) v97++;
    if ((v96 & 4) != 0) v97++;
    if ((v96 & 8) != 0) v97++;
    u8 v99 = field<u8>(b98, 0x67);
    s32 v100 = v97 >= 3 ? 1 : 0;
    if (v99 == 0) {
        v101 = field<u8>(b98, 0x61);
        if (v101 == 0) goto L18E;
    }
    v101 = 1;
L18E:;
    s32 v102 = field<u8>(b98, 0x63);
    if (v102 != 0) v102 = 1;
    s32 v103 = field<u8>(b98, 0x65);
    s32 v104 = v100 | (v98 != 0 ? 1 : 0) << 1 | v102 << 8;
    u8 v105 = field<u8>(b98, 0x66);
    if (v103 != 0) v103 = 1;
    s32 v106 = field<u8>(b98, 0x64);
    s32 v107 = v104 | v103 << 9;
    s32 v108 = v106;
    if (v108 != 0) v106 = 1;
    s32 v109 = v107 | (v105 != 0 ? 1 : 0) << 0xA | v106 << 16 | v101 << 0x18;
    s32 v110 = v109 & 0x10700;
    s32 v111 = data_006A8370;
    if (v110 != 0) v110 = 1;
    s32 v112 = data_006A8378;
    field<s32>(b98, 0x8) = v110;
    field<s32>(b98, 0xC) = v111;
    field<s32>(b98, 0x10) = v109;
    field<s32>(b98, 0x14) = v112;
    mSetupCommands.add((void*)((s32)b98 + 8), 16);
    mSetupCommands.add((void*)data_006A8064, 0xD8);
    mIndices = (void*)(v54 & ~0xF);
    mFinishCommands.add((void*)data_006A813C, 0x28);
}

void Frustum::setBox(sead::Vector3f* points, s32 num)
{
    f32 x;
    f32 y = points->y;
    f32 z = points->z;
    s32 i = 1;
    mMin.x = points->x;
    mMin.y = y;
    mMin.z = z;
    f32 y2 = points->y;
    f32 z2 = points->z;
    mMax.x = points->x;
    mMax.y = y2;
    mMax.z = z2;
    if ((u32)num > 1) {
        do {
            sead::Vector3f* vector3f = &points[i];
            x = vector3f->x;
            if (x < mMin.x) {
                mMin.x = x;
            } else {
                f32 x2 = mMax.x;
                if (!(x > x2)) x = x2;
                mMax.x = x;
            }
            f32 y3 = vector3f->y;
            if (y3 < mMin.y) {
                mMin.y = y3;
            } else {
                f32 y4 = mMax.y;
                if (!(y3 > y4)) y3 = y4;
                mMax.y = y3;
            }
            f32 z3 = vector3f->z;
            if (z3 < mMin.z) {
                mMin.z = z3;
            } else {
                f32 z4 = mMax.z;
                if (!(z3 > z4)) z3 = z4;
                mMax.z = z3;
            }
            i++;
        } while ((u32)i < (u32)num);
    }
}

void Plane::set(sead::Vector3f* a, sead::Vector3f* b, sead::Vector3f* c)
{
    f32 z = a->z;
    f32 x = c->x - a->x;
    f32 x2 = c->y - a->y;
    f32 x3 = c->z - z;
    f32 x4 = b->x - a->x;
    f32 x5 = b->y - a->y;
    f32 x6 = b->z - z;
    f32 x7 = x3 * x4 - x * x6;
    f32 x8 = x * x5 - x2 * x4;
    f32 x9 = x2 * x6 - x3 * x5;
    f32 x10 = 1.0f / __builtin_sqrtf(x9 * x9 + x7 * x7 + x8 * x8);
    mNormal.x = x9 * x10;
    mNormal.y = x7 * x10;
    mNormal.z = x8 * x10;
    mDistance = -(x9 * x10 * a->x + x7 * x10 * a->y + x8 * x10 * a->z);
}

bool MessageProject::load(void* data, sead::Heap* heap)
{
    LMS_Color lMS_Color;
    S_00490724_14* s_00490724_142;
    sMessageProjectHeap = heap;
    LMS_SetMemFuncs((void*)&allocateMessageProjectMemory, (void*)&freeMessageProjectMemory);
    unk4 = LMS_InitProject(data);
    LMS_SetMemFuncs(NULL, NULL);
    sMessageProjectHeap = NULL;
    s32 v2 = LMS_GetColorNum(unk4);
    if (v2 > 0) {
        void* p = operator new[]((v2 << 2) + 8, heap, 4);
        if (p) {
            field<s32>(p, 0x0) = 4;
            field<s32>(p, 0x4) = v2;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p + 0x8, (void*)&func_0049EE00, 4, v2);
            p = (u8*)p + 0x8;
        }
        if (p) {
            mColors = p;
            mColorNum = v2;
        }
        s32 colorNum = mColorNum;
        void* colors = mColors;
        s32 v6 = 0;
        if (colorNum != 0) {
            do {
                LMS_GetColor(unk4, v6, &lMS_Color);
                s32 v9 = (s32)((u8*)colors + v6 * 4);
                u8 g = lMS_Color.mG;
                u8 b = lMS_Color.mB;
                u8 a = lMS_Color.mA;
                field<u8>(v9, 0x3) = lMS_Color.mR;
                field<u8>(v9, 0x2) = g;
                v6++;
                field<u8>(v9, 0x1) = b;
                field<u8>(v9, 0x0) = a;
            } while (v6 != colorNum);
        }
    }
    s32 v10 = LMS_GetStyleNum(unk4);
    if (v10 > 0) {
        void* p3 = operator new[](v10 << 4, heap, 4);
        if (p3) {
            unk14 = (S_00490724_14*)p3;
            unk10 = v10;
        }
        s32 v13 = unk10;
        S_00490724_14* s_00490724_14 = unk14;
        s32 v14 = 0;
        if (v13 != 0) {
            do {
                s_00490724_14[v14].unk0 = LMS_GetStyleRegionWidth(unk4, v14);
                s_00490724_14[v14].unk4 = LMS_GetStyleLineNum(unk4, v14);
                s32 v17 = LMS_GetStyleFontIndex(unk4, v14);
                if (v17 < 0) {
                    s_00490724_14[v14].unk8 = -1;
                } else {
                    s_00490724_14[v14].unk8 = v17;
                }
                S_00490724_14* s_00490724_143 = (S_00490724_14*)LMS_GetStyleBaseColorIndex(unk4, v14);
                S_00490724_14* s_00490724_144 = s_00490724_143;
                if ((s32)s_00490724_144 < 0) {
                    s_00490724_143 = &s_00490724_14[v14];
                } else {
                    s_00490724_142 = &s_00490724_14[v14];
                }
                v14++;
                if ((s32)s_00490724_144 < 0) {
                    field<s32>(s_00490724_143, 0xC) = -1;
                } else {
                    field<s32>(s_00490724_142, 0xC) = (s32)s_00490724_143;
                }
            } while (v14 != v13);
        }
    }
    s32 v19 = LMS_GetAttributeNum(unk4);
    if (v19 > 0) {
        void* p4 = operator new[](v19 << 3, heap, 4);
        if (p4) {
            unk1C = (S_00490724_1C*)p4;
            unk18 = v19;
        }
        s32 v22 = unk18;
        S_00490724_1C* s_00490724_1C = unk1C;
        s32 v23 = 0;
        if (v22 != 0) {
            do {
                s_00490724_1C[v23].unk0 = LMS_GetAttributeType(unk4, v23);
                S_00490724_1C* s_00490724_1C2 = &s_00490724_1C[v23];
                s32 v25 = LMS_GetAttributeOffset(unk4, v23);
                v23++;
                field<s32>(s_00490724_1C2, 0x4) = v25;
            } while (v23 != v22);
        }
    }
    s32 v27 = LMS_GetContentNum(unk4);
    if (v27 < 0) {
        unk20 = 0;
    } else {
        unk20 = v27;
    }
    return true;
}

void multiplyMatrix(sead::Matrix33f* out, sead::Matrix34f* a, sead::Matrix33f* b)
{
    f32 m = b->m[0][0];
    f32 m2 = a->m[0][0];
    f32 m3 = a->m[1][0];
    f32 m4 = a->m[2][0];
    f32 m5 = b->m[0][1];
    f32 m6 = b->m[0][2];
    f32 m7 = b->m[1][2];
    f32 m8 = a->m[1][1];
    f32 m9 = b->m[1][0];
    f32 m10 = a->m[2][1];
    f32 m11 = b->m[1][1];
    f32 m12 = a->m[0][1];
    f32 m13 = b->m[2][2];
    f32 m14 = b->m[2][0];
    f32 m15 = b->m[2][1];
    f32 m16 = a->m[1][2];
    f32 m17 = a->m[2][2];
    f32 m18 = a->m[0][2];
    out->m[1][2] = m3 * m6 + m8 * m7 + m16 * m13;
    out->m[2][0] = m4 * m + m10 * m9 + m17 * m14;
    out->m[2][1] = m4 * m5 + m10 * m11 + m17 * m15;
    out->m[2][2] = m4 * m6 + m10 * m7 + m17 * m13;
    out->m[0][0] = m2 * m + m12 * m9 + m18 * m14;
    out->m[0][1] = m2 * m5 + m12 * m11 + m18 * m15;
    out->m[0][2] = m2 * m6 + m12 * m7 + m18 * m13;
    out->m[1][0] = m3 * m + m8 * m9 + m16 * m14;
    out->m[1][1] = m3 * m5 + m8 * m11 + m16 * m15;
}

void multiplyMatrix(sead::Matrix44f* out, sead::Matrix44f* a, sead::Matrix34f* b)
{
    f32 m = a->m[2][0];
    f32 m2 = a->m[0][0];
    f32 m3 = a->m[1][0];
    f32 m4 = a->m[3][0];
    f32 m5 = b->m[0][1];
    f32 m6 = b->m[0][0];
    f32 m7 = b->m[0][2];
    f32 m8 = a->m[0][1];
    f32 m9 = a->m[1][1];
    f32 m10 = b->m[1][1];
    f32 m11 = a->m[2][1];
    f32 m12 = a->m[3][1];
    f32 m13 = b->m[1][3];
    f32 m14 = b->m[1][0];
    f32 m15 = b->m[1][2];
    f32 m16 = b->m[0][3];
    f32 m17 = a->m[0][2];
    f32 m18 = b->m[2][3];
    f32 m19 = a->m[1][2];
    f32 m20 = b->m[2][0];
    f32 m21 = a->m[2][2];
    f32 m22 = b->m[2][1];
    f32 m23 = a->m[3][2];
    f32 m24 = b->m[2][2];
    f32 x = m9 * m13 + m19 * m18 + (a->m[1][3] + m3 * m16);
    f32 x2 = m11 * m13 + m21 * m18 + (a->m[2][3] + m * m16);
    f32 x3 = m12 * m13 + m23 * m18 + (a->m[3][3] + m4 * m16);
    out->m[0][3] = m8 * m13 + m17 * m18 + (a->m[0][3] + m2 * m16);
    out->m[1][3] = x;
    out->m[2][3] = x2;
    out->m[3][0] = m4 * m6 + m12 * m14 + m23 * m20;
    out->m[3][1] = m4 * m5 + m12 * m10 + m23 * m22;
    out->m[3][2] = m4 * m7 + m12 * m15 + m23 * m24;
    out->m[3][3] = x3;
    out->m[0][0] = m2 * m6 + m8 * m14 + m17 * m20;
    out->m[0][1] = m2 * m5 + m8 * m10 + m17 * m22;
    out->m[0][2] = m2 * m7 + m8 * m15 + m17 * m24;
    out->m[1][0] = m3 * m6 + m9 * m14 + m19 * m20;
    out->m[1][1] = m3 * m5 + m9 * m10 + m19 * m22;
    out->m[1][2] = m3 * m7 + m9 * m15 + m19 * m24;
    out->m[2][0] = m * m6 + m11 * m14 + m21 * m20;
    out->m[2][1] = m * m5 + m11 * m10 + m21 * m22;
    out->m[2][2] = m * m7 + m11 * m15 + m21 * m24;
}

// Planes behind the start of the ray don't count.
bool intersectRayPlaneForward(Ray* ray, Plane* plane, f32* distance)
{
    f32 b24;
    Ray ray2;
    ray2.mOrigin = ray->mOrigin;
    f32 x = ray->mDirection.x;
    f32 y = ray->mDirection.y;
    ray2.mDirection.z = ray->mDirection.z;
    ray2.mDirection.x = x;
    ray2.mDirection.y = y;
    s32 v = intersectRayPlaneImpl(&ray2, plane, &b24);
    if (v == 1) {
        f32 x6 = b24;
        if (!(x6 >= 0.0f)) {
            v = 0;
        } else if (distance) {
            *distance = x6;
        }
    }
    return v;
}

void EffectNameTable::add(const char* name, s32 value)
{
    field<s32>(mEntries, mNum * 8) = (s32)name;
    field<s32>(mEntries, mNum * 8 + 0x4) = value;
    mNum++;
}

EffectNameTable::EffectNameTable(s32 max, sead::Heap* heap)
{
    mMax = max;
    mEntries = operator new[](max << 3, heap, 4);
    mNum = 0;
}

void func_004A3B14(xlink::SystemELink* a0)
{
    xlink::ErrorMgr* errorMgr = a0->mErrorMgr;
    if (!errorMgr) return;
    func_004A3BF8((S_004A3BF8*)errorMgr);
}

// Six entries: each goes away after a number of frames.
void func_004A3BF8(S_004A3BF8* a0)
{
    if (a0->unk3C4 == 0 && a0->unk3C0 > 0) {
        s32 i = 0;
        s32 v = i;
        do {
            s32 v2 = (s32)((u8*)a0 + i * 160);
            if (field<u8>(v2, 0x0) != 0) {
                s32 v3 = field<s32>(v2, 0x9C) + 1;
                field<s32>(v2, 0x9C) = v3;
                if (a0->unk3C0 <= v3) field<u8>(v2, 0x0) = v;
            }
            i++;
        } while (i < 6);
    }
}

// The same as add; the sound library has its own copy.
void EffectNameTable::addForSound(const char* name, s32 value)
{
    field<s32>(mEntries, mNum * 8) = (s32)name;
    field<s32>(mEntries, mNum * 8 + 0x4) = value;
    mNum++;
}

EffectNameTable* EffectNameTable::initialize(s32 max, sead::Heap* heap)
{
    mMax = max;
    mEntries = operator new[](max << 3, heap, 4);
    mNum = 0;
    return this;
}

void EffectMgr::beginFrame()
{
    func_004A3B14(mEffectLink);
    func_004A7544();
}

PauseMenuMgr* PauseMenuMgr::createInstance(sead::Heap* heap)
{
    if (!sPauseMenuMgr) {
        void* p = operator new[](0x14, heap, 4);
        void* p2 = p;
        if (!p2) {
            sPauseMenuMgrDisposer = (sead::IDisposer*)p2;
            p2 = NULL;
        } else {
            new (p) PauseMenuMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sPauseMenuMgrDisposer = (sead::IDisposer*)p;
            field<s32>(p2, 0x10) = (s32)new PauseMenu();
        }
        sPauseMenuMgr = (PauseMenuMgr*)p2;
    }
    return sPauseMenuMgr;
}

void PauseMenuMgr::calc()
{
    PadMgr* sPadMgr2 = sPadMgr;
    field<u8>(sPadMgr2, 0x670) = 1;
    sPadMgr2->update(0);
    sPadMgr2->update(1);
    updateWindowFocus(sWindowFocusMgr);
    sLayoutMgr->updateWindows();
    PadMgr* sPadMgr3 = sPadMgr;
    field<u8>(sPadMgr3, 0x670) = 0;
    sPadMgr3->update(2);
}

void PauseMenuMgr::drawRight()
{
    mMenu->draw();
}

void MessageMgr::loadProject(sead::Heap* heap)
{
    GameLoadArg gameLoadArg;
    void* p = operator new(0x24);
    if (p) {
        field<s32>(p, 0x4) = 0;
        field<s32>(p, 0x0) = (s32)data_006F5920;
        field<s32>(p, 0x8) = 0;
        field<s32>(p, 0xC) = 0;
        field<s32>(p, 0x10) = 0;
        field<s32>(p, 0x14) = 0;
        field<s32>(p, 0x18) = 0;
        field<s32>(p, 0x1C) = 0;
        field<s32>(p, 0x20) = 0;
    }
    mProject = (MessageProject*)p;
    new (&gameLoadArg) sead::SafeString((const char*)data_006C57E0);
    gameLoadArg.mInstanceHeap = NULL;
    gameLoadArg.mLoadDataHeap = NULL;
    gameLoadArg.mInstanceAlignment = 32;
    gameLoadArg.mLoadDataAlignment = 0;
    gameLoadArg.mLoadDataBuffer = NULL;
    gameLoadArg.mLoadDataBufferSize = 0;
    gameLoadArg.mFactory = NULL;
    gameLoadArg.mDevice = NULL;
    gameLoadArg.mDivSize = 0;
    new (&gameLoadArg.mFolder) sead::SafeString("World");
    gameLoadArg.mLevel = 7;
    gameLoadArg.mCopiesData = false;
    gameLoadArg.mArchive = 0;
    gameLoadArg.mFolder.mStringTop = "World/Message";
    gameLoadArg.mPath.mStringTop = "CTRJack.msbp";
    gameLoadArg.mLoadDataHeap = heap;
    gameLoadArg.unk36 = 0xE;
    gameLoadArg.mIsUnlisted = true;
    GameResource* gameResource = sGameResourceMgr->load(&gameLoadArg);
    mProject->load(gameResource->mRawData, heap);
}

void MessageMgr::createInstance(sead::Heap* heap)
{
    if (!sMessageMgr) {
        void* p = operator new[](0x68, heap, 4);
        void* p2 = p;
        if (!p2) {
            sMessageMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) MessageMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sMessageMgrDisposer = (sead::IDisposer*)p;
            new (p2) MessageMgr();
            p = p2;
        }
        sMessageMgr = (MessageMgr*)p;
    }
}

void MessageMgr::loadBootMessages()
{
    GameLoadArg loadArg;
    const char* name;
    void* file;
    sead::StrTreeMapNode* strTreeMapNode2;
    new (&loadArg) sead::SafeString((const char*)data_006C57E0);
    loadArg.mInstanceHeap = NULL;
    loadArg.mLoadDataHeap = NULL;
    loadArg.mInstanceAlignment = 32;
    loadArg.mLoadDataAlignment = 0;
    loadArg.mLoadDataBufferSize = 0;
    loadArg.mFactory = NULL;
    loadArg.mFolder.mStringTop = "World";
    loadArg.mLevel = 7;
    loadArg.mLoadDataBuffer = NULL;
    field<s32>(&loadArg, 0x2C) = (s32)data_006F5988;
    loadArg.mArchive = 4;
    loadArg.mPath.mStringTop = "Byaml/Message.byaml";
    loadArg.mCopiesData = false;
    loadArg.unk36 = 0xE;
    loadArg.mDevice = NULL;
    loadArg.mDivSize = 0;
    loadArg.mIsUnlisted = true;
    GameResource* gameResource = sGameResourceMgr->load(&loadArg);
    mMessageByaml = gameResource;
    ByamlIter root(gameResource->mRawData);
    ByamlIter bootFiles;
    if (root.tryGetIterByKey(&bootFiles, "Boot")) {
        s32 size = bootFiles.getSize();
        if (size > 0) {
            void* nodes = operator new[](size * 0x54, NULL, 4);
            if (nodes) {
                mMessageFiles.mCapacity = size;
                mMessageFiles.mFreeNodes = (sead::StrTreeMapNode*)nodes;
                if (size - 1 > 0) {
                    s32 nodeOffset = 0;
                    s32 nodesLeft = size - 1;
                    do {
                        nodesLeft--;
                        field<s32>(nodes, nodeOffset * 4) = (s32)((u8*)nodes + nodeOffset * 4 + 0x54);
                        nodeOffset += 0x15;
                    } while (nodesLeft != 0);
                }
                field<s32>(nodes, size * 84 - 0x54) = 0;
                mMessageFiles.mWork = nodes;
            }
        }
        for (s32 i = 0; i < size; i++) {
            name = NULL;
            if (bootFiles.tryGetStringByIndex(&name, i)) {
                sead::FormatFixedSafeString<64> fileName("%s.msbt", name);
                void* memory = operator new(16, NULL, 4);
                if (!memory) {
                    file = NULL;
                } else {
                    initMessageFile(memory);
                    file = memory;
                }
                if (!loadMessageFile(file, fileName, 1, NULL)) {
                    if (file) {
                        destroyMessageFile(file);
                        deleteObject(file);
                    }
                    file = NULL;
                }
                if (file) {
                    s32 name2 = (s32)name;
                    if (mMessageFiles.mCapacity <= mMessageFiles.mSize) {
                        sead::StrTreeMapNode* strTreeMapNode = mMessageFiles.find(mMessageFiles.mRoot, (const char*)name2);
                        if (strTreeMapNode && &strTreeMapNode->unk18) strTreeMapNode->unk18.unk0 = (S_00687F18__18*)file;
                    } else {
                        sead::StrTreeMapNode* freeNodes = mMessageFiles.mFreeNodes;
                        if (!freeNodes) {
                            strTreeMapNode2 = NULL;
                        } else {
                            mMessageFiles.mFreeNodes = (sead::StrTreeMapNode*)freeNodes->unk0;
                            new (&freeNodes->mKey) sead::SafeString((const char*)data_006C57E0);
                            freeNodes->mLeft = NULL;
                            freeNodes->mRight = NULL;
                            freeNodes->mColor = cTreeMapNodeColor_Red;
                            freeNodes->unk0 = (S_00687F18__0*)data_006F4F48;
                            field<s32>(freeNodes, 0x1C) = (s32)&mMessageFiles;
                            freeNodes->unk18.unk0 = (S_00687F18__18*)file;
                            freeNodes->unk50 = 0;
                            s32 v13 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)name2))->calcLength();
                            if (0x31 <= v13) v13 = 0x30;
                            memcpy((u8*)freeNodes + 0x20, (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)name2))->cstr(), v13);
                            strTreeMapNode2 = freeNodes;
                            field<u8>(freeNodes, v13 + 0x20) = 0;
                            freeNodes->mKey.mStringTop = (const char*)((u8*)freeNodes + 0x20);
                        }
                        mMessageFiles.mSize++;
                        sead::StrTreeMapNode* strTreeMapNode3 = mMessageFiles.insert(mMessageFiles.mRoot, strTreeMapNode2);
                        mMessageFiles.mRoot = strTreeMapNode3;
                        strTreeMapNode3->mColor = cTreeMapNodeColor_Black;
                    }
                }
            }
        }
    }
}

void MessageMgr::loadFlowCharts()
{
    s32 b128[2];
    s32 fileIndex;
    GameLoadArg loadArg;
    s32 be0[39];
    sead::StrTreeMapNode* strTreeMapNode2;
    void* string;
    loadArg.mInstanceHeap = NULL;
    new (&loadArg) sead::SafeString((const char*)data_006C57E0);
    loadArg.mLoadDataHeap = NULL;
    loadArg.mInstanceAlignment = 32;
    loadArg.mLoadDataAlignment = 0;
    loadArg.mLoadDataBufferSize = 0;
    loadArg.mLoadDataBuffer = NULL;
    loadArg.mFactory = NULL;
    loadArg.mDevice = NULL;
    loadArg.mDivSize = 0;
    new (&loadArg.mFolder) sead::SafeString("World");
    loadArg.mLevel = 7;
    loadArg.mPath.mStringTop = "Byaml/FlowChart.byaml";
    loadArg.mArchive = 4;
    loadArg.mIsUnlisted = true;
    loadArg.mCopiesData = false;
    loadArg.unk36 = 0xE;
    GameResource* gameResource = sGameResourceMgr->load(&loadArg);
    mFlowChartByaml = gameResource;
    ByamlIter root(gameResource->mRawData);
    ByamlIter table;
    root.tryGetIterByKey(&table, "Table");
    new ((void*)((s32)be0 + 0x48)) ByamlIter();
    s32 v5 = table.tryGetIterByKey((ByamlIter*)((s32)be0 + 0x48), "File");
    field<s32>(b128, 0x0) = (s32)data_006F7088;
    if (v5 != 0) {
        s32 size = ((ByamlIter*)((s32)be0 + 0x48))->getSize();
        if (size > 0) {
            void* files = operator new[](size << 3, NULL, 4);
            if (files) __aeabi_vec_ctor_nocookie_nodtor(files, (void*)&func_004AF178, 8, size);
            if (files) {
                mFlowFileNum = size;
                mFlowFiles = files;
            }
        }
        for (s32 i = 0; i < size; i++) {
            field<s32>(be0, 0x14) = 0;
            bool v8 = ((ByamlIter*)((s32)be0 + 0x48))->tryGetStringByIndex((const char**)((s32)be0 + 0x14), i);
            if (v8) {
                void* memory = operator new(0xC);
                if (!memory) {
                    string = NULL;
                } else {
                    string = memory;
                    field<s32>(be0, 0x1C) = 0;
                    s32 v11 = field<s32>(be0, 0x14);
                    s32 bufferSize = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)v11))->calcLength() + 1;
                    void* buffer = operator new[](bufferSize, (sead::Heap*)field<s32>(be0, 0x1C), 4);
                    if (buffer) memset(buffer, 0, bufferSize);
                    void* p6 = buffer;
                    s32 length = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)v11))->calcLength();
                    field<s32>(string, 0x4) = (s32)p6;
                    s32 v16 = field<s32>(b128, 0x0);
                    field<s32>(string, 0x8) = length + 1;
                    field<s32>(string, 0x0) = v16;
                    if (length + 1 > 0) {
                        field<u8>(p6, length) = 0;
                    } else {
                        field<s32>(string, 0x4) = 0;
                        field<s32>(string, 0x8) = 0;
                    }
                    field<s32>(string, 0x0) = (s32)data_006F6AD8;
                    field<s32>(be0, 0x1C) = field<s32>(string, 0x4);
                    s32 v17 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)v11))->calcLength();
                    s32 v18 = field<s32>(string, 0x8);
                    if (v18 <= v17) v17 = v18 - 1;
                    field<s32>(be0, 0x24) = field<s32>(be0, 0x1C);
                    const char* p7 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)v11))->cstr();
                    memcpy((void*)field<s32>(be0, 0x24), (void*)p7, v17);
                    field<u8>(field<s32>(be0, 0x1C), v17) = 0;
                }
                field<s32>((u32)mFlowFileNum > (u32)i ? (u8*)mFlowFiles + i * 8 : (u8*)mFlowFiles, 0x0) = (s32)string;
            }
        }
    }
    bool v21 = table.tryGetIterByKey((ByamlIter*)((s32)be0 + 0x48), "Entry");
    if (v21) {
        s32 size3 = ((ByamlIter*)((s32)be0 + 0x48))->getSize();
        if (size3 > 0) {
            void* nodes = operator new[](size3 * 0x54, NULL, 4);
            if (nodes) {
                mFlowEntries.mCapacity = size3;
                mFlowEntries.mFreeNodes = (sead::StrTreeMapNode*)nodes;
                if (size3 - 1 > 0) {
                    s32 v24 = size3 - 1;
                    s32 v25 = 0;
                    do {
                        v24--;
                        field<s32>(nodes, v25 * 4) = (s32)((u8*)nodes + v25 * 4 + 0x54);
                        v25 += 0x15;
                    } while (v24 != 0);
                }
                field<s32>(nodes, size3 * 84 - 0x54) = 0;
                mFlowEntries.mWork = nodes;
            }
        }
        for (s32 j = 0; j < size3; j++) {
            new ((void*)((s32)be0 + 0x30)) ByamlIter();
            bool v26 = ((ByamlIter*)((s32)be0 + 0x48))->tryGetIterByIndex((ByamlIter*)((s32)be0 + 0x30), j);
            if (v26) {
                field<s32>(be0, 0xC) = 0;
                bool v28 = ((ByamlIter*)((s32)be0 + 0x30))->tryGetStringByIndex((const char**)((s32)be0 + 0xC), 0);
                if (v28) {
                    fileIndex = 0;
                    bool v30 = ((ByamlIter*)((s32)be0 + 0x30))->tryGetIntByIndex(&fileIndex, 1);
                    if (v30) {
                        field<s32>(be0, 0x28) = (s32)data_006F5988;
                        s32 entryName = field<s32>(be0, 0xC);
                        field<s32>(be0, 0x2C) = entryName;
                        if (mFlowEntries.mCapacity <= mFlowEntries.mSize) {
                            sead::StrTreeMapNode* strTreeMapNode = mFlowEntries.find(mFlowEntries.mRoot, (const char*)entryName);
                            if (strTreeMapNode && &strTreeMapNode->unk18) strTreeMapNode->unk18.unk0 = (S_00687F18__18*)fileIndex;
                        } else {
                            sead::StrTreeMapNode* freeNodes = mFlowEntries.mFreeNodes;
                            if (!freeNodes) {
                                strTreeMapNode2 = NULL;
                            } else {
                                mFlowEntries.mFreeNodes = (sead::StrTreeMapNode*)freeNodes->unk0;
                                new (&freeNodes->mKey) sead::SafeString((const char*)data_006C57E0);
                                freeNodes->mLeft = NULL;
                                freeNodes->mRight = NULL;
                                freeNodes->mColor = cTreeMapNodeColor_Red;
                                freeNodes->unk0 = (S_00687F18__0*)data_006F4F5C;
                                freeNodes->unk18.unk0 = (S_00687F18__18*)fileIndex;
                                field<s32>(freeNodes, 0x1C) = (s32)&mFlowEntries;
                                field<s32>(be0, 0x14) = (s32)((u8*)freeNodes + 0x20);
                                field<s32>(be0, 0x18) = 0x31;
                                freeNodes->unk50 = 0;
                                s32 v34 = field<s32>(be0, 0x14);
                                field<s32>(be0, 0x20) = (s32)be0 + 0x28;
                                field<s32>(be0, 0x10) = v34;
                                s32 v35 = ((sead::SafeString*)((s32)be0 + 0x28))->calcLength();
                                s32 v36 = field<s32>(be0, 0x18);
                                s32 v37 = field<s32>(be0, 0x28);
                                if (v36 <= v35) v35 = v36 - 1;
                                field<s32>(be0, 0x18) = field<s32>(be0, 0x10);
                                ((void (*)(s32))field<s32>(v37, 0x8))(field<s32>(be0, 0x20));
                                memcpy((void*)field<s32>(be0, 0x18), (void*)field<s32>(be0, 0x2C), v35);
                                strTreeMapNode2 = freeNodes;
                                field<u8>(field<s32>(be0, 0x10), v35) = 0;
                                freeNodes->mKey.mStringTop = (const char*)field<s32>(be0, 0x14);
                            }
                            mFlowEntries.mSize++;
                            sead::StrTreeMapNode* strTreeMapNode3 = mFlowEntries.insert(mFlowEntries.mRoot, strTreeMapNode2);
                            mFlowEntries.mRoot = strTreeMapNode3;
                            strTreeMapNode3->mColor = cTreeMapNodeColor_Black;
                        }
                    }
                }
            }
        }
    }
    ByamlIter load;
    root.tryGetIterByKey(&load, "Load");
    bool v45 = load.tryGetIterByKey((ByamlIter*)((s32)be0 + 0x48), "Boot");
    if (v45) {
        s32 size5 = ((ByamlIter*)((s32)be0 + 0x48))->getSize();
        s32 k = 0;
        field<s32>(be0, 0x40) = size5;
        if (size5 > 0) {
            do {
                s32 m = 0;
                field<s32>(be0, 0x44) = m;
                bool hasName = ((ByamlIter*)((s32)be0 + 0x48))->tryGetStringByIndex((const char**)((s32)be0 + 0x44), k);
                if (hasName) {
                    new ((void*)((s32)be0 + 0x50)) sead::FormatFixedSafeString<64>("%s.msbf", ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)field<s32>(be0, 0x44)))->cstr());
                    field<s32>(be0, 0x8) = m;
                    field<s32>(be0, 0x0) = (s32)data_006F5988;
                    field<s32>(be0, 0xC) = m;
                    field<s32>(be0, 0x10) = 32;
                    field<s32>(be0, 0x14) = m;
                    field<s32>(be0, 0x18) = m;
                    field<s32>(be0, 0x1C) = m;
                    field<s32>(be0, 0x20) = m;
                    field<s32>(be0, 0x24) = m;
                    field<u8>(be0, 0x34) = 7;
                    field<u8>(be0, 0x37) = m;
                    field<s32>(be0, 0x30) = (s32)"World/Flow";
                    field<u8>(be0, 0x35) = m;
                    s32 v50 = field<s32>(be0, 0x54);
                    field<u8>(be0, 0x36) = 0xE;
                    field<s32>(be0, 0x4) = v50;
                    field<u8>(be0, 0x38) = m;
                    sGameResourceMgr->load((GameLoadArg*)be0);
                    s32 v52 = field<s32>(be0, 0x44);
                    s32 flowFileNum = mFlowFileNum;
                    void* flowFiles = mFlowFiles;
                    if (flowFileNum != 0) {
                        for (;;) {
                            bool isSame = ((sead::SafeString*)field<s32>(flowFiles, m * 8))->isEqual((const char*)v52);
                            if (isSame) break;
                            m++;
                            if (m == flowFileNum) goto L1E9;
                        }
                        field<u8>(flowFiles, m * 8 + 0x4) = 0;
                    }
                }
            L1E9:;
                k++;
            } while (k < field<s32>(be0, 0x40));
        }
    }
}

MessageMgr::MessageMgr()
{
    s32 v2;
    mMessageByaml = NULL;
    mFlowChartByaml = NULL;
    mProject = NULL;
    mFlowFileNum = 0;
    mFlowFiles = NULL;
    mFlowEntries.mRoot = NULL;
    mFlowEntries.mFreeNodes = NULL;
    mFlowEntries.mWork = NULL;
    mFlowEntries.mSize = 0;
    mFlowEntries.mCapacity = 0;
    mMessageFiles.mRoot = NULL;
    mMessageFiles.mFreeNodes = NULL;
    mMessageFiles.mWork = NULL;
    mMessageFiles.mSize = 0;
    mMessageFiles.mCapacity = 0;
    mCourseMessageFiles.mRoot = NULL;
    mCourseMessageFiles.mFreeNodes = NULL;
    mCourseMessageFiles.mWork = NULL;
    mCourseMessageFiles.mSize = 0;
    mCourseMessageFiles.mCapacity = 0;
    mFlowMessageFile = NULL;
    mFlowMgr = NULL;
    sead::Heap* heap = sead::FrameHeap::tryCreate(0, "MsgMgr::Boot", sead::Heap::getCurrent(), 1, false);
    if (!heap) {
        v2 = 1;
    } else {
        v2 = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    loadProject(NULL);
    loadBootMessages();
    loadFlowCharts();
    heap->adjust();
    sead::Heap* heap2 = (sead::Heap*)v2;
    if (v2 != 1) sHeapMgr->setCurrentHeap(heap2);
}

bool loadMessageFile(void* file, const sead::SafeString& name, s8 a2, sead::Heap* heap)
{
    GameLoadArg gameLoadArg;
    gameLoadArg.mInstanceHeap = NULL;
    new (&gameLoadArg) sead::SafeString((const char*)data_006C57E0);
    gameLoadArg.mLoadDataHeap = NULL;
    gameLoadArg.mInstanceAlignment = 32;
    gameLoadArg.mLoadDataAlignment = 0;
    gameLoadArg.mLoadDataBuffer = NULL;
    gameLoadArg.mDivSize = 0;
    gameLoadArg.mLoadDataBufferSize = 0;
    new (&gameLoadArg.mFolder) sead::SafeString("World");
    gameLoadArg.mFactory = NULL;
    gameLoadArg.mLevel = 7;
    gameLoadArg.mArchive = 4;
    gameLoadArg.mDevice = NULL;
    gameLoadArg.unk36 = 0;
    gameLoadArg.mCopiesData = false;
    gameLoadArg.mIsUnlisted = false;
    const char* stringTop = sSceneMgr->mSettings.mLanguageFolder.mStringTop;
    gameLoadArg.mArchive = a2;
    gameLoadArg.mFolder.mStringTop = stringTop;
    const char* stringTop2 = name.mStringTop;
    gameLoadArg.mLoadDataHeap = heap;
    gameLoadArg.unk36 = 0xE;
    gameLoadArg.mPath.mStringTop = stringTop2;
    GameResource* gameResource = sGameResourceMgr->load(&gameLoadArg);
    u8* rawData = gameResource->mRawData;
    field<s32>(file, 0x0) = (s32)rawData;
    ((MessageSet*)((u8*)file + 0x4))->load(rawData, heap);
    return true;
}

void initMessageFile(void* file)
{
    field<s32>(file, 0x0) = 0;
    field<s32>(file, 0x8) = 0;
    field<s32>(file, 0xC) = 0;
    field<s32>(file, 0x4) = (s32)data_006F4F10;
}

void* destroyMessageFile(void* file)
{
    return file;
}

void EffectMgr::initialize(sead::Heap* heap)
{
    s32 string[3];
    EffectNameTable* optionNames;
    void* soundOptionNames;
    EffectNameTable* environmentNames;
    EffectNameTable* materialNames;
    void* soundMaterialNames;
    void* effectLink = operator new(64);
    if (effectLink) {
        field<s32>(((sead::SafeString*)string), 0x0) = 0x12C;
        ((sead::SafeString*)string)->mStringTop = (const char*)0x320;
        new (effectLink) xlink::SystemELink(sEffectSystem->mSystem, heap, 0, field<s32>(((sead::SafeString*)string), 0x0));
    }
    mEffectLink = (xlink::SystemELink*)effectLink;
    EffectNameTable* groupNames = new EffectNameTable(0xC, NULL);
    mGroupNames = groupNames;
    (groupNames)->add("Default", 0);
    mGroupNames->add("Join_Dark", 1);
    mGroupNames->add("NoJoin_NoDark", 2);
    mGroupNames->add("Join_NoDark", 3);
    mGroupNames->add("StopSword", 4);
    mGroupNames->add("PostEffect", 5);
    mGroupNames->add("LayoutTop", 6);
    mGroupNames->add("LayoutBtm", 7);
    mGroupNames->add("OnlyGetPause", 8);
    mGroupNames->add("PlayerJoin_Dark", 9);
    mGroupNames->add("PlayerJoin_NoDark", 0xA);
    mGroupNames->add("StopWallIn", 0xB);
    mEffectLink->mGroupNames = mGroupNames;
    materialNames = new EffectNameTable(0x19, NULL);
    mMaterialNames = materialNames;
    void* p6 = operator new(0xC);
    if (!p6) {
        soundMaterialNames = NULL;
    } else {
        ((EffectNameTable*)p6)->initialize(0x19, NULL);
        soundMaterialNames = p6;
    }
    mSoundMaterialNames = (EffectNameTable*)soundMaterialNames;
    for (s32 i = 0; i < 0x19; i++) {
        (materialNames)->add(getMaterialName((Material)(u8)i), i);
        ((EffectNameTable*)soundMaterialNames)->addForSound(getMaterialName((Material)(u8)i), i);
    }
    optionNames = new EffectNameTable(0xA, NULL);
    mOptionNames = optionNames;
    void* p10 = operator new(0xC);
    if (!p10) {
        soundOptionNames = NULL;
    } else {
        ((EffectNameTable*)p10)->initialize(0xA, NULL);
        soundOptionNames = p10;
    }
    mSoundOptionNames = (EffectNameTable*)soundOptionNames;
    for (s32 j = 0; j < 0xA; j++) {
        sead::SafeString* safeString = &sEffectOptionNames[j];
        (optionNames)->add(safeString->cstr(), j);
        ((EffectNameTable*)soundOptionNames)->addForSound(safeString->cstr(), j);
    }
    environmentNames = new EffectNameTable(64, NULL);
    mEnvironmentNames = environmentNames;
    for (s32 k = 0; k < 64; k++) {
        getEnvironmentName(((sead::SafeString*)string), (s8)k);
        (environmentNames)->add(((sead::SafeString*)string)->cstr(), k);
    }
    void* callback = operator new(4);
    if (callback) field<s32>(callback, 0x0) = (s32)data_006D2490;
    unk24 = (s32*)callback;
    mEffectLink->mCallback = (EffectCallback*)callback;
    mSoundLink = new xlink::SystemSLink(heap);
}

void EffectMgr::createInstance(sead::Heap* heap)
{
    if (!sEffectMgr) {
        void* p = operator new[](0x29C, heap, 4);
        void* p2 = p;
        if (!p2) {
            sEffectMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) EffectMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sEffectMgrDisposer = (sead::IDisposer*)p;
            field<s32>(p2, 0x28) = (s32)data_006E36FC;
            field<s32>(p2, 0x40) = (s32)((u8*)p2 + 0x3C);
            field<s32>(p2, 0x44) = 0;
            field<s32>(p2, 0x3C) = (s32)((u8*)p2 + 0x3C);
            field<s32>(p2, 0x48) = 0;
            field<s32>(p2, 0x4C) = 0;
            field<s32>(p2, 0x50) = 0;
            field<s32>(p2, 0x54) = 0;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p2 + 0x58, (void*)&func_004C86E8, 0x18, 0x18);
            if ((s32)((u8*)p2 + 0x58) != 0) {
                field<s32>(p2, 0x54) = 0;
                field<s32>(p2, 0x48) = (s32)((u8*)p2 + 0x58);
                field<s32>(p2, 0x4C) = 0x18;
                field<s32>(p2, 0x50) = 0;
            }
            p = p2;
            field<u8>(p, 0x298) = 0;
        }
        sEffectMgr = (EffectMgr*)p;
    }
}

// Updates the events of all players, then the colors of the effects that take part in the lighting.
void EffectMgr::calc()
{
    LitEmitterSet* lit;
    LitEmitterSet* litOwner;
    LitEmitterSet* litColor;
    if (mIsEnabled) {
        sead::ListNode* next = mEventPlayers.mStartEnd.mNext;
        while ((s32)next != (s32)&mEventPlayers) {
            ((EventPlayer*)field<s32>(next, 0x8))->calc();
            next = next->mNext;
        }
        s32 i = 0;
        if (mLitEmitterSetNum > 0) {
            do {
                s32 litEmitterSetNum = mLitEmitterSetNum;
                if ((u32)litEmitterSetNum <= (u32)i) {
                    lit = mLitEmitterSets;
                } else {
                    LitEmitterSet* litEmitterSets2 = mLitEmitterSets;
                    s32 litEmitterSetMax = mLitEmitterSetMax;
                    s32 slot = mLitEmitterSetHead + i;
                    if (litEmitterSetMax <= slot) slot -= litEmitterSetMax;
                    lit = &litEmitterSets2[slot];
                }
                nw::eft::EmitterSet* emitterSet = lit->mEmitterSet;
                if (emitterSet->mEmitterNum > 0) {
                    if ((u32)litEmitterSetNum <= (u32)i) {
                        litOwner = mLitEmitterSets;
                    } else {
                        s32 litEmitterSetMax2 = mLitEmitterSetMax;
                        LitEmitterSet* litEmitterSets4 = mLitEmitterSets;
                        s32 ownerSlot = mLitEmitterSetHead + i;
                        if (litEmitterSetMax2 <= ownerSlot) ownerSlot -= litEmitterSetMax2;
                        litOwner = &litEmitterSets4[ownerSlot];
                    }
                    if ((u32)litEmitterSetNum <= (u32)i) {
                        litColor = mLitEmitterSets;
                    } else {
                        s32 litEmitterSetMax3 = mLitEmitterSetMax;
                        LitEmitterSet* litEmitterSets6 = mLitEmitterSets;
                        s32 colorSlot = mLitEmitterSetHead + i;
                        if (litEmitterSetMax3 <= colorSlot) colorSlot -= litEmitterSetMax3;
                        litColor = &litEmitterSets6[colorSlot];
                    }
                    setEmitterLightColor((s32)litOwner->mPlayer, emitterSet, (S_00352034*)&litColor->mColor);
                    i++;
                } else {
                    s32 removed = i;
                    if (litEmitterSetNum > 0 && removed >= 0 && removed < litEmitterSetNum) {
                        if (litEmitterSetNum - 1 > removed) {
                            do {
                                s32 litEmitterSetHead = mLitEmitterSetHead;
                                s32 litEmitterSetMax4 = mLitEmitterSetMax;
                                s32 v9 = removed + 1;
                                s32 v10 = litEmitterSetHead + removed;
                                if (litEmitterSetMax4 <= v10) v10 -= litEmitterSetMax4;
                                s32 v11 = litEmitterSetHead + v9;
                                if (litEmitterSetMax4 <= v11) v11 -= litEmitterSetMax4;
                                LitEmitterSet* litEmitterSets7 = mLitEmitterSets;
                                LitEmitterSet* litEmitterSet = &litEmitterSets7[v11];
                                LitEmitterSet* litEmitterSet2 = &litEmitterSets7[v10];
                                f32 emitterSet2 = flt((s32)litEmitterSet->mEmitterSet);
                                f32 r = litEmitterSet->mColor.r;
                                f32 g = litEmitterSet->mColor.g;
                                f32 b = litEmitterSet->mColor.b;
                                f32 a = litEmitterSet->mColor.a;
                                removed++;
                                (f32&)litEmitterSet2->mPlayer = flt((s32)litEmitterSet->mPlayer);
                                (f32&)litEmitterSet2->mEmitterSet = emitterSet2;
                                litEmitterSet2->mColor.r = r;
                                litEmitterSet2->mColor.g = g;
                                litEmitterSet2->mColor.b = b;
                                litEmitterSet2->mColor.a = a;
                            } while (mLitEmitterSetNum - 1 > removed);
                        }
                        mLitEmitterSetNum--;
                    }
                }
            } while (i < mLitEmitterSetNum);
        }
    }
}

// The result is whether it may be drawn at all; what the culling says is kept in a flag.
bool ActorModel::updateVisibility(s32 frame)
{
    s32 canBeDrawn;
    s32 isInView;
    s32 v = 0;
    s32 nextFrame = (s32)((u8*)unk58 + 0x1);
    if (nextFrame == frame) mLastVisibleFlags = mVisibleFlags;
    if (nextFrame != frame) mLastVisibleFlags = v;
    unk58 = (S_004CEF4C*)frame;
    ActorMgr* sActorMgr2 = sActorMgr;
    mVisibleFlags = v;
    if (mIsVisible && (!sActorMgr2 || sActorMgr2->isReady((S_00584150*)unk54))) {
        canBeDrawn = 1;
        if ((s32)(mFlags & 0x20000000) != 0) {
            S_C_006EBEF0_54* s_C_006EBEF0_54 = unk54;
            if (s_C_006EBEF0_54 && sActorMgr2) {
                Actor* actor = sActorMgr2->mTable.findById(s_C_006EBEF0_54->unk4);
                if (actor) updateModelAlpha(actor, this);
            }
        }
        if (mDrawAlpha > 0.0f) {
            isInView = 1;
            if ((s32)(mFlags & 0x4000000) == 0) goto L4F;
            CullingMgr* sCullingMgr2 = sCullingMgr;
            s32 cullingIndex = mCullingIndex;
            s32 culler = (s32)((u8*)sCullingMgr2 + (s16)sCullingMgr2->mBufferIndex * (s16)0x1707 * 4 + 0x159C);
            if (field<u8>(culler, 0x7C) != 0) {
                s32 v8 = field<s32>(culler, 0x80);
                s32 v9 = (u32)v8 > (u32)cullingIndex ? field<s32>(culler, 0x88) + (cullingIndex * 7 << 3) : field<s32>(culler, 0x88);
                v = field<u8>(v9, 0x34) == 0 ? 0 : field<s8>((u32)v8 > (u32)cullingIndex ? field<s32>(culler, 0x88) + (cullingIndex * 7 << 3) : field<s32>(culler, 0x88), 0x35);
            }
            isInView = v ^ 1;
            goto L4F;
        }
    }
    canBeDrawn = 0;
    isInView = 1;
L4F:;
    s32 i = 0;
    s32 isVisible = canBeDrawn & isInView;
    do {
        s32 isMeshVisible = isVisible != 0 && (s32)(mFlags & lsl(1, i)) == 0 ? 1 : 0;
        s32 v12 = isMeshVisible != 0 ? 1 : 0;
        u8 visibleFlags = mVisibleFlags;
        s32 bit = (u8)lsl(1, i);
        i++;
        mVisibleFlags = v12 != 0 ? bit | visibleFlags : visibleFlags & ~bit;
    } while (i < 7);
    u32 flags = mFlags;
    mFlags = (isInView ^ 1) != 0 ? (s32)(flags | 0x20000) : (s32)(flags & ~0x20000);
    return canBeDrawn;
}

// Moves the changes of the materials into the meshes and hands those that can be seen to WorldRenderer.
void ActorModel::updateDrawables(sead::Matrix34f* view, sead::Matrix34f* inverseView, bool isUpdatingMatrix)
{
    s32 v15;
    s32 flags3;
    s32 v8;
    if (mVisibleFlags != 0) {
        u32 flags = mFlags;
        if ((s32)(flags & 0x800000) != 0) {
            mFlags = flags & ~0x800000;
            if (mLightSetIndex < 0) {
                S_C_006EBEF0_54* s_C_006EBEF0_54 = unk54;
                if (s_C_006EBEF0_54) {
                    ActorMgr* sActorMgr2 = sActorMgr;
                    if (sActorMgr2) {
                        Actor* actor = sActorMgr2->mTable.findById(s_C_006EBEF0_54->unk4);
                        if (!actor) {
                            setLightSet((u16)sLightMgr->getMainSlotIndex(), false, false);
                        } else {
                            setLightSet((u16)actor->getLightSlotIndex(this), false, false);
                        }
                    }
                }
            }
            if ((s32)(mFlags & 0x8000000) == 0) updateMatrix();
        }
        s32 hasAppeared = mLastVisibleFlags == 0 && mVisibleFlags != 0 ? 1 : 0;
        for (s32 i = 0; mDrawables.mPtrNum > i; i++) {
            (mDrawables.at(i))->update(hasAppeared);
            Drawable* drawable = mDrawables.at(i);
            s32 v6 = vcall<s32>(drawable, 0x10, 0);
            if (v6 == 0) {
                Drawable* drawable2 = mDrawables.at(i);
                if (field<u8>(drawable2, 0x9D) == 0) goto L77;
            }
            v8 = i;
            if (i >= 0) {
                sWorldRenderer->addDrawable((u32)mDrawables.mPtrNum > (u32)v8 ? mDrawables.unsafeAt(i) : NULL, false);
            } else {
                WorldRenderer* sWorldRenderer2 = sWorldRenderer;
                for (s32 j = 0; mDrawables.mPtrNum > j; j++) {
                    sWorldRenderer2->addDrawable(mDrawables.at(j), false);
                }
            }
        L77:;
        }
        s32 ptrNum = mExtraDrawables.mPtrNum;
        for (s32 k = 0; ptrNum > k; k++) {
            void* p = (u32)ptrNum > (u32)k ? mExtraDrawables.mPtrs[k] : NULL;
            s32 v13 = vcall<s32>(p, 0x10, 0);
            if (v13 == 0) {
                void* p2 = (u32)mExtraDrawables.mPtrNum > (u32)k ? mExtraDrawables.mPtrs[k] : NULL;
                if (field<u8>(p2, 0x9D) == 0) goto LAF;
            }
            v15 = k;
            if (k >= 0) {
                sWorldRenderer->addDrawable((u32)mExtraDrawables.mPtrNum > (u32)v15 ? (Drawable*)mExtraDrawables.mPtrs[k] : NULL, false);
            } else {
                WorldRenderer* sWorldRenderer3 = sWorldRenderer;
                for (s32 m = 0; mExtraDrawables.mPtrNum > m; m++) {
                    sWorldRenderer3->addDrawable((u32)mExtraDrawables.mPtrNum > (u32)m ? (Drawable*)mExtraDrawables.mPtrs[m] : NULL, false);
                }
            }
        LAF:;
            ptrNum = mExtraDrawables.mPtrNum;
        }
        u32 flags2 = mFlags;
        if ((s32)(flags2 & 0x80000) != 0 && (s32)(flags2 & 0x10000) != 0) {
            flags3 = flags2 & ~0x40000;
            mFlags = flags3;
        } else {
            if ((sWorldRenderer->mFlags & 8) != 0) {
                mGroundColors->mColors[0].mNextColor = 0;
                mGroundColors->mColors[1].mNextColor = 0;
            }
            mGroundColors->update(hasAppeared == 0 && (s32)(mFlags & 0x4000) == 0 ? 0 : 1);
            if ((s32)(mFlags & 0x4000) != 0) {
                for (s32 n = 0; (u32)mMaterialStates->mNum > (u32)n; n++) {
                    if ((s32)(mFlags & 0x80000) == 0) {
                        s32 v22 = n * 0x11;
                        s32 v23 = (s32)((u8*)mMaterialStates->mStates + v22 * 20);
                        s32 v24 = field<s32>(v23, 0x24);
                        field<s32>(v23, 0x24) = field<s32>(mGroundColors, 0x10) & 0xFFFFFF | (v24 << 0x18 | (u32)v24 >> 8 << 16 | (u32)v24 >> 16 << 8 | (u32)v24 >> 0x18) << 0x18;
                    }
                    if ((s32)(mFlags & 0x10000) == 0) {
                        s32 v25 = n * 0x11;
                        s32 v26 = (s32)((u8*)mMaterialStates->mStates + v25 * 20);
                        s32 v27 = field<s32>(v26, 0x28);
                        field<s32>(v26, 0x28) = field<s32>(mGroundColors, 0x24) & 0xFFFFFF | (v27 << 0x18 | (u32)v27 >> 8 << 16 | (u32)v27 >> 16 << 8 | (u32)v27 >> 0x18) << 0x18;
                    }
                }
            }
            s32 v28 = mFlags & ~0x4000;
            mFlags = v28;
            ModelGroundColors* groundColors = mGroundColors;
            s32 v29 = groundColors->mColors[0].mIsDefault && groundColors->mColors[1].mIsDefault ? 1 : 0;
            flags3 = (v29 ^ 1) != 0 ? v28 | 0x40000 : v28 & ~0x40000;
            mFlags = flags3;
        }
        if ((flags3 & 0x8000000) == 0 && isUpdatingMatrix) updateMatrix();
        s32 v32 = mFlags & ~0x8000000;
        mFlags = v32;
        if ((v32 & 0x10000000) != 0 && mVisibleFlags != 0) {
            H3dSkeletonState* skeletonState = mSkeletonState;
            if ((skeletonState->mFlags & 1) != 0) updateBillboards(skeletonState, view, inverseView);
        }
    }
}

void LayoutArchiveMgr::initialize()
{
    GameLoadArg gameLoadArg;
    sResourceMgr->registerFactory(&mFactory, "arc");
    nw::lyt::initialize(&mAllocator, &mAllocator);
    new (&gameLoadArg) sead::SafeString((const char*)data_006C57E0);
    gameLoadArg.mInstanceHeap = NULL;
    gameLoadArg.mLoadDataHeap = NULL;
    gameLoadArg.mInstanceAlignment = 32;
    gameLoadArg.mLoadDataAlignment = 0;
    gameLoadArg.mLoadDataBufferSize = 0;
    gameLoadArg.mFactory = NULL;
    gameLoadArg.mFolder.mStringTop = "World";
    gameLoadArg.mLevel = 7;
    gameLoadArg.mDevice = NULL;
    gameLoadArg.mCopiesData = true;
    gameLoadArg.mLoadDataBuffer = NULL;
    gameLoadArg.mIsUnlisted = true;
    field<s32>(&gameLoadArg, 0x2C) = (s32)data_006F5988;
    gameLoadArg.mPath.mStringTop = "Shader/nwfont2_RectDrawerShader.shbin";
    gameLoadArg.mArchive = 0;
    gameLoadArg.unk36 = 0xC;
    gameLoadArg.mDivSize = 0;
    u8** p = &sGameResourceMgr->load(&gameLoadArg)->mRawData;
    mRectDrawer.initialize(*p, p[1]);
    s32 v8 = 1;
    s32 v9 = v8;
    mArchives[0] = NULL;
    do {
        mArchives[v8] = NULL;
        v9 += 2;
        mArchives[v8 + 1] = NULL;
        v8 += 2;
    } while (v9 < 0x11);
    load(2, NULL);
}

void LayoutArchiveMgr::createInstance(sead::Heap* heap)
{
    if (!sLayoutArchiveMgr) {
        void* p = operator new[](0x170, heap, 4);
        void* p2 = p;
        if (!p2) {
            sLayoutArchiveMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) LayoutArchiveMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sLayoutArchiveMgrDisposer = (sead::IDisposer*)p;
            new (p2) LayoutArchiveMgr();
            p = p2;
        }
        sLayoutArchiveMgr = (LayoutArchiveMgr*)p;
    }
}

void LayoutArchiveMgr::load(s32 index, sead::Heap* a2)
{
    GameLoadArg gameLoadArg;
    sead::SafeString* safeString = &sLayoutArchiveNames[index];
    if (*safeString->mStringTop == 0) {
        mArchives[safeIndex(index, 0x11)] = mArchives[2];
        return;
    }
    gameLoadArg.mInstanceHeap = NULL;
    new (&gameLoadArg) sead::SafeString((const char*)data_006C57E0);
    gameLoadArg.mLoadDataHeap = NULL;
    gameLoadArg.mInstanceAlignment = 32;
    gameLoadArg.mLoadDataAlignment = 0;
    gameLoadArg.mLoadDataBuffer = NULL;
    gameLoadArg.mLoadDataBufferSize = 0;
    gameLoadArg.mDevice = NULL;
    gameLoadArg.mDivSize = 0;
    new (&gameLoadArg.mFolder) sead::SafeString("World");
    gameLoadArg.mLevel = 7;
    gameLoadArg.mArchive = 4;
    gameLoadArg.unk36 = 0;
    gameLoadArg.mCopiesData = true;
    gameLoadArg.mIsUnlisted = true;
    gameLoadArg.mFolder.mStringTop = "/Archive";
    gameLoadArg.mFactory = &mFactory;
    gameLoadArg.mArchive = 0xFF;
    sead::FormatFixedSafeString<128> string("%s.arc", safeString->cstr());
    gameLoadArg.mPath.mStringTop = string.mStringTop;
    gameLoadArg.mLoadDataAlignment = 128;
    gameLoadArg.mInstanceAlignment = 128;
    gameLoadArg.unk36 = 0xC;
    if (a2) {
        gameLoadArg.mLevel = 7;
        gameLoadArg.mInstanceHeap = a2;
        gameLoadArg.mLoadDataHeap = a2;
    }
    mArchives[safeIndex(index, 0x11)] = sGameResourceMgr->load(&gameLoadArg);
    mLoadedAccessor.mAccessors[index] = (LayoutResourceAccessor*)((u8*)mArchives[safeIndex(index, 0x11)] + 0xB4);
    s32 loadedNum = mLoadedAccessor.mLoadedNum;
    if (loadedNum < mLoadedAccessor.mLoadedMax) {
        mLoadedAccessor.mLoadedNum = loadedNum + 1;
        s32 loadedMax = mLoadedAccessor.mLoadedMax;
        s32* loadedIndices = mLoadedAccessor.mLoadedIndices;
        s32 v3 = loadedNum + mLoadedAccessor.mLoadedHead;
        if (v3 >= loadedMax) v3 -= loadedMax;
        loadedIndices[v3] = index;
    }
}

LayoutArchiveMgr::LayoutArchiveMgr()
{
    mLoadedAccessor.mLoadedIndices = NULL;
    mLoadedAccessor.mLoadedMax = 0;
    mLoadedAccessor.mLoadedHead = 0;
    mLoadedAccessor.mLoadedNum = 0;
    if (mLoadedAccessor.mLoadedBuffer) {
        mLoadedAccessor.mLoadedIndices = &mLoadedAccessor.mLoadedBuffer[0];
        mLoadedAccessor.mLoadedMax = 0x11;
    }
    mLoadedAccessor.mLoadedNum = 0;
    mLoadedAccessor.mLoadedHead = 0;
    s32 v2 = 1;
    s32 v3 = v2;
    mLoadedAccessor.mAccessors[0] = NULL;
    do {
        mLoadedAccessor.mAccessors[v2] = NULL;
        v3 += 2;
        mLoadedAccessor.mAccessors[v2 + 1] = NULL;
        v2 += 2;
    } while (v3 < 0x11);
    mFactory.mListNode.mPrev = NULL;
    mFactory.mListNode.mNext = NULL;
    mFactory.mListObject = &mFactory;
    mFactory.mList = 0;
    mFactory.mExt.mStringTop = &mFactory.mExt.mBuffer[0];
    mFactory.mExt.mBufferSize = 32;
    ((char*)mFactory.mExt.mStringTop)[31] = 0;
    *((char*)mFactory.mExt.mStringTop) = 0;
    field<s32>(this, 0x140) = (s32)data_006F5BF8;
}

void FogMgr::calc()
{
    f32 x5;
    sead::Matrix44f* inverseProjectionMatrix = sWorldRenderer->getInverseProjectionMatrix();
    s32 v = mLastInverseProjection.m[3][2] == inverseProjectionMatrix->m[3][2] && mLastInverseProjection.m[3][3] == inverseProjectionMatrix->m[3][3] && mLastInverseProjection.m[2][2] == inverseProjectionMatrix->m[2][2] && mLastInverseProjection.m[2][3] == inverseProjectionMatrix->m[2][3] ? 0 : 1;
    mEnvironment->mFogs->mIsEnabled = false;
    field<u8>(mEnvironment->mFogs, 0x218) = 0;
    for (s32 v2 = 0; mFogs.mPtrNum > v2; v2++) {
        if (v != 0) field<u8>((u32)mFogs.mPtrNum > (u32)v2 ? mFogs.mPtrs[v2] : NULL, 0x8A) = 1;
        ((u32)mFogs.mPtrNum > (u32)v2 ? (Fog*)mFogs.mPtrs[v2] : NULL)->updateDistances();
        void* p = (u32)mFogs.mPtrNum > (u32)v2 ? mFogs.mPtrs[v2] : NULL;
        RenderEnvironment* environment = mEnvironment;
        u8 v5 = field<u8>(p, 0x70);
        RenderFog* renderFog = &environment->mFogs[v5];
        renderFog->mIsEnabled = field<u8>(p, 0x88);
        if (field<u8>(p, 0x88) != 0) {
            s32 v7 = field<s32>(p, 0x7C);
            s32 v6 = field<s32>(p, 0x80);
            if ((u32)v7 < (u32)v6) {
                s32 v8 = v6;
                s32 v9 = 0;
                if (v8 != v9) {
                    v8 = v7 + 1;
                    v9 = 0;
                }
                field<s32>(p, 0x7C) = v7 + 1;
                field<u8>(p, 0x8A) = 1;
                if (v8 == v9) {
                    x5 = 0.0f;
                } else {
                    if ((u32)v6 > (u32)(v7 + 1)) {
                        f32 x6 = field<f32>(p, 0x84);
                        x5 = x6 / (1.0f - ((f32)(u32)(v7 + 1) * x6 - x6));
                        if (!(x5 > 1.0f)) goto L65;
                    }
                    x5 = 1.0f;
                }
            L65:;
                s32 v10 = field<s32>(p, 0x4);
                f32 x7 = field<f32>(v10, 0x38);
                field<f32>(v10, 0x38) = x7 + (field<f32>(p, 0x78) - x7) * x5;
            }
            renderFog->mIsEnabled = true;
            if (field<u8>(p, 0x8A) == 0) {
                if (field<u8>(p, 0x89) != 0) {
                    renderFog->mColor[0] = field<u8>(field<s32>(p, 0x4), 0x2C);
                    renderFog->mColor[1] = field<u8>(field<s32>(p, 0x4), 0x2D);
                    renderFog->mColor[2] = field<u8>(field<s32>(p, 0x4), 0x2E);
                    renderFog->mIsDepthFlipped = field<u8>(field<s32>(p, 0x4), 0x29) & 1;
                }
            } else {
                ((FogData*)field<s32>(p, 0x4))->apply(environment, field<u8>(p, 0x70), inverseProjectionMatrix);
            }
        }
        field<u8>(p, 0x89) = 0;
        field<u8>(p, 0x8A) = 0;
    }
    copyMatrix(&mLastInverseProjection, inverseProjectionMatrix);
}

bool FogMgr::load(u8 index, const sead::SafeString& name)
{
    s32 loadArg[55];
    void* result;
    const char* p2;
    sead::FileDevice* fileDevice;
    s32 index2 = 0;
    if (mFogs.mPtrNum > 0) {
        for (;;) {
            bool isSame = ((sead::SafeString*)(field<s32>((u32)mFogs.mPtrNum > (u32)index2 ? mFogs.mPtrs[index2] : NULL, 0x0) + 0x24))->isEqual(name);
            if (isSame) {
                void* fog_ = (u32)mFogs.mPtrNum > (u32)index2 ? mFogs.mPtrs[index2] : NULL;
                if (field<u8>(fog_, 0x70) == index) break;
            }
            index2++;
            if (mFogs.mPtrNum <= index2) goto L45;
        }
        if ((u32)mFogs.mPtrNum > (u32)index2) {
            result = mFogs.mPtrs[index2];
            if (result) goto L3D;
        }
    }
L45:;
    new (loadArg) sead::SafeString((const char*)data_006C57E0);
    field<s32>(loadArg, 0x8) = 0;
    field<s32>(loadArg, 0xC) = 0;
    field<s32>(loadArg, 0x10) = 32;
    field<s32>(loadArg, 0x14) = 0;
    field<s32>(loadArg, 0x18) = 0;
    field<s32>(loadArg, 0x1C) = 0;
    field<s32>(loadArg, 0x20) = 0;
    field<s32>(loadArg, 0x24) = 0;
    field<s32>(loadArg, 0x28) = 0;
    new ((void*)((s32)loadArg + 0x2C)) sead::SafeString("World");
    field<u8>(loadArg, 0x34) = 7;
    field<u8>(loadArg, 0x35) = 4;
    field<u8>(loadArg, 0x36) = 0;
    field<u8>(loadArg, 0x37) = 0;
    field<u8>(loadArg, 0x38) = 0;
    field<s32>(loadArg, 0x44) = 0;
    field<s32>(loadArg, 0x48) = 0;
    field<u8>(loadArg, 0x4C) = 1;
    field<s32>(loadArg, 0x30) = (s32)"World/Environment/Fog";
    new ((void*)((s32)loadArg + 0x3C)) sead::SafeString(name.mStringTop);
    field<u8>(loadArg, 0x4C) = 0;
    p2 = ((sead::SafeString*)((s32)loadArg + 0x3C))->cstr();
    new ((void*)((s32)loadArg + 0x50)) sead::FormatFixedSafeString<128>("%s/%s", ((sead::SafeString*)((s32)loadArg + 0x2C))->cstr(), p2);
    fileDevice = sGameResourceMgr->findDevice(*(sead::SafeString*)((s32)loadArg + 0x50), -1);
    field<s32>(loadArg, 0x48) = (s32)fileDevice;
    if (fileDevice) {
        field<u8>(loadArg, 0x37) = 1;
        field<u8>(loadArg, 0x36) = 0xF;
        field<u8>(loadArg, 0x38) = 1;
        ModelResource* loaded = sModelResourceMgr->load((ModelLoadArg*)loadArg);
        if (loaded) {
            if (mFogs.mPtrNumMax <= mFogs.mPtrNum) {
                result = NULL;
            } else {
                result = mFreeFogs;
                if (result) {
                    mFreeFogs = (Fog*)field<s32>(result, 0x0);
                    new (result) Fog();
                }
                s32 ptrNum = mFogs.mPtrNum;
                if (ptrNum < mFogs.mPtrNumMax) {
                    mFogs.mPtrs[ptrNum] = result;
                    mFogs.mPtrNum++;
                }
            }
            field<s32>(result, 0x0) = (s32)loaded;
            field<s32>(result, 0x4) = 0;
            S_00504AEC_4* data = loaded->mH3dResource->mContents->unk54->unk0;
            field<s32>(result, 0x4) = (s32)data;
            field<u8>(result, 0x70) = index;
            field<u8>(result, 0x88) = 1;
            s32 frameNum = data->unk38;
            field<s32>(result, 0x78) = frameNum;
            field<s32>(result, 0x74) = frameNum;
            field<s32>(result, 0x80) = 0;
            field<f32>(result, 0x84) = 0.0f;
            field<s32>(result, 0x7C) = 0;
            s32 fogData = field<s32>(result, 0x4);
            field<s32>(result, 0x8) = field<s32>(fogData, 0x30);
            field<s32>(result, 0xC) = field<s32>(fogData, 0x34);
            field<s32>(result, 0x14) = bits(sFogNoDistance);
            goto L3D;
        }
    }
    return false;
L3D:;
    mLastLoaded = (Fog*)result;
    return true;
}

void FogMgr::clear()
{
    s32 i = 0;
    if (mFogs.mPtrNum > 0) {
        do {
            void* ptrs = mFogs.mPtrs[i];
            i++;
            field<s32>(ptrs, 0x0) = (s32)mFreeFogs;
            mFreeFogs = (Fog*)ptrs;
        } while (mFogs.mPtrNum > i);
    }
    mFogs.mPtrNum = 0;
    mLastLoaded = NULL;
}

void FogMgr::createInstance(sead::Heap* heap)
{
    if (!sFogMgr) {
        void* p = operator new[](0x718, heap, 4);
        void* p2 = p;
        if (!p2) {
            sFogMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) FogMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sFogMgrDisposer = (sead::IDisposer*)p;
            new (p2) FogMgr();
            p = p2;
        }
        sFogMgr = (FogMgr*)p;
    }
}

namespace {

// Pointers to objects, and the memory that these come from.
template <class T, s32 N>
struct FixedObjectArray : public sead::PtrArray<T> {
    T* mFreePlaces; // each says where the next one is
    T* mMemory;
    u8 mPlaces[N * sizeof(T)];
    T* mPtrPlaces[N];

    T* init()
    {
        this->mPtrNum = 0;
        this->mPtrNumMax = 0;
        this->mPtrs = NULL;

        T* places = (T*)mPlaces;
        for (s32 i = 0; i < N - 1; i++) *(T**)&places[i] = &places[i + 1];
        *(T**)&places[N - 1] = NULL;
        mFreePlaces = places;
        mMemory = places;
        this->setBuffer(N, mPtrPlaces);
        return mFreePlaces;
    }
};

void copyProjection(sead::PerspectiveProjection* to, sead::PerspectiveProjection* from)
{
    to->mIsDirty = from->mIsDirty;
    to->mIsDeviceDirty = from->mIsDeviceDirty;
    copyMatrix(&to->mMatrix, &from->mMatrix);
    copyMatrix(&to->mDeviceMatrix, &from->mDeviceMatrix);
    to->mDevicePosture = from->mDevicePosture;
    to->mDeviceZScale = from->mDeviceZScale;
    to->mDeviceZOffset = from->mDeviceZOffset;
    to->mNear = from->mNear;
    to->mFar = from->mFar;
    to->mAngle = from->mAngle;
    to->mFovySin = from->mFovySin;
    to->mFovyCos = from->mFovyCos;
    to->mFovyTan = from->mFovyTan;
    to->mAspect = from->mAspect;
    to->mOffset = from->mOffset;
}

} // namespace

FogMgr::FogMgr() : mEnvironment(NULL), mFreeFogs(((FixedObjectArray<Fog, 10>&)mFogs).init()), mLastLoaded(NULL), unk714(false)
{
    sead::PerspectiveProjection projection(0.2f, 5000.0f, 0.34906584f, 1.6666666f);
    copyProjection(&mProjection, &projection);
}

void Fog::updateDistances()
{
    s32 ba0[30];
    f32 x;
    f32 m;
    if (unk10 != sFogNoDistance) {
        sead::Matrix34f* matrix34f = sWorldRenderer->getViewMatrix();
        sead::Matrix34f* matrix34f2 = sWorldRenderer->getInverseViewMatrix();
        if (unk14 == sFogNoDistance) {
            x = -sead::Vector3f::ez.x;
            f32 x2 = -sead::Vector3f::ez.z;
            f32 x3 = -sead::Vector3f::ez.y;
            field<f32>(ba0, 0x18) = x;
            field<f32>(ba0, 0x1C) = x3;
            field<f32>(ba0, 0x20) = x2;
            ((sead::Vector3f*)((s32)ba0 + 0x68))->setMul(*(sead::Vector3f*)((s32)ba0 + 0x18), mNear);
            copy<3>(ba0, (void*)((s32)ba0 + 0x68));
            transformPoint((sead::Vector3f*)((s32)ba0 + 0xC), matrix34f2, (sead::Vector3f*)ba0);
            mNearHeight = field<f32>(ba0, 0x10);
            field<f32>(ba0, 0x18) = x;
            field<f32>(ba0, 0x1C) = x3;
            field<f32>(ba0, 0x20) = x2;
            ((sead::Vector3f*)((s32)ba0 + 0x60))->setMul(*(sead::Vector3f*)((s32)ba0 + 0x18), mFar);
            copy<3>(ba0, (void*)((s32)ba0 + 0x60));
            transformPoint((sead::Vector3f*)((s32)ba0 + 0xC), matrix34f2, (sead::Vector3f*)ba0);
            mFarHeight = field<f32>(ba0, 0x10);
            unk14 = 0.0f;
        }
        copy<3>((void*)((s32)ba0 + 0x28), (void*)&sead::Vector3f::zero);
        copy<3>((void*)((s32)ba0 + 0x34), (void*)&sead::Vector3f::ex);
        field<s32>(ba0, 0x28) = bits(matrix34f2->m[0][3]);
        field<s32>(ba0, 0x2C) = bits(matrix34f2->m[1][3]);
        field<s32>(ba0, 0x30) = bits(matrix34f2->m[2][3]);
        m = matrix34f2->m[0][2];
        field<f32>(ba0, 0xC) = m;
        f32 m2 = matrix34f2->m[1][2];
        field<f32>(ba0, 0x10) = m2;
        f32 m3 = matrix34f2->m[2][2];
        field<f32>(ba0, 0x14) = m3;
        field<f32>(ba0, 0x34) = -m;
        field<f32>(ba0, 0x38) = -m2;
        field<f32>(ba0, 0x3C) = -m3;
        s32 x18 = bits(sead::Vector3f::ex.x);
        sead::Vector3f* vector3f = data_007A9234;
        field<s32>(ba0, 0x48) = (s32)data_007A9238;
        field<s32>(ba0, 0x40) = x18;
        field<s32>(ba0, 0x44) = (s32)vector3f;
        field<f32>(ba0, 0x4C) = 0.0f;
        field<s32>(ba0, 0x40) = bits(sead::Vector3f::ey.x);
        field<s32>(ba0, 0x44) = (s32)data_007A9240;
        field<s32>(ba0, 0x48) = (s32)data_007A9244;
        field<f32>(ba0, 0x8) = 0.0f;
        field<s32>(ba0, 0x4C) = bits(mNearHeight);
        if (intersectRayPlaneForward((Ray*)((s32)ba0 + 0x28), (Plane*)((s32)ba0 + 64), (f32*)((s32)ba0 + 8))) {
            ((sead::Vector3f*)((s32)ba0 + 0x68))->setMul(*(sead::Vector3f*)((s32)ba0 + 0x34), field<f32>(ba0, 0x8));
            copy<3>((void*)((s32)ba0 + 0x18), (void*)((s32)ba0 + 0x68));
            ((sead::Vector3f*)((s32)ba0 + 0x68))->setAdd(*(sead::Vector3f*)((s32)ba0 + 0x28), *(sead::Vector3f*)((s32)ba0 + 0x18));
            copy<3>((void*)((s32)ba0 + 0x5C), (void*)((s32)ba0 + 0x68));
            transformPoint((sead::Vector3f*)((s32)ba0 + 0x5C), matrix34f, (sead::Vector3f*)((s32)ba0 + 0x5C));
            FogData* data = mData;
            f32 x34 = -field<f32>(ba0, 0x64);
            if (data->mNear != x34) {
                data->mNear = x34;
                mIsTableDirty = true;
            }
        }
        field<f32>(ba0, 0x8) = 0.0f;
        field<s32>(ba0, 0x4C) = bits(mFarHeight);
        if (intersectRayPlaneForward((Ray*)((s32)ba0 + 0x28), (Plane*)((s32)ba0 + 64), (f32*)((s32)ba0 + 8))) {
            ((sead::Vector3f*)((s32)ba0 + 0x68))->setMul(*(sead::Vector3f*)((s32)ba0 + 0x34), field<f32>(ba0, 0x8));
            copy<3>((void*)((s32)ba0 + 0x18), (void*)((s32)ba0 + 0x68));
            ((sead::Vector3f*)((s32)ba0 + 0x68))->setAdd(*(sead::Vector3f*)((s32)ba0 + 0x28), *(sead::Vector3f*)((s32)ba0 + 0x18));
            copy<3>((void*)((s32)ba0 + 0x5C), (void*)((s32)ba0 + 0x68));
            transformPoint((sead::Vector3f*)((s32)ba0 + 0x5C), matrix34f, (sead::Vector3f*)((s32)ba0 + 0x5C));
            FogData* data2 = mData;
            f32 x50 = -field<f32>(ba0, 0x64);
            if (data2->mFar != x50) {
                data2->mFar = x50;
                mIsTableDirty = true;
            }
        }
    }
}

Fog::Fog()
{
    mResource = NULL;
    mData = NULL;
    unk10 = sFogNoDistance;
    unk14 = 0.0f;
    field<s32>(this, 0x18) = (s32)data_006F7500;
    nn::math::MTX34Copy((sead::Matrix34f*)((u8*)this + 0x1C), &sIdentityMatrix);
    field<s32>(this, 0x18) = (s32)data_006F5108;
    field<f32>(this, 0x4C) = 0.0f;
    field<f32>(this, 0x50) = 0.0f;
    field<f32>(this, 0x54) = 10.0f;
    field<f32>(this, 0x58) = 0.0f;
    field<f32>(this, 0x5C) = 0.0f;
    field<f32>(this, 0x60) = 0.0f;
    field<f32>(this, 0x64) = 0.0f;
    field<f32>(this, 0x68) = 1.0f;
    field<f32>(this, 0x6C) = 0.0f;
    mIndex = 0;
    mFrameNum = 0xFFFF;
    mRate = 0.000015259022f;
    mFrame = 0;
    mIsEnabled = false;
    mIsColorDirty = true;
    mIsTableDirty = true;
}

void ModelResourceMgr::createInstance(sead::Heap* heap)
{
    if (!sModelResourceMgr) {
        void* p = operator new[](0x118, heap, 4);
        void* p2 = p;
        if (!p2) {
            sModelResourceMgrDisposer = (sead::IDisposer*)p2;
        } else {
            new (p) ModelResourceMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sModelResourceMgrDisposer = (sead::IDisposer*)p;
            new (p2) ModelResourceMgr();
            p = p2;
        }
        sModelResourceMgr = (ModelResourceMgr*)p;
    }
}

ModelResource* ModelResourceMgr::find(const sead::SafeString& name, s32 a2)
{
    GameResource* gameResource = sGameResourceMgr->find(name, a2);
    ModelResource* modelResource = sead::DynamicCast<ModelResource>(gameResource);
    return modelResource;
}

ModelResource* ModelResourceMgr::load(ModelLoadArg* arg)
{
    GameLoadArg gameLoadArg;
    sLoadsToVram = arg->mLoadsToVram;
    sCleansUpOnDelete = arg->mCopiesData;
    field<s32>(&gameLoadArg, 0x0) = (s32)data_006F5988;
    gameLoadArg.mPath.mStringTop = arg->mPath.mStringTop;
    gameLoadArg.mInstanceHeap = arg->mInstanceHeap;
    gameLoadArg.mLoadDataHeap = arg->mLoadDataHeap;
    gameLoadArg.mInstanceAlignment = arg->mInstanceAlignment;
    gameLoadArg.mLoadDataAlignment = arg->mLoadDataAlignment;
    gameLoadArg.mLoadDataBuffer = arg->mLoadDataBuffer;
    gameLoadArg.mLoadDataBufferSize = arg->mLoadDataBufferSize;
    gameLoadArg.mFactory = arg->mFactory;
    gameLoadArg.mDevice = arg->mDevice;
    u32 divSize = arg->mDivSize;
    field<s32>(&gameLoadArg, 0x2C) = (s32)data_006F5988;
    gameLoadArg.mDivSize = divSize;
    gameLoadArg.mFolder.mStringTop = arg->mFolder.mStringTop;
    gameLoadArg.mLevel = (u8)arg->mLevel;
    gameLoadArg.mArchive = (u8)arg->mArchive;
    gameLoadArg.unk36 = arg->unk36;
    gameLoadArg.mCopiesData = arg->mCopiesData;
    gameLoadArg.mIsUnlisted = arg->mIsUnlisted;
    gameLoadArg.mPath.mStringTop = arg->mName.mStringTop;
    gameLoadArg.mLoadDataHeap = arg->mHeap;
    sead::Heap* heap = arg->mHeap;
    gameLoadArg.mFactory = &mModelFactory;
    gameLoadArg.mLoadDataAlignment = 128;
    gameLoadArg.mInstanceHeap = heap;
    gameLoadArg.mDevice = arg->mModelDevice;
    sLoadingName = arg->mName.mStringTop;
    GameResource* gameResource = sGameResourceMgr->load(&gameLoadArg);
    sLoadingName = "";
    ModelResource* modelResource = sead::DynamicCast<ModelResource>(gameResource);
    return modelResource;
}

// Does nothing if the address isn't in the video memory.
void ModelResourceMgr::copyToVram(void* source, void* address, s32 size)
{
    s32 b28;
    if ((u32)(s32)((u8*)address + -0x1F000000) >= 0x600000 || size == 0) return;
    sead::CriticalSection* lock = &sModelResourceMgr->mCopyLock;
    lock->lock();
    s32 isCopied = 0;
    nngx::Cmdlist* cmdlist = &sModelResourceMgr->mCopyCommands;
    void* data = source;
    if ((u32)(s32)((u8*)source + -0x14000000) > 0x7FFFFFF) {
        void* copy = allocateAligned(size, 16);
        data = copy;
        memcpy(copy, source, size);
        isCopied = 1;
    }
    flushDataCache(data, size);
    AppFramework* framework = sSceneMgr->mFramework;
    s32 isMainThread = sThreadMgr->isMainThread();
    s32 wasRunning = 0;
    if (isMainThread != 0) {
        nngxBindCmdlist(framework->mCmdlists[framework->mCmdlistIndex * -1 + 1]);
        nngxGetCmdlistParameteri(cCmdlistParameter_IsRunning, &b28);
        if (b28 == 1) {
            wasRunning = 1;
            nngxStopCmdlist();
            while (nngx::isRunning()) {
            }
        }
    }
    sGraphics->lockDrawContext();
    nngx::addVramDmaRequest(cmdlist, data, address, size);
    nngx::runCmdlist(cmdlist);
    while (nngx::isRunning(cmdlist)) {
    }
    nngx::clearCmdlist(cmdlist);
    sGraphics->unlockDrawContext();
    if (isMainThread != 0) {
        if (wasRunning != 0) {
            nngxBindCmdlist(framework->mCmdlists[framework->mCmdlistIndex * -1 + 1]);
            nngxRunCmdlist();
        }
        nngxBindCmdlist(framework->mCmdlists[framework->mCmdlistIndex]);
    }
    if (isCopied != 0) deleteObject(data);
    lock->unlock();
}

void ModelResourceMgr::loadShaders()
{
    s32 loadArg[20];
    field<s32>(loadArg, 0x8) = 0;
    field<s32>(loadArg, 0xC) = 0;
    field<s32>(loadArg, 0x10) = 32;
    field<s32>(loadArg, 0x14) = 0;
    field<s32>(loadArg, 0x18) = 0;
    field<s32>(loadArg, 0x1C) = 0;
    field<s32>(loadArg, 0x20) = 0;
    field<s32>(loadArg, 0x24) = 0;
    field<s32>(loadArg, 0x28) = 0;
    new (loadArg) sead::SafeString((const char*)data_006C57E0);
    new ((void*)((s32)loadArg + 0x2C)) sead::SafeString("World");
    field<u8>(loadArg, 0x34) = 7;
    field<s32>(loadArg, 0x40) = (s32)"Shader/nwh3d_DefaultShader.bch";
    field<u8>(loadArg, 0x38) = 0;
    field<u8>(loadArg, 0x37) = 0;
    field<u8>(loadArg, 0x4C) = 1;
    field<s32>(loadArg, 0x48) = 0;
    field<u8>(loadArg, 0x36) = 0xF;
    field<s32>(loadArg, 0x3C) = (s32)data_006F5988;
    field<s32>(loadArg, 0x44) = 0;
    field<u8>(loadArg, 0x35) = 0;
    ModelResource* modelResource = load((ModelLoadArg*)loadArg);
    mShaderResource = modelResource;
    H3dResource* h3dResource = modelResource->mH3dResource;
    u16 shaderNum = h3dResource->mContents->mShaderNum;
    if (shaderNum > 0) {
        void* entries = operator new[](shaderNum << 2, NULL, 4);
        if (entries) {
            mShaderEntries = entries;
            mShaderEntryNum = shaderNum;
        }
    }
    for (s32 i = 0; shaderNum > i; i++) {
        createShaderEntry(i, h3dResource->mContents->mShaders[i], NULL);
    }
    field<s32>(loadArg, 0x8) = 0;
    field<s32>(loadArg, 0xC) = 0;
    field<s32>(loadArg, 0x10) = 32;
    field<s32>(loadArg, 0x14) = 0;
    field<s32>(loadArg, 0x18) = 0;
    field<s32>(loadArg, 0x1C) = 0;
    field<s32>(loadArg, 0x20) = 0;
    field<s32>(loadArg, 0x24) = 0;
    field<s32>(loadArg, 0x28) = 0;
    new (loadArg) sead::SafeString((const char*)data_006C57E0);
    field<s32>(loadArg, 0x40) = (s32)"LUT/common_lut.bch";
    new ((void*)((s32)loadArg + 0x2C)) sead::SafeString("World");
    field<u8>(loadArg, 0x34) = 7;
    field<u8>(loadArg, 0x38) = 0;
    field<u8>(loadArg, 0x37) = 0;
    field<u8>(loadArg, 0x4C) = 1;
    field<s32>(loadArg, 0x48) = 0;
    field<u8>(loadArg, 0x36) = 0xF;
    field<s32>(loadArg, 0x3C) = (s32)data_006F5988;
    field<s32>(loadArg, 0x44) = 0;
    field<u8>(loadArg, 0x35) = 0;
    mSecondResource = load((ModelLoadArg*)loadArg);
}

ShaderEntry* ModelResourceMgr::createShaderEntry(s32 index, H3dShader* shader, sead::Heap* heap)
{
    void* entry = operator new(0x48, heap, 4);
    if (entry) {
        __aeabi_memclr(entry, 0x48);
        field<u8>(entry, 0x8) = 0;
        field<u8>(entry, 0x9) = 2;
        field<u8>(entry, 0xA) = 0xFF;
        field<u8>(entry, 0xB) = 0xFF;
        field<s32>(entry, 0xC) = 0;
        field<u8>(entry, 0x10) = 0;
        field<u8>(entry, 0x11) = 2;
        field<u8>(entry, 0x12) = 0xFF;
        field<u8>(entry, 0x13) = 0xFF;
        field<s32>(entry, 0x14) = 0;
        field<u8>(entry, 0x18) = 0;
        field<u8>(entry, 0x19) = 2;
        field<u8>(entry, 0x1A) = 0xFF;
        field<u8>(entry, 0x1B) = 0xFF;
        field<s32>(entry, 0x1C) = 0;
        field<u8>(entry, 0x20) = 0;
        field<u8>(entry, 0x21) = 2;
        field<u8>(entry, 0x22) = 0xFF;
        field<u8>(entry, 0x23) = 0xFF;
        field<s32>(entry, 0x24) = 0;
        field<u8>(entry, 0x28) = 0;
        field<u8>(entry, 0x29) = 2;
        field<u8>(entry, 0x2A) = 0xFF;
        field<u8>(entry, 0x2B) = 0xFF;
        field<s32>(entry, 0x2C) = 0;
        field<u8>(entry, 0x30) = 0;
        field<u8>(entry, 0x31) = 2;
        field<u8>(entry, 0x32) = 0xFF;
        field<u8>(entry, 0x33) = 0xFF;
        field<s32>(entry, 0x34) = 0;
        field<u8>(entry, 0x38) = 0;
        field<u8>(entry, 0x39) = 2;
        field<u8>(entry, 0x3A) = 0xFF;
        field<u8>(entry, 0x3B) = 0xFF;
        field<s32>(entry, 0x3C) = 0;
        field<u8>(entry, 0x40) = 0;
        field<u8>(entry, 0x41) = 2;
        field<u8>(entry, 0x42) = 0xFF;
        field<u8>(entry, 0x43) = 0xFF;
        field<s32>(entry, 0x44) = 0;
    }
    field<u8>(entry, 0x0) = index;
    field<s32>(entry, 0x4) = (s32)shader;
    H3dShaderProgram* binary = shader->mProgram;
    findBindSymbol(binary, (nn::gr::BindSymbol*)((u8*)entry + 0x8), "WrldMtx");
    findBindSymbol(binary, (nn::gr::BindSymbol*)((u8*)entry + 0x10), "NormMtx");
    findBindSymbol(binary, (nn::gr::BindSymbol*)((u8*)entry + 0x18), "UnivReg");
    findBindSymbol(binary, (nn::gr::BindSymbol*)((u8*)entry + 0x20), "HslGCol");
    findBindSymbol(binary, (nn::gr::BindSymbol*)((u8*)entry + 0x28), "HslSCol");
    findBindSymbol(binary, (nn::gr::BindSymbol*)((u8*)entry + 0x30), "HslSDir");
    findBindSymbol(binary, (nn::gr::BindSymbol*)((u8*)entry + 0x38), "MatAmbi");
    findBindSymbol(binary, (nn::gr::BindSymbol*)((u8*)entry + 0x40), "MatDiff");
    void* shaderEntries = mShaderEntries;
    if ((u32)mShaderEntryNum > (u32)index) shaderEntries = (u8*)shaderEntries + index * 4;
    field<s32>(shaderEntries, 0x0) = (s32)entry;
    return (ShaderEntry*)entry;
}

ModelResourceMgr::ModelResourceMgr()
{
    mShaderEntryNum = 0;
    mShaderEntries = NULL;
    mModelFactory.mListNode.mPrev = NULL;
    mModelFactory.mListNode.mNext = NULL;
    mModelFactory.mListObject = &mModelFactory;
    mModelFactory.mList = 0;
    mModelFactory.mExt.mBufferSize = 32;
    mModelFactory.mExt.mStringTop = &mModelFactory.mExt.mBuffer[0];
    mModelFactory.mExt.mBuffer[31] = 0;
    *((char*)mModelFactory.mExt.mStringTop) = 0;
    field<s32>(this, 0x38) = (s32)data_006F5BF8;
    mTextureFactory.mListNode.mPrev = NULL;
    mTextureFactory.mListNode.mNext = NULL;
    mTextureFactory.mListObject = &mTextureFactory;
    mTextureFactory.mList = 0;
    mTextureFactory.mExt.mBufferSize = 32;
    mTextureFactory.mExt.mStringTop = &mTextureFactory.mExt.mBuffer[0];
    mTextureFactory.mExt.mBuffer[31] = 0;
    *((char*)mTextureFactory.mExt.mStringTop) = 0;
    mShaderResource = NULL;
    field<s32>(this, 0x84) = (s32)data_006F5BF8;
    mSecondResource = NULL;
    sResourceMgr->registerFactory(&mModelFactory, "bch");
    sResourceMgr->registerFactory(&mTextureFactory, "ctpk");
    s32 v8 = nngx::getRequestsSize(32);
    void* p4 = allocateAligned(0x400, 16);
    nngx::initializeCmdlist(&mCopyCommands, 0x400, (s32)p4, 32, (nngx::Request*)allocateAligned(v8, 4));
    nngx::clearCmdlist(&mCopyCommands);
}

sead::Matrix44f* WorldRenderer::getInverseProjectionMatrix()
{
    return &mCameras[0]->mInverseProjectionMatrix;
}

sead::Matrix34f* WorldRenderer::getInverseViewMatrix()
{
    return &mCameras[0]->mInverseViewMatrix;
}

// Makes the two arrays with an entry for each part that PartCuller works with.
void createPartArrays(ModelData* model, ModelBounds* bounds, ModelVisibleRuns* runs, sead::Heap* heap, sead::Heap* secondHeap)
{
    s32 b109c[33];
    H3dBuildResult h3dBuildResult;
    sead::Heap* heap2 = secondHeap;
    sead::Heap* current = heap;
    if (!current) current = sead::Heap::getCurrent();
    s32 boundsBufferSize = model->mBufferSizes.mBoundsBufferSize;
    if (!heap2) heap2 = current;
    void* p = current->tryAlloc(boundsBufferSize, 4);
    initModelBounds(&h3dBuildResult, model->mModel, bounds, (s32)p, &model->mBufferSizes);
    void* p2 = heap2->tryAlloc(model->mBufferSizes.mRunsBufferSize, 4);
    initModelVisibleRuns((H3dBuildResult*)((s32)b109c + 0x7C), model->mModel, runs, (s32)p2, &model->mBufferSizes);
    __aeabi_vec_ctor_nocookie_nodtor((void*)((s32)b109c + 0x18), (void*)&func_00421450, 16, 6);
    field<u8>(b109c, 0x78) = 0;
    field<u8>(b109c, 0x79) = 0;
    H3dModel* model2 = model->mModel;
    for (s32 i = 0; (u32)model2->mMeshNum > (u32)i; i++) {
        model2->mMeshes[i].findVisibleRuns(&runs->mParts[i], &bounds->mParts[i], (PartCuller*)b109c);
    }
}

// A flag of the player's state. Where it isn't set, PadMgr clears all buttons while the player can't be moved, not only the stick.
bool PlayerMgr::keepsHeldButtons()
{
    return mStateMgr->keepsHeldButtons();
}

u32* writeRenderTarget(AppFramework* graphics, u32* commands, s32 screen)
{
    s32 v = screen == 2 ? 1 : 0;
    CommandBuffer* commandBuffer = &graphics->mFrameBufferCommands[safeIndex(v, 2)];
    memcpy(commands, commandBuffer->mCommands, commandBuffer->mNum << 2);
    return &commands[commandBuffer->mNum];
}

u32* writeCullMode(nn::gr::CullingTest* state, u32* commands, bool isWritingAccess)
{
    s32 v = 0;
    if (state->mIsEnabled) {
        u8 frontFace = state->mFrontFace;
        if (frontFace == 0) {
            if (state->mCulledFace != 0) goto L11;
        } else if (frontFace != 1 || state->mCulledFace != 1) {
            goto L11;
        }
        v = 2;
        goto L12;
    L11:;
        v = 1;
    }
L12:;
    *commands = v;
    commands[1] = 0xF0040;
    if (!isWritingAccess) return &commands[2];
    return writeBufferAccess(&state->mParent->mFrameBufferAccess, &commands[2], true);
}

u32* writeLogicOp(nn::gr::LogicOp* state, u32* commands, bool isWritingAccess)
{
    if (state->mIsEnabled) {
        *commands = 0xE40000;
        commands[1] = 0x30100;
        commands[2] = 0x1010000;
        commands[3] = 0xF0101;
        commands[4] = state->mOperation;
        commands[5] = 0xF0102;
        commands = &commands[6];
    }
    if (!isWritingAccess) return commands;
    return writeBufferAccess(&state->mParent->mFrameBufferAccess, commands, true);
}

u32* writeAlphaTest(nn::gr::AlphaTest* state, u32* commands, bool isWritingAccess)
{
    *commands = (state->mIsEnabled ? 1 : 0) | state->mFunction << 4 | state->mReference << 8;
    commands[1] = 0x30104;
    if (!isWritingAccess) return &commands[2];
    return writeBufferAccess(&state->mParent->mFrameBufferAccess, &commands[2], true);
}

u32* nn::gr::Shader::makeProgramCommand(u32* command, bool isPrologueIncluded)
{
    if (isPrologueIncluded) command = nn::gr::makeShaderPrologueCommand(command, (mGeometryProgram >> 0x1F) + 1, mPrimitiveMode);
    s32 geometryProgram = mGeometryProgram;
    if (geometryProgram >= 0) {
        memcpy(command, (void*)mConstantCommands[geometryProgram], mConstantCommandSizes[geometryProgram] << 2);
        u32* p2 = &command[mConstantCommandSizes[mGeometryProgram]];
        *p2 = mGeometryBools | 0x7FFF0000;
        p2[1] = 0xF0280;
        command = &p2[2];
    }
    s32 vertexProgram = mVertexProgram;
    memcpy(command, (void*)mConstantCommands[vertexProgram], mConstantCommandSizes[vertexProgram] << 2);
    u32* p4 = &command[mConstantCommandSizes[mVertexProgram]];
    *p4 = mVertexBools | 0x7FFF0000;
    p4[1] = 0xF02B0;
    p4[2] = mPrimitiveMode != 3 ? 0 : 0x100;
    s32 v3 = 0x100;
    p4[3] = 0x20229;
    if (mPrimitiveMode != 3) v3 = 0;
    p4[4] = v3;
    p4[5] = 0x20253;
    memcpy(&p4[6], (void*)mOutputCommand, mOutputCommandSize << 2);
    return &p4[mOutputCommandSize + 6];
}

void FogData::apply(RenderEnvironment* environment, s32 index, sead::Matrix44f* inverseProjection)
{
    S_003CC288 b210;
    RenderFog* renderFog = &environment->mFogs[(u16)index];
    packFogTable((S_003CC288_*)renderFog, &b210, makeFogTable(&b210, mType, inverseProjection, mNear, mFar, mDensity, environment->mDepthRange.mNear, environment->mDepthRange.mFar));
    renderFog->mColor[0] = mColor[0];
    renderFog->mColor[1] = mColor[1];
    renderFog->mColor[2] = mColor[2];
    renderFog->mIsEnabled = true;
    renderFog->mIsDepthFlipped = mFlags & 1;
}

void Light::writePosition(RenderEnvironment* environment, s32 lightSetIndex, s32 lightIndex, sead::Matrix34f* view)
{
    sead::Vector3f vector;
    f32 x;
    f32 y;
    f32 z;
    nn::gr::FragmentLight* fragmentLight = &environment->mLightSets[(u16)lightSetIndex].mLight;
    if (mIsEnabled) {
        s32 v = lightIndex * 0xB;
        if (mType == cLightType_Spot) {
            z = mDirection.z;
            x = mDirection.x;
            y = mDirection.y;
            s32 v2 = (s32)((u8*)fragmentLight + v * 4 + 0x4);
            f32 x2 = view->m[1][0] * x + view->m[1][1] * y + view->m[1][2] * z;
            f32 x3 = view->m[2][0] * x + view->m[2][1] * y + view->m[2][2] * z;
            s32 v4 = toFixed13(-(view->m[0][2] * z + (view->m[0][0] * x + view->m[0][1] * y)));
            field<s32>(v2, 0x24) = v4 | toFixed13(-x2) << 16;
            field<s32>(v2, 0x28) = toFixed13(-x3);
        }
        if (mType == cLightType_Directional) {
            f32 x16 = mDirection.x;
            f32 y2 = mDirection.y;
            f32 z2 = mDirection.z;
            s32 v7 = (s32)((u8*)fragmentLight + v * 4 + 0x4);
            f32 x17 = -(view->m[1][2] * z2 + (view->m[1][0] * x16 + view->m[1][1] * y2));
            f32 x18 = -(view->m[2][2] * z2 + (view->m[2][0] * x16 + view->m[2][1] * y2));
            s32 v9 = toFloat16(-(view->m[0][2] * z2 + (view->m[0][0] * x16 + view->m[0][1] * y2)));
            field<s32>(v7, 0x10) = v9 | toFloat16(x17) << 16;
            field<s32>(v7, 0x14) = toFloat16(x18);
            field<u8>(v7, 0x18) = 1;
            return;
        }
        nn::math::VEC3Transform(&vector, view, &mPosition);
        s32 v12 = (s32)((u8*)fragmentLight + v * 4 + 0x4);
        s32 v14 = toFloat16(vector.x);
        field<s32>(v12, 0x10) = v14 | toFloat16(vector.y) << 16;
        field<s32>(v12, 0x14) = toFloat16(vector.z);
        field<u8>(v12, 0x18) = 0;
    }
}

sead::Framework* sead::TaskBase::getFramework()
{
    return mTaskMgr->mFramework;
}

void sead::PrimitiveRenderer::setViewport(RenderViewport* viewport)
{
    viewport->apply();
}

// Sets the viewport and the scissor rectangle for the current framebuffer.
void sead::Viewport::apply()
{
    sead::Vector2f vector2;
    sead::Vector2f vector;
    f32 x;
    sead::FrameBuffer* sCurrentFrameBuffer2 = sCurrentFrameBuffer;
    if (sCurrentFrameBuffer2) {
        getOnFrameBufferPos(&vector2, sCurrentFrameBuffer2);
        getOnFrameBufferSize(&vector, sCurrentFrameBuffer2);
        sead::Graphics* sGraphics2 = sGraphics;
        sGraphics2->setViewportImpl(vector2.x, vector2.y, vector.x, vector.y);
        sead::Graphics* sGraphics3 = sGraphics;
        sGraphics3->setScissorImpl(vector2.x, vector2.y, vector.x, vector.y);
    }
}

bool sead::ThreadMgr::isMainThread()
{
    s32 value = mCurrentThread.getValue();
    return (u32)(s32)mMainThread == (u32)value ? 1 : 0;
}

bool ActorMgr::isReady(S_00584150* link)
{
    if (link && link->unk0 != 0) {
        Actor* actor = mTable.findById(link->unk4);
        if (!actor || actor->mIsDead || !actor->mIsReady) return false;
    }
    return true;
}

void nngxAdd3DCommandNoCacheFlush(void* address, s32 size)
{
    nngx::Cmdlist* sBoundCmdlist2 = sBoundCmdlist;
    s32 v = (s32)((u8*)sCurrentCommand + -sBoundCmdlist2->mBuffer);
    sBoundCmdlist2->mUsedSize = v;
    if (sBoundCmdlist2->mSplitOffset != v) nngxSplitDrawCmdlist();
    if (sBoundCmdlist2->mSplitOffset != sBoundCmdlist2->mUsedSize) return;
    nngx::Request* request = &sBoundCmdlist2->mRequests[sBoundCmdlist2->mNumRequests];
    request->mKind = cGxRequestKind_3D;
    request->mParameters[0] = (s32)address;
    request->mParameters[1] = size;
    request->mParameters[2] |= 6;
    nn::gxlow::disableInterrupts();
    sBoundCmdlist2->mNumRequests++;
    if (sRunningCmdlist == sBoundCmdlist2 && sIsRunRequested && !sIsCmdlistRunning) {
        sIsCmdlistRunning = true;
        nngx::startNextRequests();
    }
    nn::gxlow::enableInterrupts();
}

void nngxAddB2LTransferCommand(void* source, s32 sourceWidth, s32 sourceHeight, s32 sourceFormat, void* destination, s32 width, s32 height, s32 format, s32 antiAliasing, bool isFlipped, s32 blockSize)
{
    nngx::addDisplayTransferRequest(sBoundCmdlist, (s32)source, sourceWidth, sourceHeight, sourceFormat, (s32)destination, width, height, format, antiAliasing, isFlipped, blockSize);
}

void nngxAddBlockImageCopyCommand(void* source, s32 sourceWidth, s32 sourceInterval, void* destination, s32 width, s32 interval, s32 size)
{
    nngx::Cmdlist* sBoundCmdlist2 = sBoundCmdlist;
    nngx::Request* request = &sBoundCmdlist2->mRequests[sBoundCmdlist2->mNumRequests];
    request->mKind = cGxRequestKind_TextureCopy;
    request->mParameters[0] = (s32)source;
    request->mParameters[1] = (s32)destination;
    request->mParameters[2] = size;
    field<u16>(request, 0x10) = sourceInterval >> 4;
    field<u16>(request, 0x12) = sourceWidth >> 4;
    field<u16>(request, 0x14) = interval >> 4;
    field<u16>(request, 0x16) = width >> 4;
    nn::gxlow::disableInterrupts();
    sBoundCmdlist2->mNumRequests++;
    if (sRunningCmdlist == sBoundCmdlist2 && sIsRunRequested && !sIsCmdlistRunning) {
        sIsCmdlistRunning = true;
        nngx::startNextRequests();
    }
    nn::gxlow::enableInterrupts();
}

void nngxAddJumpCommand(void* address, s32 size)
{
    nngx::Cmdlist* sBoundCmdlist2 = sBoundCmdlist;
    nngx::Command* sCurrentCommand2 = sCurrentCommand;
    s32 v = (s32)((u8*)sCurrentCommand2 + -sBoundCmdlist2->mBuffer);
    sBoundCmdlist2->mUsedSize = v;
    nngx::Request* request = &sBoundCmdlist2->mRequests[sBoundCmdlist2->mNumRequests];
    if ((v & 8) != 0) {
        sBoundCmdlist2->mUsedSize = v + 0x18;
    } else {
        sBoundCmdlist2->mUsedSize = v + 32;
        if (sCurrentCommand2 < sCommandBufferEnd) {
            sCurrentCommand2->mValue = 0;
            sCurrentCommand2->mHeader = 0x8025E;
            sCurrentCommand = (nngx::Command*)((u8*)sCurrentCommand2 + 0x8);
        }
    }
    nngx::Command* sCurrentCommand3 = sCurrentCommand;
    if (sCurrentCommand3 < sCommandBufferEnd) {
        sCurrentCommand3->mHeader = 0xF0238;
        sCurrentCommand3->mValue = size >> 3;
        sCurrentCommand = (nngx::Command*)((u8*)sCurrentCommand3 + 0x8);
    }
    if (sCurrentCommand < sCommandBufferEnd) {
        s32 v2 = nn::gxlow::convertToPhysicalAddress((s32)address);
        nngx::Command* sCurrentCommand4 = sCurrentCommand;
        sCurrentCommand4->mValue = (u32)v2 >> 3;
        sCurrentCommand4->mHeader = 0xF023A;
        sCurrentCommand = (nngx::Command*)((u8*)sCurrentCommand4 + 0x8);
    }
    nngx::Command* sCurrentCommand5 = sCurrentCommand;
    if (sCurrentCommand5 < sCommandBufferEnd) {
        sCurrentCommand5->mHeader = 0xF023C;
        sCurrentCommand5->mValue = 1;
        sCurrentCommand = (nngx::Command*)((u8*)sCurrentCommand5 + 0x8);
    }
    request->mKind = cGxRequestKind_3D;
    request->mParameters[0] = sBoundCmdlist2->mBuffer + sBoundCmdlist2->mSplitOffset;
    request->mParameters[1] = sBoundCmdlist2->mUsedSize - sBoundCmdlist2->mSplitOffset;
    request->mParameters[2] &= ~2;
    if (sBoundCmdlist2->mLastJump != 0) nngx::finishJump(sBoundCmdlist2, request);
    sBoundCmdlist2->mSplitOffset = sBoundCmdlist2->mUsedSize;
    nn::gxlow::disableInterrupts();
    sBoundCmdlist2->mNumRequests++;
    if (sRunningCmdlist == sBoundCmdlist2 && sIsRunRequested && !sIsCmdlistRunning) {
        sIsCmdlistRunning = true;
        nngx::startNextRequests();
    }
    nn::gxlow::enableInterrupts();
}

bool nngx::isRunning()
{
    return sIsCmdlistRunning;
}

bool nngx::isRunning(nngx::Cmdlist* cmdlist)
{
    return sRunningCmdlist == cmdlist && sIsCmdlistRunning ? 1 : 0;
}

void heapSort(void* array, s32 compare, s32 first, s32 last)
{
    s32 b28[2];
    s32 v = field<s32>(array, 0x0);
    if ((u32)v > (u32)first && (u32)v > (u32)last) {
        s32 v2 = last - first + 1;
        if (v2 > 1) {
            s32 v3 = field<s32>(array, 0x4) + (first << 3);
            s32 v4 = (s32)(v2 + ((u32)v2 >> 0x1F)) >> 1;
            if (v4 >= 1) {
                do {
                    s32 v5 = v4;
                    s32 v6 = v4 << 1;
                    s32 v7 = v6;
                    s32 v8 = v2;
                    copy<2>(b28, (void*)(v3 + (v5 << 3) - 8));
                    while (v7 <= v8) {
                        if (v7 < v8) {
                            s32 v9 = v3 + (v6 << 3);
                            if (((s32 (*)(s32, s32, s32))compare)(v9 - 8, v9, first) < 0) v6++;
                        }
                        s32 v11 = v3 + (v6 << 3);
                        if (((s32 (*)(s32, s32))compare)((s32)b28, v11 - 8) >= 0) break;
                        first = v3 + (v5 << 3);
                        v5 = v6;
                        v6 <<= 1;
                        v7 = v6;
                        v8 = v2;
                        copy<2>((void*)(first - 8), (void*)(v11 - 8));
                    }
                    first = v3 + (v5 << 3);
                    v4--;
                    copy<2>((void*)(first - 8), b28);
                } while (v4 >= 1);
                if (v2 <= 1) return;
            }
            do {
                s32 v13 = v3 + (v2 << 3);
                v2--;
                s32 v14 = 1;
                copy<2>(b28, (void*)(v13 - 8));
                s32 v15 = field<s32>(v3, 0x4);
                s32 i = 2;
                field<s32>(v13, -0x8) = field<s32>(v3, 0x0);
                field<s32>(v13, -0x4) = v15;
                if (v2 >= 2) {
                    do {
                        if (i < v2) {
                            s32 v16 = v3 + (i << 3);
                            if (((s32 (*)(s32, s32, s32))compare)(v16 - 8, v16, v15) < 0) i++;
                        }
                        s32 v18 = v3 + (i << 3);
                        if (((s32 (*)(s32, s32))compare)((s32)b28, v18 - 8) >= 0) break;
                        v15 = v3 + (v14 << 3);
                        v14 = i;
                        i <<= 1;
                        copy<2>((void*)(v15 - 8), (void*)(v18 - 8));
                    } while (v2 >= i);
                }
                copy<2>((void*)(v3 + (v14 << 3) - 8), b28);
            } while (v2 > 1);
        }
    }
}
