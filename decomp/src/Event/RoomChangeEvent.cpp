#include "Event/RoomChangeEventParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorMgrRoomLeave.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorModelTypes.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AreaChangeClip.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrCameraInfo.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraRequest.hpp"
#include "Camera/CameraStack.hpp"
#include "Camera/CameraStackPush.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Camera/SceneCameraParam.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Event/Event.hpp"
#include "Event/EventCallback.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Event/RoomChangeKind.hpp"
#include "Field/Course.hpp"
#include "Field/CourseInfoKinSta.hpp"
#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Field/MapVRBase.hpp"
#include "Gfx/ActorModelNode.hpp"
#include "Gfx/Drawable.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/TaskRender.hpp"
#include "Gfx/UraTexture.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Input/Controller.hpp"
#include "Input/ControllerMgr.hpp"
#include "Input/ControllerMgrInstance.hpp"
#include "Input/ControllerWrapperBase.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Math/AngleTables.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/BgmMgrTalkRestore.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

s32 func_002E1B70(void*);
extern u8 data_0069C444[];
extern u8 data_0069C445[];
extern u8 data_0069C446[];
extern u8 data_0069C447[];
extern u8 data_0069C448[];
extern u8 data_0069C44A[];
extern u8 data_0069C44C[];
extern u8 data_0069C44E[];
extern u8 data_0069C450[];
extern u8 data_0069C452[];
extern u8 data_0069C454[];
extern u8 data_0069C456[];
extern u8 data_006EAA48[];
extern u8* sRoomChangeBlendKind;
extern u16* sRoomChangeFrames;

void WorldRenderer::destroyUraTextures()
{
    s32 i = 0;
    s32 v = i;
    do {
        UraTexture** p = &mUraTextures[safeIndex(i, 2)];
        i++;
        *p = (UraTexture*)v;
    } while (i < 2);
    sead::Heap* uraHeap = mUraHeap;
    uraHeap->destroy();
    mUraHeap = (sead::Heap*)v;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        ActorModelNode* next = mActorModels.mNext;
        while (next != &mActorModels) {
            ActorModel* model = next->mModel;
            if (model) {
                S_C_006EBEF0_54* s_C_006EBEF0_54 = model->unk54;
                if (s_C_006EBEF0_54) {
                    Actor* actor = sActorMgr2->mTable.findById(s_C_006EBEF0_54->unk4);
                    if (actor) {
                        actor = sead::DynamicCast<MapVRBase>(actor);
                        if (actor) {
                            ActorModel* model2 = next->mModel;
                            model2->mFlags &= ~1;
                        }
                    }
                }
            }
            next = next->mNext;
        }
    }
}

bool WorldRenderer::createUraTextures()
{
    s32 heaps[3];
    bool isPossible = sLayoutMgr->isCaptureHidden();
    if (isPossible) {
        sead::Heap* captureHeap = sTaskRender->mCaptureHeap;
        captureHeap->freeAll();
        sead::ExpHeap* expHeap = sead::ExpHeap::tryCreate(0, sead::SafeString("UraTex"), sTaskRender->mCaptureHeap, 1, false);
        mUraHeap = expHeap;
        if (!expHeap) {
            field<s32>(heaps, 0x8) = 1;
        } else {
            field<s32>(heaps, 0x8) = (s32)sHeapMgr->setCurrentHeap(expHeap);
        }
        s32 i = 0;
        do {
            void* texture = operator new(0x190);
            if (texture) {
                new (texture) UraTexture();
                field<s32>(texture, 0x188) |= 0x60000000;
            }
            mUraTextures[safeIndex(i, 2)] = (UraTexture*)texture;
            UraTexture* texture2 = mUraTextures[safeIndex(i, 2)];
            field<s32>(heaps, 0x0) = (s32)mUraHeap;
            field<s32>(heaps, 0x4) = 0;
            texture2->create(0xF0, 0x190, 1, false, (sead::Heap*)field<s32>(heaps, 0x0), field<s32>(heaps, 0x4));
            texture2->mIsLeftEye = i == 0 ? 1 : 0;
            texture2->requestDraw();
            i++;
            texture2->mIsEnabled = true;
            texture2->mIsDrawRequested = true;
        } while (i < 2);
        ActorMgr* sActorMgr2 = sActorMgr;
        if (sActorMgr2) {
            ActorModelNode* next = mActorModels.mNext;
            while (next != &mActorModels) {
                S_C_006EBEF0_54* s_C_006EBEF0_54 = next->mModel->unk54;
                if (s_C_006EBEF0_54) {
                    Actor* actor = sActorMgr2->mTable.findById(s_C_006EBEF0_54->unk4);
                    if (actor) {
                        actor = sead::DynamicCast<MapVRBase>(actor);
                        if (actor) {
                            ActorModel* model = next->mModel;
                            model->mFlags |= 1;
                        }
                    }
                }
                next = next->mNext;
            }
            sead::Heap* uraHeap = mUraHeap;
            uraHeap->adjust();
            sead::Heap* heap3 = (sead::Heap*)field<s32>(heaps, 0x8);
            if ((u32)(s32)heap3 != (u32)1) sHeapMgr->setCurrentHeap(heap3);
            return true;
        }
        sead::Heap* heap = (sead::Heap*)field<s32>(heaps, 0x8);
        if ((u32)(s32)heap != (u32)1) sHeapMgr->setCurrentHeap(heap);
        isPossible = false;
    }
    return isPossible;
}

// For the models of a room that is just being left through the floor or the ceiling.
void WorldRenderer::drawRoomOffscreen(s32 room)
{
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (sPlayerMgr2) {
            s32 playerId = sPlayerMgr2->getPlayerId();
            mOffscreenDrawables.mPtrNum = 0;
            ActorModelNode* next = mActorModels.mNext;
            while (next != &mActorModels) {
                ActorModel* model = next->mModel;
                if (model) {
                    S_C_006EBEF0_54* s_C_006EBEF0_54 = model->unk54;
                    if (s_C_006EBEF0_54) {
                        s32 actorId = s_C_006EBEF0_54->unk4;
                        if (actorId != playerId) {
                            Actor* actor = sActorMgr2->mTable.findById(actorId);
                            if (actor && ((ActorParam*)&actor->mParamProfile)->isInRoom(room)) {
                                ActorModel* model2 = next->mModel;
                                model2->drawOffscreen(true);
                                model2->mFlags |= 1;
                            }
                        }
                    }
                }
                next = next->mNext;
            }
        }
    }
}

void MapRoom::markVisited()
{
    if ((u32)(sStageMgr->mLocation.mCourse - 9) <= 0xC) {
        u16 visitedFlag = mParam.mRailWaitFrames;
        u32* visitedFlags = &sMapMgr->mCourseInfo->mKinStaFlags[0];
        visitedFlags[(visitedFlag >> 5)] = visitedFlags[(visitedFlag >> 5)] | lsl(1, visitedFlag & 0x1F);
    }
}

void PadMgr::resetPad(s32 pad)
{
    s32 v = (s32)((u8*)this + pad * 400);
    if (field<u8>(v, 0x154) != 0 || pad == 3) return;
    sead::ControllerMgr* sControllerMgr2 = sControllerMgr;
    ((sead::ControllerWrapperBase*)(v + 16))->registerWith(sControllerMgr2->mControllers.mPtrNum != 0 ? (sead::Controller*)*sControllerMgr2->mControllers.mPtrs : NULL, true);
    vcall<void>((v + 16), 0x14);
    vcall<void>((v + 16), 0x10, mPads[3].mBase.mPadHold, (s32)(mPads[3].mBase.mPointerFlag & 1) != 0 ? 1 : 0);
}

void MainCamera::resetFollowRate()
{
    mStack->resetFollowRate();
}

void MainCamera::startRoomScroll(sead::Vector3f* outAt, s32* outAngleY)
{
    mStack->startRoomScroll(outAt, outAngleY);
}

void SceneEnvMgr::enterRoom(s16 placementId, s16 room)
{
    mAreaId = placementId;
    mRoom = room;
    assignRoomEnvs();
    chooseAreaEnv();
    MapRoom* mapRoom = sMapMgr->findCurrentRoom();
    if (mapRoom) mapRoom->mSceneEnvIndex = mAreaEnvIndex;
    sLightMgr->startEnvironment(room, mAreaEnvIndex);
    applyLightFollowers();
    applyLights();
    applyFilter();
    applyEffectLightParams();
}

bool MapRooms::isShownWith(s32 room, s32 otherRoom)
{
    MapRoom* mapRoom = &mRooms[otherRoom];
    s32 i = 0;
    s32 ptrNum = mapRoom->mShownRooms.mPtrNum;
    if (ptrNum > 0) {
        for (;;) {
            void* shownRoom = (u32)ptrNum > (u32)i ? mapRoom->mShownRooms.mPtrs[i] : NULL;
            if (field<s32>(shownRoom, 0x3C0) == room) break;
            i++;
            if (ptrNum <= i) return false;
        }
        return true;
    }
    return false;
}

void MapRooms::enterRoom(s16 room, bool fadesIn)
{
    mPrevRoom = (u16)mCurrentRoom;
    mCurrentRoom = room;
    sCollisionMgr->addRoom(this);
    MapRoom* mapRoom = &mRooms[room];
    sSceneEnvMgr->enterRoom(mapRoom->mParam.mPlacementId, room);
    s8 state = mapRoom->mStateMachine.mState;
    if (state <= -1 || (state != 1 && state != 2)) {
        s32 newState = fadesIn ? 1 : 2;
        if (state != -1) {
            StateMachine<MapRoom>::Exit* exit = mapRoom->mStateMachine.mExit;
            if (field<s32>(exit, state * 8) == 0) {
                s32 v6 = field<s32>(exit, state * 8 + 0x4);
                if ((v6 & 1) == 0 || v6 == 0) goto L40;
            }
            (mapRoom->mStateMachine.mOwner->*exit[state])(newState);
        }
    L40:;
        EventPlayer* events = mapRoom->mStateMachine.mEvents;
        s32 state2 = (u8)mapRoom->mStateMachine.mState;
        mapRoom->mStateMachine.mState = newState;
        mapRoom->mStateMachine.mTimer = 0;
        mapRoom->mStateMachine.mPrevState = state2;
        if (events) {
            s8 state3 = mapRoom->mStateMachine.mState;
            const char* p = ((u32)field<s32>(mapRoom, 0x2E8) <= (u32)state3 ? (sead::SafeString*)field<s32>(mapRoom, 0x2EC) : (sead::SafeString*)(field<s32>(mapRoom, 0x2EC) + state3 * 0x24))->cstr();
            mapRoom->mStateMachine.mEvents->start(p);
        }
        s8 state4 = mapRoom->mStateMachine.mState;
        StateMachine<MapRoom>::Enter* enter = mapRoom->mStateMachine.mEnter;
        if (field<s32>(enter, state4 * 8) == 0) {
            s32 v11 = field<s32>(enter, state4 * 8 + 0x4);
            if ((v11 & 1) == 0 || v11 == 0) goto L6F;
        }
        (mapRoom->mStateMachine.mOwner->*enter[state4])();
    }
L6F:;
    s32 ptrNum = mapRoom->mShownRooms.mPtrNum;
    for (s32 i = 0; ptrNum > i; i++) {
        void* shownRoom = (u32)ptrNum > (u32)i ? mapRoom->mShownRooms.mPtrs[i] : NULL;
        s8 shownState = field<s8>(shownRoom, 0x2E4);
        if (shownState <= -1 || (shownState != 1 && shownState != 2)) {
            s32 newState2 = fadesIn ? 1 : 2;
            if (shownState != -1) {
                s32 v16 = field<s32>(shownRoom, 0x300);
                if (field<s32>(v16, shownState * 8) == 0) {
                    s32 v17 = field<s32>(v16, shownState * 8 + 0x4);
                    if ((v17 & 1) == 0 || v17 == 0) goto L9C;
                }
                pcall<void>(field<s32>(shownRoom, 0x2F4), (void*)(v16 + (shownState << 3)), newState2);
            }
        L9C:;
            s32 v20 = field<s32>(shownRoom, 0x2F0);
            u8 v21 = field<u8>(shownRoom, 0x2E4);
            field<u8>(shownRoom, 0x2E4) = newState2;
            field<s32>(shownRoom, 0x2E0) = 0;
            field<u8>(shownRoom, 0x2E5) = v21;
            if (v20 != 0) {
                s8 v22 = field<s8>(shownRoom, 0x2E4);
                const char* p3 = ((u32)field<s32>(shownRoom, 0x2E8) <= (u32)v22 ? (sead::SafeString*)field<s32>(shownRoom, 0x2EC) : (sead::SafeString*)(field<s32>(shownRoom, 0x2EC) + v22 * 0x24))->cstr();
                ((EventPlayer*)field<s32>(shownRoom, 0x2F0))->start(p3);
            }
            s8 v25 = field<s8>(shownRoom, 0x2E4);
            s32 v26 = field<s32>(shownRoom, 0x2F8);
            if (field<s32>(v26, v25 * 8) == 0) {
                s32 v27 = field<s32>(v26, v25 * 8 + 0x4);
                if ((v27 & 1) == 0 || v27 == 0) goto LCE;
            }
            pcall<void>(field<s32>(shownRoom, 0x2F4), (void*)(v26 + (v25 << 3)));
        }
    LCE:;
        ptrNum = mapRoom->mShownRooms.mPtrNum;
    }
    s16 currentRoom = mCurrentRoom;
    if (currentRoom >= 0 && mRoomNum > currentRoom) mRooms[currentRoom].startCameraLimit();
    mapRoom->markVisited();
}

bool MapRooms::showOldRooms(s32 room)
{
    bool isPossible = sLayoutMgr->isCaptureHidden();
    if (isPossible) {
        sead::PtrArrayImpl* ptrArrayImpl = &mRooms[room].mShownRooms;
        for (s32 i = 0; mRoomNum > i; i++) {
            if (i != room) {
                s32 v3 = i * 0x143;
                if (field<s8>(this, v3 * 4 + 0x1B20) >= 1) {
                    s32 ptrNum = ptrArrayImpl->mPtrNum;
                    for (s32 j = 0; ptrNum > j; j++) {
                        void* shownRoom = (u32)ptrNum > (u32)j ? ptrArrayImpl->mPtrs[j] : NULL;
                        if (field<s32>(shownRoom, 0x3C0) == i) goto L32;
                    }
                    sWorldRenderer->drawRoomOffscreen(field<s32>(this, v3 * 4 + 0x1BFC));
                }
            }
        L32:;
        }
        isPossible = true;
    }
    return isPossible;
}

void SoundMgr::enableAllSources_00297534()
{
    mSourceMgr->enableAll();
}

void RoomChangeEvent::calcCamera()
{
    PlayerCameraInfo player;
    s32 at[5];
    sead::Vector3f offset;
    sead::Vector3f position;
    sead::Vector3f vector;
    sead::Vector3f toPosition;
    f32 x;
    s32 v5;
    f32 y;
    f32 z;
    SceneCameraParam* sceneParam = sCameraMgr->mSceneParam;
    MapRoom* mapRoom = &sMapMgr->mRooms->mRooms[mRoom];
    player.mPosition = NULL;
    player.mAngle = 0;
    player.mFlags = 0;
    player.mKind = 0;
    player.mRoom = 0;
    player.mWallInfo = NULL;
    player.mWallAngle = 0;
    player.mIsPreWallIn = false;
    sPlayerMgr->getCameraInfo(&player);
    copy<3>(at, player.mPosition);
    calcViewPosition(&position, (sead::Vector3f*)at, mCameraParam.mAngleX, mCameraParam.mAngleY, mCameraParam.mDistance);
    s32 turnsDown = 0;
    if (sceneParam->mIsHeightFixed) {
        position.y = mapRoom->mFloorHeight + sceneParam->mDistance;
        if (mCameraParam.mAngleX < 0x20000000 && sPlayerMgr->getLife() == 0 && sStageMgr->mLocation.mCourse == cCourse_DungeonIce) turnsDown = 1;
    }
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    if (mapRoom->limitCamera(&offset, &position, &position)) {
        ((sead::Vector3f*)at)->setAdd(*(sead::Vector3f*)at, offset);
        position.setAdd(position, offset);
    }
    toPosition.setSub(position, *(sead::Vector3f*)at);
    vector = toPosition;
    mCameraParam.mDistance = vector.normalize();
    if (turnsDown != 0) {
        f32 x24 = vector.x;
        y = vector.y;
        z = vector.z;
        f32 x25 = __builtin_sqrtf(x24 * x24 + z * z);
        if (x25 == 0.0f && y == 0.0f) {
            v5 = 0;
        } else if (!(x25 >= 0.0f)) {
            if (!(y >= 0.0f)) {
                if (!(x25 <= y)) {
                    v5 = (s32)(s32)0xC0000000 - atanTable(x25 / y);
                } else {
                    v5 = atanTable(y / x25) + (s32)(s32)0x80000000;
                }
            } else if (!(-x25 >= y)) {
                v5 = atanTable(-x25 / y) + 0x40000000;
            } else {
                v5 = (s32)(s32)0x80000000 - atanTable(y / -x25);
            }
        } else if (!(y >= 0.0f)) {
            if (!(x25 >= -y)) {
                v5 = atanTable(x25 / -y) + (s32)(s32)0xC0000000;
            } else {
                v5 = -atanTable(-y / x25);
            }
        } else if (!(x25 >= y)) {
            v5 = 0x40000000 - atanTable(x25 / y);
        } else {
            v5 = atanTable(y / x25);
        }
        mCameraParam.mAngleX = v5;
    }
    mCameraAt.x = field<f32>(at, 0x0);
    mCameraAt.y = field<f32>(at, 0x4);
    mCameraAt.z = field<f32>(at, 0x8);
}

bool RoomChangeEvent::requestFloor(RoomExit* exit, bool showsOldRooms)
{
    s32 releaseFrames;
    mCanInterrupt = false;
    EventMgr* sEventMgr2 = sEventMgr;
    if (!sEventMgr2 || !sEventMgr2->request(this, false)) return false;
    mKind = cRoomChangeKind_Floor;
    mPrevRoom = mRoom;
    mRoom = exit->mRoom;
    sCameraMgr->getCurrentParam(&mCameraParam);
    calcCamera();
    MapMgr* sMapMgr2 = sMapMgr;
    MapRoom* mapRoom = &sMapMgr2->mRooms->mRooms[mRoom];
    MapRoom* currentMapRoom = sMapMgr2->getCurrentMapRoom();
    s16 placementId = mapRoom->mParam.mPlacementId;
    s32 i = 0;
    if (currentMapRoom->mShownRooms.mPtrNum > 0) {
        s32 ptrNum = currentMapRoom->mShownRooms.mPtrNum;
        for (;;) {
            void* shownRoom = (u32)ptrNum > (u32)i ? currentMapRoom->mShownRooms.mPtrs[i] : NULL;
            if (field<s16>(shownRoom, 0x70) == placementId) break;
            i++;
            if (ptrNum <= i) goto L40;
        }
        sRoomChangeBlendKind = (u8*)data_0069C446;
        sRoomChangeFrames = (u16*)data_0069C450;
        releaseFrames = (s32)data_0069C452;
        goto L45;
    }
L40:;
    sRoomChangeBlendKind = (u8*)data_0069C447;
    sRoomChangeFrames = (u16*)data_0069C454;
    releaseFrames = (s32)data_0069C456;
L45:;
    sRoomChangeReleaseFrames = (u16*)releaseFrames;
    mHasUraTextures = false;
    MapMgr* sMapMgr3 = sMapMgr;
    if (sMapMgr3) {
        sMapMgr3->mRooms->enterRoom(mRoom, true);
        if (showsOldRooms) {
            mHasUraTextures = false;
            bool isPossible = sMapMgr->mRooms->showOldRooms(mRoom);
            if (isPossible && sWorldRenderer->createUraTextures()) mHasUraTextures = true;
        }
    }
    return true;
}

bool RoomChangeEvent::requestNext(RoomExit* exit, sead::Vector3f* direction, bool isSameStage)
{
    sead::Vector3f toExit3;
    sead::Vector3f vector2;
    sead::Vector3f at2;
    sead::Vector3f toExit2;
    f32 b78;
    f32 b74;
    sead::Vector3f position;
    sead::Vector3f at;
    sead::Vector3f alongDirection;
    sead::Vector3f offset;
    sead::Vector3f vector;
    sead::Vector3f toExit;
    f32 z;
    s32 releaseFrames;
    f32 x;
    f32 y;
    mCanInterrupt = false;
    EventMgr* sEventMgr2 = sEventMgr;
    if (!sEventMgr2 || !sEventMgr2->request(this, false)) return false;
    bool isScaled = sPlayerMgr->isPlayerScaled();
    mIsPlayerScaled = isScaled;
    mKind = (RoomChangeKind)(!isSameStage ? 3 : 1);
    mPrevRoom = mRoom;
    mRoom = exit->mRoom;
    if (!isScaled) {
        CameraMgr* sCameraMgr2 = sCameraMgr;
        SceneCameraParam* sceneParam = sCameraMgr2->mSceneParam;
        sCameraMgr2->getCurrentParam(&mCameraParam);
        MapRoom* mapRoom = (MapRoom*)((u8*)sMapMgr->mRooms + (s16)(u16)exit->mRoom * (s16)0x143 * 4 + 0x183C);
        MainCamera* camera = sCameraMgr->mCamera;
        if (camera->mBlendFrames >= 0) {
            x = camera->mTargetView.mAt.x;
            y = camera->mTargetView.mAt.y;
            at.z = camera->mTargetView.mAt.z;
            at.x = x;
            at.y = y;
        } else {
            f32 x2 = camera->mAt.x;
            f32 y2 = camera->mAt.y;
            at.z = camera->mAt.z;
            at.x = x2;
            at.y = y2;
        }
        toExit.setSub(exit->mPosition, at);
        toExit2.setMul(*direction, toExit.x * direction->x + toExit.y * direction->y + toExit.z * direction->z);
        alongDirection = toExit2;
        toExit3.setAdd(alongDirection, at);
        at2 = toExit3;
        calcViewPosition(&position, &at2, mCameraParam.mAngleX, mCameraParam.mAngleY, mCameraParam.mDistance);
        f32 height = position.y;
        if (sceneParam->mIsHeightFixed) position.y = field<f32>(mapRoom, 0x8) + sceneParam->mDistance;
        mCameraAt = at2;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        bool isLimited = mapRoom->limitCamera(&offset, &position, &position);
        if (isLimited) {
            mCameraAt.setAdd(mCameraAt, offset);
            position.setAdd(position, offset);
            if (mKind == cRoomChangeKind_Next && direction->z < 0.0f && position.y != height) {
                sinCos(&b74, &b78, mCameraParam.mAngleX);
                mCameraAt.z = mCameraAt.z - (position.y - height) * (b78 / b74);
            }
        }
        vector2.setSub(position, mCameraAt);
        f32 y4 = vector2.y;
        z = vector2.z;
        vector.x = vector2.x;
        vector.y = y4;
        vector.z = z;
        mCameraParam.mDistance = vector.normalize();
    } else if (1 != 0) {
        sCameraMgr->getCurrentParam(&mCameraParam);
        vector2.x = 0.0f;
        sCameraMgr->mCamera->startRoomScroll(&mCameraAt, (s32*)&vector2);
        mCameraParam.mAngleY = bits(vector2.x) + mCameraParam.mAngleY;
    }
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_FieldLight || course == cCourse_FieldDark || course == cCourse_E3Field) {
        sRoomChangeBlendKind = (u8*)data_0069C445;
        sRoomChangeFrames = (u16*)data_0069C44C;
        releaseFrames = (s32)data_0069C44E;
    } else {
        sRoomChangeBlendKind = (u8*)data_0069C444;
        sRoomChangeFrames = (u16*)data_0069C448;
        releaseFrames = (s32)data_0069C44A;
    }
    sRoomChangeReleaseFrames = (u16*)releaseFrames;
    MapMgr* sMapMgr2 = sMapMgr;
    if (sMapMgr2 && mKind == cRoomChangeKind_Next) sMapMgr2->mRooms->enterRoom(mRoom, false);
    return true;
}

void RoomChangeEvent::end()
{
    s32 room;
    if (mKind == cRoomChangeKind_NextStage) sStageMgr->freeOldStage();
    if (mKind == cRoomChangeKind_Floor && mHasUraTextures) {
        MapMgr* sMapMgr2 = sMapMgr;
        if (sMapMgr2) {
            MapRooms* rooms = sMapMgr2->mRooms;
            if (rooms) {
                rooms->findRoom(&room, sPlayerMgr->mPlayerPosition);
                if (mRoom != room) {
                }
            }
        }
        sWorldRenderer->destroyUraTextures();
    }
    RoomChangeKind kind = mKind;
    mHasUraTextures = false;
    mPrevRoom = -1;
    mRoom = -1;
    if (kind != cRoomChangeKind_None) sCameraMgr->mCamera->resetFollowRate();
    mKind = cRoomChangeKind_None;
    mIsEnding = false;
    mReleasesCamera = false;
    mIsPlayerScaled = false;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2) sPlayerMgr2->setPlayerActiveInEvents();
    sPadMgr->resetPad(2);
    EventCallback* endCallback = mEndCallback;
    if (!endCallback) return;
    endCallback->invoke();
}

// mKind: 1 a room next to this one, 2 a room above or below, 3 a room of another stage, 4 like 2 with a player who is not of normal size, 5 the menu does it.
void RoomChangeEvent::start()
{
    sead::Vector3f limit;
    f32 x;
    EventCallback* startCallback = mStartCallback;
    if (startCallback) startCallback->invoke();
    RoomChangeKind kind = mKind;
    if (kind != cRoomChangeKind_None && kind != cRoomChangeKind_Menu) {
        EventMgr* sEventMgr2 = sEventMgr;
        if (sEventMgr2) sEventMgr2->clear();
    }
    RoomChangeKind kind2 = mKind;
    mCanInterrupt = true;
    RoomChangeKind v5 = kind2;
    s32 v6 = 1;
    mIsEnding = false;
    if (v5 != v6) {
        v5 = kind2;
        v6 = 2;
    }
    mReleasesCamera = false;
    if (v5 != v6) {
        v5 = kind2;
        v6 = 3;
    }
    mFrame = 0;
    if (v5 == v6) {
        if (true) {
            CameraMgr* sCameraMgr2 = sCameraMgr;
            if (sCameraMgr2) {
                MainCamera* camera = sCameraMgr2->mCamera;
                if (camera) {
                    limit.x = -1.0f;
                    limit.y = 0.0f;
                    limit.z = -1.0f;
                    camera->moveTo(&mCameraRequest, &mCameraAt, &mCameraParam, *sRoomChangeFrames, *sRoomChangeBlendKind, &limit);
                }
            }
        }
    } else if (kind2 == cRoomChangeKind_Menu) {
        u16* p = &sMenuMgr->mFlags;
        *p |= 128;
        sMenuMgr->cancelItemSelection();
    }
}

void RoomChangeEvent::cancel()
{
    if (sEventMgr && !mIsEnding) {
        RoomChangeKind kind = mKind;
        if (kind == cRoomChangeKind_Next || kind == cRoomChangeKind_Floor || kind == cRoomChangeKind_NextStage) mCameraRequest.~CameraRequest();
    }
    end();
}

bool RoomChangeEvent::calc()
{
    s32 room;
    RoomChangeKind kind = mKind;
    bool v = mIsEnding;
    mFrame++;
    if (v) {
        if (kind == cRoomChangeKind_Next || kind == cRoomChangeKind_Floor || kind == cRoomChangeKind_NextStage) {
            s32 isReleased = 0;
            if (mReleasesCamera) {
                mReleasesCamera = false;
                if (func_002E1B70(&mCameraRequest) != 0) isReleased = 1;
            }
            CameraMgr* sCameraMgr2 = sCameraMgr;
            if (sCameraMgr2 && sCameraMgr2->mCamera && isReleased == 0) return false;
        }
        return true;
    }
    if (kind == cRoomChangeKind_Floor) {
        MapMgr* sMapMgr2 = sMapMgr;
        if (sMapMgr2) {
            MapRooms* rooms = sMapMgr2->mRooms;
            if (rooms) {
                rooms->findRoom(&room, sPlayerMgr->mPlayerPosition);
                if (mPrevRoom < 0) mPrevRoom = room;
                s32 currentRoom = room;
                if (mRoom == currentRoom) rooms->isShownWith(currentRoom, mPrevRoom);
            }
        }
        calcCamera();
        sCameraMgr->mCamera->updateMove(&mCameraRequest, &mCameraAt, &mCameraParam);
    }
    if (mFrame == 0xF) sLightMgr->applyPlayerLights();
    return false;
}

void RoomChangeEvent::abort()
{
    end();
}

RoomChangeEvent::RoomChangeEvent()
    : Event(&sEmptyString, 7, false), mCameraRequest(0)
{
    mCameraParam.mFovy = 0.0f;
    mCameraParam.mAngleX = 0;
    mCameraParam.mAngleY = 0;
    mCameraParam.mDistance = 0.0f;
    mCameraParam.mStereoParam.mLevelDistance = 0.0f;
    mCameraParam.mStereoParam.mFactor = 0.0f;
    field<s32>(this, 0x5C) = 0;
    mCameraParam.mAtOffset.x = 0.0f;
    mCameraParam.mAtOffset.y = 0.0f;
    mCameraParam.mAtOffset.z = 0.0f;
    field<s32>(this, 0x6C) = 0;
    mRoom = -1;
    mFrame = 0;
    mPrevRoom = -1;
    mKind = cRoomChangeKind_None;
    mIsEnding = false;
    mReleasesCamera = false;
    mHasUraTextures = false;
    mIsPlayerScaled = false;
    mUsesCamera = true;
    mCanInterrupt = true;
}

RoomChangeEvent::~RoomChangeEvent()
{

}

void ActorMgr::removeRoomActors(s32 roomParity)
{
    mTable.forEach((void*)&removeRoomActor, (void*)roomParity);
    mMassHeapSide = 1 - mMassHeapSide;
}

void ActorModel::drawOffscreen(bool isOffscreen)
{
    u32 flags = mFlags;
    mFlags = (isOffscreen ^ 1) != 0 ? (s32)(flags | 4) : (s32)(flags & ~4);
    if (isOffscreen) {
        WorldRenderer* sWorldRenderer2 = sWorldRenderer;
        for (s32 i = 0; mDrawables.mPtrNum > i; i++) {
            sWorldRenderer2->addOffscreenDrawable(mDrawables.at(i));
        }
        for (s32 j = 0; mExtraDrawables.mPtrNum > j; j++) {
            sWorldRenderer2->addOffscreenDrawable((u32)mExtraDrawables.mPtrNum > (u32)j ? (Drawable*)mExtraDrawables.mPtrs[j] : NULL);
        }
    }
}

void StageMgr::freeOldStage()
{
    sActorMgr->removeRoomActors(1 - mStageHeapIndex);
    mFreesOtherHeap = true;
    s32 oldHeap = 1 - mStageHeapIndex;
    sead::Heap* stageHeaps = mStageHeaps[safeIndex(oldHeap, 2)];
    stageHeaps->freeAll();
    sSoundMgr->enableAllSources_00297534();
    mStageFrame = 0;
}

bool ActorParam::isInRoom(s32 room)
{
    if ((field<s32>(this, 0x2C0) & 1) == 0) {
        if (mSerial >= 0) {
            if (mProfile->mShapeTable.mSpawnKind != 1 || mRoom != room) return false;
        } else {
            s16 room2 = mRoom;
            if (room2 >= 0 && room2 != room) return false;
        }
        return true;
    }
    return false;
}

bool RoomChangeEvent::isActorActive(ActorBase* actor)
{
    if ((!actor || (s32)(actor->mFlags & 8) == 0) && (mKind == cRoomChangeKind_None || !actor || (s32)(actor->mFlags & 1) == 0)) return false;
    return true;
}
