#include "Actor/Player/PlayerObject.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimDataMaterials.hpp"
#include "Actor/AnimRequestTrack.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/AreaChangeClip.hpp"
#include "Actor/AreaChangeScene.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/ContactQuery.hpp"
#include "Actor/Enemy/BlockedDirections.hpp"
#include "Actor/Enemy/EnemyShadowLink.hpp"
#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Enemy/SandDiverParts.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Item/BottleContent.hpp"
#include "Actor/Item/GetItem.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/JointCallback.hpp"
#include "Actor/MapPartsMoveBase.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Actor/Object/CarryObject.hpp"
#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/MapDungeon.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjFirePillar.hpp"
#include "Actor/Object/ObjPendantDelegate.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjSandPillar.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Object/WaterModelBase.hpp"
#include "Actor/Player/DeadTimer.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Actor/Player/PlayerActionKind.hpp"
#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerAnimInfo.hpp"
#include "Actor/Player/PlayerAnimName.hpp"
#include "Actor/Player/PlayerApple.hpp"
#include "Actor/Player/PlayerBell.hpp"
#include "Actor/Player/PlayerBoomerang.hpp"
#include "Actor/Player/PlayerBottle.hpp"
#include "Actor/Player/PlayerBow.hpp"
#include "Actor/Player/PlayerBranch.hpp"
#include "Actor/Player/PlayerCameraTarget.hpp"
#include "Actor/Player/PlayerColliders.hpp"
#include "Actor/Player/PlayerFin.hpp"
#include "Actor/Player/PlayerFireRod.hpp"
#include "Actor/Player/PlayerFruitEscape.hpp"
#include "Actor/Player/PlayerFruitStop.hpp"
#include "Actor/Player/PlayerHammer.hpp"
#include "Actor/Player/PlayerHintGlasses.hpp"
#include "Actor/Player/PlayerHookShot.hpp"
#include "Actor/Player/PlayerIceRod.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Actor/Player/PlayerKandelaar.hpp"
#include "Actor/Player/PlayerMagic.hpp"
#include "Actor/Player/PlayerMgrDisposer.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerModelParts.hpp"
#include "Actor/Player/PlayerModelResources.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerNet.hpp"
#include "Actor/Player/PlayerPackage.hpp"
#include "Actor/Player/PlayerPaper.hpp"
#include "Actor/Player/PlayerPart.hpp"
#include "Actor/Player/PlayerSandRod.hpp"
#include "Actor/Player/PlayerShield.hpp"
#include "Actor/Player/PlayerStateBoomerang.hpp"
#include "Actor/Player/PlayerStateChange.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMove.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Actor/Player/PlayerSword.hpp"
#include "Actor/Player/PlayerTalker.hpp"
#include "Actor/Player/PlayerTornadeRod.hpp"
#include "Actor/Player/S_00734274.hpp"
#include "Actor/Player/S_007342D4.hpp"
#include "Actor/Player/S_00734304.hpp"
#include "Actor/Player/S_007AF40C.hpp"
#include "Actor/Player/WallContacts.hpp"
#include "Actor/S_00709C78_8.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionCell.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Collision/CollisionMgrCheckHit.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/GroundContact.hpp"
#include "Collision/HitAttr.hpp"
#include "Collision/HitKind.hpp"
#include "Collision/KclPolygonDelegate.hpp"
#include "Collision/Material.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/SweepQuery.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Collision/WallTracerPolygons.hpp"
#include "Collision/WallTracerSteps.hpp"
#include "Collision/WallTracerWork.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Effect/Emitter.hpp"
#include "Event/BellEvent.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/Event.hpp"
#include "Event/GameOverEvent.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Event/RoomChangeKind.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapRoom.hpp"
#include "Field/MapRooms.hpp"
#include "Field/MapRoomsBlocks.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/AnimBindingSlot.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/EffectLightKind.hpp"
#include "Gfx/FilterMgrExtra.hpp"
#include "Gfx/H3dCurveCacheHermite.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightFollower.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/ModelTexture.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Input/ControllerBase.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/MathFrustumRotation.hpp"
#include "Math/Acos.hpp"
#include "Math/AngleTables.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/FloatFunctions.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Spring.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/ModelResource.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveFileLocation.hpp"
#include "Save/SaveMgrFile.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Sound/GameAudio3DMgr.hpp"
#include "Sound/GameSound3DEngine.hpp"
#include "Sound/SequenceSoundHandleDetach.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/Sound3DListener.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersGlobalRandom.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "System/StaticInitializersMojDoorBossGanon.hpp"
#include "System/TaskRoot.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

f32 func_00115C54(void*, void*, void*);
void func_00169A28();
void func_00270A2C();
extern u8 data_00694740[];
extern s32 data_00694748;
extern s32 data_0069474C;
extern s32 data_006A3278;
extern s32 data_006A327C;
extern u8 data_006A3280[];
extern u8 data_006E495C[];
extern u8 data_006E58B8[];
extern u8 data_006E6C78[];
extern u8 data_006E6CA0[];
extern u8 data_006E6CC8[];
extern u8 data_006E6CF0[];
extern u8 data_006E7F48[];
extern u8 data_006E7F70[];
extern u8 data_006E7F98[];
extern u8 data_006E7FC0[];
extern u8 data_006E7FE8[];
extern u8 data_006E88C4[];
extern u8 data_006E88EC[];
extern u8 data_006E8914[];
extern u8 data_006E893C[];
extern u8 data_006E8F7C[];
extern u8 data_006E9904[];
extern u8 data_006E992C[];
extern u8 data_006E9954[];
extern u8 data_006E9DD4[];
extern u8 data_006EA6D8[];
extern u8 data_006EA700[];
extern u8 data_006EAA68[];
extern u8 data_006EF7DC[];
extern u8 data_006EF844[];
extern u8 data_006F4704[];
extern u8 data_006F7AE8[];
extern u8 data_006F7C44[];
extern u8 data_00709D3C[];
extern u8 data_00709D44[];
extern u8 data_00709D48[];
extern s32 data_00711E30;
extern s32 data_00711E34;
extern s32 sLowerBodyEventNameGuard;
extern s32 data_0072776C;
extern s32 data_0073426C;
extern s32 data_00734270;
extern S_00734274* data_00734274;
extern u8 data_00734278[];
extern s32 data_007342CC;
extern s32 data_007342D0;
extern S_007342D4* data_007342D4;
extern u8 data_007342D8[];
extern s32 data_007342FC;
extern s32 data_00734300;
extern S_00734304* data_00734304;
extern u8 data_00734308[];
extern f32 data_0079665C;
extern f32 data_00796660;
extern f32 data_00796664;
extern f32 data_00796668;
extern f32 data_0079666C;
extern f32 data_00796670;
extern sead::FixedSafeString<64> sLowerBodyEventName;
extern s32 data_007AF404;
extern s32 data_007AF408;
extern S_007AF40C* data_007AF40C;
extern u8 data_007AF410[];

void Life::addMax(s32 num, s32 a2, bool heals)
{
    if (num > 0) {
        s32 lifeMax = num + mLifeMax;
        if (lifeMax < 0) {
            lifeMax = 0;
        } else if (lifeMax > 0x50) {
            lifeMax = 0x50;
        }
        s32 newLifeMax = (u8)lifeMax;
        mLifeMax = newLifeMax;
        if (heals) {
            u8 life = mLife;
            if (newLifeMax != life) {
                s32 newLife = newLifeMax - life + life;
                if (newLife < 0) {
                    newLife = 0;
                } else if (newLifeMax < newLife) {
                    newLife = newLifeMax;
                }
                mLife = newLife;
            }
        }
    }
}

void Life::add(s32 num)
{
    if (num != 0) {
        s32 newLife = num + mLife;
        u8 lifeMax = mLifeMax;
        if (newLife < 0) {
            newLife = 0;
        } else if (lifeMax < newLife) {
            newLife = lifeMax;
        }
        mLife = newLife;
    }
}

void Life::save(PlayerSaveData* out)
{
    s32 life = mLife;
    if ((u32)life < 0xC) life = 0xC;
    out->mLife = life;
    out->mLifeMax = mLifeMax;
    out->mHeartPieceNum = mPieceNum;
}

void Life::load(PlayerSaveData* data)
{
    mLife = data->mLife;
    u8 lifeMax = data->mLifeMax;
    mLifeMax = lifeMax;
    mPieceNum = data->mHeartPieceNum;
    if ((lifeMax & 3) != 0) mLifeMax = lifeMax & ~3;
    u8 lifeMax2 = mLifeMax;
    if (lifeMax2 > 0x50) {
        mLifeMax = 0x50;
    } else if (lifeMax2 < 0xC) {
        mLifeMax = 0xC;
    }
    u8 lifeMax3 = mLifeMax;
    if (mLife > lifeMax3) mLife = lifeMax3;
    if (mLife < 0xC) mLife = 0xC;
    if (mPieceNum > 3) mPieceNum = 0;
}

Life::Life()
{
    mLife = 0x34;
    mPieceNum = 0;
    mLifeMax = 0x34;
}

void SoundMgr::setCamera(MainCamera* camera)
{
    m3DMgr->setCamera(camera);
}

// In screen-based mode the listener is where the camera's view meets the ground.
void GameAudio3DMgr::setCamera(MainCamera* camera)
{
    s32 b58[16];
    f32 x;
    F3 q1;
    copy<3>((void*)((s32)b58 + 0xC), &camera->mPosition);
    copy<3>((void*)((s32)b58 + 0x18), &camera->mAt);
    copy<3>((void*)((s32)b58 + 0x24), (void*)((s32)b58 + 0xC));
    ((sead::Vector3f*)((s32)b58 + 0x30))->setSub(*(sead::Vector3f*)((s32)b58 + 0x18), *(sead::Vector3f*)((s32)b58 + 0xC));
    copy<3>(&mViewDirection, (void*)((s32)b58 + 0x30));
    if (mViewDirection.normalize() != 0.0f) {
        f32 x8 = mViewDirection.x;
        if (x8 == x8) {
            f32 y = mViewDirection.y;
            if (y == y) {
                f32 z = mViewDirection.z;
                if (z == z) {
                    bool v = mIsScreenBased;
                    mIsCameraKnown = true;
                    if (!v) {
                        field<s32>(b58, 0x24) = field<s32>(b58, 0x18);
                        field<s32>(b58, 0x28) = field<s32>(b58, 0x1C);
                        field<s32>(b58, 0x2C) = field<s32>(b58, 0x20);
                        if ((data_00711E34 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00711E34) != 0) {
                            data_00796668 = 0.0f;
                            data_0079666C = 1.0f;
                            data_00796670 = 0.0f;
                        }
                        mCamera.mUp.x = data_00796668;
                        mCamera.mUp.y = data_0079666C;
                        mCamera.mUp.z = data_00796670;
                        mCamera.mUp.normalize();
                        mCameraHeight = 0.0f;
                    } else {
                        q1 = lerp((sead::Vector3f*)((s32)b58 + 0xC), (sead::Vector3f*)((s32)b58 + 0x18), 1.1f);
                        f32 x17 = q1.v[0];
                        f32 x18 = q1.v[1];
                        f32 x19 = q1.v[2];
                        field<f32>(b58, 0x24) = x17;
                        field<f32>(b58, 0x28) = x18;
                        field<f32>(b58, 0x2C) = x19;
                        f32 x21 = field<f32>(b58, 0xC) - x17;
                        f32 x22 = field<f32>(b58, 0x10) - x18;
                        f32 x23 = field<f32>(b58, 0x14) - x19;
                        mCameraDistance = __builtin_sqrtf(x21 * x21 + x22 * x22 + x23 * x23);
                        if ((data_00711E30 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00711E30) != 0) {
                            data_0079665C = 0.0f;
                            data_00796660 = 0.0f;
                            data_00796664 = 1.0f;
                        }
                        mCamera.mUp.x = data_0079665C;
                        mCamera.mUp.y = data_00796660;
                        mCamera.mUp.z = data_00796664;
                        mCamera.mUp.normalize();
                        mCameraHeight = field<f32>(b58, 0x10) - field<f32>(b58, 0x28);
                        f32 fovy = camera->mFovy;
                        if (mFieldOfView != fovy) {
                            mFieldOfView = fovy;
                            f32 x32 = tanOf(toUInt(fovy * 0.5f * 2147483648.0f * 0.0055555557f));
                            mEngine->setHalfSizePerHeight(mCameraDistance * x32 / mCameraHeight * 400.0f * 0.004166667f);
                        }
                    }
                    mCamera.mPosition.x = field<f32>(b58, 0x24);
                    mCamera.mPosition.y = field<f32>(b58, 0x28);
                    mCamera.mPosition.z = field<f32>(b58, 0x2C);
                    f32 x36 = func_00115C54(b58, (void*)((s32)b58 + 0x24), &mViewDirection);
                    s32 atX = field<s32>(b58, 0x0);
                    s32 atY = field<s32>(b58, 0x4);
                    s32 atZ = field<s32>(b58, 0x8);
                    field<s32>(b58, 0x18) = atX;
                    field<s32>(b58, 0x1C) = atY;
                    field<s32>(b58, 0x20) = atZ;
                    mCamera.mAt.x = flt(atX);
                    mCamera.mAt.y = field<f32>(b58, 0x1C);
                    mCamera.mAt.z = field<f32>(b58, 0x20);
                    mCamera.doUpdateMatrix(&mCamera.mMatrix);
                    setListenerMatrix(&mCamera.mMatrix);
                }
            }
        }
    }
}

void GameAudio3DMgr::stopScreenBased()
{
    mEngine->stopScreenBased();
    setListenerParam(unk20);
    mIsScreenBased = false;
}

// Like stopScreenBased, with other parameters for the listener.
void GameAudio3DMgr::stopScreenBasedInStage()
{
    mEngine->stopScreenBased();
    setListenerParam(unk24);
    mIsScreenBased = false;
}

void SoundMgr::setPlayer(ActorBase* player)
{
    mPlayerActor = player;
    m3DMgr->setPlayer(player);
}

void PlayerModel::setBoots(s32 level)
{
    AnimTrack* track = mBootsAnimator->mTracks;
    f32 frame = (f32)(u32)(level != 0 ? 1 : 0);
    if (track->mFrame != frame) {
        track->mFrame = frame;
        track->mIsFrameSet = true;
    }
    mBootsAnimator->update();
}

void Animator::update()
{
    s32 animName[2];
    sead::SafeString* safeString;
    f32 startFrame;
    AnimTrack* requestNum = (AnimTrack*)mRequest.mTrackNum;
    if (requestNum) {
        s32 trackNum2 = mTrackNum;
        f32 weight = 1.0f;
        if (trackNum2 == 0) {
            mWeightStep = weight;
            mPrevWeight = 0.0f;
        } else {
            if ((u32)trackNum2 == (u32)(s32)requestNum) {
                s32 requestIndex = 0;
                if (trackNum2 > 0) {
                    AnimRequestTrack* tracks = mRequest.mTracks;
                    s32 trackNum3 = mTrackNum;
                    AnimTrack* tracks2 = mTracks;
                    do {
                        s32 anim = ((u32)trackNum3 > (u32)requestIndex ? &tracks2[requestIndex] : tracks2)->mAnim;
                        AnimRequestTrack* request = (u32)(s32)requestNum > (u32)requestIndex ? &tracks[requestIndex] : tracks;
                        if (anim != request->mAnim) goto L78;
                        requestIndex++;
                    } while (trackNum3 > requestIndex);
                }
                s32 trackIndex = 0;
                if ((s32)requestNum > 0) {
                    do {
                        AnimRequestTrack* request2 = mRequest.mTracks;
                        s32 trackNum5 = mTrackNum;
                        if ((u32)mRequest.mTrackNum > (u32)trackIndex) request2 = &request2[trackIndex];
                        f32 endFrame = request2->mEndFrame;
                        AnimTrack* animTrack3 = (u32)trackNum5 > (u32)trackIndex ? &mTracks[trackIndex] : mTracks;
                        if (endFrame < 0.0f) endFrame = animTrack3->mResource->mAnimation->mFrameNum;
                        animTrack3->mEndFrame = endFrame;
                        s32 isLoop_ = request2->mLoops;
                        s32 v7 = isLoop_;
                        if (v7 == 0) isLoop_ = 0;
                        if (v7 >= 0) {
                            if (v7 == 0) goto L4C;
                        } else {
                            isLoop_ = animTrack3->mResource->mAnimation->mFlags & 1;
                            if (isLoop_ == 0) goto L4C;
                        }
                        isLoop_ = 1;
                    L4C:;
                        animTrack3->mIsLoop = isLoop_;
                        f32 requestFrame = request2->mStartFrame;
                        f32 requestSpeed = request2->mSpeed;
                        if (!(requestSpeed >= 0.0f) && requestFrame == 0.0f) {
                            f32 endFrame2 = animTrack3->mEndFrame;
                            animTrack3->mPrevFrame = endFrame2;
                            animTrack3->mFrame = endFrame2;
                        } else {
                            animTrack3->mPrevFrame = requestFrame;
                            animTrack3->mFrame = requestFrame;
                        }
                        animTrack3->mSpeed = requestSpeed;
                        animTrack3->mLoopNum = 0;
                        animTrack3->mIsFrameSet = true;
                        animTrack3->mIsNew = true;
                        trackIndex++;
                        animTrack3->mWeight = request2->mWeight;
                    } while (mRequest.mTrackNum > trackIndex);
                }
                if (!mEventPlayer) goto LF1;
                safeString = ((sead::SafeString*)animName);
                startFrame = mTracks->mFrame;
                goto L6D;
            }
        L78:;
            f32 prevWeight = mPrevWeight;
            if (!(prevWeight <= 0.0f) && prevWeight >= 0.5f) {
                s32 slotTrack = 0;
                if (trackNum2 > 0) {
                    do {
                        requestNum = (AnimTrack*)mTrackNum;
                        AnimTrack* animTrack = (u32)(s32)requestNum > (u32)slotTrack ? &mTracks[slotTrack] : mTracks;
                        if (animTrack->mSlotIndex >= 0) {
                            AnimTrack* tracks3 = mTracks;
                            s32 slotNum = mSlotNum;
                            if ((u32)(s32)requestNum > (u32)slotTrack) tracks3 = &tracks3[slotTrack];
                            AnimBindingSlot* slots = mSlots;
                            requestNum = (AnimTrack*)tracks3->mSlotIndex;
                            if ((u32)slotNum > (u32)(s32)requestNum) {
                                requestNum = (AnimTrack*)((s32)requestNum * 5);
                                slots = (AnimBindingSlot*)((u8*)slots + (s32)requestNum * 4);
                            }
                            slots->mIsUsed = false;
                        }
                        slotTrack++;
                    } while (mTrackNum > slotTrack);
                }
            } else {
                for (s32 prevIndex = 0; mPrevTrackNum > prevIndex; prevIndex++) {
                    s32 prevTrackNum = mPrevTrackNum;
                    AnimTrack* animTrack2 = (u32)prevTrackNum > (u32)prevIndex ? &mPrevTracks[prevIndex] : mPrevTracks;
                    if (animTrack2->mSlotIndex >= 0) {
                        AnimTrack* prevTracks = mPrevTracks;
                        s32 slotNum2 = mSlotNum;
                        if ((u32)prevTrackNum > (u32)prevIndex) prevTracks = &prevTracks[prevIndex];
                        AnimBindingSlot* slots2 = mSlots;
                        s8 slotIndex = prevTracks->mSlotIndex;
                        if ((u32)slotNum2 > (u32)slotIndex) slots2 = &slots2[slotIndex];
                        slots2->mIsUsed = false;
                    }
                }
                s32 trackNum4 = mTrackNum;
                memcpy(mPrevTracks, mTracks, trackNum4 * 0x28);
                if ((u32)mPrevTrackNumMax >= (u32)trackNum4) mPrevTrackNum = trackNum4;
                mPrevWeight = weight;
            }
            if (!mRequest.mKeepsPrevMoving) {
                s32 stopIndex = 0;
                if (mPrevTrackNum > 0) {
                    do {
                        s32 prevTrackNum2 = mPrevTrackNum;
                        s32 v3 = prevTrackNum2;
                        s32 v4 = stopIndex;
                        if ((u32)v3 > (u32)v4) {
                            requestNum = mPrevTracks;
                            prevTrackNum2 = stopIndex * 5;
                        }
                        stopIndex++;
                        field<f32>((u32)v3 > (u32)v4 ? (u8*)requestNum + prevTrackNum2 * 8 : (u8*)mPrevTracks, 0x10) = 0.0f;
                    } while (mPrevTrackNum > stopIndex);
                }
            }
            s32 blendFrames = mRequest.mBlendFrames;
            if (blendFrames > 0) weight = weight / (f32)blendFrames;
            mWeightStep = weight;
        }
        mTrackNum = 0;
        startTracks(&mRequest);
        if (!mEventPlayer) goto LF1;
        safeString = ((sead::SafeString*)animName);
        startFrame = mTracks->mFrame;
    L6D:;
        new (((sead::SafeString*)animName)) sead::SafeString(mTracks->mResource->mAnimation->mName);
        mEventPlayer->play(*safeString, startFrame);
    LF1:;
        mRequest.mTrackNum = 0;
    }
    if (mPrevWeight > 0.0f && mType == 0) {
        for (s32 prevTrackIndex = 0; mPrevTrackNum > prevTrackIndex; prevTrackIndex++) {
            AnimTrack* prevTracks2 = mPrevTracks;
            if ((u32)mPrevTrackNum > (u32)prevTrackIndex) prevTracks2 = &prevTracks2[prevTrackIndex];
            if (prevTracks2->mResource && !prevTracks2->mIsNew) {
                f32 frame2 = prevTracks2->mFrame;
                f32* prevFrames = &prevTracks2->mFrame;
                f32 nextFrame = frame2 + prevTracks2->mSpeed;
                bool v11 = prevTracks2->mIsLoop;
                *prevFrames = nextFrame;
                prevFrames[1] = frame2;
                f32 endFrame3 = prevTracks2->mEndFrame;
                if (!v11) {
                    if (nextFrame > endFrame3) {
                        *prevFrames = endFrame3;
                    } else {
                        if (!(nextFrame > 0.0f)) nextFrame = 0.0f;
                        *prevFrames = nextFrame;
                    }
                } else if (!(nextFrame > endFrame3)) {
                    if (nextFrame < 0.0f) {
                        s32 loopNum = bits(prevFrames[4]) + 1;
                        *prevFrames = nextFrame + endFrame3;
                        prevFrames[4] = flt(loopNum);
                    }
                } else {
                    s32 loopNum2 = bits(prevFrames[4]) + 1;
                    *prevFrames = nextFrame - endFrame3;
                    prevFrames[4] = flt(loopNum2);
                }
            }
            prevTracks2->mIsNew = false;
        }
    }
    s32 trackNum6 = mTrackNum;
    for (s32 playIndex = 0; trackNum6 > playIndex; playIndex++) {
        AnimTrack* tracks5 = mTracks;
        if ((u32)mTrackNum > (u32)playIndex) tracks5 = &tracks5[playIndex];
        if (tracks5->mResource && !tracks5->mIsNew) {
            f32 speed2 = tracks5->mSpeed;
            f32 frame3 = tracks5->mFrame;
            bool isLoop = tracks5->mIsLoop;
            tracks5->mPrevFrame = frame3;
            f32 nextFrame2 = frame3 + speed2;
            f32* frames = &tracks5->mFrame;
            tracks5->mFrame = nextFrame2;
            f32 endFrame4 = tracks5->mEndFrame;
            if (!isLoop) {
                if (nextFrame2 > endFrame4) {
                    *frames = endFrame4;
                } else {
                    if (!(nextFrame2 > 0.0f)) nextFrame2 = 0.0f;
                    *frames = nextFrame2;
                }
            } else if (!(nextFrame2 > endFrame4)) {
                if (nextFrame2 < 0.0f) {
                    s32 loopNum3 = bits(frames[4]) + 1;
                    *frames = nextFrame2 + endFrame4;
                    frames[4] = flt(loopNum3);
                }
            } else {
                s32 loopNum4 = bits(frames[4]) + 1;
                *frames = nextFrame2 - endFrame4;
                frames[4] = flt(loopNum4);
            }
        }
        tracks5->mIsNew = false;
        trackNum6 = mTrackNum;
    }
}

s32 Animator::createBuffers(s32 jointNum, s32 materialNum, ActorModel* model)
{
    u16* indices;
    AnimKeyCache* animKeyCache;
    s32 boneNum = 0;
    s32 curveNumMax = boneNum;
    s32 resourceIndex = boneNum;
    if (mResourceNum > 0) {
        AnimData** resources = mResources;
        s32 resourceNum = mResourceNum;
        do {
            AnimData** p = (u32)resourceNum > (u32)resourceIndex ? &resources[resourceIndex] : resources;
            if (*p) {
                s32 elementNum = (*((u32)resourceNum > (u32)resourceIndex ? &resources[resourceIndex] : resources))->mAnimation->mElementNum;
                u16 curveNum = (*((u32)resourceNum > (u32)resourceIndex ? &resources[resourceIndex] : resources))->mAnimation->mCurveNum;
                if (boneNum < elementNum) boneNum = elementNum;
                if (curveNumMax < curveNum) curveNumMax = curveNum;
            }
            resourceIndex++;
        } while (resourceNum > resourceIndex);
    }
    if (jointNum > 0) boneNum = jointNum;
    if (materialNum > 0) curveNumMax = materialNum;
    s32 indexSize = boneNum << 1;
    s32 cacheSize = curveNumMax << 5;
    if (indexSize != 0) indexSize = indexSize + 3 & ~3;
    if (cacheSize != 0) cacheSize = cacheSize + 3 & ~3;
    s32 size = (indexSize + cacheSize) * mSlotNum;
    sead::Heap* current = sead::Heap::getCurrent();
    void* buffer = current->tryAlloc(size, 4);
    s32 slotIndex = 0;
    if (mSlotNum > 0) {
        do {
            if (indexSize == 0) {
                indices = NULL;
            } else {
                indices = (u16*)((s32)((u8*)buffer + 0x3) & ~3);
                buffer = (u8*)indices + indexSize;
            }
            ((u32)mSlotNum > (u32)slotIndex ? &mSlots[slotIndex].mBinding : &mSlots->mBinding)->initialize(indices, boneNum);
            if (cacheSize == 0) {
                animKeyCache = NULL;
            } else {
                animKeyCache = (AnimKeyCache*)((s32)((u8*)buffer + 0x3) & ~3);
                buffer = (u8*)animKeyCache + cacheSize;
            }
            (&((u32)mSlotNum > (u32)slotIndex ? &mSlots[slotIndex] : mSlots)->mKeyCaches)->initialize(animKeyCache, curveNumMax);
            s32 slotNum = mSlotNum;
            s32* p4 = &mSlotNum;
            s32 v11 = slotNum;
            s32 v12 = slotIndex;
            if ((u32)v11 > (u32)v12) {
                slotNum = p4[1];
                p4 = (s32*)(slotIndex * 5);
            }
            slotIndex++;
            field<u8>((u32)v11 > (u32)v12 ? slotNum + ((s32)p4 << 2) : p4[1], 0x10) = 0;
        } while (mSlotNum > slotIndex);
    }
    s32 excludedNumMax = boneNum + 1;
    if (excludedNumMax > 0) {
        void* excludedBones = operator new[](excludedNumMax << 1, NULL, 4);
        if (excludedBones) {
            mExcludedBones = (u16*)excludedBones;
            mExcludedBoneNumMax = excludedNumMax;
            mExcludedBoneNum = 0;
        }
    }
    if (model) {
        for (s32 i = 0; mResourceNum > i; i++) {
            s32 resourceNum2 = mResourceNum;
            AnimData** p6 = (u32)resourceNum2 > (u32)i ? &mResources[i] : mResources;
            if (*p6) (*((u32)resourceNum2 > (u32)i ? &mResources[i] : mResources))->bind(model);
        }
    }
    field<u8>(this, 0x85) = 1;
    return 1;
}

void Animator::setResource(s32 index, AnimData* resource)
{
    AnimData** resources = mResources;
    s32 resourceNum = mResourceNum;
    if (!resource) {
        if ((u32)resourceNum > (u32)index) resources = &resources[index];
        *resources = NULL;
        return;
    }
    if (mType < 0) mType = resource->mAnimation->mType;
    if ((u32)resourceNum > (u32)index) resources = &resources[index];
    *resources = resource;
}

Animator::Animator(s32 resourceNum, const sead::SafeString& name, s32 trackNum)
{
    mType = -1;
    mResourceNum = 0;
    mResources = NULL;
    mTrackNum = 0;
    mTrackNumMax = 0;
    mTracks = NULL;
    mPrevTrackNum = 0;
    mPrevTrackNumMax = 0;
    mPrevTracks = NULL;
    mRequest.mTrackNum = 0;
    mRequest.mTrackNumMax = 3;
    mRequest.mTracks = NULL;
    if (mRequest.mTrackBuffer) mRequest.mTracks = &mRequest.mTrackBuffer[0];
    mRequest.mBlendFrames = 0xA;
    mRequest.mKeepsPrevMoving = false;
    field<s32>(this, 0x80) = 0;
    field<u8>(this, 0x84) = 0;
    field<u8>(this, 0x85) = 0;
    mPrevWeight = 0.0f;
    mWeightStep = 1.0f;
    mSlotNum = 0;
    mSlots = NULL;
    mExcludedBoneNum = 0;
    mExcludedBoneNumMax = 0;
    mExcludedBones = NULL;
    s32 trackSize = trackNum * 0x28;
    mEventPlayer = NULL;
    void* tracks = operator new[](trackSize);
    if (tracks) __aeabi_vec_ctor_nocookie_nodtor(tracks, (void*)&func_00270A2C, 0x28, trackNum);
    if (trackNum > 0 && tracks) {
        mTracks = (AnimTrack*)tracks;
        mTrackNumMax = trackNum;
        mTrackNum = 0;
    }
    void* prevTracks = operator new[](trackSize);
    if (prevTracks) __aeabi_vec_ctor_nocookie_nodtor(prevTracks, (void*)&func_00270A2C, 0x28, trackNum);
    if (trackNum > 0 && prevTracks) {
        mPrevTracks = (AnimTrack*)prevTracks;
        mPrevTrackNumMax = trackNum;
        mPrevTrackNum = 0;
    }
    if (trackNum << 1 > 0) {
        void* slots = operator new[](trackNum * 0x28, NULL, 4);
        if (slots) __aeabi_vec_ctor_nocookie_nodtor(slots, (void*)&func_00169A28, 0x14, trackNum << 1);
        if (slots) {
            mSlots = (AnimBindingSlot*)slots;
            mSlotNum = trackNum << 1;
        }
    }
    if (resourceNum > 0) {
        void* resources = operator new[](resourceNum << 2, NULL, 4);
        if (resources) {
            mResources = (AnimData**)resources;
            mResourceNum = resourceNum;
        }
    }
    s32 resourceNum2 = mResourceNum;
    if (resourceNum2 > 0) {
        s32 v9 = resourceNum2 & 1;
        s32 index = 0;
        if (v9 == 1) {
            index = 1;
            *mResources = NULL;
        }
        while (v9 < resourceNum2) {
            v9 += 2;
            mResources[index] = NULL;
            mResources[index + 1] = NULL;
            index += 2;
        }
    }
}

void PlayerObject::onRoomLeave(s32 kind, s32 roomParity)
{
    Course course2 = sStageMgr->mLocation.mCourse;
    if (course2 == cCourse_CrossBattle || course2 == cCourse_TestCrossBattle) mLife.add(mLife.mLifeMax - mLife.mLife);
    mStateMgr->stopBlinking();
    mStateMgr->rememberStage();
}

void PlayerObject::createEventPlayer()
{
    s32 arg[9];
    mEventPlayer.unk34 = 0x160;
    mEventPlayer.mStateNum = 0xB2;
    new (arg) EventPlayerArg("PlayerObject", &((EventPlayerHost&)*this));
    mModel->createEventPlayers(&mEventPlayer, (EventPlayerArg*)arg);
    field<s32>(arg, 0x14) = 3;
    mEventPlayer.initialize((EventPlayerArg*)arg, mSoundSourceFactory);
}

bool PlayerObject::throwCarried(sead::Vector3f* velocity, s32 a2)
{
    s32 carriedId = mCarriedId;
    if (carriedId != 0) {
        Actor* actor = sActorMgr->mTable.findById(carriedId);
        CarryObject* carryObject = sead::DynamicCast<CarryObject>(actor);
        if (!carryObject || !carryObject->mIsCarried) {
            mCarriedId = 0;
            return false;
        }
        if (carryObject->onThrow(mId, velocity)) {
            if (a2 != 0) func_001E48E4(carryObject);
            mCarriedId = 0;
            return true;
        }
    }
    return false;
}

// If the point lies inside a sand pillar, the player is put on top of it.
void PlayerObject::returnToSafePoint(s32 angle)
{
    s32 b1084[3];
    s32 query[11];
    s32 b1040[2];
    sead::Vector3f position;
    sead::Vector3f offset;
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 delegate[4];
    sead::Vector3f lineStart;
    s32 v;
    s32 z;
    s32 room = sMapMgr->getCurrentRoom();
    PlayerMover* mover = mMover;
    f32 x = mover->mSafePoint.mPosition.x;
    f32 y = mover->mSafePoint.mPosition.y;
    s32 isInSandPillar = 0;
    position.z = mover->mSafePoint.mPosition.z;
    position.x = x;
    position.y = y;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** it = sActorMgr2->findNextActor(cActorId_ObjSandPillar, sActorMgr2->mTable.mActors);
    if (sActorMgr->mTable.mEnd != it) {
        do {
            ActorBase* pillar = *it;
            pillar = sead::DynamicCast<ObjSandPillar>(pillar);
            if (pillar) {
                offset.x = 0.0f;
                offset.y = 0.1f;
                offset.z = 0.0f;
                vector2.setAdd(position, offset);
                vector = vector2;
                isInSandPillar |= ((ObjSandPillar*)pillar)->contains(&vector);
            }
            it = sActorMgr->findNextActor(cActorId_ObjSandPillar, &it[1]);
        } while (sActorMgr->mTable.mEnd != it);
        if (isInSandPillar != 0) {
            mSandPillarHeight = -9999.0f;
            field<s32>(delegate, 0x4) = 0;
            copy<2>(b1040, (void*)data_006A3280);
            field<s32>(delegate, 0x0) = (s32)data_006F4704;
            s32 v6 = data_006A3278;
            s32 v7 = data_006A327C;
            field<s32>(delegate, 0x4) = (s32)this;
            field<s32>(delegate, 0x8) = v6;
            field<s32>(delegate, 0xC) = v7;
            f32 y2 = position.y;
            z = bits(position.z);
            field<s32>(b1084, 0x0) = bits(position.x);
            field<s32>(b1084, 0x8) = z;
            lineStart = position;
            field<f32>(b1084, 0x4) = y2 + 6.0f;
            field<s32>(query, 0x0) = 0;
            field<s32>(query, 0x8) = 0;
            field<s32>(query, 0xC) = 0;
            field<s32>(query, 0x10) = v & (-0x10000) | (u32)-1 >> 16;
            field<s32>(query, 0x18) = 0;
            field<f32>(query, 0x24) = 0.0f;
            field<u8>(query, 0x28) = 0;
            field<s32>(query, 0x20) = (s32)b1084;
            field<s32>(query, 0x1C) = (s32)&lineStart;
            field<s32>(query, 0x4) = (s32)delegate;
            field<u8>(query, 0x29) = 1;
            field<s32>(query, 0x14) = -1;
            if (sCollisionMgr->checkLine((SweepQuery*)query, 2)) {
                position.y = mSandPillarHeight;
                if (mLife.mLife == 0 && sMapMgr->getRoomAt(&position) != room) mStateMgr->changeState(0x29);
                setPosition(&position, angle);
                return;
            }
        }
    }
    SafePoint* safePoint = mMover->findSafePoint();
    if (safePoint->mIsInWater) mStateMgr->changeState(0x3F);
    if (mLife.mLife == 0 && sMapMgr->getRoomAt(&safePoint->mPosition) != room) mStateMgr->changeState(0x29);
    setPosition(&safePoint->mPosition, angle);
}

void PlayerObject::setModelMaterial(s32 material, s32 kind)
{
    mModel->setGroundMaterial(material, kind);
    for (s32 i = 0; i < 0x19; i++) {
        mParts[i]->setGroundMaterial(material, kind);
    }
}

// In dungeons and the like Link's outline can be seen through walls; elsewhere only in the attractions.
void PlayerObject::setSilhouetteEnabled(bool isEnabled)
{
    s32 isShooterRoom;
    s32 isShown;
    StageMgr* sStageMgr2 = sStageMgr;
    if (!sStageMgr2) return;
    Course course = sStageMgr2->mLocation.mCourse;
    s32 isAttraction = course == cCourse_AttractionLight || course == cCourse_AttractionDark ? 1 : 0;
    s32 v2 = course;
    s32 v3 = 2;
    if (v2 == v3) {
        v2 = sStageMgr2->mLocation.mStage;
        v3 = 0xB;
        if (v2 == v3) {
            isShooterRoom = 1;
            goto L11;
        }
    }
    isShooterRoom = 0;
L11:;
    if ((isShooterRoom | isAttraction) != 0) {
        mModel->setSilhouetteEnabled(isEnabled);
        return;
    }
    if ((u32)course > 5 && (u32)(course - 0x16) > 4 && !DemoMgr::isDemoStage() && isEnabled) {
        isShown = 1;
    } else {
        isShown = 0;
    }
    mModel->setSilhouetteEnabled(isShown);
}

void PlayerObject::updateModel()
{
    sead::Vector3f shadowPosition2;
    sead::Vector3f shadowScale2;
    s32 shadowPosition;
    sead::Vector3f position;
    sead::Vector3f offset;
    sead::Vector3f scale;
    sead::Vector3f modelPosition;
    s32 showsShadow;
    f32 y;
    f32 z;
    s32 isCreditsStage = 0;
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2->mLocation.mCourse == cCourse_FieldLight) {
        s32 stage = sStageMgr2->mLocation.mStage;
        isCreditsStage = (stage == 0x2B ? 1 : 0) | ((stage == 0x28 ? 1 : 0) | (stage == 0x2A ? 1 : 0));
    }
    f32 clothesFrame = 0.0f;
    s32 isBare = (sSceneMgr->mSceneKind == cSceneKind_Staffroll ? 1 : 0) | isCreditsStage;
    s32 clothes = mItems.mLevels[31];
    if (clothes != 2) {
        if (clothes == 3) {
            clothesFrame = 1.0f;
        } else if (clothes == 4) {
            clothesFrame = 2.0f;
        }
    }
    mModel->setClothes(clothesFrame);
    mModel->setSheath(mItems.mLevels[0], isBare ^ 1);
    bool canMerge = PlayerObject::canMerge();
    mModel->setBracelet(mItems.mLevels[23] != 0 && isBare == 0 ? 1 : 0, canMerge);
    mModel->setGloves(mItems.mLevels[30]);
    mModel->setBoots(mItems.mLevels[32]);
    mModel->mGroundNormal = mMover->mGround.mNormal;
    PlayerModel* model = mModel;
    model->mSlopeAngle = mMover->mGround.getSlopeAngle();
    PlayerModel* model2 = mModel;
    shadowPosition = mPrevAngle - mAngle;
    s32 turnSize = absAngle(&shadowPosition);
    s32 angle = mAngle;
    model2->mIsTurning = (u32)turnSize > 0xE38E38E ? 1 : 0;
    model2->mAngle = angle;
    f32 modelOffsetY = mModelOffsetY;
    f32 offsetY = mStateMgr->mModelEffect.mOffsetY;
    offset.x = 0.0f;
    offset.y = offsetY + modelOffsetY;
    offset.z = 0.0f;
    modelPosition.setAdd(mPosition, offset);
    y = modelPosition.y;
    z = modelPosition.z;
    position.x = modelPosition.x;
    position.y = y;
    position.z = z;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    mModel->update(&scale, mAngle, &position, &mWallInfo);
    mStateMgr->updateModel();
    mModel->updateMatrix();
    for (s32 i = 0; i < 0x19; i++) {
        PlayerPart* part = mParts[i];
        if (part) part->calc(this);
    }
    mModel->setVisible(false);
    mMover->setFrescoVisible(false);
    for (s32 j = 0; j < 0x19; j++) {
        PlayerPart* part2 = mParts[j];
        if (part2) part2->setVisible(false);
    }
    updateParts();
    if (bits(mWallInfo.mScale) == 0x3F800000) {
        s16 state = mStateMgr->mState;
        if (state != 0x67 && state != 0x42 && state != 64 && state != 0x3F && mIsVisible) {
            showsShadow = 1;
            goto LAC;
        }
    }
    showsShadow = 0;
LAC:;
    mShadow->setVisible(showsShadow);
    bool v35 = mShadow->isVisible();
    if (v35) {
        mStateMgr->getShadowPosition(&shadowPosition2);
        mShadow->setPosition(&shadowPosition2);
        f32 shadowScale = mShadowScale;
        shadowScale2.x = shadowScale;
        shadowScale2.y = shadowScale;
        shadowScale2.z = shadowScale;
        mShadow->setScale(&shadowScale2);
    }
    PlayerStateMgr* isUsingHintGlasses = (PlayerStateMgr*)mStateMgr->mIsUsingHintGlasses;
    if (isUsingHintGlasses) {
        s32 slot = 0;
        s32 v39 = slot;
        do {
            if (mItemSlots[slot].mItem == 0xE) {
                s32 v40 = slot * 3;
                isUsingHintGlasses = (PlayerStateMgr*)((u8*)this + v40 * 4 + 0x694);
                if ((s32)((u8*)this + v40 * 4 + 0x694) != 0) return;
                break;
            }
            slot++;
        } while (slot < 3);
        isUsingHintGlasses = mStateMgr;
        isUsingHintGlasses->mIsUsingHintGlasses = v39;
    }
}

void PlayerObjectMgr::prepareStage()
{
    mPlayer->prepareStage();
}

void PlayerObject::prepareStage()
{
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    bool areItemModelsNew = modelResources->loadItemModels();
    mAreItemModelsNew = areItemModelsNew;
    if (areItemModelsNew) {
        for (s32 i = 0; i < 0x19; i++) {
            PlayerPart* part = mParts[i];
            part->clearModel();
        }
    }
    mMover->prepareStage(mAreItemModelsNew);
    if (sPlayerObjectMgr->mModelResources->loadStageAnims()) {
        mModel->mUpperAnim.reload();
        mModel->mLowerAnim.reload();
    }
    mStateMgr->updateStage();
}

bool PlayerObject::enterOrLeaveWall(bool isForced, bool ignoresGround)
{
    f32 x;
    bool canEnter = canEnterWall(ignoresGround);
    if (!canEnter) {
        if (bits(mWallScaleGoal) != 0x3F800000 && !mWallInfo.mIsLeavingForbidden && mStateMgr->getNextState() != 0x5F) {
            void* state = mStateMgr->changeState(isForced ? 0x69 : 0x68);
            if (state) goto L31;
        }
    } else {
        sead::Vector3f* wall = &mWallTracer->mPosition;
        void* state2 = mStateMgr->changeState(0x67);
        if (state2) {
            f32 x5 = field<f32>(wall, 0x64);
            field<f32>(state2, 0x0) = field<f32>(wall, 0x24);
            field<f32>(state2, 0x4) = field<f32>(wall, 0x28);
            field<f32>(state2, 0x8) = field<f32>(wall, 0x2C);
            field<f32>(state2, 0xC) = wall->x;
            field<f32>(state2, 0x10) = wall->y;
            field<f32>(state2, 0x14) = wall->z;
            field<f32>(state2, 0x18) = x5;
            goto L31;
        }
    }
    return false;
L31:;
    mCameraTarget->mHoldFrames = 0;
    return true;
}

void PlayerObject::updateRunEffect()
{
    s32 handle[3];
    PlayerMover* mover = mMover;
    u8 flags = mover->mGround.mFlags;
    if (((flags & 1) == 0 && (flags & 8) == 0 && !mover->mCountsAsOnGround) || mStateMgr->getStateGroup() == cPlayerStateGroup_Swim || (u16)mStateMgr->mState == 0x46) {
        xlink::EventELink* event = mRunEffect.mEvent;
        if (event && event->mId == mRunEffect.mId) {
            s32 flags2 = event->mFlags;
            if ((flags2 & 4) == 0 && (flags2 & 64) == 0) {
                nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
                if (!emitterSet || event->mEffect.mCreateId != emitterSet->mCreateId || emitterSet->mEmitterNum <= 0) return;
            }
            event->mFlags = flags2 & ~0x44 | 8;
            event->killEmitterSet();
        }
    } else {
        xlink::EventELink* event2 = mRunEffect.mEvent;
        if (event2 && event2->mId == mRunEffect.mId) {
            s32 flags3 = event2->mFlags;
            if ((flags3 & 4) != 0 || (flags3 & 64) != 0) return;
            nw::eft::EmitterSet* emitterSet2 = event2->mEffect.mEmitterSet;
            if (emitterSet2 && event2->mEffect.mCreateId == emitterSet2->mCreateId && emitterSet2->mEmitterNum > 0) return;
        }
        if (!mEventPlayer.mEffects) {
            mRunEffect.mEvent = NULL;
            mRunEffect.mId = 0;
        } else {
            if (event2 && event2->mId == mRunEffect.mId) event2->fade();
            xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), mEventPlayer.mEffects, "Run");
            mRunEffect = (*(xlink::HandleELink*)handle);
        }
    }
}

void PlayerMgr::setLightSets(s32 modelSet, s32 frescoSet, u8 frescoBowSet)
{
    mPlayer->setLightSets(modelSet, frescoSet, frescoBowSet);
}

void PlayerObject::setLightSets(s32 modelSet, s32 frescoSet, u8 frescoBowSet)
{
    mModel->setLightSet(modelSet);
    PlayerFresco* fresco = mMover->mFresco;
    fresco->mModel->setLightSet(frescoSet, false, false);
    fresco->setMeshLayer(frescoBowSet);
    for (s32 i = 0; i < 0x19; i++) {
        PlayerPart* parts = mParts[i];
        if (parts) parts->setLightSet(modelSet);
    }
    Actor* actor = sActorMgr->mTable.findById(mCarriedId);
    CarryObject* carryObject = sead::DynamicCast<CarryObject>(actor);
    if (!carryObject) return;
    carryObject->vf68();
}

void PlayerObject::updateLookAt()
{
    sead::Vector3f target2;
    sead::Vector3f vector2;
    sead::Vector3f toTarget;
    sead::Vector3f target;
    sead::Vector3f headPosition;
    sead::Vector3f forward;
    sead::Vector3f vector;
    sead::Vector3f direction;
    f32 y;
    f32 z;
    f32 m;
    if (!mHasLookAt) {
        mModel->setLookAt(false, &mPosition, 0.15f, 0.5f);
        return;
    }
    target = mLookAtPosition;
    sead::Matrix34f* headMatrix = mModel->getHeadMatrix();
    headPosition.x = headMatrix->m[0][3];
    m = headMatrix->m[1][3];
    headPosition.y = m;
    f32 minY = m + 0.25f;
    headPosition.z = headMatrix->m[2][3];
    y = mLookAtPosition.y;
    if (!(y > minY)) y = minY;
    mLookAtPosition.y = y;
    vector.setSub(target, headPosition);
    f32 x6 = vector.x;
    f32 y2 = vector.y;
    z = vector.z;
    toTarget.x = x6;
    toTarget.y = y2;
    toTarget.z = z;
    makeVector(&forward, mAngle, __builtin_sqrtf(x6 * x6 + y2 * y2 + z * z));
    forward.y = 0.0f;
    turnVectorTo(&direction, &forward, &toTarget, NULL, 1.0f, 0.87266463f);
    vector2.setAdd(direction, headPosition);
    target2 = vector2;
    mModel->setLookAt(true, &target2, mLookAtRate, 0.5f);
}

void PlayerObject::onEventCalc(Event* event)
{
    if (mIsHidden) return;
    mStateMgr->onEventCalc(event);
}

bool PlayerObject::addLifeMax(s32 num)
{
    s32 v;
    if (mLife.mLife == 0) {
        v = 0;
    } else {
        mLife.addMax(num, 1, true);
        v = 1;
    }
    return v;
}

bool PlayerMgr::addLife(s32 num, s32 a2)
{
    return mPlayer->addLife(num, a2);
}

bool PlayerObject::addLife(s32 num, s32 a2)
{
    u8 life = mLife.mLife;
    if (life == 0 || mIsLifeLocked) return false;
    if (num < 0) {
        Course course = sStageMgr->mLocation.mCourse;
        if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
            s32 v = -num;
            if (v > life) v = life;
            if (v > 0) {
                ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
                if (sShadowLinkMgr2) sShadowLinkMgr2->addPlayerDamage((u16)v);
            }
        }
    }
    mLife.add(num);
    return true;
}

// The hint glasses color the whole picture, so their filter is shown and hidden here too.
void PlayerObject::updateParts()
{
    bool hasBoomerang;
    PlayerStateGroup stateGroup = mStateMgr->getStateGroup();
    if (stateGroup != cPlayerStateGroup_StageChange) {
        if (!mStateMgr->mIsUsingHintGlasses) {
            sFilterMgr->hideGlassFilter();
        } else {
            sFilterMgr->showGlassFilter(false);
        }
    }
    if (mIsVisible && !mStateMgr->isBlinkedOut()) {
        ModelTexture* texture = mModel->mTexture;
        if (bits(mWallInfo.mScale) != 0x3F800000) {
            mMover->setFrescoVisible(true);
            texture->requestDraw();
            return;
        }
        texture->cancelDraw();
        mModel->setVisible(true);
        bool showsShield = mStateMgr->showsShield();
        if (showsShield) mParts[10]->setVisible(true);
        bool showsPackage = mStateMgr->showsPackage();
        if (showsPackage) mParts[20]->setVisible(true);
        PlayerStateMgr* stateMgr = mStateMgr;
        if (stateMgr->mIsEatingApple) (mParts[(stateMgr->mIsAppleRed ? 0x15 : 0x16)])->setVisible(true);
        bool showsPaper = mStateMgr->showsPaper();
        if (showsPaper) mParts[23]->setVisible(true);
        s32 slot = 0;
        s32 v23 = slot;
        do {
            if (mItemSlots[slot].mItem == 0xC) {
                if (!&mItemSlots[slot] || (u16)mStateMgr->mState == 0x9C) break;
                PlayerKandelaar* playerKandelaar = sead::DynamicCast<PlayerKandelaar>(mParts[11]);
                playerKandelaar->mIsSwinging = v23;
                playerKandelaar->endSwing();
                playerKandelaar->setVisible(true);
                break;
            }
            slot++;
        } while (slot < 3);
        if (mStateMgr->mIsUsingHintGlasses) mParts[15]->setVisible(true);
        bool showsFins = mStateMgr->showsFins();
        if (showsFins) {
            mParts[18]->setVisible(true);
            mParts[19]->setVisible(true);
        }
        if (mModel->mUpperAnim.mAnim == cPlayerAnim_Read) mParts[23]->setVisible(true);
        switch (mStateMgr->mHeldItem + 1) {
        case 1:
            if (!mStateMgr->mIsEatingApple) {
                mParts[0]->setVisible(true);
                return;
            }
            break;
        case 4:
            hasBoomerang = mStateMgr->showsBoomerang();
            mParts[9]->setVisible(hasBoomerang);
            return;
        case 5:
            mParts[4]->setVisible(true);
            if ((u16)mStateMgr->mState == 0x35) {
                mParts[5]->setVisible(true);
                return;
            }
            break;
        case 7:
            mParts[6]->setVisible(true);
            return;
        case 8:
            mParts[2]->setVisible(true);
            return;
        case 9:
            mParts[1]->setVisible(true);
            return;
        case 10:
            mParts[3]->setVisible(true);
            return;
        case 11:
            mParts[7]->setVisible(true);
            return;
        case 12:
            mParts[8]->setVisible(true);
            return;
        case 13:
            mParts[11]->setVisible(true);
            return;
        case 14:
            mParts[12]->setVisible(true);
            return;
        case 16:
            mParts[14]->setVisible(true);
            return;
        case 17:
            mParts[16]->setVisible(sead::DynamicCast<PlayerFruitEscape>(mParts[16])->mIsUsed ^ 1);
            return;
        case 18:
            mParts[17]->setVisible(sead::DynamicCast<PlayerFruitStop>(mParts[17])->mIsUsed ^ 1);
            return;
        case 19: case 20: case 21: case 22: case 23:
            mParts[13]->setVisible(true);
            return;
        case 24:
            mParts[24]->setVisible(true);
            return;
        case 0: case 2: case 3: case 6: case 15: default:
            break;
        }
    }
}

bool PlayerObject::onSandPillarContact(ContactInfo* contact)
{
    Actor* actor = sActorMgr->mTable.findById(contact->mOtherId);
    if (!sead::IsDerivedFrom<ObjSandPillar>(actor)) return false;
    mSandPillarHeight = contact->mPosition.y;
    return true;
}

PlayerItemSlot* PlayerObject::findItemSlot(ItemId item)
{
    s32 i = 0;
    while (mItemSlots[i].mItem != item) {
        i++;
        if (i >= 3) return NULL;
    }
    return &mItemSlots[i];
}

void PlayerObject::setSplashEffect(bool isOn, s32 material)
{
    s32 handle[2];
    const char* effectName;
    xlink::EventELink* event = mSplashEffect.mEvent;
    if (!isOn) {
        if (event && event->mId == mSplashEffect.mId) event->fade();
    } else {
        if (event && event->mId == mSplashEffect.mId) {
            s32 flags = event->mFlags;
            if ((flags & 4) != 0 || (flags & 64) != 0) return;
            nw::eft::EmitterSet* emitterSet = event->mEffect.mEmitterSet;
            if (emitterSet && event->mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) return;
        }
        if (material == 0xC) {
            effectName = "Splash";
            if (mEventPlayer.mEffects) {
                if (event && event->mId == mSplashEffect.mId) goto L3E;
                goto L36;
            }
        } else {
            if (material != 6) return;
            effectName = "SplashSand";
            if (mEventPlayer.mEffects) {
                if (event && event->mId == mSplashEffect.mId) goto L3E;
                goto L36;
            }
        }
        mSplashEffect.mEvent = NULL;
        mSplashEffect.mId = 0;
        return;
    L3E:;
        event->fade();
    L36:;
        xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), mEventPlayer.mEffects, effectName);
        mSplashEffect = (*(xlink::HandleELink*)handle);
    }
}

void PlayerObject::updateModelMaterial(s32 material, s32 kind)
{
    mModel->setGroundMaterial(material, kind);
    for (s32 i = 0; i < 0x19; i++) {
        mParts[i]->setGroundMaterial(material, kind);
    }
}

bool PlayerObject::setPosition(sead::Vector3f* position, s32 angle)
{
    mPrevPosition = *position;
    f32 x = position->x;
    f32 y = position->y;
    mPosition.z = position->z;
    mPosition.x = x;
    mPosition.y = y;
    mAngle = angle;
    mMover->resetSweepStart();
    updateModel();
    LightMgr* sLightMgr2 = sLightMgr;
    s32 ptrNum = sLightMgr2->mTransitions.mPtrNum;
    for (s32 i = 0; ptrNum > i; i++) {
        void* transition = (u32)sLightMgr2->mTransitions.mPtrNum > (u32)i ? sLightMgr2->mTransitions.mPtrs[i] : NULL;
        LightFollower* lightFollower = (LightFollower*)field<s32>(transition, 0x20);
        if (lightFollower) lightFollower->jumpTo(&mPosition);
        LightFollower* lightFollower2 = (LightFollower*)field<s32>(transition, 0x24);
        if (lightFollower2) lightFollower2->jumpTo(&mPosition);
        ptrNum = sLightMgr2->mTransitions.mPtrNum;
    }
    return ptrNum;
}

void PlayerObject::calc()
{
    s32 isGameOverStart;
    f32 newScale;
    if (mIsHidden) {
        mStateMgr->update(mColliders, true);
        return;
    }
    mPrevAngle = mAngle;
    s32 carriedId = mCarriedId;
    if (carriedId != 0) {
        Actor* actor = sActorMgr->mTable.findById(carriedId);
        CarryObject* carryObject = sead::DynamicCast<CarryObject>(actor);
        if (!carryObject || !carryObject->mIsCarried) mCarriedId = 0;
    }
    bool canChangeItems = mStateMgr->canChangeItems();
    if (canChangeItems) {
        for (s32 i = 0; i < 3; i++) {
            mItemSlots[i].update();
        }
    }
    f32 scale = mWallInfo.mScale;
    f32 wallScaleGoal = mWallScaleGoal;
    if (!(scale < wallScaleGoal)) {
        if (!(scale > wallScaleGoal)) goto L64;
        newScale = scale - 0.5f;
        if (!(newScale <= wallScaleGoal) && !(newScale > scale)) goto L63;
    } else {
        newScale = scale + 0.5f;
        if (!(wallScaleGoal <= newScale) && !(scale > newScale)) goto L63;
    }
    mWallInfo.mScale = wallScaleGoal;
    goto L64;
L63:;
    mWallInfo.mScale = newScale;
L64:;
    s32 isInEvent = mStateMgr->isInEvent();
    bool canRunOut = mStateMgr->canRunOutOfMagic();
    s32 levels = mItems.mLevels[38];
    s32 canRunOut2 = canRunOut;
    if (levels != 0) levels = 1;
    bool isEmpty = mMagic->update(&mWallInfo, canRunOut2, isInEvent);
    if (isEmpty) enterOrLeaveWall(true, false);
    s32 hasEvent = sEventMgr->mCurrent ? 1 : 0;
    mInput->update(&mWallInfo);
    mMover->applyGravity();
    mMover->mGravityRate = 1.0f;
    mMoveInput.x = 0.0f;
    mMoveInput.y = 0.0f;
    mMoveInput.z = 0.0f;
    updateLookAt();
    mStateMgr->update(mColliders, hasEvent);
    bool ignoresCollision = mStateMgr->ignoresCollision();
    PlayerMover* mover = mMover;
    s32 ignoresCollision2 = ignoresCollision;
    if (mStateMgr->mAction.mKind == cPlayerAction_EnterWall) {
    }
    mover->update(ignoresCollision2);
    mColliders->update();
    updateModel();
    mCameraTarget->update();
    u8 lifeMax = mLife.mLifeMax;
    u8 life = mLife.mLife;
    s32 lowLife = 0xC;
    if (lifeMax != 0x18) {
        if (lifeMax <= 0x18) {
            if (lifeMax == 0xC) {
                lowLife = 4;
                goto LC2;
            }
            if (lifeMax != 16 && lifeMax != 0x14) goto LC2;
            lowLife = 6;
            goto LC2;
        }
        if (lifeMax != 0x1C) {
            if (lifeMax != 32 && lifeMax != 0x24) goto LC2;
            lowLife = 0xA;
            goto LC2;
        }
    }
    lowLife = 8;
LC2:;
    if (life <= (u32)lowLife && life != 0) {
        EventMgr* sEventMgr2 = sEventMgr;
        if ((!sEventMgr2 || !sEventMgr2->mCurrent) && !mIsLowLifeSoundOff) sSoundMgr->holdSE("SE_S_HART_WARNING", NULL);
    }
    updateRunEffect();
    mStateMgr->mCanSetSafePoint = true;
    mStateMgr->updateCanRingBell();
    EventMgr* sEventMgr3 = sEventMgr;
    bool wasInEvent = mWasInEvent;
    Event* current = sEventMgr3->mCurrent;
    s32 isInEvent2 = current && current != mStateMgr->mRoomChangeEvent ? 1 : 0;
    mWasInEvent = isInEvent2;
    PlayerStateMgr* stateMgr = mStateMgr;
    Event* current2 = sEventMgr3->mCurrent;
    if (current2 && current2 == stateMgr->mGameOverEvent) {
        s16 state = stateMgr->mState;
        if (state == 0x24 || state == 0x1A || state == 0x11 || state == 0x12 || state == 0x13 || state == 0x14 || state == 0x18) {
            isGameOverStart = 1;
            goto LFC;
        }
    }
    isGameOverStart = 0;
LFC:;
    if (!wasInEvent && isInEvent2 != 0 && isGameOverStart == 0) {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
    }
    mHasLookAt = false;
    mIsWallInDisabledByArea = false;
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2->mLocation.mCourse == cCourse_FieldLight) {
        if (sStageMgr2->mLocation.mStage != 0x2A) return;
        stateMgr->mAreItemsDisabled = true;
    }
    if (sStageMgr2->mLocation.mCourse == cCourse_CaveDark) {
        if (sStageMgr2->mLocation.mStage != 9) return;
        mStateMgr->mAreItemsDisabled = true;
    }
    if (sStageMgr2->mLocation.mCourse == cCourse_AttractionLight) {
        if (sStageMgr2->mLocation.mStage != 2) return;
        mStateMgr->mCanSetSafePoint = false;
    }
    if (sStageMgr2->mLocation.mCourse == cCourse_CaveLight) {
        if (sStageMgr2->mLocation.mStage != 0xE) return;
        mStateMgr->mAreItemsDisabled = true;
    }
    if (sStageMgr2->mLocation.mCourse == cCourse_IndoorLight && sStageMgr2->mLocation.mStage == 0 && sEventMgr3->isFlagOn(0xF2)) mStateMgr->mAreItemsDisabled = true;
}

void PlayerObject::onShieldGuard()
{
    sead::Vector3f handPosition;
    s32 handle[2];
    f32 x;
    Spring* spring = &mStateMgr->mModelEffect.mSpring;
    spring->mValue = 1.5f;
    spring->mVelocity = 0.0f;
    sead::Matrix34f* handMatrix = mModel->getRightHandMatrix();
    handPosition.x = handMatrix->m[0][3];
    handPosition.y = handMatrix->m[1][3];
    handPosition.z = handMatrix->m[2][3];
    sLightMgr->mEffectLight->start(cEffectLightKind_ReboundShield, &handPosition);
    xlink::UserInstanceELink* elink = mEventPlayer.mEffects;
    if (elink) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)handle), elink, "Shield");
    ShadowLinkMgr* sShadowLinkMgr2 = sShadowLinkMgr;
    if (sShadowLinkMgr2) {
        sShadowLinkMgr2->setMedalCondition(0x26);
        if (mItems.mLevels[1] == 3) sShadowLinkMgr->setMedalCondition(0x27);
    }
    sSoundMgr->playPlayerSEAt("SE_PL_Shield_GARD", &handPosition);
}

PlayerObject::PlayerObject(ActorParam* param)
    : Actor(param)
{
    f32 x;
    mItems.initialize(this);
    mMoveInput.x = 0.0f;
    mMoveInput.y = 0.0f;
    mMoveInput.z = 0.0f;
    mWallScaleGoal = 1.0f;
    mWallInfo.mActorId = 0;
    mWallInfo.reset();
    mWallTracer = new WallTracer();
    mMagic = new PlayerMagic();
    mInput = new PlayerInput(this);
    mModel = new PlayerModel();
    mMover = new PlayerMover(this);
    mColliders = new PlayerColliders(this);
    mShadow = NULL;
    mTalker = new PlayerTalker(this);
    mStateMgr = new PlayerStateMgr(this);
    mCameraTarget = new PlayerCameraTarget(this, mStateMgr);
    mFissureModel = new FissureModel(sPlayerObjectMgr->mModelResources);
    mCarriedId = 0;
    mSandRodId = 0;
    mIceRodId = 0;
    mBoomerangId = 0;
    field<u8>(this, 0x6B9) = 0;
    field<u8>(this, 0x6BA) = 0;
    mIsHidden = false;
    mIsVisible = true;
    mIsInFightStance = false;
    mAreItemModelsNew = false;
    mHasLookAt = false;
    mIsRentItemBack = false;
    mIsLifeLocked = false;
    mWasInEvent = false;
    mIsLowLifeSoundOff = false;
    mIsEscapeDisabled = false;
    mIsWallInDisabled = false;
    mIsCollisionOff = false;
    mIsWallInDisabledByArea = false;
    mRefillsLifeOnEnter = false;
    mSwordReach = 3.40282347e38f;
    mShadowScale = 1.0f;
    mSplashEffect.mEvent = NULL;
    mRunEffect.mEvent = NULL;
    mLookAtPosition.x = 0.0f;
    mLookAtPosition.y = 0.0f;
    mLookAtPosition.z = 0.0f;
    mLookAtRate = 0.07f;
    mPrevAngle = mAngle;
    mSandPillarHeight = -9999.0f;
    mModelOffsetY = 0.0f;
    mFlags |= 2;
    registerEventReceiver();
    for (s32 i = 0; i < 3; i++) {
        mItemSlots[i].initialize(this, (s8)i);
    }
    PlayerMgr::createInstance(NULL);
    sPlayerMgr->setPlayer(this, mStateMgr);
    mShadow = mProfile->mShapeTable.createShadow(this, 0);
    s32 v19 = 1;
    s32 v20 = v19;
    mParts[0] = NULL;
    do {
        v20 += 2;
        s32 v21 = (s32)((u8*)this + v19 * 4 + 0x4);
        mParts[v19] = NULL;
        v19 += 2;
        field<s32>(v21, 0x630) = 0;
    } while (v20 < 0x19);
    mParts[0] = new PlayerSword(&mItems);
    void* fireRod = operator new(0x1C);
    if (fireRod) new (fireRod) PlayerFireRod(&mItems);
    mParts[1] = (PlayerPart*)fireRod;
    void* sandRod = operator new(0x1C);
    if (sandRod) new (sandRod) PlayerSandRod(&mItems);
    mParts[2] = (PlayerPart*)sandRod;
    void* iceRod = operator new(0x1C);
    if (iceRod) new (iceRod) PlayerIceRod(&mItems);
    mParts[3] = (PlayerPart*)iceRod;
    void* bow = operator new(0x1C);
    if (bow) new (bow) PlayerBow(&mItems);
    mParts[4] = (PlayerPart*)bow;
    void* arrow = operator new(0x30);
    if (arrow) {
        void* p18 = arrow;
        PlayerPart* parts = mParts[4];
        PlayerBow* playerBow = sead::DynamicCast<PlayerBow>(parts);
        new (p18) PlayerPart(&mItems);
        arrow = p18;
        field<s32>(arrow, 0x0) = (s32)data_006E6CA0;
        field<s32>(arrow, 0x1C) = (s32)playerBow;
        field<s32>(arrow, 0x20) = -1;
        field<f32>(arrow, 0x24) = 0.0f;
        field<f32>(arrow, 0x28) = 0.0f;
        field<f32>(arrow, 0x2C) = 0.0f;
    }
    mParts[5] = (PlayerPart*)arrow;
    void* hammer = operator new(0x1C);
    if (hammer) new (hammer) PlayerHammer(&mItems);
    mParts[6] = (PlayerPart*)hammer;
    void* tornadeRod = operator new(32);
    if (tornadeRod) new (tornadeRod) PlayerTornadeRod(&mItems);
    mParts[7] = (PlayerPart*)tornadeRod;
    mParts[8] = new PlayerHookShot(&mItems);
    mParts[9] = new PlayerBoomerang(&mItems);
    void* shield = operator new(0x2C);
    if (shield) {
        new (shield) PlayerShield(&mItems);
        field<s32>(shield, 0x28) = 0;
        field<s32>(shield, 0x24) = 0;
        field<s32>(shield, 0x20) = 0;
        field<s32>(shield, 0x1C) = 0;
    }
    mParts[10] = (PlayerPart*)shield;
    void* kandelaar = operator new(0x60);
    if (kandelaar) {
        new (kandelaar) PlayerKandelaar(&mItems);
        field<s32>(kandelaar, 0x1C) = (s32)data_006EF844;
        field<s32>(kandelaar, 0x20) = (s32)kandelaar;
        field<s32>(kandelaar, 0x24) = -1;
        field<s32>(kandelaar, 0x34) = 0;
        field<s32>(kandelaar, 0x38) = 0;
        field<f32>(kandelaar, 0x3C) = 0.0f;
        field<f32>(kandelaar, 0x40) = 0.0f;
        field<f32>(kandelaar, 0x44) = 0.0f;
        field<f32>(kandelaar, 0x48) = 0.0f;
        field<f32>(kandelaar, 0x4C) = 0.0f;
        field<f32>(kandelaar, 0x50) = 0.0f;
        field<f32>(kandelaar, 0x54) = 0.0f;
        field<f32>(kandelaar, 0x58) = 0.0f;
        field<f32>(kandelaar, 0x5C) = 0.0f;
    }
    mParts[11] = (PlayerPart*)kandelaar;
    mParts[12] = new PlayerNet(&mItems);
    void* bottle = operator new(32);
    if (bottle) new (bottle) PlayerBottle(&mItems);
    mParts[13] = (PlayerPart*)bottle;
    void* bell = operator new(0x1C);
    if (bell) new (bell) PlayerBell(&mItems);
    mParts[14] = (PlayerPart*)bell;
    mParts[15] = new PlayerHintGlasses(&mItems);
    mParts[16] = new PlayerFruitEscape(&mItems);
    mParts[17] = new PlayerFruitStop(&mItems);
    void* finB = operator new(32);
    if (finB) {
        new (finB) PlayerFin(&mItems);
        field<u8>(finB, 0x1C) = 0;
    }
    mParts[19] = (PlayerPart*)finB;
    void* finA = operator new(32);
    if (finA) {
        new (finA) PlayerFin(&mItems);
        field<u8>(finA, 0x1C) = 1;
    }
    mParts[18] = (PlayerPart*)finA;
    void* package = operator new(0x1C);
    if (package) new (package) PlayerPackage(&mItems);
    mParts[20] = (PlayerPart*)package;
    void* package2 = operator new(0x1C);
    if (package2) new (package2) PlayerPackage(&mItems);
    mParts[20] = (PlayerPart*)package2;
    void* apple = operator new(0x2C);
    if (apple) {
        new (apple) PlayerApple(&mItems);
        field<u8>(apple, 0x1C) = 1;
        ((Spring*)((u8*)apple + 0x20))->reset(1.0f);
        field<s32>(apple, 0x28) = 0;
    }
    mParts[21] = (PlayerPart*)apple;
    void* apple2 = operator new(0x2C);
    if (apple2) {
        new (apple2) PlayerApple(&mItems);
        field<u8>(apple2, 0x1C) = 0;
        ((Spring*)((u8*)apple2 + 0x20))->reset(1.0f);
        field<s32>(apple2, 0x28) = 0;
    }
    mParts[22] = (PlayerPart*)apple2;
    void* paper = operator new(0x1C);
    if (paper) new (paper) PlayerPaper(&mItems);
    mParts[23] = (PlayerPart*)paper;
    void* branch = operator new(0x1C);
    if (branch) new (branch) PlayerBranch(&mItems);
    mParts[24] = (PlayerPart*)branch;
    sSoundMgr->setPlayer(this);
}

PlayerObject::~PlayerObject()
{
    sSoundMgr->setPlayer(NULL);
}

bool PlayerWallInfo::getMove(sead::Vector3f* outMove, sead::Vector3f* position)
{
    f32 x;
    if (bits(mScale) != 0x3F800000) {
        s32 actorId = mActorId;
        if (actorId != 0) {
            Actor* actor = sActorMgr->mTable.findById(actorId);
            Actor* actor2 = sead::DynamicCast<Actor>(actor);
            if (!actor2) {
                mActorId = 0;
            } else {
                Event* current = sEventMgr->mCurrent;
                if (!current || current->isActorActive(actor2)) {
                    actor2->getMove(outMove, position);
                    return true;
                }
            }
        }
    }
    outMove->x = 0.0f;
    outMove->y = 0.0f;
    outMove->z = 0.0f;
    return false;
}

void PlayerWallInfo::reset()
{
    mIsFlipped = false;
    mIsLeavingForbidden = false;
    mHasWall = false;
    mScale = 1.0f;
    mNormal.x = 0.0f;
    mNormal.y = 0.0f;
    mNormal.z = 1.0f;
    mActorId = 0;
    mFramesWithoutWall = 0;
}

// Traces the wall to the given distance to that side and averages the normals of what lies there.
bool WallTracer::getSideNormal(sead::Vector3f* outNormal, bool isKnown, f32 distance)
{
    sead::Vector3f point32;
    CollisionShapeDelegate collisionShapeDelegate;
    KclPolygonDelegate kclPolygonDelegate;
    sead::Vector3f corner3;
    sead::Vector3f point2;
    sead::Vector3f corner2;
    sead::Vector3f point;
    sead::Vector3f vector3;
    WallTurnArray hits;
    s32 hitBuffer[128];
    sead::Vector3f center;
    WallStep traceArg;
    sead::Vector3f corner;
    sead::Vector3f vector2;
    sead::Vector3f reverseSide;
    sead::Vector3f point3;
    sead::Vector3f vector;
    f32 radius;
    s32 m;
    WallTurn* num;
    f32 x;
    f32 y;
    f32 z;
    if (mResult != 0 && mPolygon) {
        if (!isKnown) {
            hits.mTurns = (WallTurn*)hitBuffer;
            hits.mMax = 32;
            hits.mNum = 0;
            WallPolygon* surface = mPolygon;
            WallTracerWork* sWallTracerWork2 = sWallTracerWork;
            s32 body = surface->mOwnerId;
            s32 polygon = surface->mTriangle.mKclTriangle.mPrismIndex;
            s32 i3 = 0;
            if (sWallTracerWork2->mPolygons.mPtrNum > 0) {
                do {
                    WallPolygon* p = sWallTracerWork2->mPolygons.unsafeAt(i3);
                    i3++;
                    p->mOwnerId = (s32)sWallTracerWork2->mFreePolygons;
                    sWallTracerWork2->mFreePolygons = p;
                } while (sWallTracerWork2->mPolygons.mPtrNum > i3);
            }
            sWallTracerWork2->mPolygons.mPtrNum = 0;
            s32 i2 = 0;
            if (sWallTracerWork2->mBodyPolygons.mPtrNum > 0) {
                do {
                    WallPolygon* p2 = sWallTracerWork2->mBodyPolygons.unsafeAt(i2);
                    i2++;
                    p2->mOwnerId = (s32)sWallTracerWork2->mFreeBodyPolygons;
                    sWallTracerWork2->mFreeBodyPolygons = p2;
                } while (sWallTracerWork2->mBodyPolygons.mPtrNum > i2);
            }
            sWallTracerWork2->mBodyPolygons.mPtrNum = 0;
            sWallTracerWork2->mClipTriangleNum = 0;
            ((sead::ListImpl*)&mSidePolygons)->clear();
            ((sead::ListImpl*)&mUpPolygons)->clear();
            mRange.mMin.x = 3.40282347e38f;
            mRange.mMin.y = 3.40282347e38f;
            mRange.mMin.z = 3.40282347e38f;
            mRange.mMax.x = -3.40282347e38f;
            mRange.mMax.y = -3.40282347e38f;
            mRange.mMax.z = -3.40282347e38f;
            point3.setMul(*(sead::Vector3f*)&mTraceAxes, distance);
            y = point3.y;
            z = point3.z;
            corner.x = point3.x;
            corner.y = y;
            corner.z = z;
            mRange.merge(&corner);
            point.setMul(*(sead::Vector3f*)mTraceAxes.m[2], distance);
            f32 y2 = point.y;
            f32 z2 = point.z;
            corner2.x = point.x;
            corner2.y = y2;
            corner2.z = z2;
            mRange.merge(&corner2);
            f32 x11 = -mTraceAxes.m[2][1];
            f32 x12 = -mTraceAxes.m[2][2];
            reverseSide.x = -mTraceAxes.m[2][0];
            reverseSide.y = x11;
            reverseSide.z = x12;
            point2.setMul(reverseSide, distance);
            f32 y3 = point2.y;
            f32 z3 = point2.z;
            corner3.x = point2.x;
            corner3.y = y3;
            corner3.z = z3;
            mRange.merge(&corner3);
            f32 x18 = mTracePosition.x;
            f32 x19 = distance;
            f32 x20 = mRange.mMin.x + x18;
            f32 y4 = mTracePosition.y;
            f32 z4 = mTracePosition.z;
            mRange.mMin.x = x20;
            f32 x21 = mRange.mMin.y + y4;
            mRange.mMin.y = x21;
            f32 x22 = mRange.mMin.z + z4;
            mRange.mMin.z = x22;
            f32 x23 = mRange.mMax.x + x18;
            mRange.mMax.x = x23;
            f32 x24 = mRange.mMax.y + y4;
            mRange.mMax.y = x24;
            f32 x25 = mRange.mMax.z + z4;
            mRange.mMax.z = x25;
            center.x = (x20 + x23) * 0.5f;
            center.y = (x21 + x24) * 0.5f;
            center.z = (x22 + x25) * 0.5f;
            f32 x26 = mRange.mMax.x;
            f32 x27 = mRange.mMin.x;
            WallTracerWork* sWallTracerWork3 = sWallTracerWork;
            if (!(x19 > 0.0f)) x19 = -x19;
            f32 z5 = mRange.mMin.z;
            f32 x28 = (x26 - x27) * 0.5f;
            f32 z6 = mRange.mMax.z;
            mWork = sWallTracerWork3;
            mOtherPolygons = &sWallTracerWork->mBodyPolygons;
            mRangeCenter.x = center.x;
            f32 x29 = (z6 - z5) * 0.5f;
            mRangeCenter.y = center.y;
            mRangeCenter.z = center.z;
            if (!(x28 > x29)) x28 = x29;
            mRangeRadius = x28;
            copy<2>((void*)kclPolygonDelegate.mFunction, (void*)data_00694740);
            WallStepResult* wallStepResult = distance > 0.0f ? (WallStepResult*)1 : NULL;
            CollisionMgr** p3 = &sCollisionMgr;
            field<s32>(&kclPolygonDelegate, 0x0) = (s32)data_006F7AE8;
            kclPolygonDelegate.mOwner = this;
            (*p3)->visitPolygons(&center, &kclPolygonDelegate, 0x1F, x28, x28, 0xF, false);
            s32 v6 = data_0069474C;
            field<s32>(&collisionShapeDelegate, 0x8) = data_00694748;
            kclPolygonDelegate.mFunction[1] = v6;
            collisionShapeDelegate.unk0 = (s32*)data_006F7C44;
            collisionShapeDelegate.mOwner = this;
            (*p3)->visitShapes(&center, &collisionShapeDelegate, 0x1F, x28, radius, 0xF);
            WallTracerWork* work = mWork;
            s32 ptrNum = work->mPolygons.mPtrNum;
            if (ptrNum == 0) return false;
            s32 j = 0;
            for (;;) {
                s32 v9 = j;
                if (ptrNum <= v9) return false;
                WallPolygon* wallPolygon = (u32)ptrNum > (u32)v9 ? work->mPolygons.unsafeAt(j) : NULL;
                if (wallPolygon->mOwnerId == body) {
                    WallPolygon* wallPolygon2 = (u32)ptrNum > (u32)j ? work->mPolygons.unsafeAt(j) : NULL;
                    if (wallPolygon2->mTriangle.mKclTriangle.mPrismIndex == polygon) break;
                }
                j++;
            }
            if ((u32)ptrNum <= (u32)j) return false;
            WallPolygon* p4 = work->mPolygons.unsafeAt(j);
            if (!p4) return false;
            WallStepResult tracer;
            tracer.mTurns = &hits;
            traceArg.mPolygon = p4;
            WallStepResult* wallStepResult6 = wallStepResult;
            traceArg.mPosition = mTracePosition;
            if (!wallStepResult6) {
                f32 x38 = -mTraceAxes.m[0][1];
                f32 x39 = -mTraceAxes.m[0][2];
                traceArg.mDirection.x = -mTraceAxes.m[0][0];
                traceArg.mDirection.y = x38;
                traceArg.mDirection.z = x39;
            } else {
                traceArg.mDirection.x = mTraceAxes.m[0][0];
                traceArg.mDirection.y = mTraceAxes.m[0][1];
                traceArg.mDirection.z = mTraceAxes.m[0][2];
            }
            traceArg.mNormal.x = p4->mTriangle.mNormal.x;
            f32 y5 = p4->mTriangle.mNormal.y;
            if (wallStepResult6) {
                wallStepResult = &tracer;
                p3 = (CollisionMgr**)&traceArg;
            }
            traceArg.mNormal.y = y5;
            f32 z7 = p4->mTriangle.mNormal.z;
            traceArg.mUp = &sead::Vector3f::ey;
            traceArg.mNormal.z = z7;
            traceArg.mLength = x19;
            traceArg.mPolygons = &mSidePolygons;
            if (!wallStepResult6) {
                ((sead::ListImpl*)&mSidePolygons)->clear();
                ((sead::ListImpl*)&mUpPolygons)->clear();
                s32 k = 0;
                for (;;) {
                    WallTracerWork* work2 = mWork;
                    WallPolygon** ptrNum2 = (WallPolygon**)work2->mPolygons.mPtrNum;
                    WallPolygon** p5 = ptrNum2;
                    s32 v12 = k;
                    if ((s32)p5 <= v12) break;
                    if ((u32)(s32)p5 > (u32)v12) ptrNum2 = work2->mPolygons.ptrs();
                    mSidePolygons.mStartEnd.insertFront((sead::ListNode*)((u8*)((u32)(s32)p5 > (u32)v12 ? ptrNum2[k] : NULL) + mSidePolygons.mOffset));
                    mSidePolygons.mCount++;
                    WallTracerWork* work3 = mWork;
                    mUpPolygons.mStartEnd.insertFront((sead::ListNode*)((u8*)(work3->mPolygons.at(k)) + mUpPolygons.mOffset));
                    k++;
                    mUpPolygons.mCount++;
                }
                stepLeftAnyHeight(&tracer, &traceArg);
            } else {
                ((sead::ListImpl*)&mSidePolygons)->clear();
                ((sead::ListImpl*)&mUpPolygons)->clear();
                m = 0;
                for (;;) {
                    WallTracerWork* work4 = mWork;
                    WallPolygon** ptrNum3 = (WallPolygon**)work4->mPolygons.mPtrNum;
                    WallPolygon** p6 = ptrNum3;
                    s32 v17 = m;
                    if ((s32)p6 <= v17) break;
                    if ((u32)(s32)p6 > (u32)v17) ptrNum3 = work4->mPolygons.ptrs();
                    mSidePolygons.mStartEnd.insertFront((sead::ListNode*)((u8*)((u32)(s32)p6 > (u32)v17 ? ptrNum3[m] : NULL) + mSidePolygons.mOffset));
                    mSidePolygons.mCount++;
                    WallTracerWork* work5 = mWork;
                    mUpPolygons.mStartEnd.insertFront((sead::ListNode*)((u8*)(work5->mPolygons.at(m)) + mUpPolygons.mOffset));
                    m++;
                    mUpPolygons.mCount++;
                }
                stepRightAnyHeight(wallStepResult, (WallStep*)p3);
            }
            s32 v20 = hits.mNum;
            if (v20 == 0) return false;
            f32 weightSum = 0.0f;
            s32 n2 = 0;
            if (v20 > 0) {
                do {
                    num = (WallTurn*)hits.mNum;
                    WallTurn* turns = hits.mTurns;
                    if ((u32)hits.mNum > (u32)n2) turns = &turns[n2];
                    n2++;
                    weightSum = turns->mLength + weightSum;
                } while ((s32)num > n2);
            }
            outNormal->x = 0.0f;
            outNormal->y = 0.0f;
            outNormal->z = 0.0f;
            s32 hit = hits.mNum;
            f32 weightRate = 1.0f / weightSum;
            for (s32 v21 = 0; hit > v21; v21++) {
                s32 v22 = hit;
                s32 v23 = v21;
                WallTurn* turns2 = hits.mTurns;
                if ((u32)v22 > (u32)v23) {
                    num = hits.mTurns;
                    turns2 = &turns2[v21];
                }
                vector.setMul(turns2->mNormal, ((u32)v22 <= (u32)v23 ? hits.mTurns : &num[v21])->mLength);
                f32 y6 = vector.y;
                f32 z8 = vector.z;
                point32.x = vector.x;
                point32.y = y6;
                point32.z = z8;
                vector3.setMul(point32, weightRate);
                vector2 = vector3;
                num = (WallTurn*)&vector2;
                outNormal->setAdd(*outNormal, *(sead::Vector3f*)num);
                hit = hits.mNum;
            }
            f32 length = outNormal->normalize();
            if (length < 0.001f) return false;
        } else if (!(distance > 0.0f)) {
            outNormal->x = mSideNormals[1].x;
            outNormal->y = mSideNormals[1].y;
            outNormal->z = mSideNormals[1].z;
        } else {
            outNormal->x = mSideNormals[0].x;
            outNormal->y = mSideNormals[0].y;
            outNormal->z = mSideNormals[0].z;
        }
        return true;
    }
    return false;
}

void PlayerItems::initialize(PlayerObject* player)
{
    mPlayer = player;
    mIsCrossBattle = false;
    unk21 = 1;
    mSmallKeyNum = 0;
    mBossKeyNum = 0;
    mRupeeNum = 0;
    mCountedRupees = 0;
    mIsCountingRupees = false;
    mLiverBlueNum = 0;
    mLiverPurpleNum = 0;
    mLiverYellowNum = 0;
    mKinStaTotal = 0;
    mKinStaNum = 0;
    mFairyRupeeNum = 0;
    s32 v = 0;
    mGameOverNum = 0;
    s32 v2 = v;
    mRupeeTotal = 0;
    do {
        mCourseSmallKeyNums[v] = 0;
        v2 += 2;
        mCourseSmallKeyNums[v + 1] = 0;
        v += 2;
    } while (v2 < 64);
    s32 v3 = 0;
    s32 v4 = v3;
    do {
        mCourseBossKeyNums[v3] = 0;
        v4 += 2;
        mCourseBossKeyNums[v3 + 1] = 0;
        v3 += 2;
    } while (v4 < 64);
    s32 v5 = 1;
    s32 v6 = v5;
    mLevels[0] = 2;
    do {
        v6 += 2;
        BottleContent* p = &mSavedBottleContents[v5];
        mLevels[v5] = 2;
        v5 += 2;
        p[10] = cBottleContent_PotionBlue;
    } while (v6 < 0x2D);
    mLevels[29] = 0;
    mLevels[38] = 0;
    mLevels[30] = 3;
    unk21 = 1;
    mBottleContents[0] = cBottleContent_Heart;
    mBottleContents[3] = cBottleContent_PotionPurple;
    mBottleContents[4] = cBottleContent_PotionYellow;
    mLevels[0] = 3;
    mBottleContents[1] = cBottleContent_AppleRed;
    mBottleContents[2] = cBottleContent_AppleGreen;
    mRupeeNum = 0x3E7;
}

void GameSound3DEngine::setHalfSizePerHeight(f32 size)
{
    mHalfWidthPerHeight = size;
    mHalfDepthPerHeight = size;
}

void GameSound3DEngine::stopScreenBased()
{
    mIsScreenBased = false;
}

void PlayerModel::createEventPlayers(EventPlayer* upperEventPlayer, EventPlayerArg* a2)
{
    mUpperAnim.mEventPlayer = upperEventPlayer;
    mLowerAnim.mEventPlayer = upperEventPlayer;
    upperEventPlayer->mModel = mModel;
    a2->mMatrix = (sead::Matrix34f*)((u8*)mModel + 0xB0);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    a2->mScale = &model->mScale;
}

void PlayerModel::updateMatrix()
{
    mModel->updateMatrix();
    mAreAnimsPaused = 0;
}

void PlayerModel::setVisible(bool isVisible)
{
    mModel->setVisible(isVisible);
    s32 v3 = isVisible;
    s32 v4 = 0;
    if (v3 != v4) {
        v3 = mIsSilhouetteEnabled;
        v4 = 0;
    }
    mSilhouetteModel->setVisible(v3 == v4 ? 0 : 1);
}

// The model's tilt follows mTiltRate slowly.
void PlayerModel::update(sead::Vector3f* scale, s32 angle, sead::Vector3f* position, PlayerWallInfo* wallInfo)
{
    sead::Vector3f scaleOrPosition2;
    sead::Vector3f scaleOrPosition;
    f32 x;
    scaleOrPosition.setMul(*scale, mScaleRate);
    f32 x4 = scaleOrPosition.x;
    f32 y = scaleOrPosition.y;
    f32 z = scaleOrPosition.z;
    scaleOrPosition2.setAdd(*position, mOffset);
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    makeMatrix(&model->mMatrix, mAngleX, angle, &scaleOrPosition2);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    model2->mScale.x = x4;
    model2->mScale.y = y;
    model2->mScale.z = z;
    mUpperAnim.update(wallInfo, mAreAnimsPaused);
    mLowerAnim.update(wallInfo, mAreAnimsPaused);
    updateGlow();
    updateInvincibleGlow();
    mClothesAnimator->apply(mModel, 0);
    mSheathAnimator->apply(mModel, 0);
    mBraceletAnimator->apply(mModel, 0);
    mGloveAnimator->apply(mModel, 0);
    mBootsAnimator->apply(mModel, 0);
    mFaceAnimator->apply(mModel, 0);
    f32 tiltBackRate = mModel->mTiltBackRate;
    f32 x53 = tiltBackRate + (mTiltRate * unk104 - tiltBackRate) * 0.1f;
    mModel->mTiltBackRate = x53;
    mSilhouetteModel->mTiltBackRate = x53;
}

void PlayerModel::updateGlow()
{
    s32 color[1];
    s32 glowFrames = mGlowFrames;
    if (glowFrames != -1) {
        if ((u32)(glowFrames - 5) <= 0x23) {
            u8 sGlowColor2 = sGlowColor[2];
            u8 sGlowColor3 = sGlowColor[1];
            s32 invincibleGlowPhase = mInvincibleGlowPhase;
            f32* sine = &sSinCosTable[((u32)invincibleGlowPhase >> 0x18) * 4];
            s32 i = 0;
            f32 sineStep = sine[1];
            f32 p3 = *sine;
            field<u8>(color, 0x0) = sGlowColor[3];
            field<u8>(color, 0x1) = sGlowColor2;
            field<u8>(color, 0x2) = sGlowColor3;
            field<u8>(color, 0x3) = toUInt((0.75f + (p3 + sineStep * ((f32)(u32)(invincibleGlowPhase & 0xFFFFFF) * 5.9604645e-8f)) * 0.25f) * 255.0f);
            s32 num = mModel->mMaterialStates->mNum;
            if (num > 0) {
                do {
                    mModel->setConstantColor(i, 2, (u32*)color);
                    i++;
                } while (num > i);
            }
        }
        mInvincibleGlowPhase = sGlowPhaseSpeed + mInvincibleGlowPhase;
        s32 newGlowFrames = mGlowFrames + 1;
        mGlowFrames = newGlowFrames;
        if (newGlowFrames > 0x28) {
            s32 num2 = mModel->mMaterialStates->mNum;
            for (s32 j = 0; num2 > j; j++) {
                mModel->setConstantColor(j, 2, &mConstantColor);
            }
            setGlowEnabled(false);
            mGlowFrames = -1;
        }
    }
}

void PlayerModel::setSilhouetteEnabled(bool isEnabled)
{
    mIsSilhouetteEnabled = isEnabled;
    mSilhouetteModel->setVisible(isEnabled);
}

void PlayerModel::stopGlow()
{
    s32 num = mModel->mMaterialStates->mNum;
    for (s32 i = 0; num > i; i++) {
        mModel->setConstantColor(i, 2, &mConstantColor);
    }
    setGlowEnabled(false);
    mGlowFrames = -1;
}

void PlayerModel::startGlow()
{
    setGlowEnabled(true);
    s32 num = mModel->mMaterialStates->mNum;
    for (s32 i = 0; num > i; i++) {
        mModel->setConstantColor(i, 2, &mConstantColor);
    }
    mInvincibleGlowPhase = (s32)(s32)0x80000000;
    mGlowFrames = 0;
}

void PlayerModel::setGroundMaterial(s32 material, s32 kind)
{
    mModel->setGroundMaterial(material);
    mModel->setGroundKind(kind);
}

void PlayerModel::setGloves(s32 level)
{
    f32 frame = 0.0f;
    if (level == 2) {
        frame = 1.0f;
    } else if (level == 3) {
        frame = 2.0f;
    }
    AnimTrack* tracks = mGloveAnimator->mTracks;
    if (tracks->mFrame != frame) {
        tracks->mFrame = frame;
        tracks->mIsFrameSet = true;
    }
    mGloveAnimator->update();
}

void PlayerModel::setSheath(s32 swordLevel, bool isVisible)
{
    f32 frame = (u32)swordLevel >= 3 ? 1.0f : 0.0f;
    AnimTrack* tracks = mSheathAnimator->mTracks;
    if (tracks->mFrame != frame) {
        tracks->mFrame = frame;
        tracks->mIsFrameSet = true;
    }
    mSheathAnimator->update();
    ActorModel* model = mModel;
    s32 v3 = swordLevel;
    s32 v4 = 0;
    if (v3 != v4) {
        v3 = isVisible;
        v4 = 0;
    }
    model->setMeshVisible(v3 == v4 ? 0 : 1, mSheathMesh);
}

void PlayerModel::setClothes(f32 frame)
{
    AnimTrack* tracks = mClothesAnimator->mTracks;
    if (tracks->mFrame != frame) {
        tracks->mFrame = frame;
        tracks->mIsFrameSet = true;
    }
    mClothesAnimator->update();
}

void PlayerModel::setInvincible(bool isInvincible)
{
    if (!mIsInvincible) {
        if (isInvincible) {
            setGlowEnabled(true);
            s32 num = mModel->mMaterialStates->mNum;
            for (s32 i = 0; num > i; i++) {
                mModel->setConstantColor(i, 2, &mConstantColor);
            }
            mInvincibleGlowPhase = (s32)(s32)0x80000000;
        }
    } else if (!isInvincible) {
        s32 num2 = mModel->mMaterialStates->mNum;
        for (s32 j = 0; num2 > j; j++) {
            mModel->setConstantColor(j, 2, &mConstantColor);
        }
        setGlowEnabled(false);
    }
    mIsInvincible = isInvincible;
}

void PlayerModel::updateInvincibleGlow()
{
    s32 colors[2];
    if (mIsInvincible) {
        u8 sInvincibleGlowColor2 = sInvincibleGlowColor[2];
        u8 sInvincibleGlowColor3 = sInvincibleGlowColor[1];
        s32 invincibleGlowPhase = mInvincibleGlowPhase;
        f32* sine = &sSinCosTable[((u32)invincibleGlowPhase >> 0x18) * 4];
        f32 sineStep = sine[1];
        f32 p3 = *sine;
        field<u8>(colors, 0x4) = sInvincibleGlowColor[3];
        field<u8>(colors, 0x5) = sInvincibleGlowColor2;
        field<u8>(colors, 0x6) = sInvincibleGlowColor3;
        field<u8>(colors, 0x7) = toUInt((0.75f + (p3 + sineStep * ((f32)(u32)(invincibleGlowPhase & 0xFFFFFF) * 5.9604645e-8f)) * 0.25f) * 255.0f);
        setGlowEnabled(true);
        s32 num = mModel->mMaterialStates->mNum;
        for (s32 i = 0; num > i; i++) {
            mModel->setConstantColor(i, 2, (u32*)((s32)colors + 4));
        }
        s32 j = 0;
        u8 sInvincibleGlowBaseColor2 = sInvincibleGlowBaseColor[2];
        u8 sInvincibleGlowBaseColor3 = sInvincibleGlowBaseColor[1];
        u8 sInvincibleGlowBaseColor4 = sInvincibleGlowBaseColor[0];
        field<u8>(colors, 0x0) = sInvincibleGlowBaseColor[3];
        field<u8>(colors, 0x1) = sInvincibleGlowBaseColor2;
        field<u8>(colors, 0x2) = sInvincibleGlowBaseColor3;
        field<u8>(colors, 0x3) = sInvincibleGlowBaseColor4;
        s32 num2 = mModel->mMaterialStates->mNum;
        if (num2 > 0) {
            do {
                mModel->setConstantColor(j, 1, (u32*)colors);
                j++;
            } while (num2 > j);
        }
        mInvincibleGlowPhase = sGlowPhaseSpeed + mInvincibleGlowPhase;
    }
}

void PlayerAnim::reload()
{
    PlayerModelResources* modelResources = sPlayerObjectMgr->mModelResources;
    for (s32 i = 0; i < 0xB0; i++) {
        mAnimator->setResource(i, modelResources->mAnims[(s16)i]);
    }
}

// As a painting the player moves on every second frame only, twice as far.
void PlayerAnim::update(PlayerWallInfo* wallInfo, s8 isPaused)
{
    enum { cAnim_None = -1, cAnim_Unchanged = -2 };

    bool isNew = false;
    if (mIsRestarted || (mNextAnim != cAnim_Unchanged && mNextAnim != mAnim)) {
        if (mNextAnim != cAnim_None) {
            const PlayerAnimInfo& info = sPlayerAnimInfos[mNextAnim];
            AnimRequest request;
            request.mTrackNum = 0;
            request.mTrackNumMax = 3;
            request.mTracks = request.mTrackBuffer;
            request.mKeepsPrevMoving = false;
            request.mBlendFrames = mBlendFrames;
            AnimRequestTrack& track = request.mTracks[request.mTrackNum++];
            track.mAnim = mNextAnim;
            track.mStartFrame = info.mStartFrame >= 0.0f ? info.mStartFrame : 0.0f;
            track.mSpeed = info.mSpeed;
            track.mEndFrame = info.mEndFrame >= 0.0f ? info.mEndFrame : -1.0f;
            track.mWeight = 1.0f;
            track.mLoops = info.mLoops;
            if (!mIsBlended) request.mBlendFrames = 0;
            mAnimator->setRequest(&request);

            if (mEventPlayer != NULL) {
                if ((sLowerBodyEventNameGuard & 1) == 0 && __cxa_guard_acquire(&sLowerBodyEventNameGuard) != 0) {
                    new (&sLowerBodyEventName) sead::FixedSafeString<64>;
                }
                if (mIsUpperBody) {
                    f32 frame = request.mTracks[0].mStartFrame;
                    mEventPlayer->playEvents(getPlayerAnimName(mNextAnim)->cstr(), 0, frame);
                } else {
                    sLowerBodyEventName = "btm_";
                    sLowerBodyEventName.append(*getPlayerAnimName(mNextAnim));
                    f32 frame = request.mTracks[0].mStartFrame;
                    mEventPlayer->playEvents(sLowerBodyEventName.cstr(), 1, frame);
                }
            }
        } else {
            AnimRequest request(cAnim_None, 10, false);
            mAnimator->setRequest(&request);
        }
        mAnim = mNextAnim;
        isNew = true;
    }

    if (!isPaused) mAnimator->update();
    if (mEventPlayer != NULL) mEventPlayer->update(!mIsUpperBody, mAnimator->mTracks[0].mFrame);

    // As a painting the player moves on every second frame only, twice as far.
    f32 speed = mAnimator->mTracks[0].mSpeed;
    if (wallInfo->mScale == 0.0f) {
        if (isNew) {
            mWallFrames = 0;
        } else {
            mWallFrames++;
            mAnimator->mTracks[0].mSpeed = (mWallFrames & 1) != 0 ? 0.0f : speed * 2.0f;
        }
    }
    mNextAnim = (PlayerAnimId)cAnim_Unchanged;
    mIsRestarted = false;
    mIsBlended = false;
    mAnimator->apply(mModel, 0);
    mAnimator->mTracks[0].mSpeed = speed;
}

void PlayerStateMgr::getShadowPosition(sead::Vector3f* outPosition)
{
    sead::Vector3f temp3;
    sead::Vector3f temp2;
    sead::Vector3f weightedCenter;
    sead::Vector3f weightedFeet;
    sead::Vector3f feet;
    sead::Vector3f temp;
    sead::Vector3f center;
    PlayerObject* player = mPlayer;
    f32 x = player->mPosition.x;
    f32 y = player->mPosition.y;
    feet.z = player->mPosition.z;
    feet.x = x;
    feet.y = y;
    sead::Matrix34f* centerMatrix = mModel->getCenterMatrix();
    center.x = centerMatrix->m[0][3];
    center.y = centerMatrix->m[1][3];
    center.z = centerMatrix->m[2][3];
    temp.setMul(feet, mModelEffect.mShadowRate);
    weightedFeet = temp;
    temp2.setMul(center, 1.0f - mModelEffect.mShadowRate);
    weightedCenter = temp2;
    temp3.setAdd(weightedFeet, weightedCenter);
    *outPosition = temp3;
    if (mModelEffect.mShadowRate != 0.0f) outPosition->y = mPlayer->mPosition.y;
}

// Some walls hurt: the player loses life and is thrown back or forward.
bool PlayerStateMgr::checkWallDamage()
{
    sead::Vector3f forward;
    f32 x;
    if (mBlinkFrames == 0 && !mModelEffect.mIsInvincible) {
        s16 nextState = mCurrentState->mNextState;
        if (mMover->mTouchesHurtingWall && sPlayerStateInfos[mState].mGroup != cPlayerStateGroup_Damage && nextState != 0x1F && nextState != 32) {
            makeVector(&forward, mPlayer->mAngle, 1.0f);
            forward.y = 0.0f;
            PlayerMover* mover = mMover;
            bool isInvincible = mModelEffect.mIsInvincible;
            PlayerObject* player = mPlayer;
            f32 angle = flt(player->mAngle);
            s32 isFacingAway = !(mover->mHurtingWallNormal.x * forward.x + mover->mHurtingWallNormal.y * 0.0f + mover->mHurtingWallNormal.z * forward.z > 0.0f) ? 0 : 1;
            if (isInvincible || player->isDead() || (sPlayerStateInfos[mState].mFlags & 0x100) != 0) return false;
            PlayerState* currentState = mCurrentState;
            currentState->onDamage();
            s32 damage = mPlayer->getDamage(-2);
            mPlayer->addLife(damage, 1);
            s32* p = mCurrentState->changeState((PlayerStateId)(isFacingAway != 0 ? 32 : 0x1F));
            if (p) {
                (f32&)*p = angle;
                (f32&)p[1] = 0.1f;
            }
            return true;
        }
    }
    return false;
}

void PlayerStateMgr::updateModel()
{
    PlayerState* currentState = mCurrentState;
    if (!currentState) return;
    currentState->onModelUpdate();
}

void PlayerModelEffect::update()
{
    f32 newRate;
    mSpring.update(1.0f, 0.08f, 0.7f);
    mSwordBeamWait++;
    f32 x4 = 0.0f;
    mFrames++;
    PlayerStateMgr* stateMgr = mStateMgr;
    PlayerMover* mover = stateMgr->mMover;
    if ((mover->mGround.mCodes & 2) != 0 && mover->mGround.mMaterial == cMaterial_Water) x4 = -0.25f;
    f32 offsetY = mOffsetY;
    mOffsetY = offsetY + (x4 - offsetY) * 0.1f;
    if (mIsInvincible) {
        if (stateMgr->mPlayer->mMagic->mAmount == 0.0f) {
            mIsInvincible = false;
        } else {
            sSoundMgr->playPlayerSE("SE_PL_INVINCIBILITY", NULL);
        }
    }
    mStateMgr->mPlayer->mModel->setInvincible(mIsInvincible);
    mStateMgr->mPlayer->mMagic->mIsInUse = mIsInvincible;
    PlayerStateMgr* stateMgr2 = mStateMgr;
    if (stateMgr2->mPlayer->mIsLifeLocked) mIsInvincible = false;
    mShadowRateGoal = 0.5f;
    PlayerAnimId anim = stateMgr2->mPlayer->mModel->mUpperAnim.mAnim;
    if (anim != cPlayerAnim_BedWake) {
        if (anim > cPlayerAnim_BedWake) {
            if (anim != cPlayerAnim_BedWakeWait && anim != cPlayerAnim_MMabsorb && anim != cPlayerAnim_KnockDownGuri) goto L54;
        } else if (anim != cPlayerAnim_BedSleep && anim != cPlayerAnim_BedStandUp && anim != cPlayerAnim_BedSurprise) {
            goto L54;
        }
    }
    mShadowRateGoal = 0.0f;
L54:;
    StageMgr* sStageMgr2 = sStageMgr;
    StageLocation* stage2 = &sStageMgr2->mLocation;
    if (sStageMgr2->mLocation.mCourse == cCourse_IndoorLight) {
        stage2 = (StageLocation*)stage2->mStage;
        if (!stage2) {
            stage2 = (StageLocation*)sEventMgr->isFlagOn(9);
            if (!stage2) mShadowRateGoal = 0.0f;
        }
    }
    f32 shadowRateGoal = mShadowRateGoal;
    f32 shadowRate = mShadowRate;
    f32 step = (shadowRateGoal - shadowRate) * 0.15f;
    if (!(step > 0.0f)) step = -step;
    if (step < 0.05f) {
        step = 0.05f;
    } else if (step > 3.40282347e38f) {
        step = 3.40282347e38f;
    }
    if (!(shadowRate < shadowRateGoal)) {
        if (!(shadowRate > shadowRateGoal)) return;
        newRate = shadowRate - step;
        if (newRate <= shadowRateGoal || newRate > shadowRate) goto L7C;
    } else {
        newRate = shadowRate + step;
        if (shadowRateGoal <= newRate || shadowRate > newRate) goto L7C;
    }
    mShadowRate = newRate;
    return;
L7C:;
    mShadowRate = shadowRateGoal;
}

void PlayerStateMgr::updateCanRingBell()
{
    if (bits(mPlayer->mWallInfo.mScale) == 0x3F800000 && !sEventMgr->mCurrent && !mAreItemsDisabled) {
        PlayerStateGroup group = sPlayerStateInfos[mState].mGroup;
        if (group != cPlayerStateGroup_Swim && group != cPlayerStateGroup_PushPull && group != cPlayerStateGroup_Door && !PlayerObject::isMiniGameStage()) {
            PlayerMover* mover = mMover;
            if ((mover->mGround.mCodes & 128) == 0 || mover->mGround.mMaterial != cMaterial_Water) {
                if (!mover->isOnGround()) {
                    if ((sPlayerStateInfos[mPrevState].mFlags & 2) == 0 || (u32)mStateTimer > 2) {
                        s16 state = mState;
                        if (state != 0 && state != 1 && state != 0x6B && state != 0x6C) goto L43;
                    } else if ((u16)mState == 7) {
                        goto L43;
                    }
                }
                s16 state2 = mState;
                if (state2 != 0x1D && state2 != 0x1E && state2 != 0x5F && mPlayer->mCarriedId == 0) {
                    mCanRingBell = true;
                    return;
                }
            }
        }
    }
L43:;
    mCanRingBell = false;
}

bool PlayerStateMgr::applyStateChange()
{
    PlayerStateChange change;
    s32 v18;
    s32 v19;
    PlayerAnimId v16;
    PlayerAnim* playerAnim;
    s32 v17;
    s32 hasChanged;
    PlayerState* currentState = mCurrentState;
    s16 nextState = currentState->mNextState;
    if (nextState == -2) {
        hasChanged = 0;
    } else {
        s16 state = mState;
        PlayerStateInfo* info = &sPlayerStateInfos[nextState];
        PlayerStateGroup group = sPlayerStateInfos[state].mGroup;
        PlayerStateGroup nextGroup = info->mGroup;
        change.mPrevState = state;
        change.mPrevGroup = group;
        change.mState = nextState;
        change.mGroup = nextGroup;
        f32 nextArg = flt(currentState->mNextArg[1]);
        f32 nextArg2 = flt(currentState->mNextArg[2]);
        f32 nextArg3 = flt(currentState->mNextArg[3]);
        f32 nextArg4 = flt(currentState->mNextArg[4]);
        f32 nextArg5 = flt(currentState->mNextArg[5]);
        f32 nextArg6 = flt(currentState->mNextArg[6]);
        f32 nextArg7 = flt(currentState->mNextArg[7]);
        (f32&)change.mArg[0] = flt(currentState->mNextArg[0]);
        (f32&)change.mArg[1] = nextArg;
        (f32&)change.mArg[2] = nextArg2;
        (f32&)change.mArg[3] = nextArg3;
        (f32&)change.mArg[4] = nextArg4;
        (f32&)change.mArg[5] = nextArg5;
        (f32&)change.mArg[6] = nextArg6;
        (f32&)change.mArg[7] = nextArg7;
        if (group != nextGroup) {
            PlayerState* currentState2 = mCurrentState;
            currentState2->~PlayerState();
            u8* leaveFunction = &sPlayerStateCreators[info->mGroup * 8];
            s32 v4 = field<s32>(leaveFunction, 0x4);
            s32 v5 = (s32)((u8*)this + (v4 >> 1));
            ((void (*)(s32))((v4 & 1) == 0 ? field<s32>(leaveFunction, 0x0) : field<s32>(field<s32>(v5, 0x0), field<s32>(leaveFunction, 0x0))))(v5);
        }
        s32 v8 = nextState;
        s32 v9 = 0x58;
        if (v8 != v9) {
            v8 = nextState;
            v9 = 0x59;
        }
        s32 heldItem = -1;
        if (v8 == v9) {
            if (!mIsSwordPutAway && mPlayer->mItems.mLevels[0] != 0) {
                mHeldItem = 0;
            } else {
                mHeldItem = heldItem;
            }
        }
        if (!mAreItemsDisabled) {
            s32 flags = info->mFlags;
            if ((flags & 0x200) == 0 && (!mIsSwordPutAway || nextGroup != cPlayerStateGroup_Move)) {
                if (nextState == 1 || nextState == 0) {
                    PlayerObject* player = mPlayer;
                    if (player->mCarriedId == 0 && player->mItems.mLevels[0] != 0) goto L4E;
                }
                if ((flags & 0x400) == 0) goto LA8;
                switch (nextGroup - 2) {
                case 0:
                    break;
                case 1:
                    mHeldItem = 1;
                    goto LA8;
                case 2:
                    mHeldItem = 8;
                    goto LA8;
                case 3:
                    heldItem = 4;
                    goto LA7;
                case 4:
                    heldItem = 6;
                    goto LA7;
                case 5:
                    heldItem = 0xA;
                    goto LA7;
                case 8:
                    heldItem = 3;
                    goto LA7;
                case 9:
                    heldItem = 0xB;
                    goto LA7;
                case 10:
                    heldItem = 7;
                    goto LA7;
                case 11:
                    heldItem = 9;
                    goto LA7;
                case 21:
                    if (nextState == 0x9C) {
                        heldItem = 0xC;
                        goto LA7;
                    }
                    if (nextState == 0x9D) {
                        heldItem = 0xD;
                        goto LA7;
                    }
                    if (nextState == 0xA1 || nextState == 0xA2) {
                        heldItem = 0xF;
                        goto LA7;
                    }
                    if (nextState == 0xA4) {
                        heldItem = 2;
                        goto LA7;
                    }
                    if (nextState == 0xA6) {
                        heldItem = 16;
                        goto LA7;
                    }
                    if (nextState == 0xA7) {
                        heldItem = 0x11;
                        goto LA7;
                    }
                    if (nextState != 0x9E && nextState != 0x9F) goto LA8;
                    switch (change.mArg[0]) {
                    case 0:
                        heldItem = 0x12;
                        goto LA7;
                    case 1:
                        heldItem = 0x13;
                        goto LA7;
                    case 2:
                        heldItem = 0x14;
                        goto LA7;
                    case 3:
                        heldItem = 0x15;
                        goto LA7;
                    case 4:
                        heldItem = 0x16;
                        goto LA7;
                    default:
                        goto LA8;
                    }
                    break;
                case 22:
                    heldItem = mMiniGameItem;
                    goto LA7;
                case 6: case 7: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: default:
                    goto LA8;
                }
            L4E:;
                mHeldItem = 0;
                goto LA8;
            }
        }
    LA7:;
        mHeldItem = heldItem;
    LA8:;
        if (mIsEatingApple && nextState != 0 && nextState != 1) mIsEatingApple = false;
        PlayerAnimId anim = info->mAnim;
        if (anim == cPlayerAnim_Wait) {
            PlayerAnimId idleAnim = getIdleAnim();
            anim = idleAnim;
            if (idleAnim == cPlayerAnim_WaitAtoFight) mWasPeaceful = false;
        } else if (anim == cPlayerAnim_JumpEdS && mModel->mUpperAnim.mAnim == cPlayerAnim_JumpEdS) {
            anim = (PlayerAnimId)-2;
        }
        f32 blendFrames = 1.0f;
        if (nextState == 1) {
            s32 isMerged = bits(mPlayer->mWallInfo.mScale) != 0x3F800000 ? 1 : 0;
            f32 speed = (isMerged != 0 ? 0.0855f : 0.095f) * mInput->mStickPower;
            s32 heldId = *mCurrentState->mCarriedId;
            if (heldId != 0) {
                Actor* actor = sActorMgr->mTable.findById(heldId);
                CarryObject* carryObject = sead::DynamicCast<CarryObject>(actor);
                if (carryObject) speed = carryObject->getCarrySpeedRate() * speed;
            }
            anim = (PlayerAnimId)(speed > 0.065f ? 0xA : 7);
        }
        s16 state2 = mState;
        s32 v11 = info->mGroup;
        s32 v12 = 2;
        if (v11 != v12) {
            v11 = state2;
            v12 = 0x11;
        }
        if (v11 == v12) {
            blendFrames = 0.0f;
        } else if (state2 == 0x84 || state2 == 0x88) {
            blendFrames = 20.0f;
        } else if (nextState == 5) {
            blendFrames = 3.0f;
        } else if (nextState != 0x17) {
            if (nextState == 0x4B) {
                blendFrames = 5.0f;
            } else if (nextState != 0x51) {
                blendFrames = 6.0f;
            }
        }
        bool isEatingApple = mIsEatingApple;
        s32 isBlended2 = blendFrames != 0.0f ? 1 : 0;
        if (!isEatingApple) {
            PlayerModel* model = mModel;
            model->mUpperAnim.play(anim, true, isBlended2 != 1 ? 0 : 1, toInt(blendFrames));
            v16 = anim;
            v17 = toInt(blendFrames);
            v18 = isBlended2 == 1 ? 1 : 0;
            v19 = 1;
            playerAnim = &model->mLowerAnim;
        } else {
            v18 = isBlended2 == 1 ? 1 : 0;
            v19 = 1;
            v16 = anim;
            playerAnim = &mModel->mLowerAnim;
            v17 = toInt(blendFrames);
        }
        playerAnim->play(v16, v19, v18, v17);
        if ((info->mFlags & 8) != 0 && mPlayer->isCarryingInState(nextState)) mModel->mUpperAnim.play(cPlayerAnim_GrabWait, true, isBlended2 == 1 ? 1 : 0, 6);
        mModel->setFace(0);
        PlayerState* currentState3 = mCurrentState;
        currentState3->enter(&change);
        mPrevState = (u16)mState;
        mState = nextState;
        mStateTimer = 0;
        if (mPlayer->mEventPlayer.mEffects) {
            const char* stateName = info->mName.cstr();
            mPlayer->mEventPlayer.playEvents(stateName, 2, 0.0f);
        }
        hasChanged = 1;
    }
    return hasChanged;
}

void PlayerStateMgr::onEventCalc(Event* event)
{
    sead::Vector3f toArea;
    f32 x;
    s32* p2;
    u8 waitingItem;
    PlayerState* currentState2;
    PlayerState* currentState = mCurrentState;
    if (!currentState || currentState->mNextState == -2) {
        EventMgr* sEventMgr2 = sEventMgr;
        BellEvent* bellEvent = mBellEvent;
        Event* current = sEventMgr2->mCurrent;
        if (!current || current != bellEvent) {
            if (!mIsRoomChangeWanted) {
                s32 isShown = 1;
                if (mAreaChange) mIsCameraEventWanted = false;
                if (mIsCameraEventWanted) {
                    if (bellEvent->mIsDeparture || !mHasStartedBell) {
                        bellEvent->mHasMissed = false;
                        bool v30 = bellEvent->CameraEvent::requestWithoutCamera(false);
                        if (v30) {
                            mIsCameraEventWanted = false;
                            mHasStartedBell = isShown;
                        }
                        return;
                    }
                    bellEvent->mHasMissed = false;
                    bool v32 = bellEvent->CameraEvent::requestWithoutCamera(false);
                    if (v32) {
                        mIsCameraEventWanted = false;
                        mHasStartedBell = false;
                    }
                    return;
                }
                if (!mIsGameOverWanted) {
                    if (mHasNextRoom && currentState->changeState(cPlayerState_ZeldaScroll)) {
                        f32 nextRoomDistance = mNextRoomDistance;
                        mWalkAngle = mNextRoom.mAngle;
                        mWalkDistance = nextRoomDistance;
                        bool isNextRoomInStage = mIsNextRoomInStage;
                        bool v24 = canLeave(false);
                        if (v24) mRoomChangeEvent->requestNext(&mNextRoom, &mNextRoomDirection, isNextRoomInStage);
                        mHasNextRoom = false;
                        mIsNextRoomInStage = false;
                        unkDB = 0;
                        unkDA = 0;
                        mNextRoomDistance = 0.0f;
                        return;
                    }
                    if (mHasNextFloor) {
                        MapRoom* mapRoom = sMapMgr->getCurrentMapRoom();
                        MapRoom* nextRoom = sMapMgr->getRoom(mNextFloor.mRoom);
                        s16 parity = nextRoom->mParam.mPlacementId;
                        s32 i = 0;
                        if (mapRoom->mShownRooms.mPtrNum > 0) {
                            s32 ptrNum = mapRoom->mShownRooms.mPtrNum;
                            do {
                                void* shownRoom = (u32)ptrNum > (u32)i ? mapRoom->mShownRooms.mPtrs[i] : NULL;
                                if (field<s16>(shownRoom, 0x70) == parity) goto L9C;
                                i++;
                            } while (ptrNum > i);
                        }
                        isShown = 0;
                    L9C:;
                        if ((u16)mState != 8 || isShown != 0) {
                            s32 v17 = (s8)field<s32>(sStageMgr, 0x18) == 0xB && isShown == 0 && nextRoom->mIndex == 3 ? 1 : 0;
                            bool v18 = canLeave(true);
                            if (v18) {
                                RoomChangeEvent* roomChangeEvent = mRoomChangeEvent;
                                if (bits(mPlayer->mWallInfo.mScale) == 0x3F800000) {
                                    roomChangeEvent->requestFloor(&mNextFloor, v17);
                                } else {
                                    roomChangeEvent->requestFloorScaled(&mNextFloor);
                                }
                            }
                        }
                        mHasNextFloor = false;
                        mIsNextFloorInStage = false;
                        unk117 = 0;
                        unk116 = 0;
                        mNextFloorDistance = 0.0f;
                        return;
                    }
                    AreaChangeScene* areaChange = mAreaChange;
                    if (areaChange) {
                        if (sStageMgr->mLocation.mCourse == (s8)(u16)areaChange->mArgs[2] || (u8)(u16)areaChange->mArgs[1] != 5) {
                            s32 kind = (u8)(u16)areaChange->mArgs[1];
                            if (kind == 2) {
                                if ((u16)mState == 0x63) goto L164;
                                sSoundMgr->playSE(sead::SafeString("SE_S_STAIR_UP"), NULL);
                                p2 = mCurrentState->changeState(cPlayerState_StairUpOut);
                                if (!p2) goto L164;
                            } else {
                                if (kind != 3) {
                                    s32 v9 = areaChange->requestChange();
                                    if (v9 != 1) {
                                        if (v9 != 2 || !mCurrentState->changeState(cPlayerState_ZeldaScroll)) goto L164;
                                        toArea.setSub(mAreaChange->mPosition, mPlayer->mPosition);
                                        mWalkAngle = angleOf(toArea);
                                        mWalkDistance = 5.0f;
                                        goto L160;
                                    }
                                    s32 kind2 = (u8)(u16)mAreaChange->mArgs[1];
                                    s32* p3 = mCurrentState->changeState((PlayerStateId)(kind2 == 1 ? 0x5D : (kind2 == 3 ? 0x64 : (kind2 != 4 ? 0x5C : 0x5E))));
                                    if (!p3) goto L164;
                                    p3[2] = mAreaChange->mId;
                                    AreaChangeScene* areaChange2 = mAreaChange;
                                    mAreaChangeKind = (u16)areaChange2->mArgs[1];
                                    mWalkAngle = areaChange2->mAngle;
                                    mWalkDistance = 0.0f;
                                    goto L160;
                                }
                                if ((u16)mState == 0x64) goto L164;
                                sSoundMgr->playSE(sead::SafeString("SE_S_STAIR_DOWN"), NULL);
                                p2 = mCurrentState->changeState(cPlayerState_StairDownOut);
                                if (!p2) goto L164;
                            }
                            p2[2] = mAreaChange->mId;
                            mAreaChange = NULL;
                            return;
                        }
                        if (bits(mPlayer->mWallInfo.mScale) != 0x3F800000 && canLeave(false)) {
                            s32* p = mCurrentState->changeState(cPlayerState_UraOmoteOut);
                            if (p) {
                                p[1] = (s32)mAreaChange;
                                mRoomChangeEvent->requestByMenu();
                                mAreaChange = NULL;
                            }
                        }
                    }
                L164:;
                    waitingItem = mWaitingItem;
                    if (waitingItem != 0) {
                        toArea.x = 0.0f;
                        bool v14 = startGetDemo((GetItem)waitingItem, 0, false, (ObjPendantDelegate*)bits(toArea.x));
                        if (v14) mWaitingItem = 0;
                        return;
                    }
                    currentState2 = mCurrentState;
                    if (currentState2) currentState2->onEventCalc(event);
                L160:;
                    mAreaChange = NULL;
                    return;
                }
                if (!sEventMgr2->mCurrent && sEventMgr2->isUnused(mGameOverEvent)) {
                    GameOverEvent* gameOverEvent = mGameOverEvent;
                    new (&toArea) sead::SafeString("GameOver_Ver2");
                    bool v28 = gameOverEvent->requestFlow(*(sead::SafeString*)&toArea, false);
                    if (v28) mIsGameOverWanted = false;
                }
            } else {
                bool v34 = sEventMgr2->request(mRoomChangeEvent, false);
                if (v34) mIsRoomChangeWanted = false;
            }
        }
    }
}

void PlayerStateMgr::stopBlinking()
{
    mBlinkFrames = 0;
    mNoBlinkFrames = 0;
}

void PlayerStateMgr::updateStage()
{
    mHasSafePoints = true;
    StageMgr* sStageMgr2 = sStageMgr;
    Course course = sStageMgr2->mLocation.mCourse;
    if (course == cCourse_FieldLight) {
        s32 stage = sStageMgr2->mLocation.mStage;
        if (stage != 2 && stage != 0xF && stage != 0x11 && stage != 0x24) return;
    } else {
        if (course != cCourse_FieldDark) return;
        s32 stage2 = sStageMgr2->mLocation.mStage;
        if (stage2 != 8 && stage2 != 0x11 && stage2 != 0x1A) return;
    }
    mHasSafePoints = false;
}

void PlayerStateMgr::update(PlayerColliders* colliders, bool isInEvent)
{
    sead::Vector3f vector;
    s32 b48;
    s32 b44;
    f32 y;
    f32 z;
    s32 isFromBehind;
    s16 state6;
    HitKind hitKind;
    f32 x;
    mAction.reset();
    if (isInEvent || mPlayer->isDead() || (sPlayerStateInfos[mState].mFlags & 0x1000) == 0) {
        mPlayer->mItemSlots[0].mCanUse = false;
        mPlayer->mItemSlots[1].mCanUse = false;
        mPlayer->mItemSlots[2].mCanUse = false;
    }
    if (mCanPlayIdleAnim && (u8)mHeldItem != 0xF && !PlayerObject::isMiniGameStage()) {
        s8 heldItem = mHeldItem;
        if (heldItem != -1 && !mPlayer->hasItemOnButton((ItemId)heldItem)) mHeldItem = -1;
    }
    if (!isInEvent) {
        u8 noBlinkFrames = mNoBlinkFrames;
        if (noBlinkFrames != 0) {
            mNoBlinkFrames = noBlinkFrames - 1;
        } else {
            u8 blinkFrames = mBlinkFrames;
            if (blinkFrames != 0) mBlinkFrames = blinkFrames - 1;
        }
    }
    mHasFallenIntoLava = false;
    checkWallDamage();
    if (mCurrentState->mNextState == -2) {
        bool v5 = mPlayer->isDead();
        if (v5) {
            s16 state = mState;
            if (state != 0x28 && state != 0x58 && state != 0x5A) {
                bool v6 = sEventMgr->isUnused(mGameOverEvent);
                if (v6) mIsGameOverWanted = true;
                if (!mPlayer->mIsLifeLocked) {
                    s32 isStaggering = 0;
                    bool v8 = mMover->isOnGround();
                    if (!v8) {
                        s16 state2 = mState;
                        if ((state2 == 0 || state2 == 0x3F || state2 == 0x29) && (u32)(mStateTimer - 3) <= 3 && mPlayer->isDead()) {
                            s16 prevState = mPrevState;
                            if (prevState == 0x11 || prevState == 0x12 || prevState == 0x13 || prevState == 0x14) isStaggering = 1;
                        }
                    }
                    bool v10 = mMover->isOnGround();
                    if (v10 || bits(mPlayer->mWallInfo.mScale) != 0x3F800000 || mDeadTimer.isOver() || isStaggering != 0) {
                        Event* current = sEventMgr->mCurrent;
                        if (current && current == mGameOverEvent && (sPlayerStateInfos[mState].mFlags & 0x800) != 0 && mCurrentState->changeState(cPlayerState_DieBefore)) goto L278;
                    }
                }
            }
        }
        if (!isInEvent && canLeave(true)) {
            b48 = 0;
            bool v12 = sMapMgr->mRooms->findRoom(&b48, &mPlayer->mPosition);
            if (v12) {
                s32 v29 = b48;
                mHasNextFloor = true;
                mNextFloor.mPosition.x = 0.0f;
                mNextFloor.mPosition.y = 0.0f;
                mNextFloor.mPosition.z = 0.0f;
                s32 v30 = (u16)0 | v29 << 16;
                field<f32>(this, 0x124) = 0.0f;
                field<f32>(this, 0x128) = 0.0f;
                field<f32>(this, 0x12C) = 0.0f;
                mNextFloor.mAngle = 0;
                s32 v31 = (u16)-1 | (-0x10000);
                mNextFloor.unk1C = v30;
                mNextFloor.mRoom = v30 >> 16;
                mNextFloor.unk20 = v31;
                mNextFloor.unk22 = v31 >> 16;
                mNextFloor.unk24 = 0;
                goto L278;
            }
        }
        if ((u16)mState != 0x11) {
            PlayerMover* mover = mMover;
            if ((mover->mTouchesValley || mover->isBelowFloatRoom()) && !mPlayer->isDead()) {
                Event* current2 = sEventMgr->mCurrent;
                if (!current2 || current2 != mBellEvent) {
                    s16 state3 = mState;
                    if (state3 != 0x7B) {
                        if (state3 >= 0x7B) {
                            if (state3 == 0x7C || state3 == 0x7D || state3 == 0xA6 || state3 == 0xA9) goto LF8;
                        } else if (state3 == 0x28 || state3 == 0x29 || state3 == 0x5C || state3 == 0x5D) {
                            goto LF8;
                        }
                        if (sPlayerStateInfos[state3].mGroup != cPlayerStateGroup_Talk && mCurrentState->changeState(cPlayerState_DamageFall)) goto L278;
                    }
                }
            }
        }
    LF8:;
        if ((sPlayerStateInfos[mState].mFlags & 0x100) == 0) {
            PlayerObject* player = mPlayer;
            if (!player->mIsCollisionOff && bits(player->mWallInfo.mScale) == 0x3F800000 && !colliders->checkShieldHit() && !mModelEffect.mIsInvincible) {
                s16 state4 = mState;
                bool v14 = colliders->checkBodyHit(true, (state4 != 0x3C && state4 != 0x3B && state4 != 0x3E && state4 != 7 && state4 != 0x46 ? 0 : 1) ^ 1);
                if (v14) {
                    PlayerObject* player2 = mPlayer;
                    if (player2->mLife.mLife != 0 && !isInEvent) {
                        ColliderAttr* hitAttr = colliders->mHitAttr;
                        if (hitAttr) {
                            s8 damageKind = hitAttr->mDamageKind;
                            if ((damageKind == 3 || damageKind == 4) && (u16)mState == 0x17) goto L26F;
                        }
                        if (mBlinkFrames == 0 && hitAttr) {
                            s8 damageKind_ = hitAttr->mDamageKind;
                            if (damageKind_ == -1) {
                                s16 state5 = mState;
                                if (state5 != 0x3B && state5 != 0x3C && state5 != 0x3E) {
                                    y = colliders->mHitCorrection.y;
                                    z = colliders->mHitCorrection.z;
                                    vector.x = colliders->mHitCorrection.x;
                                    vector.y = y;
                                    vector.z = z;
                                    vector.y = 0.0f;
                                    sead::Vector3f* vector3f = &mPlayer->mPosition;
                                    vector3f->setAdd(*vector3f, vector);
                                }
                            } else {
                                f32 knockSpeed = 0.2f;
                                switch (damageKind_) {
                                case 1:
                                    knockSpeed = 0.5f;
                                    break;
                                case 2: case 5: case 7:
                                    break;
                                case 8:
                                    knockSpeed = 0.6f;
                                    break;
                                case 0: case 3: case 4: case 6: default:
                                    knockSpeed = 0.16f;
                                    break;
                                }
                                s32 knockAngle = getAngleTo(&player2->mPosition, &colliders->mHitPosition, player2->mAngle);
                                if (colliders->mAttackDirection.x != 0.0f || colliders->mAttackDirection.y != 0.0f || colliders->mAttackDirection.z != 0.0f) knockAngle = angleOf(colliders->mAttackDirection) + (s32)(s32)0x80000000;
                                b44 = knockAngle - mPlayer->mAngle;
                                s32 turn = absAngle(&b44);
                                s32 hitCodes = colliders->mHitCodes;
                                if ((u32)turn > 0x40B60B60) {
                                    isFromBehind = 1;
                                    knockAngle += (s32)(s32)0x80000000;
                                } else {
                                    isFromBehind = 0;
                                }
                                s32 isShielded = isGuarded(&colliders->mAttackDirection, &colliders->mHitPosition, hitCodes, hitAttr);
                                if (isShielded != 0 && (colliders->mHitCodes & 8) == 0) isShielded = 0;
                                s32 v22 = mPlayer->getDamage(-hitAttr->mDamage);
                                s32 damageState = 0xB;
                                s32 v24 = 0;
                                switch (damageKind_) {
                                case 0:
                                    damageState = isFromBehind != 0 ? 0xC : 0xB;
                                    break;
                                case 1:
                                    damageState = isFromBehind != 0 ? 0xE : 0xD;
                                    break;
                                case 2:
                                    damageState = isFromBehind != 0 ? 16 : 0xF;
                                    break;
                                case 3:
                                    if (isFromBehind != 0) knockAngle += (s32)(s32)0x80000000;
                                    damageState = 0x17;
                                    v24 = 1;
                                    break;
                                case 4:
                                    if (isFromBehind != 0) knockAngle += (s32)(s32)0x80000000;
                                    damageState = 0x17;
                                    break;
                                case 5:
                                    state6 = mState;
                                    if (state6 == 0x16 || (state6 == 0x21 && v22 == 0)) goto L26F;
                                    damageState = 0x16;
                                    break;
                                case 6:
                                    damageState = 0x15;
                                    break;
                                case 7: case 8:
                                    damageState = isFromBehind != 0 ? 32 : 0x1F;
                                    break;
                                case 9:
                                    if ((u16)mState == 0x21) goto L26F;
                                    damageState = 0x21;
                                    break;
                                default:
                                    break;
                                }
                                if (hitAttr->mElement == 1) {
                                    Actor* actor = sActorMgr->mTable.findById(colliders->mAttackerId);
                                    if (actor) {
                                        if (mPlayer->mId != actor->mParentId && ((hitAttr->mLayer == 3 && hitAttr->mHitKind == cHitKind_Rod) || hitAttr->mHitKind == cHitKind_Fire)) damageState = 0x18;
                                        Course course = sStageMgr->mLocation.mCourse;
                                        if ((course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) && hitAttr->mHitKind == cHitKind_Object) {
                                            if (hitAttr->mLayer != 2) goto L1F5;
                                            damageState = 0x18;
                                            goto L1F5;
                                        }
                                    }
                                    if (hitAttr->mHitKind == cHitKind_Lantern) damageState = isFromBehind != 0 ? 32 : 0x1F;
                                }
                            L1F5:;
                                if (hitAttr->mElement == 2) {
                                    Actor* actor2 = sActorMgr->mTable.findById(colliders->mAttackerId);
                                    if (actor2 && actor2->mParentId != 0 && hitAttr->mLayer == 3 && hitAttr->mHitKind == cHitKind_Rod) {
                                        if ((u16)mState == 0x16) goto L26F;
                                        damageState = 0x16;
                                        goto L21B;
                                    }
                                }
                                hitKind = hitAttr->mHitKind;
                                if (hitKind == cHitKind_ShockWave) {
                                    damageState = 0x19;
                                } else if (hitKind == cHitKind_Tornado) {
                                    s16 state7 = mState;
                                    if (state7 == 0x3C || state7 == 0x3E) goto L26F;
                                    damageState = 0x1A;
                                } else if (hitKind == cHitKind_Boomerang) {
                                    damageState = 0x1C;
                                } else if (hitKind == cHitKind_HookShot && isShielded == 0) {
                                    knockSpeed = 0.0f;
                                }
                            L21B:;
                                PlayerMover* mover2 = mMover;
                                if ((mover2->mGround.mCodes & 128) != 0 && mover2->mGround.mMaterial == cMaterial_Water) {
                                    knockSpeed *= 0.25f;
                                    damageState = isFromBehind != 0 ? 0x1E : 0x1D;
                                }
                                if (isShielded != 0) {
                                    if ((u16)mState == 0x27 && (u32)mStateTimer <= 8) goto L26F;
                                    damageState = 0x27;
                                }
                                PlayerState* currentState = mCurrentState;
                                currentState->onDamage();
                                if (isShielded == 0 && mPlayer->addLife(v22, 1) && mPlayer->isDead() && damageState == 0x16) goto L278;
                                s32* p = mCurrentState->changeState((PlayerStateId)damageState);
                                if (p) {
                                    *p = knockAngle;
                                    if (isShielded != 0) knockSpeed = hitAttr->unk14 * knockSpeed;
                                    (f32&)p[1] = knockSpeed;
                                    field<u8>(p, 0x8) = isShielded;
                                    field<u8>(p, 0x9) = v24;
                                    field<u8>(p, 0xA) = hitAttr->mDamage == 0 ? 1 : 0;
                                    p[3] = colliders->mAttackerId;
                                    mModel->mScaleRate = 1.0f;
                                    goto L278;
                                }
                            }
                        }
                    }
                }
            }
        }
    L26F:;
        mStateTimer++;
        PlayerState* currentState2 = mCurrentState;
        currentState2->execute((PlayerStateId)mState, isInEvent);
    }
L278:;
    bool hasChanged = applyStateChange();
    if (!hasChanged && sPlayerStateInfos[mState].mAnim == cPlayerAnim_Wait && !mIsEatingApple && mCanPlayIdleAnim) {
        PlayerModel* model = mModel;
        PlayerAnimId idleAnim2_ = getIdleAnim();
        model->mUpperAnim.play(idleAnim2_, true, true, 6);
        model->mLowerAnim.play(idleAnim2_, true, true, 6);
    }
    PlayerModel* model2 = mModel;
    if (model2->mUpperAnim.mAnim == cPlayerAnim_AppleBite && model2->mUpperAnim.isFinished()) mIsEatingApple = false;
    RoomChangeEvent* roomChangeEvent = mRoomChangeEvent;
    if (roomChangeEvent) {
        Event* current3 = sEventMgr->mCurrent;
        if (current3 && current3 == roomChangeEvent) {
            RoomChangeKind kind = roomChangeEvent->mKind;
            if ((kind == cRoomChangeKind_Floor || kind == cRoomChangeKind_FloorScaled) && (mMover->isOnGround() || mMover->mTouchesValley || bits(mPlayer->mWallInfo.mScale) != 0x3F800000 || (u16)mState == 0x11)) roomChangeEvent->finish(false);
        }
    }
    if (field<u8>(this, 0x96) != 0) {
        s32 v41 = field<s32>(this, 0x90);
        if (v41 != 0) {
            u8 v42 = field<u8>(this, 0x95);
            field<s32>(this, 0x90) = v41 + 1;
            if ((u32)v41 > v42) {
                MainCamera* camera = sCameraMgr->mCamera;
                camera->mHoldFlags &= ~1;
                camera->toggleWallMode();
                field<s32>(this, 0x90) = 0;
            }
        }
    }
    mModelEffect.update();
    mDeadTimer.update(isInEvent);
    mCurrentState->clearNextState();
    bool wasPeaceful = mWasPeaceful;
    mWasOnRaft = mIsOnRaft;
    mIsOnRaft = false;
    if (!wasPeaceful) {
        s32 isBattle = 0;
        Course course2 = sStageMgr->mLocation.mCourse;
        Course v51 = course2;
        s32 v52 = 7;
        if (v51 != v52) {
            v51 = course2;
            v52 = 0x25;
        }
        PlayerObject* player3 = mPlayer;
        if (v51 == v52) isBattle = 1;
        if (player3->mIsInFightStance) isBattle = 1;
        mWasPeaceful = isBattle ^ 1;
    }
}

void PlayerStateMgr::rememberStage()
{
    StageMgr* sStageMgr2 = sStageMgr;
    s32 v = field<s32>(sStageMgr2, 0x18);
    s32 stage = sStageMgr2->mLocation.mStage;
    field<s32>(this, 0x16C) = field<s32>(sStageMgr2, 0x20);
    field<s32>(this, 0x164) = v;
    mPrevStage.mStage = stage;
}

void PlayerCameraTarget::update()
{
    mPrevPosition = mPosition;
    mPrevKind = mKind;
    s32 holdFrames = mHoldFrames;
    if (holdFrames != 0) {
        mHoldFrames = holdFrames - 1;
    } else {
        mKind = mStateMgr->getCameraTarget(&mPosition);
    }
}

void PlayerFresco::loadModel(s8 clothes, sead::Heap* heap)
{
    s32 loadArg[20];
    s32 v5;
    s32 oldHeap;
    mTunic = clothes;
    if (clothes < 0) return;
    s32 i = 0;
    s32 none = i;
    do {
        s32 model3 = (s32)((u8*)this + i * 40);
        ActorModel* actorModel = (ActorModel*)field<s32>(model3, 0x28);
        if (actorModel) {
            mTexture->removeModel(actorModel);
            field<s32>(model3, 0x28) = none;
        }
        i++;
        v5 = i;
    } while (v5 < 4);
    if (!heap) {
        oldHeap = 1;
    } else {
        oldHeap = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    new (loadArg) ModelLoadArg(sFlatLinkModelPaths[clothes]);
    field<u8>(loadArg, 0x35) = 0xFF;
    field<u8>(loadArg, 0x36) = 0xA;
    field<u8>(loadArg, 0x4C) = none;
    field<s32>(loadArg, 0x44) = (s32)heap;
    createModels(sModelResourceMgr->load((ModelLoadArg*)loadArg), false);
    ModelTexture* texture = mTexture;
    if (texture) {
        copy<3>((void*)texture->mClearColor, (void*)&sPlayerFrescoClearColor);
        texture->mClearColor[3] = 0.0f;
        u8 modelIndex = mModelIndex;
        ActorModel* model = mModels[modelIndex].mModel;
        if (model) mTexture->addModel(model, true);
        ActorModel* bowModel = mBowModel;
        if (bowModel) mTexture->addModel(bowModel, false);
        ActorModel* model2 = mModel;
        field<s32>(field<s32>(model2, 0x1E8), 0x0) = (u32)nngxGetPhysicalAddr((void*)mTexture->mRenderBuffer.mColorAddress) >> 3;
    }
    sead::Heap* heap2 = (sead::Heap*)oldHeap;
    if (oldHeap != 1) sHeapMgr->setCurrentHeap(heap2);
}

void PlayerFresco::updateBlinkAndScroll()
{
    sead::Vector3f ownMove2;
    sead::Vector3f move2;
    sead::Vector3f ownMove;
    f32 newScroll;
    f32 x;
    u8 modelIndex = mModelIndex;
    Animator* faceAnimator = mModels[modelIndex].mFaceAnimator;
    s32 blinkCounter = mBlinkCounter;
    AnimTrack* tracks = faceAnimator->mTracks;
    s32 v = (s32)(((s64)0x57619F1 * blinkCounter) >> 32);
    s32 blinkFrame = blinkCounter + (((v >> 5) - (v >> 0x1F)) * (-0x177) << 2);
    if (blinkFrame == 0x5A || blinkFrame == 0x258 || blinkFrame - 0x200 == 0xEE || blinkFrame - 0x3EE == 0xC2) {
        AnimRequest move(0, 0xA, false);
        faceAnimator->play(&move);
        faceAnimator->mTracks->mIsLoop = false;
        faceAnimator->mTracks->mSpeed = 1.0f;
        AnimTrack* tracks2 = faceAnimator->mTracks;
        if (tracks2->mFrame != 0.0f) {
            tracks2->mFrame = 0.0f;
            tracks2->mIsFrameSet = true;
        }
        faceAnimator->update();
    }
    PlayerObject* player = mPlayer;
    s32 isBlocked = 0;
    ownMove.setSub(player->mPosition, player->mPrevPosition);
    move2 = ownMove;
    ownMove2.setSub(move2, mPlayer->mMover->mPrevCarryMove);
    f32 x17 = ownMove2.x;
    f32 y = ownMove2.y;
    f32 z = ownMove2.z;
    if (__builtin_sqrtf(x17 * x17 + y * y + z * z) < 0.001f) {
        PlayerObject* player2 = mPlayer;
        f32 x18 = player2->mVelocity.x;
        f32 z2 = player2->mVelocity.z;
        if (0.0f < __builtin_sqrtf(x18 * x18 + z2 * z2)) {
            isBlocked = 1;
            if (faceAnimator->mTrackNum > 0 && (!tracks || tracks->mAnim == 1)) goto L82;
            u8 modelIndex2 = mModelIndex;
            Animator* faceAnimator2 = mModels[modelIndex2].mFaceAnimator;
            AnimRequest animRequest(1, 0xA, false);
            faceAnimator2->play(&animRequest);
            faceAnimator2->mTracks->mIsLoop = false;
            faceAnimator2->mTracks->mSpeed = 1.0f;
            AnimTrack* tracks3 = faceAnimator2->mTracks;
            if (tracks3->mFrame != 0.0f) {
                tracks3->mFrame = 0.0f;
                tracks3->mIsFrameSet = true;
            }
            faceAnimator2->update();
            goto L82;
        }
    }
    if (faceAnimator->mTrackNum > 0 && tracks->mAnim == 1) resetFace();
L82:;
    mIsBlocked = isBlocked;
    PlayerObject* player3 = mPlayer;
    f32 moveX = player3->mPosition.x - player3->mPrevPosition.x;
    f32 moveZ = player3->mPosition.z - player3->mPrevPosition.z;
    f32 scroll = mScroll;
    f32 distance = __builtin_sqrtf(moveX * moveX + moveZ * moveZ);
    if (!player3->mWallInfo.mIsFlipped) {
        newScroll = scroll - distance * 0.5f;
        mScroll = newScroll;
        if (!(newScroll <= 0.0f)) goto L99;
        newScroll += 1.0f;
    } else {
        newScroll = scroll + distance * 0.5f;
        mScroll = newScroll;
        if (newScroll < 1.0f) goto L99;
        newScroll -= 1.0f;
    }
    mScroll = newScroll;
L99:;
    s32 i = 0;
    for (;;) {
        H3dMaterialStates* materialStates = mModel->mMaterialStates;
        if ((u32)materialStates->mNum <= (u32)i) break;
        s32 v14 = i * 0x11;
        s32 material = (s32)((u8*)materialStates->mStates + v14 * 20);
        if (field<s32>(material, 0x148) != 0) {
            s32 v16 = field<s32>(material, 0x114);
            field<f32>(material, 0x110) = newScroll;
            field<s32>(material, 0x114) = v16;
        }
        i++;
    }
    mBlinkCounter++;
}

void PlayerFresco::createModels(ModelResource* resource, bool isSecond)
{
    s32 ba0e8[25];
    s32 modelCreateArg[15];
    s32 first = isSecond ? 2 : 0;
    ModelData* modelData = resource->findModel("FlatLinkSide");
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelData = modelData;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 1;
    ((ModelCreateArg*)modelCreateArg)->mName.mStringTop = "FlatLinkSide";
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 1;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 1;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)modelCreateArg));
    s32 v4 = (s32)((u8*)this + first * 40);
    field<s32>(v4, 0x28) = (s32)actorModel;
    actorModel->mFlags |= 1;
    s32 slot3Index = sLightMgr->getSlot3Index();
    ((ActorModel*)field<s32>(v4, 0x28))->setLightSet((u16)slot3Index, false, false);
    field<s32>(v4, 0x2C) = (s32)new Animator(3, "\227\240\225\140\211\346\203\130\203\120\203\213\203\136\203\213side" /* 裏描画スケルタルside */, 1);
    AnimData* animData = resource->findAnim("FlatLinkSide_walk", 0);
    ((Animator*)field<s32>(v4, 0x2C))->setResource(0, animData);
    AnimData* animData2 = resource->findAnim("FlatLinkSide_ArrowShoot", 0);
    ((Animator*)field<s32>(v4, 0x2C))->setResource(1, animData2);
    AnimData* animData3 = resource->findAnim("FlatLinkSide_ArrowWalk", 0);
    ((Animator*)field<s32>(v4, 0x2C))->setResource(2, animData3);
    ((Animator*)field<s32>(v4, 0x2C))->createBuffers(-1, -1, (ActorModel*)field<s32>(v4, 0x28));
    AnimRequest animRequest(0, 0xA, false);
    ((Animator*)field<s32>(v4, 0x2C))->play(&animRequest);
    field<s32>(v4, 0x30) = (s32)new Animator(1, "\227\240\225\140\211\346\203\175\203\145\203\212\203\101\203\213side" /* 裏描画マテリアルside */, 1);
    AnimData* animData4 = resource->findAnim("FlatLinkSide_linevibrate", 1);
    ((Animator*)field<s32>(v4, 0x30))->setResource(0, animData4);
    ((Animator*)field<s32>(v4, 0x30))->createBuffers(-1, -1, (ActorModel*)field<s32>(v4, 0x28));
    AnimRequest animRequest2(0, 0xA, false);
    ((Animator*)field<s32>(v4, 0x30))->play(&animRequest2);
    field<s32>(v4, 0x34) = (s32)new Animator(2, "\227\240\225\140\211\346Eye\203\175\203\145\203\212\203\101\203\213side" /* 裏描画Eyeマテリアルside */, 1);
    AnimData* animData5 = resource->findAnim("FlatLinkSide_eyeclose", 1);
    ((Animator*)field<s32>(v4, 0x34))->setResource(0, animData5);
    AnimData* animData6 = resource->findAnim("FlatLinkSide_eyesurprise", 1);
    ((Animator*)field<s32>(v4, 0x34))->setResource(1, animData6);
    ((Animator*)field<s32>(v4, 0x34))->createBuffers(-1, -1, (ActorModel*)field<s32>(v4, 0x28));
    new ((void*)((s32)ba0e8 + 8)) AnimRequest(0, 0xA, false);
    ((Animator*)field<s32>(v4, 0x34))->play((AnimRequest*)((s32)ba0e8 + 8));
    field<f32>(field<s32>(field<s32>(v4, 0x34), 0x14), 0x10) = 0.0f;
    s32 v32 = field<s32>(field<s32>(v4, 0x34), 0x14);
    if (field<f32>(v32, 0x8) != 0.0f) {
        field<f32>(v32, 0x8) = 0.0f;
        field<u8>(v32, 0x26) = 1;
    }
    field<s32>(v4, 0x38) = ((ActorModel*)field<s32>(v4, 0x28))->findMesh("mdl_FlatLink_hintglass");
    field<s32>(v4, 0x3C) = ((ActorModel*)field<s32>(v4, 0x28))->findMesh("mdl_FlatLink_ringR");
    field<s32>(v4, 0x40) = ((ActorModel*)field<s32>(v4, 0x28))->findMesh("mdl_FlatLink_ringL");
    field<s32>(v4, 0x44) = ((ActorModel*)field<s32>(v4, 0x28))->findMesh("mdl_FlatLink_kandelaar");
    field<s32>(v4, 0x48) = ((ActorModel*)field<s32>(v4, 0x28))->findJoint("kandelaar");
    field<s32>(v4, 0x4C) = ((ActorModel*)field<s32>(v4, 0x28))->findJoint("armR");
    ModelData* modelData2 = resource->findModel("FlatLinkFront");
    new (ba0e8) sead::SafeString((const char*)data_006C57E0);
    field<s32>(ba0e8, 0x10) = (s32)modelData2;
    field<s32>(ba0e8, 0x14) = 0;
    new ((void*)((s32)ba0e8 + 8)) sead::SafeString((const char*)data_006C57E0);
    field<s32>(ba0e8, 0x34) = 0;
    field<u8>(ba0e8, 0x38) = 1;
    field<s32>(ba0e8, 0x30) = 0;
    field<s32>(ba0e8, 0x20) = 0;
    field<s32>(ba0e8, 0x24) = 0;
    field<s32>(ba0e8, 0x2C) = 0;
    field<u8>(ba0e8, 0x1C) = 1;
    field<s32>(ba0e8, 0xC) = (s32)"FlatLinkFront";
    field<s32>(ba0e8, 0x28) = 0;
    field<u8>(ba0e8, 0x39) = 0xC4;
    field<s32>(ba0e8, 0x18) = 1;
    field<u8>(ba0e8, 0x1D) = 1;
    ActorModel* actorModel2 = createActorModel((ModelCreateArg*)ba0e8);
    field<s32>(v4, 0x50) = (s32)actorModel2;
    actorModel2->mFlags |= 1;
    s32 slot3Index2 = sLightMgr->getSlot3Index();
    ((ActorModel*)field<s32>(v4, 0x50))->setLightSet((u16)slot3Index2, false, false);
    void* p4 = operator new(0xA8);
    void* p5 = p4;
    if (p5) {
        new (p5) Animator(1, "\227\240\225\140\211\346\203\130\203\120\203\213\203\136\203\213front" /* 裏描画スケルタルfront */, 1);
        p4 = p5;
    }
    field<s32>(v4, 0x54) = (s32)p4;
    AnimData* animData7 = resource->findAnim("FlatLinkFront_walk", 0);
    ((Animator*)field<s32>(v4, 0x54))->setResource(0, animData7);
    ((Animator*)field<s32>(v4, 0x54))->createBuffers(-1, -1, (ActorModel*)field<s32>(v4, 0x50));
    AnimRequest animRequest3(0, 0xA, false);
    ((Animator*)field<s32>(v4, 0x54))->play(&animRequest3);
    field<s32>(v4, 0x58) = (s32)new Animator(1, "\227\240\225\140\211\346\203\175\203\145\203\212\203\101\203\213front" /* 裏描画マテリアルfront */, 1);
    AnimData* animData8 = resource->findAnim("FlatLinkFront_linevibrate", 1);
    ((Animator*)field<s32>(v4, 0x58))->setResource(0, animData8);
    ((Animator*)field<s32>(v4, 0x58))->createBuffers(-1, -1, (ActorModel*)field<s32>(v4, 0x50));
    AnimRequest animRequest4(0, 0xA, false);
    ((Animator*)field<s32>(v4, 0x58))->play(&animRequest4);
    field<s32>(v4, 0x5C) = (s32)new Animator(2, "\227\240\225\140\211\346Eye\203\175\203\145\203\212\203\101\203\213front" /* 裏描画Eyeマテリアルfront */, 1);
    AnimData* animData9 = resource->findAnim("FlatLinkFront_eyeclose", 1);
    ((Animator*)field<s32>(v4, 0x5C))->setResource(0, animData9);
    AnimData* animData10 = resource->findAnim("FlatLinkFront_eyesurprise", 1);
    ((Animator*)field<s32>(v4, 0x5C))->setResource(1, animData10);
    ((Animator*)field<s32>(v4, 0x5C))->createBuffers(-1, -1, (ActorModel*)field<s32>(v4, 0x50));
    AnimRequest animRequest5(0, 0xA, false);
    ((Animator*)field<s32>(v4, 0x5C))->play(&animRequest5);
    field<f32>(field<s32>(field<s32>(v4, 0x5C), 0x14), 0x10) = 0.0f;
    s32 v64 = field<s32>(field<s32>(v4, 0x5C), 0x14);
    if (field<f32>(v64, 0x8) != 0.0f) {
        field<f32>(v64, 0x8) = 0.0f;
        field<u8>(v64, 0x26) = 1;
    }
    field<s32>(v4, 0x60) = ((ActorModel*)field<s32>(v4, 0x50))->findMesh("mdl_FlatLink_hintglass");
    field<s32>(v4, 0x64) = ((ActorModel*)field<s32>(v4, 0x50))->findMesh("mdl_FlatLink_ringL");
    field<s32>(v4, 0x68) = ((ActorModel*)field<s32>(v4, 0x50))->findMesh("mdl_FlatLink_ringR");
    field<s32>(v4, 0x6C) = ((ActorModel*)field<s32>(v4, 0x50))->findMesh("mdl_FlatLink_kandelaar");
    field<s32>(v4, 0x70) = ((ActorModel*)field<s32>(v4, 0x50))->findJoint("kandelaar");
    field<s32>(v4, 0x74) = ((ActorModel*)field<s32>(v4, 0x50))->findJoint("armR");
}

void PlayerFresco::updateAnim(s32 modelIndex, s16 state, f32 speed)
{
    Animator* bodyAnimator;
    s16 state2 = mState;
    mState = state;
    u8 modelIndex2 = mModelIndex;
    s32 isStateNew = state2 != state ? 1 : 0;
    s32 firstModel = modelIndex2 < 2 ? 0 : 2;
    if (modelIndex == 0 || modelIndex == 2) {
        if (state == 0xAB) {
            if (isStateNew != 0) {
                AnimRequest request(2, 0xA, false);
                s32 v3 = (s32)((u8*)this + firstModel * 40);
                ((Animator*)field<s32>(v3, 0x2C))->play(&request);
                ((Animator*)field<s32>(v3, 0x2C))->setFrame(0.0f, 1.0f);
                s32 arrowMesh = mArrowMesh;
                if (arrowMesh != -1) mBowModel->setMeshVisible(true, arrowMesh);
            }
            bodyAnimator = mModels[firstModel].mBodyAnimator;
        } else {
            if (state == 0xAC) {
                if (isStateNew != 0) {
                    AnimRequest request2(1, 0xA, false);
                    s32 v9 = (s32)((u8*)this + firstModel * 40);
                    ((Animator*)field<s32>(v9, 0x2C))->play(&request2);
                    ((Animator*)field<s32>(v9, 0x2C))->setFrame(0.0f, 1.0f);
                    mBowShootAnimator->setFrame(0.0f, 0.0f);
                    s32 arrowMesh2 = mArrowMesh;
                    if (arrowMesh2 != -1) mBowModel->setMeshVisible(true, arrowMesh2);
                }
                mBowShootAnimator->mTracks->mSpeed = 1.0f;
                f32* track = &mBowShootAnimator->mTracks->mFrame;
                bool isFramePassed = AnimTrack::isFramePassed(4.0f, *track, track[1], track[3]);
                if (!isFramePassed) goto L1B;
                s32 arrowMesh3 = mArrowMesh;
                if (arrowMesh3 == -1) goto L1B;
                mBowModel->setMeshVisible(false, arrowMesh3);
                goto L1B;
            }
            if (isStateNew != 0 && (state2 == 0xAB || state2 == 0xAC)) {
                AnimRequest request3(0, 0xA, false);
                mModels[firstModel].mBodyAnimator->play(&request3);
            }
            bodyAnimator = mModels[firstModel].mBodyAnimator;
        }
        bodyAnimator->mTracks->mSpeed = speed;
        mBowShootAnimator->setFrame(0.0f, 0.0f);
    } else {
        mModels[firstModel + 1].mBodyAnimator->mTracks->mSpeed = speed * 0.75f;
    }
L1B:;
    s32 v22 = (s32)((u8*)this + modelIndex * 40);
    ((Animator*)field<s32>(v22, 0x2C))->update();
    ((Animator*)field<s32>(v22, 0x2C))->apply((ActorModel*)field<s32>(v22, 0x28), 0);
    ((ActorModel*)field<s32>(v22, 0x28))->updateMatrix();
    playStepSound(modelIndex, state);
}

f32 PlayerFresco::getNormalMapFrame(s32* actorId, s32 attribute)
{
    f32 frame;
    StageLocation* stageLocation = &sStageMgr->mLocation;
    Actor* actor = sActorMgr->mTable.findById(*actorId);
    if (actor) {
        s32 actorId2 = actor->getActorId();
        if (cActorId_MassBlockColorBlue == actorId2 || cActorId_MassBlockColorRed == actorId2 || cActorId_MapBlock == actorId2 || cActorId_EnemyHagureShield == actorId2) {
            frame = 4.0f;
            return frame;
        }
    }
    s32 material = (u32)(attribute & 0x7E0) >> 5;
    if (material == 5 || material == 0x17) {
        frame = 0.0f;
    } else {
        Course course = stageLocation->mCourse;
        frame = 1.0f;
        if (course != cCourse_DungeonWind) {
            if (course >= cCourse_DungeonWind) {
                if (course != cCourse_DungeonHera && course != cCourse_DungeonCastle && course != cCourse_DungeonSand && course != cCourse_AttractionLight) goto L3A;
            } else if (course != cCourse_FieldLight && course != cCourse_IndoorLight && course != cCourse_CaveLight && course != cCourse_DungeonEast) {
                goto L3A;
            }
        }
        if ((attribute & 0x7E0) == 32) return frame;
    L3A:;
        switch (course) {
        case cCourse_FieldLight: case cCourse_IndoorLight: case cCourse_CaveLight: case cCourse_Dummy7: case cCourse_CrossBattle: case cCourse_Demo: case cCourse_DungeonEast: case cCourse_DungeonWind: case cCourse_DungeonHera: case cCourse_DungeonCastle: case cCourse_DungeonSand: case cCourse_AttractionLight:
            break;
        case cCourse_FieldDark: case cCourse_IndoorDark: case cCourse_CaveDark: case cCourse_DungeonDark: case cCourse_DungeonWater: case cCourse_DungeonDokuro: case cCourse_DungeonHagure: case cCourse_DungeonIce: case cCourse_DungeonKame: case cCourse_DungeonGanon: case cCourse_DungeonBoss: case cCourse_AttractionDark: case cCourse_EnemyAttackS: case cCourse_EnemyAttackM: case cCourse_EnemyAttackL:
            if ((attribute & 0x7E0) != 32) {
                if ((attribute & 0x7E0) == 64) frame = 3.0f;
                return frame;
            }
            frame = 2.0f;
            break;
        default:
            return frame;
        }
    }
    return frame;
}

// Kind 0 walks, 1 stands; once the tunic of the current dungeon is on, the second pair of models is used.
void PlayerFresco::setModel(s32 kind)
{
    s32 firstModel = 0;
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_DungeonWater || course == cCourse_DungeonGanon) {
        s32 tunicItem = mPlayer->mItems.mLevels[31];
        if (tunicItem == 3) {
            if ((u8)mTunic != 0) goto L16;
        } else if (tunicItem != 4 || (u8)mTunic != 1) {
            goto L16;
        }
        firstModel = 2;
    }
L16:;
    s32 modelIndex_ = (u8)(firstModel + kind);
    mModelIndex = modelIndex_;
    if (modelIndex_ == kind) return;
    resetFace();
}

void PlayerFresco::playStepSound(s32 modelIndex, s32 state)
{
    s32 side;
    s32 track;
    f32 frame;
    f32 prevFrame;
    f32 endFrame;
    if (!mIsBlocked) {
        if (modelIndex != 0) {
            if (modelIndex != 1) {
                if (modelIndex == 2) goto L1E;
                if (modelIndex != 3) return;
            }
            s32 front = (s32)((u8*)this + modelIndex * 40);
            s32 track3 = field<s32>(field<s32>(front, 0x2C), 0x14) + 8;
            if (AnimTrack::isFramePassed(9.0f, field<f32>(track3, 0x0), field<f32>(track3, 0x4), field<f32>(track3, 0xC))) goto L57;
            s32 track4 = field<s32>(field<s32>(front, 0x2C), 0x14) + 8;
            if (!AnimTrack::isFramePassed(0.0f, field<f32>(track4, 0x0), field<f32>(track4, 0x4), field<f32>(track4, 0xC))) return;
            goto L57;
        }
    L1E:;
        side = (s32)((u8*)this + modelIndex * 40);
        track = field<s32>(field<s32>(side, 0x2C), 0x14) + 8;
        frame = field<f32>(track, 0x0);
        prevFrame = field<f32>(track, 0x4);
        endFrame = field<f32>(track, 0xC);
        if (state == 0xAB) {
            if (!AnimTrack::isFramePassed(9.0f, frame, prevFrame, endFrame)) {
                s32 track2 = field<s32>(field<s32>(side, 0x2C), 0x14) + 8;
                if (!AnimTrack::isFramePassed(0.0f, field<f32>(track2, 0x0), field<f32>(track2, 0x4), field<f32>(track2, 0xC))) return;
            }
        } else if (!AnimTrack::isFramePassed(9.0f, frame, prevFrame, endFrame)) {
            s32 track5 = field<s32>(field<s32>(side, 0x2C), 0x14) + 8;
            if (!AnimTrack::isFramePassed(0.0f, field<f32>(track5, 0x0), field<f32>(track5, 0x4), field<f32>(track5, 0xC))) return;
        }
    L57:;
        sSoundMgr->playWallFootstep(mModels[modelIndex].mBodyAnimator->mTracks->mSpeed);
    }
}

void PlayerFresco::updateModelParts(PlayerFrescoModel* model, bool isFlipped)
{
    sead::Vector3f move;
    s32 goalAngle2;
    sead::Vector3f vector;
    s32 goalAngle;
    ActorModel* model3;
    s32 ringMesh;
    s32 v10;
    f32 x;
    f32 y;
    f32 z;
    s32* i = NULL;
    s32* p = i;
    do {
        s32 other = (s32)((u8*)this + (s32)i * 40);
        s32 otherModel = field<s32>(other, 0x28);
        if (otherModel != 0) {
            s32 v3 = field<s32>(other, 0x48);
            s32 v4 = field<s32>(field<s32>(otherModel, 0x24), 0xC);
            field<s32>(v4, v3 * 64) &= ~16;
            model->mModel->mJointCallback = (JointCallback*)p;
        }
        i = (s32*)((u8*)i + 0x1);
    } while ((s32)i < 4);
    if (model) {
        mTexture->clearModels();
        mTexture->addModel(model->mModel, true);
        model->mModel->setMeshVisible(mPlayer->mStateMgr->mIsUsingHintGlasses, model->mHintGlassesMesh);
        ActorModel* model2 = model->mModel;
        s32 flippedRingMesh = model->mFlippedRingMesh;
        if (!isFlipped) {
            model2->setMeshVisible(true, flippedRingMesh);
            model3 = model->mModel;
            ringMesh = model->mRingMesh;
            v10 = 0;
        } else {
            model2->setMeshVisible(false, flippedRingMesh);
            model3 = model->mModel;
            ringMesh = model->mRingMesh;
            v10 = 1;
        }
        model3->setMeshVisible(v10, ringMesh);
        bool v15 = mPlayer->mStateMgr->hasKandelaarOut();
        model->mModel->setMeshVisible(v15, model->mKandelaarMesh);
        if (!mPlayer->mStateMgr->hasKandelaarOut()) {
            i = NULL;
            mKandelaarAngle = (s32)i;
            mKandelaarAngleVelocity = (s32)i;
            mKandelaarPosition.x = 0.0f;
            mKandelaarPosition.y = 0.0f;
            mKandelaarPosition.z = 0.0f;
            mPrevKandelaarPosition.x = 0.0f;
            mPrevKandelaarPosition.y = 0.0f;
            mPrevKandelaarPosition.z = 0.0f;
        } else {
            H3dBoneTransform* h3dBoneTransform = &model->mModel->mSkeletonState->mTransforms[model->mKandelaarBone];
            h3dBoneTransform->mFlags |= 16;
            model->mModel->mJointCallback = &mKandelaarCallback;
            mKandelaarCallback.mJoint = model->mKandelaarBone;
            vector.setSub(mKandelaarPosition, mPrevKandelaarPosition);
            f32 x5 = vector.x;
            y = vector.y;
            z = vector.z;
            move.x = x5;
            move.y = y;
            move.z = z;
            goalAngle2 = 0;
            if (x5 != 0.0f || y != 0.0f || z != 0.0f) {
                rotateY(&move, -mPlayer->mAngle);
                f32 x10 = move.y + 0.25f;
                f32 z2 = move.z;
                if (x10 == 0.0f && z2 == 0.0f) {
                    goalAngle = 0;
                } else if (!(x10 >= 0.0f)) {
                    if (!(z2 >= 0.0f)) {
                        if (!(x10 <= z2)) {
                            goalAngle = (s32)(s32)0xC0000000 - atanTable(x10 / z2);
                        } else {
                            goalAngle = atanTable(z2 / x10) + (s32)(s32)0x80000000;
                        }
                    } else if (!(-x10 >= z2)) {
                        goalAngle = atanTable(-x10 / z2) + 0x40000000;
                    } else {
                        goalAngle = (s32)(s32)0x80000000 - atanTable(z2 / -x10);
                    }
                } else if (!(z2 >= 0.0f)) {
                    if (!(x10 >= -z2)) {
                        goalAngle = atanTable(x10 / -z2) + (s32)(s32)0xC0000000;
                    } else {
                        goalAngle = -atanTable(-z2 / x10);
                    }
                } else if (!(x10 >= z2)) {
                    goalAngle = 0x40000000 - atanTable(x10 / z2);
                } else {
                    goalAngle = atanTable(z2 / x10);
                }
                goalAngle2 = goalAngle;
            }
            i = &mKandelaarAngle;
            ((SpringAngle*)i)->update(&goalAngle2, 0.1f, 0.9f);
        }
        ActorModel* bowModel = mBowModel;
        if (bowModel) {
            s16 state = mState;
            if (state == 0xAB || state == 0xAC) mTexture->addModel(bowModel, false);
            ActorModel* bowModel2 = mBowModel;
            bowModel2->mFlags |= 0x40000000;
            u8 modelIndex = mModelIndex;
            s32 shownModel = (s32)((u8*)this + modelIndex * 40);
            s32 bone = field<s32>(shownModel, 0x4C);
            copyMatrix(&bowModel2->mMatrix, (sead::Matrix34f*)(field<s32>(field<s32>(field<s32>(shownModel, 0x28), 0x24), 0x14) + bone * 0x30));
            mBowModel->updateMatrix();
            mBowStringAnimator->update();
            mBowStringAnimator->apply(mBowModel, 0);
        }
    }
}

void PlayerFresco::loadSecondModel()
{
    s32 loadArg[20];
    s32 nextTunic2;
    mNextTunic = -1;
    mModels[2].mModel = NULL;
    mModels[2].mBodyAnimator = NULL;
    mModels[2].mLineAnimator = NULL;
    mModels[3].mModel = NULL;
    mModels[3].mBodyAnimator = NULL;
    mModels[3].mLineAnimator = NULL;
    Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_DungeonWater || course == cCourse_DungeonGanon) {
        s8 tunic = mTunic;
        if (tunic == 0) {
            nextTunic2 = 1;
        } else {
            if (tunic != 1) goto L1A;
            nextTunic2 = 2;
        }
        mNextTunic = nextTunic2;
    L1A:;
        s8 nextTunic = mNextTunic;
        if (nextTunic != -1) {
            new (loadArg) ModelLoadArg(sFlatLinkModelPaths[nextTunic]);
            field<u8>(loadArg, 0x35) = -1;
            field<u8>(loadArg, 0x36) = 0xA;
            field<u8>(loadArg, 0x4C) = 0;
            createModels(sModelResourceMgr->load((ModelLoadArg*)loadArg), true);
        }
    }
}

void PlayerFresco::updateModel(WallTraceArg* arg, s16 state, bool isFlipped, f32 speed, s32 attribute)
{
    arg->unk64 = 0;
    arg->mModel = mModel;
    mModel->setTextureScaleU(isFlipped ? 1.0f : -1.0f);
    mModel->setTextureOffsetU(!isFlipped ? 1.0f : 0.0f);
    f32 animSpeed = 1.0f;
    if (speed <= 0.005f) {
        animSpeed = 0.0f;
    } else if (!(speed >= 0.04f)) {
        animSpeed = 1.0f * (speed - 0.005f) / 0.035f + 0.0f;
    }
    u8 modelIndex = mModelIndex;
    if (mModels[modelIndex].mModel) {
        mPrevKandelaarPosition = mKandelaarPosition;
        u8 modelIndex2 = mModelIndex;
        ActorModel* model = mModels[modelIndex2].mModel;
        model->mFlags |= 0x40000000;
        model->mMatrix.m[0][0] = arg->mAxes.m[0][0];
        model->mMatrix.m[0][1] = arg->mAxes.m[1][0];
        model->mMatrix.m[0][2] = arg->mAxes.m[2][0];
        model->mMatrix.m[0][3] = arg->mPosition.x;
        model->mMatrix.m[1][0] = arg->mAxes.m[0][1];
        model->mMatrix.m[1][1] = arg->mAxes.m[1][1];
        model->mMatrix.m[1][2] = arg->mAxes.m[2][1];
        model->mMatrix.m[1][3] = arg->mPosition.y;
        model->mMatrix.m[2][0] = arg->mAxes.m[0][2];
        model->mMatrix.m[2][1] = arg->mAxes.m[1][2];
        model->mMatrix.m[2][2] = arg->mAxes.m[2][2];
        model->mMatrix.m[2][3] = arg->mPosition.z;
        updateAnim(mModelIndex, state, animSpeed);
        u8 modelIndex3 = mModelIndex;
        mModels[modelIndex3].mLineAnimator->mTracks->mSpeed = 1.0f;
        u8 modelIndex4 = mModelIndex;
        mModels[modelIndex4].mLineAnimator->update();
        u8 modelIndex5 = mModelIndex;
        s32 shownModel = (s32)((u8*)this + modelIndex5 * 40);
        ((Animator*)field<s32>(shownModel, 0x30))->apply((ActorModel*)field<s32>(shownModel, 0x28), 0);
        u8 modelIndex6 = mModelIndex;
        mModels[modelIndex6].mFaceAnimator->update();
        u8 modelIndex7 = mModelIndex;
        s32 shownModel2 = (s32)((u8*)this + modelIndex7 * 40);
        ((Animator*)field<s32>(shownModel2, 0x34))->apply((ActorModel*)field<s32>(shownModel2, 0x28), 0);
        u8 modelIndex8 = mModelIndex;
        updateModelParts(&mModels[modelIndex8], isFlipped);
    }
    if (!mModel) return;
    f32 normalMapFrame3 = getNormalMapFrame(arg->mActorId, attribute);
    mNormalMapAnimator->mTracks->mIsLoop = false;
    mNormalMapAnimator->mTracks->mSpeed = 0.0f;
    AnimTrack* tracks = mNormalMapAnimator->mTracks;
    if (tracks->mFrame != normalMapFrame3) {
        tracks->mFrame = normalMapFrame3;
        tracks->mIsFrameSet = true;
    }
    mNormalMapAnimator->update();
    mNormalMapAnimator->apply(mModel, 0);
}

void PlayerFresco::resetFace()
{
    u8 modelIndex = mModelIndex;
    Animator* faceAnimator = mModels[modelIndex].mFaceAnimator;
    AnimRequest request(0, 0xA, false);
    faceAnimator->play(&request);
    faceAnimator->mTracks->mIsLoop = false;
    faceAnimator->mTracks->mSpeed = 0.0f;
    AnimTrack* tracks = faceAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    faceAnimator->update();
    mBlinkCounter = 0;
}

void PlayerPart::setVisible(bool isVisible)
{
    mModel->setVisible(isVisible);
}

void PlayerPart::setLightSet(s32 lightSet)
{
    ActorModel* model = mModel;
    if (!model) return;
    model->setLightSet(lightSet, false, false);
}

void PlayerPart::setGroundMaterial(s32 material, s32 kind)
{
    mModel->setGroundMaterial(material);
    mModel->setGroundKind(kind);
}

void PlayerItemSlot::initialize(PlayerObject* player, s8 index)
{
    s32 item;
    if (index != 0) {
        item = -1;
        if (index != 1) {
            if (index != 2) goto L9;
            item = 8;
        }
    } else {
        item = 0;
    }
    mItem = item;
L9:;
    mPlayer = player;
    mIndex = index;
}

void PlayerItemSlot::dropLostItem()
{
    if (mPlayer->mItems.getLevel((ItemId)mItem) == 0) mItem = 0xFF;
}

void PlayerItemSlot::update()
{
    s8 nextItem = mNextItem;
    if (nextItem != -2) {
        if (nextItem != -1) {
            s8 index = mIndex;
            if (index == 0) {
                if (nextItem != 0) goto L39;
            } else {
                if (index != 1 && index != 2) goto L39;
                switch (nextItem) {
                case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22:
                    break;
                case 0: default:
                    goto L39;
                }
            }
            PlayerObject* player = mPlayer;
            if (player) {
                PlayerItemSlot* playerItemSlot = player->findItemSlot((ItemId)nextItem);
                if (playerItemSlot && this != playerItemSlot && unk8 == 0 && unk9 == 0) goto L39;
            }
        }
        mItem = (u8)mNextItem;
    L39:;
        mNextItem = 0xFE;
        unk8 = 0;
        unk9 = 0;
    }
}

void PlayerItemSlot::setItem(ItemId item, bool a2, bool a3)
{
    s32 isElsewhere;
    PlayerObject* player = mPlayer;
    switch (player->mStateMgr->mState - 0x4D) {
    case 0: case 1: case 2: case 3: case 5:
        break;
    case 4: default:
        if (!a3 && item != (ItemId)-1) {
            s8 index = mIndex;
            if (index == 0) {
                if (item != 0) break;
            } else {
                if (index != 1 && index != 2) break;
                switch (item) {
                case cItem_Shield: case cItem_Bomb: case cItem_Boomerang: case cItem_Bow: case cItem_BowLight: case cItem_Hammer: case cItem_SandRod: case cItem_FireRod: case cItem_IceRod: case cItem_TornadeRod: case cItem_HookShot: case cItem_Kandelaar: case cItem_InsectNet: case cItem_HintGlasses: case cItem_Bell: case cItem_EscapeFruit: case cItem_StopFruit: case cItem_Bottle0: case cItem_Bottle1: case cItem_Bottle2: case cItem_Bottle3: case cItem_Bottle4:
                    break;
                case cItem_Sword: default:
                    return;
                }
            }
            PlayerObject* playerObject = player;
            PlayerItemSlot* playerItemSlot = NULL;
            if ((s32)playerObject != (s32)playerItemSlot) {
                PlayerItemSlot* playerItemSlot2 = player->findItemSlot(item);
                playerObject = (PlayerObject*)playerItemSlot2;
                playerItemSlot = NULL;
                if ((s32)playerObject != (s32)playerItemSlot) {
                    playerObject = (PlayerObject*)this;
                    playerItemSlot = playerItemSlot2;
                    if ((s32)playerObject != (s32)playerItemSlot) {
                        isElsewhere = 1;
                        goto L41;
                    }
                }
            }
            isElsewhere = 0;
        L41:;
            player = (PlayerObject*)(isElsewhere & ~a2);
            if (player) break;
        }
        unk8 = a2;
        unk9 = a3;
        mNextItem = item;
        return;
    }
}

PlayerItemSlot::PlayerItemSlot()
{
    mPlayer = NULL;
    mIndex = -1;
    mItem = -1;
    mNextItem = 0xFE;
    mCanUse = false;
    unk8 = 0;
    unk9 = 0;
}

void FissureModel::executeSleep()
{

}

FissureModel::FissureModel(PlayerModelResources* resources)
{
    AnimRequest animRequest;
    s32 modelCreateArg[15];
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mAnimator = NULL;
    mFrames = 0;
    mDuration = 0;
    mRate = 1.0f;
    mIsPaused = false;
    H3dModel* models = resources->mModels[2];
    s32 resource = field<s32>(models, 0x0);
    new (((ModelCreateArg*)modelCreateArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)modelCreateArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)modelCreateArg)->mModelData = (ModelData*)models;
    ((ModelCreateArg*)modelCreateArg)->mSource = NULL;
    ((ModelCreateArg*)modelCreateArg)->mSharesMaterials = true;
    ((ModelCreateArg*)modelCreateArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)modelCreateArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk2C = 0;
    ((ModelCreateArg*)modelCreateArg)->unk39 = 0xC4;
    ((ModelCreateArg*)modelCreateArg)->unk1D = 1;
    ((ModelCreateArg*)modelCreateArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)modelCreateArg)->unk28 = 0;
    ((ModelCreateArg*)modelCreateArg)->mFlags = 1;
    ((ModelCreateArg*)modelCreateArg)->mModelKind = 1;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)modelCreateArg));
    mModel = actorModel;
    s32 v3 = actorModel->mFlags | 0x90000;
    actorModel->mFlags = v3;
    mModel->mFlags = v3 | 1;
    mModel->setVisible(false);
    mAnimator = new Animator(1, "SlitImage", 1);
    mAnimator->setResource(0, field<s32>(resource, 0xD4) != 0 ? (AnimData*)field<s32>(field<s32>(resource, 0xDC), 0x0) : NULL);
    mAnimator->createBuffers(-1, -1, mModel);
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mTrackNum = 1;
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(0, "cState_Sleep", &FissureModel::enterSleep, &FissureModel::executeSleep, NULL);
    mStateMachine.registerState(1, "cState_FadeIn", &FissureModel::enterFadeIn, &FissureModel::executeFadeIn, NULL);
    mStateMachine.registerState(2, "cState_Active", &FissureModel::enterActive, &FissureModel::executeActive, NULL);
    mStateMachine.registerState(3, "cState_FadeOut", &FissureModel::enterFadeOut, &FissureModel::executeFadeOut, NULL);
    ((StateMachine<FissureModel>*)this)->change(0);
    Animator* animator7 = mAnimator;
    f32 endFrame = animator7->mTracks->mEndFrame;
    f32 randomFrame = sPadMgr->mRandom.getF32() * endFrame;
    s32 startFrame = toInt(randomFrame);
    if ((f32)startFrame != randomFrame && 0.0f <= randomFrame) startFrame++;
    AnimTrack* tracks = animator7->mTracks;
    f32 x22 = (f32)startFrame;
    if (tracks->mFrame != x22) {
        tracks->mFrame = x22;
        tracks->mIsFrameSet = true;
    }
}

bool RoomChangeEvent::requestByMenu()
{
    EventMgr* sEventMgr2 = sEventMgr;
    if (!sEventMgr2 || !sEventMgr2->request(this, false)) return false;
    mKind = cRoomChangeKind_Menu;
    return true;
}

bool RoomChangeEvent::requestFloorScaled(RoomExit* exit)
{
    mCanInterrupt = false;
    EventMgr* sEventMgr2 = sEventMgr;
    if (!sEventMgr2 || !sEventMgr2->request(this, false)) return false;
    mKind = cRoomChangeKind_FloorScaled;
    mPrevRoom = mRoom;
    s16 room = exit->mRoom;
    mRoom = room;
    MapMgr* sMapMgr2 = sMapMgr;
    if (sMapMgr2) sMapMgr2->mRooms->enterRoom(room, true);
    return true;
}

void ModelTexture::removeModel(ActorModel* model)
{
    s32 i;
    void** ptrs2;
    s32 ptrNum = mModels.mPtrNum;
    if (ptrNum <= 0) {
        i = 0;
    } else {
        i = ptrNum & 1;
        s32 j = 0;
        if (i > 0) {
            void** ptrs = mModels.mPtrs;
            while ((s32)ptrs[j] != (s32)model) {
                j++;
                if (i <= j) goto L14;
            }
            i = j;
            goto L20;
        }
    }
L14:;
    if (i >= ptrNum) goto L26;
    ptrs2 = mModels.mPtrs;
    for (;;) {
        if ((s32)ptrs2[i] == (s32)model) goto L20;
        if ((s32)ptrs2[i + 1] == (s32)model) break;
        i += 2;
        if (ptrNum <= i) goto L26;
    }
    i++;
L20:;
    if (i >= 0 && ptrNum >= i) mModels.erase(i, 1);
L26:;
    if (mMainModel == model) {
        void* ptrNum2 = (void*)mModels.mPtrNum;
        void* p = ptrNum2;
        if (p) ptrNum2 = p ? *mModels.mPtrs : NULL;
        mMainModel = (ActorModel*)ptrNum2;
    }
}

void PlayerInput::update(PlayerWallInfo* wallInfo)
{
    s32 b1028;
    s32 b28;
    s32 padAngle;
    sead::Vector2f stick;
    s32 slant;
    s32 newAngle;
    s32 stickLockTimer = mStickLockTimer;
    if (stickLockTimer != 0) mStickLockTimer = stickLockTimer - 1;
    s32 stickReturnTimer = mStickReturnTimer;
    if (stickReturnTimer != 0) mStickReturnTimer = stickReturnTimer - 1;
    mWallMove = 0.0f;
    padAngle = 0;
    s32 v = bits(wallInfo->mScale);
    sead::Vector2f* vector2f = &mPad->mLeftStick;
    f32 stickX = vector2f->x + mAddedStick.x;
    f32 x2 = vector2f->y + mAddedStick.y;
    stick.x = stickX;
    stick.y = x2;
    if (v == 0x3F800000) {
        readStick(&stick, &mStickPower, &mStickAngle, &padAngle);
        return;
    }
    mStickPower = 0.0f;
    if (stickX != 0.0f) {
        readStick(&stick, &mStickPower, &mStickAngle, &padAngle);
        s32 padAngle2 = padAngle;
        if (padAngle2 < 0) {
            b28 = padAngle2 + 0x40000000;
            slant = absAngle(&b28);
        } else {
            b1028 = padAngle2 + (s32)(s32)0xC0000000;
            slant = absAngle(&b1028);
        }
        s32 slantMax = sStickSlantMax;
        if ((u32)slant < (u32)slantMax) {
            s32 slantMin = sStickSlantMin;
            if ((u32)slantMin < (u32)slant) mStickPower = mStickPower * ((f32)(u32)slantMax == (f32)(u32)slantMin ? 0.0f : ((f32)(u32)slant - (f32)(u32)slantMax) / ((f32)(u32)slantMin - (f32)(u32)slantMax));
        } else {
            mStickPower = 0.0f;
        }
        if (!(stick.x > 0.0f)) {
            mWallMove = -mStickPower;
            newAngle = getAngle(wallInfo->mNormal.x, wallInfo->mNormal.z) + (s32)(s32)0xC0000000;
        } else {
            mWallMove = mStickPower;
            newAngle = getAngle(wallInfo->mNormal.x, wallInfo->mNormal.z) + 0x40000000;
        }
        mStickAngle = newAngle;
    }
    mAddedStick.x = 0.0f;
    mAddedStick.y = 0.0f;
}

bool PlayerMover::isLineBlocked(sead::Vector3f* start, sead::Vector3f* end, bool isHeadOnOnly)
{
    s32 query[15];
    sead::Vector3f direction;
    s32 b6c[11];
    ContactQuery contactQuery;
    new (b6c) SweepQuery(&contactQuery);
    memcpy(query, b6c, 0x2A);
    field<f32>(query, 0x2C) = 0.1f;
    field<f32>(query, 0x30) = 0.0f;
    field<f32>(query, 0x34) = 0.1f;
    field<f32>(query, 0x38) = 0.0f;
    s32 id = mPlayer->mId;
    field<s32>(query, 0x4) = (s32)&mHeadOnDelegate;
    field<s32>(query, 0x1C) = (s32)end;
    field<s32>(query, 0xC) = id;
    field<s32>(query, 0x14) = 0x18;
    field<s32>(query, 0x20) = (s32)start;
    field<u8>(query, 0x28) = mIsOutOfWall;
    direction.setSub(*end, *start);
    mLineDirection = direction;
    mLineDirection.normalize();
    mIsHeadOnOnly = isHeadOnOnly;
    return sCollisionMgr->checkLine((SweepQuery*)query, 0xFF);
}

// The only check while the player is a painting: a sphere from the last to the new position.
void PlayerMover::collideMerged()
{
    s32 query[15];
    s32 b5c[11];
    ContactQuery contactQuery;
    new (b5c) SweepQuery(&contactQuery);
    memcpy(query, b5c, 0x2A);
    field<f32>(query, 0x2C) = 0.4f;
    field<f32>(query, 0x30) = 0.0f;
    field<f32>(query, 0x34) = 0.4f;
    field<f32>(query, 0x38) = 0.0f;
    field<s32>(query, 0x20) = (s32)mPrevPosition;
    sead::Vector3f* position = mPosition;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x4) = (s32)&mContactDelegate;
    field<s32>(query, 0x1C) = (s32)position;
    field<s32>(query, 0xC) = mPlayerId;
    field<s32>(query, 0x14) = 0x5BF;
    field<u8>(query, 0x28) = 0;
    sCollisionMgr->checkSphere((SphereSweepQuery*)query, 0xFF, 2.0f, 4.0f);
    mGround.reset();
}

// Remembers where the player last stood safely: no edge may be near in the eight directions, or the point is moved away from it.
void PlayerMover::updateGroundAndSafePoint()
{
    s32 b30d0[11];
    sead::Vector3f vector4;
    sead::Vector3f vector3;
    s32 b20c0[11];
    s32 b10f0[3];
    sead::Vector3f vector2;
    sead::Vector3f vector;
    s32 contactQuery3[7];
    s32 bf0[5];
    sead::Vector3f backOff;
    s32 bd0[4];
    s32 bc0[11];
    s32 b94[3];
    sead::Vector3f dropDirection;
    f32 x;
    u8 flags2;
    s16* p;
    s32 isDrop;
    s32 isEdge;
    s32 x41;
    s32 z;
    f32 y2;
    s32 v17;
    f32 x32;
    f32 x33;
    bool v18;
    sead::Vector3f* position4;
    f32 heightDifference;
    mIsCorrected = false;
    collide(true, true);
    u8 flags = mGround.mFlags;
    if ((flags & 1) == 0) {
        flags2 = mGround.mFlags;
        p = &mOldSafePoints[2].mLocation.mEntrance;
        if ((flags2 & 1) != 0) {
            if ((flags2 & 2) == 0) goto L73;
            goto L71;
        }
    } else if ((flags & 2) != 0 && (flags & 4) == 0) {
        flags2 = mGround.mFlags;
        p = &mOldSafePoints[2].mLocation.mEntrance;
        if ((flags2 & 1) != 0) {
            if ((flags2 & 2) == 0) goto L73;
            goto L71;
        }
    } else {
        u8 flags3 = mPrevGround.mFlags;
        if ((flags3 & 1) == 0) {
            flags2 = mGround.mFlags;
            p = &mOldSafePoints[2].mLocation.mEntrance;
            if ((flags2 & 1) != 0) {
                if ((flags2 & 2) == 0) goto L73;
                goto L71;
            }
        } else if ((flags3 & 2) != 0 && (flags3 & 4) == 0) {
            flags2 = mGround.mFlags;
            p = &mOldSafePoints[2].mLocation.mEntrance;
            if ((flags2 & 1) != 0) {
                if ((flags2 & 2) == 0) goto L73;
                goto L71;
            }
        } else if (!(mVelocity->y <= 0.0f)) {
            flags2 = mGround.mFlags;
            p = &mOldSafePoints[2].mLocation.mEntrance;
            if ((flags2 & 1) != 0) {
                if ((flags2 & 2) == 0) goto L73;
                goto L71;
            }
        } else {
            sead::Vector3f* input = mInput;
            if (input->x == 0.0f) {
                if (input->y == 0.0f) {
                    if (input->z != 0.0f) {
                        flags2 = mGround.mFlags;
                        p = &mOldSafePoints[2].mLocation.mEntrance;
                        if ((flags2 & 1) != 0) {
                            if ((flags2 & 2) == 0) goto L73;
                            goto L71;
                        }
                    } else {
                        bool canStandStill = mPlayer->mStateMgr->canStandStill();
                        if (canStandStill) {
                            sead::Vector3f* position = mPosition;
                            sead::Vector3f* prevPosition = mPrevPosition;
                            position->x = prevPosition->x;
                            position->y = prevPosition->y;
                            position->z = prevPosition->z;
                            sead::Vector3f* position2 = mPosition;
                            position2->setAdd(*position2, mCarryMove);
                            if (mCarryMove.x != 0.0f || mCarryMove.y != 0.0f || mCarryMove.z != 0.0f) collide(false, true);
                            mGround.mFlags = mPrevGround.mFlags;
                            mGround.mKind = mPrevGround.mKind;
                            field<u16>(this, 0x326) = field<u16>(this, 0x302);
                            mGround.mCodes = mPrevGround.mCodes;
                            mGround.mNormal = mPrevGround.mNormal;
                            mGround.mActorId = mPrevGround.mActorId;
                            mGround.mMaterial = mPrevGround.mMaterial;
                            mGround.mDepth = mPrevGround.mDepth;
                            mGround.mIsFromWall = mPrevGround.mIsFromWall;
                            field<u16>(this, 0x345) = field<u16>(this, 0x321);
                            field<u8>(this, 0x347) = field<u8>(this, 0x323);
                            return;
                        }
                        flags2 = mGround.mFlags;
                        p = &mOldSafePoints[2].mLocation.mEntrance;
                        if ((flags2 & 1) != 0) {
                            if ((flags2 & 2) == 0) goto L73;
                            goto L71;
                        }
                    }
                } else {
                    flags2 = mGround.mFlags;
                    p = &mOldSafePoints[2].mLocation.mEntrance;
                    if ((flags2 & 1) != 0) {
                        if ((flags2 & 2) == 0) goto L73;
                        goto L71;
                    }
                }
            } else {
                flags2 = mGround.mFlags;
                p = &mOldSafePoints[2].mLocation.mEntrance;
                if ((flags2 & 1) != 0) {
                    if ((flags2 & 2) == 0) goto L73;
                    goto L71;
                }
            }
        }
    }
    if ((flags2 & 8) == 0) {
        if (field<u8>(p, 0x68) == 0) return;
        if ((flags2 & 2) == 0) goto L73;
    } else if ((flags2 & 2) == 0) {
        goto L73;
    }
L71:;
    if ((flags2 & 4) == 0) return;
L73:;
    if ((u32)(s32)(s32)0xC1A00000 > (u32)bits(mPosition->y) && field<u8>(p, 0x6E) == 0 && field<u8>(p, 0xE0) == 0 && !mPlayer->mStateMgr->canSetSafePoint() && mPlayer->mStateMgr->mHasSafePoints && mTouchedIdNum != 0) {
        sead::Vector3f* velocity = mVelocity;
        if (velocity->x != 0.0f || velocity->z != 0.0f || mCarryMove.x != 0.0f || mCarryMove.y != 0.0f || mCarryMove.z != 0.0f) {
            s32 isSpecialRoom = 0;
            StageMgr* sStageMgr2 = sStageMgr;
            if (sStageMgr2->mLocation.mCourse == cCourse_DungeonWind && sStageMgr2->mLocation.mStage == 2 && sMapMgr->getCurrentRoom() == 0) isSpecialRoom = 1;
            s32 touchedIdNum = mTouchedIdNum;
            for (s32 i = 0; touchedIdNum > i; i++) {
                s32 v7 = touchedIdNum;
                s32* p2 = (u32)touchedIdNum > (u32)i ? &mTouchedIds[i] : mTouchedIds;
                if (*p2 != 0) {
                    Actor* actor = sActorMgr->mTable.findById(*((u32)v7 > (u32)i ? &mTouchedIds[i] : mTouchedIds));
                    if (!actor) return;
                    s32 actorId = actor->getActorId();
                    if (actorId != cActorId_MapPartsFixed && actorId != cActorId_MapField && actorId != cActorId_MapDungeon && actorId != cActorId_MapFixed && actorId != cActorId_AreaLoad && actorId != cActorId_MassBlockColorBlue && actorId != cActorId_MassBlockColorRed && actorId != cActorId_MapBlock && actorId != cActorId_MapSurfaceFixed && actorId != cActorId_MapSurfaceFloor && actorId != cActorId_MapSurfaceRoom && actorId != cActorId_MojWaterModel1 && (isSpecialRoom == 0 || cActorId_MapFloatRoom != actorId)) return;
                }
                touchedIdNum = mTouchedIdNum;
            }
            mSafePoint.mPrevPosition = mSafePoint.mPosition;
            backOff.x = 0.0f;
            backOff.y = 0.0f;
            backOff.z = 0.0f;
            if (mCarryMove.x != 0.0f || mCarryMove.z != 0.0f || !(mCarryMove.y > 0.0f)) {
                dropDirection.x = 0.0f;
                s32 dropNum = 0;
                dropDirection.y = 0.0f;
                dropDirection.z = 0.0f;
                f32 highestY = -3.40282347e38f;
                s32 wasDrop = dropNum;
                s32 directionIndex = dropNum;
                s32 v9 = dropNum;
                s32 v10 = dropNum;
                for (;;) {
                    makeVector((sead::Vector3f*)((s32)bd0 + 4), directionIndex << 0x1D, 1.0f);
                    field<f32>(bd0, 0x8) = 0.0f;
                    sead::Vector3f* position3 = mPosition;
                    f32 x17 = position3->x + field<f32>(bd0, 0x4) * 0.4f;
                    field<f32>(b94, 0x0) = x17;
                    field<f32>(b94, 0x4) = position3->y + 0.25f;
                    f32 x18 = mPosition->z + field<f32>(bd0, 0xC) * 0.4f;
                    field<f32>(b94, 0x8) = x18;
                    field<f32>(bf0, 0x8) = x17;
                    field<f32>(bf0, 0xC) = mPosition->y - 0.25f;
                    field<f32>(bf0, 0x10) = x18;
                    ContactQuery contactQuery;
                    new (bc0) SweepQuery(&contactQuery);
                    field<u8>(bc0, 0x28) = 1;
                    field<s32>(bc0, 0x4) = (s32)&mGroundDelegate;
                    field<s32>(bc0, 0x20) = (s32)b94;
                    field<s32>(bc0, 0x1C) = (s32)bf0 + 8;
                    mHighestContact.y = highestY;
                    bool v13 = sCollisionMgr->checkLine((SweepQuery*)bc0, isSpecialRoom != 0 ? 0xF : 1);
                    f32 heightDifference2 = (!v13 ? highestY : mHighestContact.y) - mPosition->y;
                    if (!(heightDifference2 > 0.0f)) heightDifference2 = -heightDifference2;
                    if (heightDifference2 > 0.25f) {
                        isDrop = 1;
                        dropDirection.setAdd(dropDirection, *(sead::Vector3f*)((s32)bd0 + 4));
                        dropNum++;
                    } else {
                        isDrop = 0;
                    }
                    if (directionIndex == 0) {
                        wasDrop = isDrop;
                        directionIndex = 1;
                        v9 = isDrop;
                    } else {
                        if (wasDrop != isDrop) {
                            wasDrop = isDrop;
                            v10++;
                        }
                        if (directionIndex == 7) {
                            if (v9 == isDrop) break;
                            v10++;
                            break;
                        }
                        directionIndex++;
                        if (directionIndex >= 8) break;
                    }
                }
                if (dropNum == 8) {
                    isEdge = 0;
                } else {
                    isEdge = v10 < 3 ? 1 : 0;
                    if (dropNum == 0) goto L1D5;
                }
                dropDirection.normalize();
                if (dropNum > 5) dropNum = 5;
                x32 = -dropDirection.x;
                x33 = -dropDirection.y;
                backOff.z = -dropDirection.z;
                backOff.x = x32;
                backOff.y = x33;
                backOff.setMul(backOff, (f32)dropNum * 0.15f);
                vector.setAdd(*mPosition, backOff);
                x41 = bits(vector.x);
                z = bits(vector.z);
                y2 = vector.y;
                field<s32>(bd0, 0x0) = x41;
                field<f32>(bd0, 0x4) = y2;
                field<s32>(bd0, 0x8) = z;
                v17 = field<s32>(bd0, 0x8);
                field<s32>(bf0, 0x0) = x41;
                field<f32>(bf0, 0x4) = y2;
                field<s32>(bf0, 0x8) = v17;
                field<f32>(bd0, 0x4) = y2 + 0.25f;
                field<f32>(bf0, 0x4) = y2 - 0.25f;
                new (((ContactQuery*)contactQuery3)) ContactQuery();
                new (b20c0) SweepQuery(((ContactQuery*)contactQuery3));
                field<u8>(b20c0, 0x28) = 1;
                field<s32>(b20c0, 0x4) = (s32)&mGroundDelegate;
                field<s32>(b20c0, 0x20) = (s32)bd0;
                field<s32>(b20c0, 0x1C) = (s32)bf0;
                mHighestContact.y = highestY;
                v18 = sCollisionMgr->checkLine((SweepQuery*)b20c0, isSpecialRoom != 0 ? 0xF : 1);
                position4 = mPosition;
                if (v18) highestY = mHighestContact.y;
                heightDifference = highestY - position4->y;
                if (!(heightDifference > 0.0f)) heightDifference = -heightDifference;
                if (heightDifference > 0.25f) return;
            L1D5:;
                if (isEdge == 0) return;
                if (backOff.x != 0.0f || backOff.y != 0.0f || backOff.z != 0.0f) {
                    sead::Vector3f* position5 = mPosition;
                    vector2.setAdd(*position5, backOff);
                    s32 y3 = bits(vector2.y);
                    s32 z2 = bits(vector2.z);
                    field<s32>(b10f0, 0x0) = bits(vector2.x);
                    field<s32>(b10f0, 0x4) = y3;
                    field<s32>(b10f0, 0x8) = z2;
                    ContactQuery contactQuery2;
                    new (b30d0) SweepQuery(&contactQuery2);
                    field<s32>(b30d0, 0x4) = (s32)&mWallDelegate;
                    s32 v20 = 1;
                    field<s32>(b30d0, 0x20) = (s32)position5;
                    field<s32>(b30d0, 0x1C) = (s32)b10f0;
                    field<u8>(b30d0, 0x28) = v20;
                    bool v21 = sCollisionMgr->checkLine((SweepQuery*)b30d0, 0xF);
                    if (!v21) v20 = 0;
                    if ((v20 ^ 1) == 0) return;
                }
            }
            vector3.setAdd(*mPosition, backOff);
            f32 y4 = vector3.y;
            f32 z3 = vector3.z;
            vector4.x = vector3.x;
            vector4.y = y4;
            vector4.z = z3;
            updateSafePoint(&vector4, false, false);
        }
    }
}

void PlayerMover::resetSweepStart()
{
    sead::Vector3f vector2;
    sead::Vector3f vector;
    f32 x;
    sead::Vector3f* vector3f = &mPlayer->mPosition;
    vector2.x = 0.0f;
    vector2.y = 0.5f;
    vector2.z = 0.0f;
    vector.setAdd(*vector3f, vector2);
    mSweepStart = vector;
}

void PlayerMover::prepareStage(bool areItemModelsNew)
{
    s32 oldHeap;
    if (areItemModelsNew) {
        sead::Heap* heap = sGameResourceMgr->getPlayerItemHeap();
        if (!heap) {
            oldHeap = 1;
        } else {
            oldHeap = (s32)sHeapMgr->setCurrentHeap(heap);
        }
        mFrescoTexture->clearModels();
        mFresco->mTexture = mFrescoTexture;
        mFresco->loadModel(sPlayerObjectMgr->mModelResources->mClothes, heap);
        sead::Heap* heap2 = (sead::Heap*)oldHeap;
        if (oldHeap != 1) sHeapMgr->setCurrentHeap(heap2);
    }
    mFresco->loadSecondModel();
}

// Everything other actors do to the player's movement holds for one frame.
void PlayerMover::resetFrame()
{
    mGripRate = 1.0f;
    mIsCarried = false;
    mPrevCarryMove = mCarryMove;
    mCarryMove.x = 0.0f;
    mCarryMove.y = 0.0f;
    mCarryMove.z = 0.0f;
    mCarryTurn = 0;
    mStickPower = 0.0f;
    mStickAngle = 0;
    mAddedVelocity.x = 0.0f;
    mAddedVelocity.y = 0.0f;
    mAddedVelocity.z = 0.0f;
    mIsPushed = false;
    mPushVelocity.x = 0.0f;
    mPushVelocity.y = 0.0f;
    mPushVelocity.z = 0.0f;
    mIsFlowing = false;
    field<u8>(this, 0x52A) = 0;
    mIsBodyCheckEnabled = true;
    mSlipperyGripRate = 1.0f;
    mWaterGripRate = 1.0f;
    mIgnoresMaterial = false;
    mIsRadiusSmall = false;
    mSpeedRate = 1.0f;
    mIgnoredActorId = 0;
}

void PlayerMgr::addCarryMove(sead::Vector3f* move, s32* turn)
{
    mMover->addCarryMove(move, turn);
}

void PlayerMover::addCarryMove(sead::Vector3f* move, s32* turn)
{
    f32 moveX = move->x;
    f32 moveY = move->y;
    f32 moveZ = move->z;
    if (__builtin_sqrtf(moveX * moveX + moveY * moveY + moveZ * moveZ) != 0.0f || *turn != 0) {
        mIsCarried = true;
        mCarryMove.setAdd(mCarryMove, *move);
        mCarryTurn = *turn + mCarryTurn;
    }
}

// Walking against a wall next to its edge pushes the player past the edge.
void PlayerMover::slideAroundCorner()
{
    sead::Vector3f temp4;
    sead::Vector3f temp3;
    sead::Vector3f ahead2;
    sead::Vector3f start2;
    sead::Vector3f end2;
    sead::Vector3f temp2;
    f32 sine;
    f32 cosine;
    sead::Vector3f ahead;
    sead::Vector3f direction;
    sead::Vector3f start;
    sead::Vector3f end;
    sead::Vector3f temp;
    f32 x29;
    f32 x30;
    f32 y;
    f32 z;
    s32 normalNum = mWalls.mNormalNum;
    if (normalNum != 0) {
        normalNum = (s32)mInput;
        if ((field<f32>(normalNum, 0x0) != 0.0f || field<f32>(normalNum, 0x4) != 0.0f || field<f32>(normalNum, 0x8) != 0.0f) && (mGround.mFlags & 1) == 0) {
            f32 x = field<f32>(normalNum, 0x0);
            f32 x2 = field<f32>(normalNum, 0x4);
            direction.z = field<f32>(normalNum, 0x8);
            direction.x = x;
            direction.y = x2;
            direction.normalize();
            s32 normalNum2 = mWalls.mNormalNum;
            s32 isAgainstWall = 0;
            normalNum = isAgainstWall;
            if (normalNum2 > 0) {
                f32 x7 = direction.x;
                y = direction.y;
                z = direction.z;
                do {
                    if (mWalls.mIsWall[normalNum]) {
                        sead::Vector3f* vector3f = &mWalls.mNormals[normalNum];
                        if (vector3f->x * x7 + vector3f->y * y + vector3f->z * z < -0.95f) {
                            normalNum = normalNum2;
                            isAgainstWall = 1;
                        }
                    }
                    normalNum++;
                } while (normalNum2 > normalNum);
                if (isAgainstWall != 0) {
                    sine = 0.0f;
                    cosine = 0.0f;
                    sinCos(&sine, &cosine, *mAngle);
                    s32 codes = mGround.mCodes;
                    f32 maxSpeed = 0.08f;
                    if ((codes & 128) == 0) {
                        if ((codes & 2) == 0) goto L50;
                    } else if (mGround.mMaterial == cMaterial_Water) {
                        maxSpeed = 0.02f;
                        if ((codes & 2) == 0) goto L50;
                    } else if ((codes & 2) == 0) {
                        goto L50;
                    }
                    if (mGround.mMaterial == cMaterial_Ice) maxSpeed = 0.02f;
                L50:;
                    sead::Vector3f* position = mPosition;
                    f32 x13 = position->y + 0.1f;
                    f32 x14 = position->z + sine * 0.5f;
                    start.x = position->x - cosine * 0.5f;
                    start.y = x13;
                    start.z = x14;
                    temp.setMul(direction, 1.0f);
                    ahead = temp;
                    temp2.setAdd(start, ahead);
                    end = temp2;
                    if (!isLineBlocked(&start, &end, false)) {
                        sead::Vector3f* velocity = mVelocity;
                        f32 x26 = velocity->x;
                        f32 z2 = velocity->z;
                        f32 speed = __builtin_sqrtf(x26 * x26 + z2 * z2);
                        f32 x28 = x26 - cosine * speed;
                        x29 = -maxSpeed;
                        if (x28 < x29) {
                            x28 = x29;
                        } else if (x28 > maxSpeed) {
                            x28 = maxSpeed;
                        }
                        velocity->x = x28;
                        normalNum = (s32)mVelocity;
                        x30 = field<f32>(normalNum, 0x8) + sine * speed;
                        if (!(x30 < x29)) {
                            if (!(x30 > maxSpeed)) goto LDA;
                            goto LD5;
                        }
                    } else {
                        sead::Vector3f* position2 = mPosition;
                        f32 x31 = position2->x + cosine * 0.5f;
                        f32 x32 = position2->y + 0.1f;
                        start2.z = position2->z - sine * 0.5f;
                        start2.x = x31;
                        start2.y = x32;
                        temp3.setMul(direction, 1.0f);
                        ahead2 = temp3;
                        temp4.setAdd(start2, ahead2);
                        end2 = temp4;
                        normalNum = isLineBlocked(&start2, &end2, false);
                        if (normalNum != 0) return;
                        sead::Vector3f* velocity2 = mVelocity;
                        f32 x44 = velocity2->x;
                        f32 z3 = velocity2->z;
                        f32 speed2 = __builtin_sqrtf(x44 * x44 + z3 * z3);
                        f32 x46 = x44 + cosine * speed2;
                        x29 = -maxSpeed;
                        if (x46 < x29) {
                            x46 = x29;
                        } else if (x46 > maxSpeed) {
                            x46 = maxSpeed;
                        }
                        velocity2->x = x46;
                        normalNum = (s32)mVelocity;
                        x30 = field<f32>(normalNum, 0x8) - sine * speed2;
                        if (!(x30 < x29)) {
                            if (x30 > maxSpeed) goto LD5;
                            goto LDA;
                        }
                    }
                    x30 = x29;
                    goto LDA;
                LD5:;
                    x30 = maxSpeed;
                LDA:;
                    field<f32>(normalNum, 0x8) = x30;
                }
            }
        }
    }
}

void PlayerMover::collide(bool usesListener, bool isMoved)
{
    PlayerMover* self = this;
    s32 b1a4[86];
    s32 isNotFalling;
    s32 v6;
    s32 m;
    f32 y;
    PlayerMover* playerMover = self;
    if (usesListener) self = NULL;
    if (usesListener) playerMover->unk1E0 = (s32)self;
    bool mover = playerMover->mPlayer->mStateMgr->isNotFalling();
    if (mover) {
        bool touchesWall = false;
        field<f32>(b1a4, 0x0) = 0.0f;
        field<f32>(b1a4, 0x4) = 0.0f;
        field<f32>(b1a4, 0x8) = 0.0f;
        if (playerMover->mIsBodyCheckEnabled) {
            f32 radiusScale = 1.0f;
            s16 state = playerMover->mPlayer->mStateMgr->mState;
            isNotFalling = state != 8 && state != 0x3C && state != 0x3B && state != 0x3E ? 0 : 1;
            copy<3>((void*)((s32)b1a4 + 0x4C), playerMover->mPosition);
            sead::Matrix34f* headMatrix = playerMover->mPlayer->mModel->getHeadMatrix();
            field<s32>(b1a4, 0x4C) = bits(headMatrix->m[0][3]);
            m = bits(headMatrix->m[1][3]);
            field<s32>(b1a4, 0x50) = m;
            field<s32>(b1a4, 0x54) = bits(headMatrix->m[2][3]);
            f32 bodyCheckAhead = playerMover->mBodyCheckAhead;
            if (bodyCheckAhead != 0.0f) {
                makeVector((sead::Vector3f*)((s32)b1a4 + 0x70), *playerMover->mAngle, bodyCheckAhead);
                field<f32>(b1a4, 0x74) = 0.0f;
                ((sead::Vector3f*)((s32)b1a4 + 0x64))->setAdd(*(sead::Vector3f*)((s32)b1a4 + 0x70), *(sead::Vector3f*)((s32)b1a4 + 0x4C));
                m = field<s32>(b1a4, 0x68);
                s32 isHeadHigh = field<s32>(b1a4, 0x6C);
                field<s32>(b1a4, 0x4C) = field<s32>(b1a4, 0x64);
                field<s32>(b1a4, 0x50) = m;
                field<s32>(b1a4, 0x54) = isHeadHigh;
            }
            if (isNotFalling != 0) {
                radiusScale = 1.3f;
                field<f32>(b1a4, 0x50) = flt(m) + 0.4f;
            }
            f32 x10 = field<f32>(b1a4, 0x50);
            y = playerMover->mPosition->y;
            if (!(x10 > y)) x10 = y;
            field<f32>(b1a4, 0x50) = x10;
            if (!(playerMover->mPosition->y > x10) && playerMover->mPlayer->mStateMgr->getStateGroup() != cPlayerStateGroup_Swim) {
                v6 = 0;
            } else {
                v6 = 1;
            }
            ((sead::Vector3f*)((s32)b1a4 + 0x64))->setSub(*(sead::Vector3f*)((s32)b1a4 + 0x4C), *playerMover->mPosition);
            f32 x15 = field<f32>(b1a4, 0x64);
            f32 x16 = field<f32>(b1a4, 0x6C);
            if (__builtin_sqrtf(x15 * x15 + x16 * x16) <= 0.5f && !playerMover->mPlayer->mStateMgr->isReachingOut()) {
                sead::Vector3f* position = playerMover->mPosition;
                field<f32>(b1a4, 0x64) = 0.0f;
                field<f32>(b1a4, 0x68) = 0.2f;
                field<f32>(b1a4, 0x6C) = -0.2f;
                ((sead::Vector3f*)((s32)b1a4 + 0x74))->setAdd(*position, *(sead::Vector3f*)((s32)b1a4 + 0x64));
                copy<3>((void*)((s32)b1a4 + 0x4C), (void*)((s32)b1a4 + 0x74));
            } else {
                field<f32>(b1a4, 0x50) = playerMover->mPosition->y + 0.2f;
            }
            if (isNotFalling != 0) {
                radiusScale = 1.3f;
                field<f32>(b1a4, 0x50) += 1.0f;
            }
            if (v6 != 0) field<f32>(b1a4, 0x50) = playerMover->mPosition->y + 0.2f;
            field<f32>(b1a4, 0xB4) = 0.0f;
            field<f32>(b1a4, 0xB8) = -0.2f;
            field<f32>(b1a4, 0xBC) = 0.0f;
            ((sead::Vector3f*)((s32)b1a4 + 0x64))->setAdd(*(sead::Vector3f*)((s32)b1a4 + 0x4C), *(sead::Vector3f*)((s32)b1a4 + 0xB4));
            f32 radius = radiusScale * 0.4f;
            copy<3>(&playerMover->mSweepStart, (void*)((s32)b1a4 + 0x64));
            field<f32>(b1a4, 0xB4) = 0.0f;
            field<f32>(b1a4, 0xB8) = radius;
            field<f32>(b1a4, 0xBC) = 0.0f;
            new ((void*)((s32)b1a4 + 0xEC)) ContactQuery();
            new ((void*)((s32)b1a4 + 0xC0)) SweepQuery((ContactQuery*)((s32)b1a4 + 0xEC));
            memcpy((void*)((s32)b1a4 + 16), (void*)((s32)b1a4 + 0xC0), 0x2A);
            field<f32>(b1a4, 0x3C) = radius;
            copy<3>((void*)((s32)b1a4 + 64), (void*)((s32)b1a4 + 0xB4));
            field<s32>(b1a4, 0x2C) = (s32)b1a4 + 0x4C;
            field<s32>(b1a4, 0x30) = (s32)&playerMover->mSweepStart;
            field<s32>(b1a4, 0x10) = (s32)(isMoved ? b1a4 : NULL);
            field<s32>(b1a4, 0x1C) = playerMover->mPlayerId;
            field<s32>(b1a4, 0x14) = (s32)(usesListener ? &playerMover->mContactDelegate : NULL);
            field<s32>(b1a4, 0x24) = 0x18;
            field<s32>(b1a4, 0x108) = isNotFalling ^ 1;
            field<u8>(b1a4, 0x39) = isNotFalling ^ 1;
            field<u8>(b1a4, 0x38) = playerMover->mIsOutOfWall;
            playerMover->mIsBodyCheck = true;
            bool isLow = sCollisionMgr->checkSphere((SphereSweepQuery*)((s32)b1a4 + 16), 0xFF, 2.0f, 4.0f);
            if (isLow && playerMover->mPlayer->isNotInDemoState()) playerMover->mPlayerModel->unk104 = 0.5f;
            if (isNotFalling == 0) field<f32>(b1a4, 0x4) = 0.0f;
            sead::Vector3f* position2 = playerMover->mPosition;
            touchesWall = playerMover->mTouchesWall;
            position2->setAdd(*position2, *(sead::Vector3f*)b1a4);
            playerMover->mIsCorrected = (field<f32>(b1a4, 0x0) != 0.0f || field<f32>(b1a4, 0x8) != 0.0f ? 0 : 1) ^ 1;
            if (usesListener) {
                f32 x34 = radius * 1.2f;
                new ((void*)((s32)b1a4 + 0x138)) ContactQuery();
                new ((void*)((s32)b1a4 + 0x10C)) SweepQuery((ContactQuery*)((s32)b1a4 + 0x138));
                memcpy((void*)((s32)b1a4 + 0x58), (void*)((s32)b1a4 + 0x10C), 0x2A);
                field<f32>(b1a4, 0x84) = x34;
                field<f32>(b1a4, 0x88) = 0.0f;
                field<f32>(b1a4, 0x8C) = x34;
                field<f32>(b1a4, 0x90) = 0.0f;
                field<s32>(b1a4, 0x58) = 0;
                field<s32>(b1a4, 0x5C) = 0;
                field<s32>(b1a4, 0x6C) = 0x18;
                field<s32>(b1a4, 0x74) = (s32)b1a4 + 0x4C;
                field<s32>(b1a4, 0x78) = (s32)&playerMover->mSweepStart;
                field<u8>(b1a4, 0x81) = field<s32>(b1a4, 0x108);
                field<u8>(b1a4, 0x80) = playerMover->mIsOutOfWall;
                bool v11 = sCollisionMgr->checkSphere((SphereSweepQuery*)((s32)b1a4 + 0x58), 0xFF, 2.0f, 4.0f);
                if (v11 && playerMover->mPlayer->isNotInDemoState()) playerMover->mPlayerModel->unk104 = 0.5f;
            }
        }
        f32 x39 = 1.0f;
        f32 originY = 0.0f;
        field<f32>(b1a4, 0x0) = originY;
        field<f32>(b1a4, 0x4) = originY;
        field<f32>(b1a4, 0x8) = originY;
        s16 state2 = playerMover->mPlayer->mStateMgr->mState;
        s32 v13 = state2;
        s32 v14 = 0x45;
        if (v13 != v14) {
            v13 = state2;
            v14 = 0x49;
        }
        bool isRadiusSmall = playerMover->mIsRadiusSmall;
        if (v13 == v14) x39 = 1.25f;
        if (isRadiusSmall) x39 = 0.8f;
        if (!isMoved) originY = -0.2f;
        new ((void*)((s32)b1a4 + 0xB4)) ContactQuery();
        new ((void*)((s32)b1a4 + 0x64)) SweepQuery((ContactQuery*)((s32)b1a4 + 0xB4));
        memcpy((void*)((s32)b1a4 + 0xC), (void*)((s32)b1a4 + 0x64), 0x2A);
        field<f32>(b1a4, 0x38) = x39 * 0.4f;
        field<f32>(b1a4, 0x3C) = 0.0f;
        field<f32>(b1a4, 0x40) = originY + x39 * 0.4f;
        field<f32>(b1a4, 0x44) = 0.0f;
        copy<3>((void*)((s32)b1a4 + 0x58), playerMover->mPrevPosition);
        if (playerMover->mCarryMove.x != 0.0f || playerMover->mCarryMove.y != 0.0f || playerMover->mCarryMove.z != 0.0f) ((sead::Vector3f*)((s32)b1a4 + 0x58))->setAdd(*(sead::Vector3f*)((s32)b1a4 + 0x58), playerMover->mCarryMove);
        field<s32>(b1a4, 0x2C) = (s32)b1a4 + 0x58;
        field<s32>(b1a4, 0x28) = (s32)playerMover->mPosition;
        field<s32>(b1a4, 0xC) = (s32)(isMoved ? b1a4 : NULL);
        field<s32>(b1a4, 0x18) = playerMover->mPlayerId;
        field<s32>(b1a4, 0x10) = (s32)(usesListener ? &playerMover->mContactDelegate : NULL);
        field<s32>(b1a4, 0x20) = 0x5BF;
        field<u8>(b1a4, 0x34) = playerMover->mIsOutOfWall;
        s16 state3 = playerMover->mPlayer->mStateMgr->mState;
        if (state3 == 0x46 || state3 == 0x4E) field<s32>(b1a4, 0x20) = 0x5FF;
        playerMover->mIsBodyCheck = false;
        sCollisionMgr->checkSphere((SphereSweepQuery*)((s32)b1a4 + 0xC), 0xFF, 1.0f, 4.0f);
        field<s32>(b1a4, 0x4C) = (s32)&playerMover->mPrevGround;
        for (s32 i = 0; playerMover->mTouchesWall && !playerMover->mTouchesGround && i < 3; i++) {
            playerMover->mTouchesWall = false;
            playerMover->mTouchesGround = false;
            if (isMoved && playerMover->mPlayer->mStateMgr->isPressedToGround()) field<f32>(b1a4, 0x4) = -0.05f;
            sead::Vector3f* position3 = playerMover->mPosition;
            position3->setAdd(*position3, *(sead::Vector3f*)b1a4);
            s32 v18 = (field<f32>(b1a4, 0x0) != 0.0f || field<f32>(b1a4, 0x8) != 0.0f ? 0 : 1) ^ 1 | playerMover->mIsCorrected;
            if (v18 != 0) v18 = 1;
            playerMover->mIsCorrected = v18;
            field<f32>(b1a4, 0x0) = 0.0f;
            field<f32>(b1a4, 0x4) = 0.0f;
            field<f32>(b1a4, 0x8) = 0.0f;
            if (field<u8>(field<s32>(b1a4, 0x4C), 0x44) == 0) playerMover->mGround.reset();
            sCollisionMgr->checkSphere((SphereSweepQuery*)((s32)b1a4 + 0xC), 0xFF, 2.0f, 4.0f);
        }
        field<u8>(playerMover, 0x4BB) = playerMover->mTouchesGround;
        if (playerMover->mIsGoingUp) {
            u8 flags = playerMover->mGround.mFlags;
            if ((flags & 1) == 0 && (flags & 8) == 0 && !playerMover->mCountsAsOnGround) playerMover->mCountsAsOnGround = true;
        }
        bool touchesWall2 = playerMover->mTouchesWall;
        field<u8>(playerMover, 0x4BC) = touchesWall2;
        sead::Vector3f* position4 = playerMover->mPosition;
        position4->setAdd(*position4, *(sead::Vector3f*)b1a4);
        s32 v22 = (field<f32>(b1a4, 0x0) != 0.0f || field<f32>(b1a4, 0x8) != 0.0f ? 0 : 1) ^ 1 | playerMover->mIsCorrected;
        if (v22 != 0) v22 = 1;
        playerMover->mIsCorrected = v22;
        playerMover->mTouchesWall = touchesWall | touchesWall2;
        if (playerMover->mHasExtraCheck && usesListener) {
            field<f32>(b1a4, 0x0) = 0.0f;
            field<f32>(b1a4, 0x4) = 0.0f;
            field<f32>(b1a4, 0x8) = 0.0f;
            f32 extraRadius = playerMover->mExtraCheckScale * 0.4f;
            new ((void*)((s32)b1a4 + 0xB0)) ContactQuery();
            new ((void*)((s32)b1a4 + 0x78)) SweepQuery((ContactQuery*)((s32)b1a4 + 0xB0));
            memcpy((void*)((s32)b1a4 + 0xC), (void*)((s32)b1a4 + 0x78), 0x2A);
            field<f32>(b1a4, 0x38) = extraRadius;
            field<f32>(b1a4, 0x3C) = 0.0f;
            field<f32>(b1a4, 0x40) = extraRadius;
            field<f32>(b1a4, 0x44) = 0.0f;
            copy<3>((void*)((s32)b1a4 + 0x54), playerMover->mPrevPosition);
            copy<3>((void*)((s32)b1a4 + 0x60), playerMover->mPosition);
            field<s32>(b1a4, 0x58) = bits(playerMover->mExtraCheckHeight);
            field<s32>(b1a4, 0x64) = bits(playerMover->mExtraCheckHeight);
            field<s32>(b1a4, 0x2C) = (s32)b1a4 + 0x54;
            field<s32>(b1a4, 0x28) = (s32)b1a4 + 0x60;
            field<s32>(b1a4, 0xC) = (s32)(isMoved ? b1a4 : NULL);
            field<s32>(b1a4, 0x18) = playerMover->mPlayerId;
            field<s32>(b1a4, 0x20) = 0x39;
            field<u8>(b1a4, 0x34) = playerMover->mIsOutOfWall;
            sCollisionMgr->checkSphere((SphereSweepQuery*)((s32)b1a4 + 0xC), 0xFF, 2.0f, 4.0f);
            field<f32>(b1a4, 0x4) = 0.0f;
            sead::Vector3f* position5 = playerMover->mPosition;
            position5->setAdd(*position5, *(sead::Vector3f*)b1a4);
            s32 v26 = (field<f32>(b1a4, 0x0) != 0.0f || field<f32>(b1a4, 0x8) != 0.0f ? 0 : 1) ^ 1 | playerMover->mIsCorrected;
            if (v26 != 0) v26 = 1;
            playerMover->mIsCorrected = v26;
        }
    }
}

SafePoint* PlayerMover::findSafePoint()
{
    sead::Vector3f offset;
    sead::Vector3f groundPosition;
    sead::Vector3f above;
    f32 x;
    SafePoint* safePoint;
    if (!isBlocked(&mSafePoint.mPosition, false)) {
        safePoint = &mSafePoint;
    } else {
        for (s32 i = 0; i < 4; i++) {
            if (!isBlocked(&mOldSafePoints[i].mPosition, false)) return &mOldSafePoints[i];
        }
        mFallbackPoint.mPosition = mSafePoint.mPosition;
        mFallbackPoint.mPrevPosition = mSafePoint.mPrevPosition;
        mFallbackPoint.mLocation = mSafePoint.mLocation;
        mFallbackPoint.mIsInWater = false;
        offset.x = 0.0f;
        offset.y = 2.25f;
        offset.z = 0.0f;
        above.setAdd(mSafePoint.mPosition, offset);
        groundPosition = above;
        f32 groundY = sMapMgr->getGroundHeightAt(&groundPosition, -1);
        if (bits(groundY) + 0x800001 != 0) mFallbackPoint.mPosition.y = groundY;
        safePoint = &mFallbackPoint;
    }
    return safePoint;
}

void PlayerMover::applyGravity()
{
    sead::Vector3f* velocity = mVelocity;
    if (bits(mWallInfo->mScale) != 0x3F800000) {
        velocity->y = 0.0f;
    } else {
        u8 flags = mGround.mFlags;
        f32 velocityY = velocity->y - ((flags & 1) == 0 || ((flags & 2) != 0 && (flags & 4) == 0) ? mGravityRate : 1.0f) * 0.025f;
        velocity->y = velocityY;
        sead::Vector3f* velocity2 = mVelocity;
        if (velocityY <= -0.5f) velocityY = -0.5f;
        velocity2->y = velocityY;
    }
}

void PlayerMover::update(bool ignoresCollision)
{
    s32 b160[67];
    f32 x;
    f32 minStep;
    sead::Vector3f* velocity11;
    sead::Vector3f* vector3f4;
    f32 grip3;
    f32 maxStep;
    s32 y6;
    sead::Vector3f* velocity12;
    f32 z;
    s32 y;
    s32 m;
    f32 grip;
    sead::Vector3f* velocity3;
    PlayerWallInfo* wallInfo = mWallInfo;
    if (bits(wallInfo->mScale) == 0x3F800000 && (u16)mPlayer->mStateMgr->mState != 0x67) wallInfo->mActorId = 0;
    if (mIsCarried) {
        s32* angle = mAngle;
        *angle = mCarryTurn + *angle;
    }
    if (!mPlayer->mIsCollisionOff) {
        PlayerWallInfo* wallInfo2 = mWallInfo;
        field<s32>(b160, 0xC8) = (s32)&mPushVelocity;
        if (bits(wallInfo2->mScale) == 0x3F800000) {
            if (!ignoresCollision) {
                u8 flags = mGround.mFlags;
                if (((flags & 1) != 0 || (flags & 8) != 0 || mCountsAsOnGround) && !mIsJumping) {
                    s32 codes = mGround.mCodes;
                    if ((codes & 2) == 0) {
                        if ((codes & 128) == 0) goto L4D;
                    } else {
                        if (mGround.mMaterial == cMaterial_Ice) goto L4A;
                        if ((codes & 128) == 0) goto L4D;
                    }
                    if (mGround.mMaterial != cMaterial_Water) goto L4D;
                }
            L4A:;
                if (!mIgnoresMaterial) {
                    s32 codes2 = mGround.mCodes;
                    if ((codes2 & 128) == 0) {
                        if ((codes2 & 2) == 0) goto L71;
                    } else {
                        if (mGround.mMaterial == cMaterial_Water) {
                            sead::Vector3f* velocity = mVelocity;
                            velocity->setMulAdd(0.015f, *mInput, *velocity);
                            goto L71;
                        }
                        if ((codes2 & 2) == 0) goto L71;
                    }
                    if (mGround.mMaterial != cMaterial_Ice) goto L71;
                    sead::Vector3f* velocity2 = mVelocity;
                    velocity2->setMulAdd(0.05f, *mInput, *velocity2);
                    goto L71;
                }
            } else if (ignoresCollision != 1) {
                goto L7D;
            }
        L4D:;
            grip = mGrip;
            velocity3 = mVelocity;
            velocity3->setMulAdd(grip + (1.0f - grip) * 0.015625f, *mInput, *velocity3);
            if (ignoresCollision) goto L7D;
        L71:;
            sead::Vector3f* velocity4 = mVelocity;
            velocity4->setAdd(*velocity4, mAddedVelocity);
            sead::Vector3f* velocity5 = mVelocity;
            velocity5->setAdd(*velocity5, *(sead::Vector3f*)field<s32>(b160, 0xC8));
            sead::Vector3f* velocity6 = mVelocity;
            velocity6->setMul(*velocity6, mSpeedRate);
        } else {
            mVelocity->x = mInput->x;
            mVelocity->z = mInput->z;
        }
    L7D:;
        mCountsAsOnGround = false;
        mIsGoingUp = false;
        mIsGoingDown = false;
        if (bits(mWallInfo->mScale) == 0x3F800000) {
            sead::Vector3f* velocity7 = mVelocity;
            f32 x21 = velocity7->x;
            if (x21 != 0.0f || velocity7->z != 0.0f || mCarryMove.x != 0.0f || mCarryMove.z != 0.0f) {
                if ((mGround.mFlags & 1) == 0) {
                    sead::Vector3f* position = mPosition;
                    position->x = x21 + mCarryMove.x + position->x;
                    sead::Vector3f* position2 = mPosition;
                    position2->z = mVelocity->z + mCarryMove.z + position2->z;
                } else {
                    s32 x22 = bits(mGround.mNormal.x);
                    field<f32>(b160, 0x30) = -mGround.mNormal.z;
                    field<f32>(b160, 0x34) = 0.0f;
                    field<s32>(b160, 0x38) = x22;
                    sinCos((f32*)((s32)b160 + 0x54), (f32*)((s32)b160 + 0x58), mGround.getSlopeAngle());
                    field<f32>(b160, 0x60) = 0.0f;
                    field<f32>(b160, 0x64) = 0.0f;
                    field<f32>(b160, 0x68) = 0.0f;
                    crossProduct((sead::Vector3f*)((s32)b160 + 16), (sead::Vector3f*)((s32)b160 + 0x30), &mGround.mNormal);
                    f32 x31 = field<f32>(b160, 0x10);
                    f32 x32 = field<f32>(b160, 0x18);
                    field<f32>(b160, 0x0) = x31;
                    field<f32>(b160, 0x8) = x32;
                    field<f32>(b160, 0x4) = 0.0f;
                    if (x31 != 0.0f || x32 != 0.0f) {
                        ((sead::Vector3f*)b160)->normalize();
                        u8 flags2 = mGround.mFlags;
                        ((sead::Vector3f*)((s32)b160 + 0x48))->setMul(*(sead::Vector3f*)b160, ((flags2 & 1) == 0 || ((flags2 & 2) != 0 && (flags2 & 4) == 0) ? mGravityRate : 1.0f) * 0.025f);
                        copy<3>((void*)((s32)b160 + 16), (void*)((s32)b160 + 0x48));
                        ((sead::Vector3f*)((s32)b160 + 0x48))->setMul(*(sead::Vector3f*)((s32)b160 + 16), field<f32>(b160, 0x54));
                        copy<3>((void*)((s32)b160 + 32), (void*)((s32)b160 + 0x48));
                        ((sead::Vector3f*)((s32)b160 + 0x48))->setMul(*(sead::Vector3f*)((s32)b160 + 32), field<f32>(b160, 0x58));
                        copy<3>((void*)((s32)b160 + 0x3C), (void*)((s32)b160 + 0x48));
                        ((sead::Vector3f*)((s32)b160 + 0x60))->setAdd(*(sead::Vector3f*)((s32)b160 + 0x60), *(sead::Vector3f*)((s32)b160 + 0x3C));
                    }
                    f32 grip2 = mGrip;
                    sead::Vector3f* velocity8 = mVelocity;
                    velocity8->setMulAdd(grip2 + (1.0f - grip2) * 0.015625f, *(sead::Vector3f*)((s32)b160 + 0x60), *velocity8);
                    sead::Vector3f* velocity9 = mVelocity;
                    sead::Vector3f* position3 = mPosition;
                    f32 x53 = velocity9->x;
                    f32 slopeDot = field<f32>(b160, 0x38) * x53 - field<f32>(b160, 0x30) * velocity9->z;
                    position3->x = position3->x + (x53 + mCarryMove.x) * field<f32>(b160, 0x58);
                    sead::Vector3f* position4 = mPosition;
                    position4->z = position4->z + (mVelocity->z + mCarryMove.z) * field<f32>(b160, 0x58);
                    sead::Vector3f* velocity10 = mVelocity;
                    f32 x55 = velocity10->x;
                    z = velocity10->z;
                    f32 z2 = mCarryMove.z;
                    f32 speed = __builtin_sqrtf(x55 * x55 + z * z);
                    f32 x57 = mCarryMove.x;
                    f32 carrySpeed = __builtin_sqrtf(x57 * x57 + z2 * z2);
                    if (!(slopeDot < 0.0f)) {
                        sead::Vector3f* position5 = mPosition;
                        position5->y = position5->y - (speed + carrySpeed) * field<f32>(b160, 0x54) * 2.0f;
                        mIsGoingDown = true;
                    } else {
                        sead::Vector3f* position6 = mPosition;
                        position6->y = position6->y + (speed + carrySpeed) * field<f32>(b160, 0x54);
                        mIsGoingUp = true;
                    }
                }
            }
            sead::Vector3f* position7 = mPosition;
            position7->y = mVelocity->y + mCarryMove.y + position7->y;
        }
        clearContacts();
        s32 isOutOfWall = bits(mWallInfo->mScale) == 0x3F800000 ? 1 : 0;
        mIsOutOfWall = isOutOfWall;
        if (isOutOfWall != 0) {
            new ((void*)((s32)b160 + 128)) ContactQuery();
            new ((void*)((s32)b160 + 0x54)) SweepQuery((ContactQuery*)((s32)b160 + 128));
            memcpy((void*)((s32)b160 + 4), (void*)((s32)b160 + 0x54), 0x2A);
            field<f32>(b160, 0x30) = 2.0f;
            field<f32>(b160, 0x34) = 0.0f;
            field<f32>(b160, 0x38) = 0.85f;
            field<f32>(b160, 0x3C) = 0.0f;
            field<s32>(b160, 0x20) = (s32)mPosition;
            field<s32>(b160, 0x24) = (s32)mPrevPosition;
            field<s32>(b160, 0x18) = 0x5BF;
            field<s32>(b160, 0x10) = mPlayerId;
            sCollisionMgr->cachePolygonsForSweep((SphereSweepQuery*)((s32)b160 + 4), 0xFF, 0);
        }
        if (mPosition->y > -20.0f) {
            if (ignoresCollision == 1) {
                mGround.mFlags = mPrevGround.mFlags;
                mGround.mKind = mPrevGround.mKind;
                field<u16>(this, 0x326) = field<u16>(this, 0x302);
                mGround.mCodes = mPrevGround.mCodes;
                mGround.mActorId = mPrevGround.mActorId;
                mGround.mMaterial = mPrevGround.mMaterial;
                mGround.mDepth = mPrevGround.mDepth;
                mGround.mIsFromWall = mPrevGround.mIsFromWall;
                field<u16>(this, 0x345) = field<u16>(this, 0x321);
                field<u8>(this, 0x347) = field<u8>(this, 0x323);
                mGround.mNormal.x = 0.0f;
                mGround.mNormal.y = 1.0f;
                mGround.mNormal.z = 0.0f;
                bool followsGround = mPlayer->mStateMgr->followsGround();
                if (followsGround) {
                    copy<3>((void*)((s32)b160 + 0x38), mPosition);
                    sead::Vector3f* position8 = mPosition;
                    y = bits(position8->y);
                    s32 z3 = bits(position8->z);
                    field<s32>(b160, 0x44) = bits(position8->x);
                    field<s32>(b160, 0x48) = y;
                    field<s32>(b160, 0x4C) = z3;
                    field<f32>(b160, 0x3C) += 1.0f;
                    field<f32>(b160, 0x48) = flt(y) - 20.0f;
                    field<s32>(b160, 0x8) = 0xF;
                    new ((void*)((s32)b160 + 0x54)) ContactQuery();
                    new ((void*)((s32)b160 + 0xC)) SweepQuery((ContactQuery*)((s32)b160 + 0x54));
                    field<u8>(b160, 0x34) = 1;
                    f32 groundY = -3.40282347e38f;
                    field<s32>(b160, 0x10) = (s32)&mGroundDelegate;
                    field<s32>(b160, 0x2C) = (s32)b160 + 0x38;
                    field<s32>(b160, 0x28) = (s32)b160 + 0x44;
                    mHighestContact.y = groundY;
                    bool hasGround = sCollisionMgr->checkLine((SweepQuery*)((s32)b160 + 0xC), field<s32>(b160, 0x8));
                    sead::Vector3f* position9 = mPosition;
                    if (hasGround) groundY = mHighestContact.y;
                    f32 y3 = position9->y;
                    if (y3 <= groundY && !(groundY >= y3 + 0.5f)) position9->y = groundY;
                }
                if (bits(mWallInfo->mScale) == 0x3F800000) {
                    s16 state = mPlayer->mStateMgr->mState;
                    if (state != 0x63 && state != 0x64 && state != 0x65 && state != 0x66) collide(true, false);
                } else {
                    collideMerged();
                }
                s16 state2 = mPlayer->mStateMgr->mState;
                if (state2 == 0x66 || state2 == 0x64 || state2 == 0x65 || state2 == 0x63) {
                    mGround.reset();
                    field<s32>(b160, 0x0) = (s32)data_006F0F80;
                    field<f32>(b160, 0x1C) = 0.0f;
                    field<u16>(b160, 0x48) = 0x1F;
                    field<s32>(b160, 0x48) = 0x1F;
                    u16 v15 = field<u16>(b160, 0x48);
                    field<s32>(b160, 0x24) = 0;
                    field<s32>(b160, 0x28) = 0;
                    field<u16>(b160, 0x20) = v15;
                    field<s32>(b160, 0x30) = 0;
                    field<s32>(b160, 0x34) = 0;
                    field<u8>(b160, 0x38) = 0;
                    field<s32>(b160, 0x4) = bits(sead::Vector3f::ey.x);
                    field<s32>(b160, 0x8) = (s32)data_007A9240;
                    field<s32>(b160, 0xC) = (s32)data_007A9244;
                    field<u16>(b160, 0x48) = 0xA2;
                    field<u16>(b160, 0x20) = 0xA2;
                    mGround.add((ContactInfo*)b160, false);
                }
            } else if (!ignoresCollision) {
                if (bits(mWallInfo->mScale) == 0x3F800000) {
                    updateGroundAndSafePoint();
                } else {
                    collideMerged();
                }
                mPlayer->mEventPlayer.setMaterial(mGround.mMaterial);
            }
            bool canSearchWall = mPlayer->mStateMgr->canSearchWall();
            if (canSearchWall) {
                field<s32>(b160, 0xDC) = mWallInfo->mIsFlipped;
                field<f32>(b160, 0x4C) = 0.0f;
                field<f32>(b160, 0x5C) = 1.0f;
                field<f32>(b160, 0x60) = 1.0f;
                field<f32>(b160, 0x64) = 1.0f;
                field<s32>(b160, 0x68) = 0;
                field<s32>(b160, 0x6C) = 0;
                field<f32>(b160, 0x74) = 1.0f;
                field<s32>(b160, 0x7C) = 4;
                field<s32>(b160, 0x80) = (s32)b160 + 0x84;
                field<u8>(b160, 0x98) = 0;
                field<u8>(b160, 0x99) = 0;
                field<s32>(b160, 0x78) = 0;
                field<u8>(b160, 0x9A) = 0;
                field<s32>(b160, 0x94) = 0;
                field<u8>(b160, 0x9B) = 0;
                field<s32>(b160, 0x9C) = 0;
                field<s32>(b160, 0xA0) = 0;
                field<s32>(b160, 0xA4) = 0;
                ((sead::Vector3f*)((s32)b160 + 0xA8))->setSub(*mPosition, *mPrevPosition);
                copy<3>((void*)((s32)b160 + 0xE0), (void*)((s32)b160 + 0xA8));
                if (bits(mWallInfo->mScale) == 0x3F800000 || mPlayer->mStateMgr->getStateGroup() == cPlayerStateGroup_PreWall) {
                    PlayerStateGroup stateGroup = mPlayer->mStateMgr->getStateGroup();
                    if (stateGroup == cPlayerStateGroup_PreWall) {
                        field<f32>(b160, 0x48) = 0.95f;
                        goto L314;
                    }
                    mFresco->setModel(1);
                    unk54 = 0.0f;
                    field<f32>(b160, 0x4C) = 0.0f;
                    sead::Vector3f* position10 = mPosition;
                    field<s32>(b160, 0x4) = bits(position10->x);
                    f32 y4 = position10->y;
                    field<f32>(b160, 0x8) = y4;
                    field<s32>(b160, 0xC) = bits(position10->z);
                    field<f32>(b160, 0x8) = (sStageMgr->mLocation.mCourse == cCourse_DungeonWater && (mGround.mCodes & 2) != 0 && mGround.mMaterial == cMaterial_Water ? -0.18f : 0.0f) + y4;
                    sead::Matrix34f* matrix = mPlayerModel->getMatrix();
                    m = bits(matrix->m[1][0]);
                    s32 m2 = bits(matrix->m[2][0]);
                    field<s32>(b160, 0x10) = bits(matrix->m[0][0]);
                    field<s32>(b160, 0x14) = m;
                    field<s32>(b160, 0x18) = m2;
                    s32 m3 = bits(matrix->m[1][1]);
                    s32 m4 = bits(matrix->m[2][1]);
                    field<s32>(b160, 0x1C) = bits(matrix->m[0][1]);
                    field<s32>(b160, 0x20) = m3;
                    field<s32>(b160, 0x24) = m4;
                    f32 m5 = matrix->m[1][2];
                    s32 m6 = bits(matrix->m[2][2]);
                    field<s32>(b160, 0x28) = bits(matrix->m[0][2]);
                    field<f32>(b160, 0x2C) = m5;
                    field<s32>(b160, 0x30) = m6;
                    field<f32>(b160, 0x34) = 0.0f;
                    field<f32>(b160, 0x38) = 0.0f;
                    field<s32>(b160, 0x68) = 0;
                    field<s32>(b160, 0x6C) = 0;
                    field<s32>(b160, 0xA0) = 0;
                    ((sead::Vector3f*)((s32)b160 + 0xCC))->setMul(*(sead::Vector3f*)((s32)b160 + 0x1C), 0.05f);
                    copy<3>((void*)((s32)b160 + 0xA8), (void*)((s32)b160 + 0xCC));
                    ((sead::Vector3f*)((s32)b160 + 4))->setAdd(*(sead::Vector3f*)((s32)b160 + 4), *(sead::Vector3f*)((s32)b160 + 0xA8));
                    field<f32>(b160, 0x3C) = 0.0f;
                    field<f32>(b160, 0x40) = 0.0f;
                    field<f32>(b160, 0x44) = 0.0f;
                    field<f32>(b160, 0x50) = 1.94f;
                    field<f32>(b160, 0x54) = 0.85f;
                    field<f32>(b160, 0x58) = 0.85f;
                    field<f32>(b160, 0x64) = 0.98f;
                    field<f32>(b160, 0x70) = 0.8f;
                    field<s32>(b160, 0x9C) = (s32)b160 + 0xE0;
                    field<u8>(b160, 0x9B) = mIsOutOfWall;
                    field<s32>(b160, 0x94) = (s32)mAreaWalls;
                } else {
                    updateFrescoAnim();
                    field<f32>(b160, 0x3C) = 0.0f;
                    field<f32>(b160, 0x40) = 0.0f;
                    field<f32>(b160, 0x44) = 0.0f;
                    mWallInfo->getMove((sead::Vector3f*)((s32)b160 + 0x3C), &mWallTracer->mPosition);
                    copy<2>((void*)((s32)b160 + 0x34), mVelocity);
                    sead::Matrix33f* matrix33f = &mWallTracer->mAxes;
                    field<s32>(b160, 0x10) = bits(matrix33f->m[0][0]);
                    field<s32>(b160, 0x14) = bits(matrix33f->m[0][1]);
                    field<s32>(b160, 0x18) = bits(matrix33f->m[0][2]);
                    field<s32>(b160, 0x1C) = bits(matrix33f->m[1][0]);
                    field<s32>(b160, 0x20) = bits(matrix33f->m[1][1]);
                    field<s32>(b160, 0x24) = bits(matrix33f->m[1][2]);
                    field<s32>(b160, 0x28) = bits(matrix33f->m[2][0]);
                    field<s32>(b160, 0x2C) = bits(matrix33f->m[2][1]);
                    field<s32>(b160, 0x30) = bits(matrix33f->m[2][2]);
                    sead::Vector3f* vector3f = &mWallTracer->mPosition;
                    field<s32>(b160, 0x4) = bits(vector3f->x);
                    field<s32>(b160, 0x8) = bits(vector3f->y);
                    field<s32>(b160, 0xC) = bits(vector3f->z);
                    field<s32>(b160, 0xA0) = (s32)&mWallTracer->mActorId;
                    field<s32>(b160, 0xA4) = (s32)&mWallTracer->mPolygonIndex;
                    field<f32>(b160, 0x50) = 1.94f;
                    field<f32>(b160, 0x54) = 0.85f;
                    field<f32>(b160, 0x58) = 0.85f;
                    field<f32>(b160, 0x64) = 0.98f;
                    field<f32>(b160, 0x70) = 1.0f;
                    field<s32>(b160, 0x74) = bits(mWallSteepness);
                    field<u8>(b160, 0x98) = (u16)mPlayer->mStateMgr->mState == 0x5F ? 1 : 0;
                    field<u8>(b160, 0x99) = field<u8>(this, 0x52A);
                    field<u8>(b160, 0x9A) = 1;
                    field<u8>(b160, 0x9B) = 0;
                    field<s32>(b160, 0x94) = (s32)mAreaWalls;
                    f32 x114 = mVelocity->x;
                    PlayerStateMgr* stateMgr = mPlayer->mStateMgr;
                    field<u16>(b160, 0x0) = mWallTracer->mAttribute;
                    if (!(x114 > 0.0f)) x114 = -x114;
                    mFresco->updateModel((WallTraceArg*)((s32)b160 + 4), stateMgr->mState, field<s32>(b160, 0xDC), x114, field<s32>(b160, 0x0));
                    field<f32>(b160, 0x5C) = 0.7225f;
                    field<f32>(b160, 0x60) = 0.7225f;
                }
                field<f32>(b160, 0x48) = 0.95f;
                mWallTracer->trace((WallTraceArg*)((s32)b160 + 4));
                if (mWallTracer->mResult == 2 && (field<f32>(b160, 0x34) != 0.0f || field<f32>(b160, 0x38) != 0.0f)) {
                    field<f32>(b160, 0x34) = 0.0f;
                    field<f32>(b160, 0x38) = 0.0f;
                    mWallTracer->trace((WallTraceArg*)((s32)b160 + 4));
                }
                sead::Vector3f* wall = &mWallTracer->mPosition;
                mWallInfo->mIsLeavingForbidden = false;
                s32 hasWall = field<u8>(wall, 0x6E);
                PlayerWallInfo* wallInfo3 = mWallInfo;
                if (hasWall != 0) hasWall = 1;
                wallInfo3->mHasWall = hasWall;
                if (field<u8>(wall, 0x6E) == 0) {
                    PlayerWallInfo* wallInfo4 = mWallInfo;
                    if (bits(wallInfo4->mScale) == 0x3F800000) {
                        wallInfo4->mFramesWithoutWall = 0;
                    } else {
                        s32 framesWithoutWall = (u8)(wallInfo4->mFramesWithoutWall + 1);
                        wallInfo4->mFramesWithoutWall = framesWithoutWall;
                        if ((u32)framesWithoutWall >= 3) mPlayer->enterOrLeaveWall(true, false);
                    }
                    PlayerWallInfo* wallInfo5 = mWallInfo;
                    f32 x131 = sead::Vector3f::ez.x;
                    f32 y5 = sead::Vector3f::ez.y;
                    wallInfo5->mNormal.z = sead::Vector3f::ez.z;
                    wallInfo5->mNormal.x = x131;
                    wallInfo5->mNormal.y = y5;
                } else {
                    f32 x132 = field<f32>(wall, 0x34);
                    s32 v40 = field<s32>(wall, 0x38);
                    f32 x133 = field<f32>(wall, 0x48);
                    f32 x134 = field<f32>(wall, 0x4C);
                    f32 x135 = field<f32>(wall, 0x50);
                    s32 v41 = (s32)((u8*)mWallInfo + 0x18);
                    field<f32>(v41, 0x0) = field<f32>(wall, 0x30);
                    field<f32>(v41, 0x4) = x132;
                    field<s32>(v41, 0x8) = v40;
                    field<f32>(v41, 0xC) = x133;
                    field<f32>(v41, 0x10) = x134;
                    field<f32>(v41, 0x14) = x135;
                    PlayerWallInfo* wallInfo6 = mWallInfo;
                    f32 x136 = field<f32>(wall, 0x40);
                    f32 x137 = field<f32>(wall, 0x44);
                    f32 x138 = field<f32>(wall, 0x54);
                    f32 x139 = field<f32>(wall, 0x58);
                    f32 x140 = field<f32>(wall, 0x5C);
                    field<f32>(wallInfo6, 0x30) = field<f32>(wall, 0x3C);
                    field<f32>(wallInfo6, 0x34) = x136;
                    field<f32>(wallInfo6, 0x38) = x137;
                    field<f32>(wallInfo6, 0x3C) = x138;
                    field<f32>(wallInfo6, 0x40) = x139;
                    field<f32>(wallInfo6, 0x44) = x140;
                    PlayerWallInfo* wallInfo7 = mWallInfo;
                    if (bits(wallInfo7->mScale) == 0x3F800000) {
                        f32 steepness = mWallTracer->mAxes.m[1][1];
                        if (steepness < 0.0f) {
                            steepness = 0.0f;
                        } else if (steepness > 1.0f) {
                            steepness = 1.0f;
                        }
                        mWallSteepness = steepness;
                        copy<3>(&mWallInfo->mNormal, (u8*)wall + 0x24);
                        if ((field<u16>(wall, 0x6C) & 0x7E0) == 0x1E0) mWallTracer->mResult = 0;
                    } else {
                        wallInfo7->mFramesWithoutWall = 0;
                        sead::Vector3f* position11 = mPosition;
                        ((sead::Vector3f*)((s32)b160 + 0xEC))->setMul(*(sead::Vector3f*)((u8*)wall + 0x24), 0.01f);
                        copy<3>((void*)((s32)b160 + 0xFC), (void*)((s32)b160 + 0xEC));
                        ((sead::Vector3f*)((s32)b160 + 0xEC))->setAdd(*wall, *(sead::Vector3f*)((s32)b160 + 0xFC));
                        copy<3>(position11, (void*)((s32)b160 + 0xEC));
                        field<s32>(b160, 0xA8) = (s32)mAngle;
                        s32 angle2 = getAngle(field<f32>(wall, 0xC), field<f32>(wall, 0x14));
                        s32 isFlipped = field<s32>(b160, 0xDC);
                        field<s32>(field<s32>(b160, 0xA8), 0x0) = angle2;
                        if (isFlipped != 0) {
                            s32* angle7 = mAngle;
                            *angle7 += (s32)(s32)0x80000000;
                        }
                        f32 x148 = field<f32>(wall, 0x28);
                        f32 x149 = field<f32>(wall, 0x2C);
                        sead::Vector3f* vector3f3 = &mWallInfo->mNormal;
                        vector3f3->x = field<f32>(wall, 0x24);
                        vector3f3->y = x148;
                        vector3f3->z = x149;
                        mWallInfo->mActorId = field<s32>(wall, 0x64);
                        bool sideNormal = mWallTracer->getSideNormal((sead::Vector3f*)((s32)b160 + 0xCC), mKeepsSideNormals, (isFlipped == 0 ? 1.0f : -1.0f) * 3.0f);
                        if (!sideNormal) {
                            mWallAngle = getAngle(field<f32>(wall, 0x24), field<f32>(wall, 0x2C));
                        } else {
                            mWallAngle = getAngle(field<f32>(b160, 0xCC), field<f32>(b160, 0xD4));
                        }
                        if ((field<u16>(wall, 0x6C) & 0x7E0) == 0x1E0) mWallInfo->mIsLeavingForbidden = true;
                        f32 wallSpeed = mVelocity->x;
                        if (!(-1.1920929e-7f <= wallSpeed) || !(wallSpeed <= 1.1920929e-7f)) {
                            f32 steepness2 = mWallTracer->mAxes.m[1][1];
                            if (steepness2 < 0.0f) {
                                steepness2 = 0.0f;
                            } else if (steepness2 > 1.0f) {
                                steepness2 = 1.0f;
                            }
                            f32 wallSteepness = mWallSteepness;
                            mWallSteepness = wallSteepness + (steepness2 - wallSteepness) * 0.1f;
                        }
                    }
                }
                mKeepsSideNormals = false;
                mAreaWalls = NULL;
                if (bits(mWallInfo->mScale) != 0x3F800000) mFresco->updateBlinkAndScroll();
                WallTracer* wallTracer = mWallTracer;
                s32 i = 0;
                WallTracerWork* sWallTracerWork2 = sWallTracerWork;
                if (sWallTracerWork2->mPolygons.mPtrNum > 0) {
                    do {
                        WallPolygon* p2 = sWallTracerWork2->mPolygons.unsafeAt(i);
                        i++;
                        p2->mOwnerId = (s32)sWallTracerWork2->mFreePolygons;
                        sWallTracerWork2->mFreePolygons = p2;
                    } while (sWallTracerWork2->mPolygons.mPtrNum > i);
                }
                sWallTracerWork2->mPolygons.mPtrNum = 0;
                s32 j = 0;
                if (sWallTracerWork2->mBodyPolygons.mPtrNum > 0) {
                    do {
                        WallPolygon* p3 = sWallTracerWork2->mBodyPolygons.unsafeAt(j);
                        j++;
                        p3->mOwnerId = (s32)sWallTracerWork2->mFreeBodyPolygons;
                        sWallTracerWork2->mFreeBodyPolygons = p3;
                    } while (sWallTracerWork2->mBodyPolygons.mPtrNum > j);
                }
                sWallTracerWork2->mBodyPolygons.mPtrNum = 0;
                sWallTracerWork2->mClipTriangleNum = 0;
                ((sead::ListImpl*)&wallTracer->mSidePolygons)->clear();
                ((sead::ListImpl*)&wallTracer->mUpPolygons)->clear();
                goto L406;
            }
        L314:;
            mWallTracer->clearActor();
        L406:;
            for (s32 k = 0; mWalls.mNormalNum > k; k++) {
                s32 v47 = (s32)((u8*)this + k * 12);
                field<f32>(v47, 0x34C) = 0.0f;
                ((sead::Vector3f*)(v47 + 0x348))->normalize();
            }
            if ((!ignoresCollision || ignoresCollision == 1) && bits(mWallInfo->mScale) == 0x3F800000) {
                PlayerObject* player = mPlayer;
                if (!mIgnoresMaterial) {
                    PlayerStateMgr* stateMgr2 = player->mStateMgr;
                    s16 state3 = stateMgr2->mState;
                    if (state3 != 0x4E && state3 != 4 && state3 != 5 && state3 != 0x3B) {
                        s32 codes3 = mGround.mCodes;
                        f32 grip_ = 0.02f;
                        if ((codes3 & 128) == 0) {
                            if ((codes3 & 2) == 0) goto L4B0;
                        } else {
                            if (mGround.mMaterial == cMaterial_Water) {
                                minStep = 0.0f;
                                field<f32>(b160, 0x8) = minStep;
                                field<f32>(b160, 0xC) = minStep;
                                field<f32>(b160, 0x10) = minStep;
                                velocity11 = mVelocity;
                                vector3f4 = (sead::Vector3f*)((s32)b160 + 8);
                                grip3 = mWaterGripRate * grip_;
                                maxStep = 3.40282347e38f;
                                goto L565;
                            }
                            if ((codes3 & 2) == 0) goto L4B0;
                        }
                        if (mGround.mMaterial == cMaterial_Ice) {
                            sead::Vector3f* input = mInput;
                            vector3f4 = (sead::Vector3f*)((s32)b160 + 8);
                            f32 x162 = input->x;
                            f32 x163 = x162;
                            f32 x164 = 0.0f;
                            if (x163 == x164) {
                                x162 = input->y;
                                x163 = x162;
                                x164 = 0.0f;
                                if (x163 == x164) x162 = input->z;
                            }
                            field<f32>(b160, 0x8) = 0.0f;
                            field<f32>(b160, 0xC) = 0.0f;
                            field<f32>(b160, 0x10) = 0.0f;
                            velocity11 = mVelocity;
                            if (x163 == x164) {
                                x163 = x162;
                                x164 = 0.0f;
                            }
                            f32 slipperyGripRate = mSlipperyGripRate;
                            maxStep = 3.40282347e38f;
                            if (x163 != x164) grip_ = 0.05f;
                            grip3 = slipperyGripRate * grip_;
                            minStep = 0.0009999999f;
                            goto L565;
                        }
                    L4B0:;
                        if (state3 != 0x3D) {
                            s32 pushVelocity = field<s32>(b160, 0xC8);
                            if (field<f32>(pushVelocity, 0x0) == 0.0f && field<f32>(pushVelocity, 0x4) == 0.0f && field<f32>(pushVelocity, 0x8) == 0.0f) {
                                if (!mTouchesWall || state3 != 7 || (u16)stateMgr2->mPrevState != 0x45) {
                                    if (ignoresCollision != 1) {
                                        u8 flags3 = mGround.mFlags;
                                        if (((flags3 & 1) == 0 && (flags3 & 8) == 0 && !mCountsAsOnGround) || mIsJumping) goto L4FA;
                                    }
                                    u8 flags4 = mGround.mFlags;
                                    if ((flags4 & 2) != 0 && (flags4 & 4) == 0) {
                                        mGrip = 0.0f;
                                    } else {
                                        mGrip = mGripRate * 0.5f;
                                    }
                                    sead::Vector3f* input2 = mInput;
                                    if (input2->x == 0.0f && input2->y == 0.0f && input2->z == 0.0f) {
                                        velocity12 = mVelocity;
                                        f32 x165 = velocity12->x - mCarryMove.x;
                                        f32 x166 = velocity12->z - mCarryMove.z;
                                        if (!(__builtin_sqrtf(x165 * x165 + x166 * x166) >= mGrip * 0.0125f)) {
                                            velocity12->x = 0.0f;
                                            velocity12->y = 0.0f;
                                            goto L4F9;
                                        }
                                    }
                                    field<f32>(b160, 0xC) = 0.0f;
                                    field<f32>(b160, 0x10) = 0.0f;
                                    field<f32>(b160, 0x14) = 0.0f;
                                    maxStep = 3.40282347e38f;
                                    minStep = 0.0009999999f;
                                    velocity11 = mVelocity;
                                    vector3f4 = (sead::Vector3f*)((s32)b160 + 0xC);
                                    grip3 = mGrip;
                                    goto L565;
                                }
                                mVelocity->x = 0.0f;
                                velocity12 = mVelocity;
                            L4F9:;
                                velocity12->z = 0.0f;
                                goto L4FA;
                            }
                        }
                        maxStep = 3.40282347e38f;
                        minStep = 0.0009999999f;
                        grip3 = 0.1f;
                        y6 = bits(mVelocity->y);
                        field<f32>(b160, 0x4) = 0.0f;
                        vector3f4 = (sead::Vector3f*)((s32)b160 + 4);
                        field<s32>(b160, 0x8) = y6;
                        field<f32>(b160, 0xC) = 0.0f;
                        velocity11 = mVelocity;
                    L565:;
                        chaseRate(velocity11, *vector3f4, grip3, minStep, maxStep);
                    }
                } else {
                    u8 flags5 = mGround.mFlags;
                    if ((u16)player->mStateMgr->mState == 0x45) {
                        if ((flags5 & 2) != 0 && (flags5 & 4) == 0) {
                            mGrip = 0.0f;
                        } else {
                            mGrip = mGripRate * 0.5f;
                        }
                        sead::Vector3f* input3 = mInput;
                        if (input3->x == 0.0f && input3->y == 0.0f && input3->z == 0.0f) {
                            sead::Vector3f* velocity13 = mVelocity;
                            f32 x171 = velocity13->x - mCarryMove.x;
                            f32 x172 = velocity13->z - mCarryMove.z;
                            if (!(__builtin_sqrtf(x171 * x171 + x172 * x172) >= mGrip * 0.0125f)) {
                                velocity13->x = 0.0f;
                                velocity13->y = 0.0f;
                                velocity13->z = 0.0f;
                                goto L4FA;
                            }
                        }
                        field<f32>(b160, 0xC) = 0.0f;
                        field<f32>(b160, 0x10) = 0.0f;
                        field<f32>(b160, 0x14) = 0.0f;
                        chaseRate(mVelocity, *(sead::Vector3f*)((s32)b160 + 0xC), mGrip, 0.0009999999f, 3.40282347e38f);
                    } else {
                        if ((flags5 & 2) != 0 && (flags5 & 4) == 0) {
                            mGrip = 0.0f;
                        } else {
                            mGrip = mGripRate * 0.5f;
                        }
                        sead::Vector3f* input4 = mInput;
                        if (input4->x == 0.0f && input4->y == 0.0f && input4->z == 0.0f) {
                            sead::Vector3f* velocity14 = mVelocity;
                            f32 x177 = velocity14->x - mCarryMove.x;
                            f32 x178 = velocity14->z - mCarryMove.z;
                            if (!(__builtin_sqrtf(x177 * x177 + x178 * x178) >= mGrip * 0.0125f)) {
                                velocity14->x = 0.0f;
                                mVelocity->z = 0.0f;
                                goto L4FA;
                            }
                        }
                        s32 y7 = bits(mVelocity->y);
                        field<f32>(b160, 0xC) = 0.0f;
                        field<s32>(b160, 0x10) = y7;
                        field<f32>(b160, 0x14) = 0.0f;
                        chaseRate(mVelocity, *(sead::Vector3f*)((s32)b160 + 0xC), mGrip, 0.0009999999f, 3.40282347e38f);
                    }
                }
            L4FA:;
                if (mCarryMove.x == 0.0f && mCarryMove.y == 0.0f && mCarryMove.z == 0.0f && mPlayer->mStateMgr->isInAir()) chaseRate(mVelocity, sead::Vector3f::zero, 0.015625f, 0.0009999999f, 3.40282347e38f);
                bool isWalking = mPlayer->mStateMgr->isWalking();
                if (isWalking) {
                    u8 flags6 = mGround.mFlags;
                    if ((flags6 & 1) != 0 || (flags6 & 8) != 0 || mCountsAsOnGround) slideAroundCorner();
                }
            }
            mPlayer->updateModelMaterial(mGround.mMaterial, mGround.mKind);
            Material splashMaterial = mSplashMaterial;
            mPlayer->setSplashEffect(splashMaterial != cMaterial_Default ? 1 : 0, splashMaterial);
            resetFrame();
            sSoundMgr->setGroundMaterial(mGround.mMaterial);
            return;
        }
        mTouchesValley = true;
    }
}

void PlayerMgr::setPlayer(PlayerObject* player, PlayerStateMgr* stateMgr)
{
    mPlayer = player;
    mStateMgr = stateMgr;
    PlayerMover* mover = player->mMover;
    mCarriedId = &player->mCarriedId;
    mWallInfo = &player->mWallInfo;
    mMover = mover;
    mPlayerAngle = &player->mAngle;
    mPlayerPosition = &player->mPosition;
    mPlayerVelocity = &player->mVelocity;
}

PlayerMgr* PlayerMgr::createInstance(sead::Heap* heap)
{
    if (!sPlayerMgr) {
        void* memory = operator new[](0x30, heap, 4);
        void* mgr = memory;
        if (!mgr) {
            sPlayerMgrDisposer = (sead::IDisposer*)mgr;
            mgr = NULL;
        } else {
            new (memory) PlayerMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
            sPlayerMgrDisposer = (sead::IDisposer*)memory;
            field<s32>(mgr, 0x10) = 0;
            field<s32>(mgr, 0x14) = 0;
            field<s32>(mgr, 0x18) = 0;
            field<s32>(mgr, 0x1C) = 0;
            field<s32>(mgr, 0x20) = 0;
            field<s32>(mgr, 0x24) = 0;
            field<s32>(mgr, 0x28) = 0;
            field<s32>(mgr, 0x2C) = 0;
        }
        sPlayerMgr = (PlayerMgr*)mgr;
    }
    return sPlayerMgr;
}

bool PlayerColliders::checkBodyHit(bool checksGroundBody, bool checksModelBody)
{
    HitQuery query;
    s32 v = (s32)((u8*)this + 0x33C);
    field<u8>(v, 0x3) = 0;
    field<f32>(v, 0x4) = 0.0f;
    field<f32>(v, 0x8) = 0.0f;
    field<f32>(v, 0xC) = 0.0f;
    field<s32>(v, 0x10) = 0;
    field<s32>(v, 0x14) = 0;
    field<f32>(v, 0x18) = 0.0f;
    field<f32>(v, 0x1C) = 0.0f;
    field<f32>(v, 0x20) = 0.0f;
    field<f32>(v, 0x24) = 0.0f;
    field<f32>(v, 0x28) = 0.0f;
    field<f32>(v, 0x2C) = 0.0f;
    mHasHardHit = false;
    if (checksGroundBody) {
        query.mContactDelegate = NULL;
        query.mFilterDelegate = NULL;
        field<s32>(&query, 0x10) = (u16)-1 | v & (-0x10000);
        query.mOwnerId = 0;
        query.mCodeMask = 0xFF;
        query.mHitAttr = NULL;
        query.mShape = NULL;
        query.unk20 = 0;
        s32 ownerId = mBodyCollider.mOwnerId;
        query.mShape = &mBodyShape;
        query.mOwnerId = ownerId;
        query.mCorrection = &mHitCorrection;
        query.mContactDelegate = (ContactDelegate*)&mBodyDelegate;
        HitAttr* bodyHitAttr = mBodyHitAttr;
        query.unk20 = 1;
        query.mHitAttr = bodyHitAttr;
        mIsGroundBody = true;
        v = sCollisionMgr->checkHit(&query, 0xC);
    }
    if (checksModelBody) {
        query.mCorrection = NULL;
        query.mContactDelegate = NULL;
        query.mFilterDelegate = NULL;
        query.mRoom = -1;
        query.mOwnerId = 0;
        query.mCodeMask = 0xFF;
        query.mHitAttr = NULL;
        query.mShape = NULL;
        query.unk20 = 0;
        s32 ownerId2 = mBodyCollider.mOwnerId;
        query.mShape = &mBodyCheckShape;
        query.mContactDelegate = (ContactDelegate*)&mBodyDelegate;
        query.mOwnerId = ownerId2;
        HitAttr* bodyHitAttr2 = mBodyHitAttr;
        query.unk20 = 1;
        query.mHitAttr = bodyHitAttr2;
        mIsGroundBody = false;
        sCollisionMgr->checkHit(&query, 0xC);
    }
    return mIsHit;
}

bool PlayerColliders::checkShieldHit()
{
    HitQuery hitQuery;
    s32 r3;
    if (!mPlayer->isShieldUp() || bits(mPlayer->mWallInfo.mScale) != 0x3F800000) return false;
    mShieldShape.mAttribute = 0xE0;
    mShieldShape.mFlags |= 0x70;
    hitQuery.mCorrection = NULL;
    hitQuery.mCodeMask = 0xFF;
    hitQuery.mContactDelegate = NULL;
    hitQuery.mFilterDelegate = NULL;
    hitQuery.mOwnerId = 0;
    field<s32>(&hitQuery, 0x10) = (u32)-1 >> 16 | r3 & (-0x10000);
    hitQuery.mHitAttr = NULL;
    hitQuery.mShape = NULL;
    hitQuery.unk20 = 0;
    s32 id = mPlayer->mId;
    hitQuery.mCodeMask = -1;
    hitQuery.mOwnerId = id;
    hitQuery.mShape = &mShieldShape;
    hitQuery.mContactDelegate = (ContactDelegate*)&mShieldDelegate;
    hitQuery.mFilterDelegate = (ContactDelegate*)&mShieldFilterDelegate;
    hitQuery.mHitAttr = mShieldHitAttr;
    return sCollisionMgr->checkHit(&hitQuery, 0xC);
}

void DeadTimer::update(bool isInEvent)
{
    if (isInEvent) return;
    bool isDead = mPlayer->isDead();
    if (!isDead) {
        mFrames = isDead;
    } else {
        s32 newFrames = mFrames + 1;
        mFrames = newFrames;
        if (newFrames >= 0x96) mPlayer->returnToSafePoint(0);
    }
}

void GameAudio3DMgr::setListenerMatrix(sead::Matrix34f* matrix)
{
    mListener->setMatrix(matrix);
}

F3 lerp(sead::Vector3f* from, sead::Vector3f* to, f32 rate)
{
    sead::Vector3f temp2;
    sead::Vector3f move;
    sead::Vector3f temp;
    f32 x;
    temp.setSub(*to, *from);
    move = temp;
    move.setMul(move, rate);
    temp2.setAdd(*from, move);
    return pack(temp2.x, temp2.y, temp2.z);
}

bool CollisionMgr::checkSphere(SphereSweepQuery* query, s32 layerMask, f32 minRate, f32 maxRate)
{
    s32 work[126];
    f32 x16;
    f32 x17;
    f32 x18;
    f32 x19;
    f32 step;
    f32 stepMax;
    s32 v42;
    s32 v43;
    s32 v44;
    s32 v38;
    s32 v39;
    s32 v40;
    s32 v41;
    f32 stepped;
    s32 v45;
    s32 v46;
    s32 v47;
    s32 v48;
    s32 v49;
    s32 v50;
    s32 v51;
    s32 v52;
    s32 v53;
    s32 v54;
    s32 v55;
    s32 v56;
    s32 v57;
    s32 v58;
    s32 hasStepHit;
    sead::Vector3f* vector3f;
    s32 v61;
    s32 j;
    s32 v62;
    s32 v63;
    s32 v64;
    s32 v65;
    s32 v66;
    s32 v67;
    s32 v69;
    s32 v72;
    sead::Vector3f* vector3f4;
    sead::Vector3f* vector3f2;
    sead::Vector3f* vector3f3;
    s32 result;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v6;
    s32 v5;
    sead::ListImpl* listImpl;
    s32 v9;
    sead::ListNode* next;
    s32 v10;
    s32 v11;
    s32 v12;
    s32 v13;
    s32 v14;
    s32 node;
    s32 body;
    sead::Vector3f* correction;
    s32 isHit;
    sead::Vector3f* end;
    s32 cellNum;
    s32 cellIndex;
    s32 v22;
    s32 listEnd2;
    s32 node2;
    s32 body2;
    sead::Vector3f* correction2;
    s32 isHit2;
    s32 v28;
    s32 nextLayer;
    sead::Vector3f* correction3;
    sead::Vector3f* correction4;
    s64 q1;
L0_0:;
    field<f32>(work, 0x1F0) = minRate;
    field<f32>(work, 0x1F4) = maxRate;
    field<f32>(work, 0x1E0) = x16;
    field<f32>(work, 0x1E4) = x17;
    field<f32>(work, 0x1E8) = x18;
    field<f32>(work, 0x1EC) = x19;
    ((sead::BoundBox3f*)((s32)work + 0x150))->set(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    s32 hasHit = 0;
    ((sead::Vector3f*)((s32)work + 0x1A8))->setSub(*query->mEnd, *query->mStart);
    f32 moveX = field<f32>(work, 0x1A8);
    f32 moveY = field<f32>(work, 0x1AC);
    f32 moveZ = field<f32>(work, 0x1B0);
    f32 length = __builtin_sqrtf(moveX * moveX + moveY * moveY + moveZ * moveZ);
    query->mLength = length;
    f32 radius = query->mRadius;
    if (!(length > radius * minRate) || !(length <= radius * maxRate)) goto L16D;
    goto L27;
L16D:;
    new (work) CollisionShapeSphere();
    ((sead::Vector3f*)((s32)work + 0x5C))->setAdd(query->mOrigin, *query->mEnd);
    copy<3>((void*)((s32)work + 4), (void*)((s32)work + 0x5C));
    ((sead::Vector3f*)((s32)work + 0x5C))->setAdd(query->mOrigin, *query->mStart);
    v2 = field<s32>(work, 0x5C);
    v3 = field<s32>(work, 0x60);
    v4 = field<s32>(work, 0x64);
    field<s32>(work, 0x1C) = v2;
    field<s32>(work, 0x20) = v3;
    field<s32>(work, 0x24) = v4;
    field<s32>(work, 0x10) = v2;
    field<s32>(work, 0x14) = v3;
    field<s32>(work, 0x18) = v4;
    field<s32>(work, 0x58) = bits(query->mRadius);
    if (((s32&)data_00709D44 & 1) != 0) goto L196;
    goto L187;
L196:;
    field<s32>(work, 0x78) = 5;
    v5 = 0;
    listImpl = &mActiveLists;
    if ((layerMask & lsl(1, field<s32>(work, 0x78))) == 0) goto L226;
    goto L1A2;
L187:;
    v6 = __cxa_guard_acquire((s32*)data_00709D44);
    if (v6 == 0) goto L196_1870;
    goto L18C;
L196_1870:;
    field<s32>(work, 0x78) = 5;
    v5 = 0;
    listImpl = &mActiveLists;
    if ((layerMask & lsl(1, field<s32>(work, 0x78))) == 0) goto L226;
    goto L1A2;
L18C:;
    data_007342CC = 0;
    data_007342D0 = 0;
    data_007342D4 = NULL;
    ((sead::PtrArrayImpl*)&data_007342CC)->setBuffer(9, (void*)data_007342D8);
    field<s32>(work, 0x78) = 5;
    v5 = 0;
    listImpl = &mActiveLists;
    if ((layerMask & lsl(1, field<s32>(work, 0x78))) == 0) goto L226;
L1A2:;
    v9 = field<s32>(listImpl, 0xC);
    next = listImpl->mStartEnd.mNext;
    field<s32>(work, 0x6C) = v9;
    v10 = (s32)((u8*)next + -v9);
    v11 = field<s32>(work, 0x78);
    field<s32>(work, 0x5C) = v11 * 3;
L1D0:;
    if (v10 != (s32)((u8*)listImpl + -field<s32>(listImpl, 0xC))) goto L1AA;
    goto L1D4;
L1AA:;
    v12 = v10 + 0xB4;
    v13 = field<s32>(work, 0x78);
    if ((u32)v13 < 6) goto L1AD_1;
    goto L1B0;
L1AD_1:;
    next = (sead::ListNode*)field<s32>(work, 0x5C);
    v12 = v12 + (field<s32>(work, 0x5C) << 2);
L1B0:;
    v14 = v10 + 0xB4;
    if ((u32)v13 < 6) goto L1B1_1;
    goto L1B2;
L1B1_1:;
    v14 = v14 + ((s32)next << 2);
L1B2:;
    node = field<s32>(v14, 0x4);
    if (node == v12) goto L1CB;
L1B5:;
    body = field<s32>(node, 0x8);
    sCheckedBody = (CollisionBody*)body;
    if (query->mOwnerId == field<s32>(body, 0x20) || field<u8>(body, 0x44) == 0) goto L1C7;
L1BD:;
    correction = query->mCorrection;
    if (correction) goto L1C2_1;
    goto L1C3;
L1C2_1:;
    correction = (sead::Vector3f*)((s32)work + 0x150);
L1C3:;
    isHit = vcall<s32>(body, 0x8, (s32)correction, (s32)query, (s32)work);
    if (isHit != 0) goto L1C6_1;
    goto L1C7;
L1C6_1:;
    hasHit = 1;
L1C7:;
    sCheckedBody = (CollisionBody*)v5;
    node = field<s32>(node, 0x4);
    if (node != v12) goto L1B5;
L1CB:;
    next = (sead::ListNode*)field<s32>(field<s32>(work, 0x6C), v10 + 0x4);
    v10 = (s32)((u8*)next + -field<s32>(work, 0x6C));
    goto L1D0;
L1D4:;
    data_007342CC = v5;
    end = query->mEnd;
    if (!end) goto L1DD;
L1D9:;
    collectCells(end, (sead::PtrArrayImpl*)&data_007342CC, field<s32>(work, 0x78));
L1DD:;
    cellNum = data_007342CC;
    cellIndex = 0;
    field<s32>(work, 0x64) = cellNum;
    if (cellNum <= 0) goto L209;
L1E2:;
    v22 = data_007342CC;
    listEnd2 = (u32)v22 > (u32)cellIndex ? data_007342D4[cellIndex].unk0 : 0;
    node2 = field<s32>((u32)v22 > (u32)cellIndex ? data_007342D4[cellIndex].unk0 : 0, 0x4);
    if (node2 == listEnd2) goto L205;
L1EF:;
    body2 = field<s32>(node2, 0x8);
    sCheckedBody = (CollisionBody*)body2;
    if (query->mOwnerId == field<s32>(body2, 0x20) || field<u8>(body2, 0x44) == 0) goto L201;
L1F7:;
    correction2 = query->mCorrection;
    if (correction2) goto L1FC_1;
    goto L1FD;
L1FC_1:;
    correction2 = (sead::Vector3f*)((s32)work + 0x150);
L1FD:;
    isHit2 = vcall<s32>(body2, 0x8, (s32)correction2, (s32)query, (s32)work);
    if (isHit2 != 0) goto L200_1;
    goto L201;
L200_1:;
    hasHit = 1;
L201:;
    sCheckedBody = (CollisionBody*)v5;
    node2 = field<s32>(node2, 0x4);
    if (node2 != listEnd2) goto L1EF;
L205:;
    cellIndex++;
    if (cellIndex < field<s32>(work, 0x64)) goto L1E2;
L209:;
    if (!query->mCorrection) goto L226;
L20C:;
    v28 = field<s32>(work, 0x78);
    if (v28 > 2 || v28 <= 0) goto L226;
L211:;
    ((sead::Vector3f*)((s32)work + 0x64))->setAdd(query->mOrigin, *query->mEnd);
    copy<3>((void*)((s32)work + 4), (void*)((s32)work + 0x64));
    ((sead::Vector3f*)((s32)work + 4))->setAdd(*(sead::Vector3f*)((s32)work + 4), *(sead::Vector3f*)((s32)work + 0x150));
    ((sead::Vector3f*)((s32)work + 4))->setAdd(*(sead::Vector3f*)((s32)work + 4), *(sead::Vector3f*)((s32)work + 0x15C));
    ((CollisionShape*)work)->update();
L226:;
    nextLayer = field<s32>(work, 0x78) - 1;
    field<s32>(work, 0x78) = nextLayer;
    if (nextLayer >= 0) goto L19C_2260;
    goto L22A;
L19C_2260:;
    if ((layerMask & lsl(1, field<s32>(work, 0x78))) == 0) goto L226;
    goto L1A2;
L22A:;
    if (hasHit != 0) goto L22B_1;
    goto L235;
L22B_1:;
    correction3 = query->mCorrection;
    if (!correction3) goto L235;
L22E:;
    correction3->setAdd(*correction3, *(sead::Vector3f*)((s32)work + 0x150));
    correction4 = query->mCorrection;
    correction4->setAdd(*correction4, *(sead::Vector3f*)((s32)work + 0x15C));
L235:;
    result = hasHit;
    goto L164;
L27:;
    stepped = 0.0f;
    field<f32>(work, 0x1A8) = moveX / length;
    field<f32>(work, 0x1AC) = field<f32>(work, 0x1AC) / length;
    field<f32>(work, 0x1B0) = field<f32>(work, 0x1B0) / query->mLength;
    field<s32>(work, 0x114) = 0;
    field<s32>(work, 0x1B8) = (s32)this;
    field<s32>(work, 0x110) = 0;
    field<s32>(work, 0x118) = 0;
    field<s32>(work, 0x1C0) = layerMask;
    field<s32>(work, 0x10C) = 0;
    field<s32>(work, 0x11C) = 1 * 0xFFFF | (u32)layerMask >> 16 << 16;
    field<s32>(work, 0x120) = 0xFF;
    field<s32>(work, 0x124) = 0;
    field<s32>(work, 0x128) = 0;
    field<s32>(work, 0x12C) = 0;
    field<f32>(work, 0x130) = stepped;
    field<u8>(work, 0x134) = 0;
    field<u8>(work, 0x135) = 1;
    memcpy((void*)((s32)work + 0x5C), (void*)((s32)work + 0x10C), 0x2A);
    field<f32>(work, 0x88) = stepped;
    copy<3>((void*)((s32)work + 0x8C), (void*)&sead::Vector3f::zero);
    memcpy((void*)((s32)work + 0x5C), query, 0x3C);
    ((sead::BoundBox3f*)((s32)work + 0x138))->set(stepped, stepped, stepped, stepped, stepped, stepped);
    hasStepHit = 0;
    if ((data_0072776C & 1) != 0 || __cxa_guard_acquire((s32*)&data_0072776C) == 0) goto L6F;
L66:;
    data_007AF404 = 0;
    data_007AF408 = 0;
    data_007AF40C = NULL;
    ((sead::PtrArrayImpl*)&data_007AF404)->setBuffer(9, (void*)data_007AF410);
L6F:;
    copy<3>((void*)((s32)work + 0x100), (void*)((s32)work + 0x1A8));
    step = field<f32>(work, 0x88);
    stepMax = sKclMinThickness - 0.1f;
    if (stepMax < step) goto L7C_1;
    goto L7D;
L7C_1:;
    step = stepMax;
L7D:;
    ((sead::Vector3f*)((s32)work + 0x100))->setMul(*(sead::Vector3f*)((s32)work + 0x100), step);
    copy<3>((void*)((s32)work + 0x184), (void*)field<s32>(work, 0x78));
    v38 = field<s32>(work, 0x7C);
    v39 = field<s32>(v38, 0x0);
    v40 = field<s32>(v38, 0x4);
    v41 = field<s32>(v38, 0x8);
    field<s32>(work, 0x178) = v39;
    field<s32>(work, 0x17C) = v40;
    field<s32>(work, 0x180) = v41;
    v42 = field<s32>(work, 0x17C);
    v43 = field<s32>(work, 0x180);
    field<s32>(work, 0xF4) = v39;
    field<s32>(work, 0xF8) = v42;
    field<s32>(work, 0xFC) = v43;
    v44 = field<s32>(work, 0x1B8) + 0xBF3C;
L90:;
    stepped += step;
    if (!(field<f32>(work, 0x80) <= stepped)) goto L9A;
    goto L95;
L9A:;
    ((sead::Vector3f*)((s32)work + 0xF4))->setAdd(*(sead::Vector3f*)((s32)work + 0xF4), *(sead::Vector3f*)((s32)work + 0x100));
    goto L9E;
L95:;
    copy<3>((void*)((s32)work + 0xF4), (void*)((s32)work + 0x184));
L9E:;
    field<s32>(work, 0x78) = (s32)work + 0xF4;
    field<s32>(work, 0x7C) = (s32)work + 0x178;
    new ((void*)((s32)work + 0x98)) CollisionShapeSphere();
    ((sead::Vector3f*)((s32)work + 0x1C8))->setAdd(*(sead::Vector3f*)((s32)work + 0x8C), *(sead::Vector3f*)((s32)work + 0xF4));
    copy<3>((void*)((s32)work + 0x9C), (void*)((s32)work + 0x1C8));
    ((sead::Vector3f*)((s32)work + 0x1D4))->setAdd(*(sead::Vector3f*)((s32)work + 0x8C), *(sead::Vector3f*)((s32)work + 0x178));
    v45 = field<s32>(work, 0x1D4);
    v46 = field<s32>(work, 0x1D8);
    v47 = field<s32>(work, 0x1DC);
    field<s32>(work, 0xB4) = v45;
    field<s32>(work, 0xB8) = v46;
    field<s32>(work, 0xBC) = v47;
    field<s32>(work, 0xA8) = v45;
    field<s32>(work, 0xAC) = v46;
    field<s32>(work, 0xB0) = v47;
    field<s32>(work, 0xF0) = field<s32>(work, 0x88);
    field<s32>(work, 0x1BC) = 5;
LBB:;
    v48 = lsl(1, field<s32>(work, 0x1BC));
    if ((field<s32>(work, 0x1C0) & v48) == 0) goto L149;
LC1:;
    v49 = field<s32>(v44, 0xC);
    v50 = field<s32>(v44, 0x4) - v49;
    v51 = field<s32>(work, 0x1BC);
    field<s32>(work, 0x16C) = v51 * 3;
LF4:;
    if (v50 != v44 - field<s32>(v44, 0xC)) goto LD0;
    goto LF8;
LD0:;
    v52 = v50 + 0xB4;
    v53 = field<s32>(work, 0x1BC);
    if ((u32)v53 < 6) goto LD3_1;
    goto LD6;
LD3_1:;
    v48 = field<s32>(work, 0x16C);
    v52 = v52 + (field<s32>(work, 0x16C) << 2);
LD6:;
    v54 = v50 + 0xB4;
    if ((u32)v53 < 6) goto LD7_1;
    goto LD8;
LD7_1:;
    v54 = v54 + (v48 << 2);
LD8:;
    v55 = field<s32>(v54, 0x4);
    if (v55 == v52) goto LF1;
LDB:;
    v56 = field<s32>(v55, 0x8);
    sCheckedBody = (CollisionBody*)v56;
    v48 = field<s32>(v56, 0x20);
    if (field<s32>(work, 0x68) != v48) goto LE0_1;
    goto LED;
LE0_1:;
    v48 = field<u8>(v56, 0x44);
    if (v48 == 0) goto LED;
LE3:;
    v57 = field<s32>(work, 0x5C);
    if (v57 != 0) goto LE8_1;
    goto LE9;
LE8_1:;
    v57 = (s32)work + 0x138;
LE9:;
    q1 = vcall<s64>(v56, 0x8, v57, (s32)work + 0x5C, (s32)work + 0x98);
    v58 = (s32)q1;
    v48 = (s32)(q1 >> 32);
    if (v58 != 0) goto LEC_1;
    goto LED;
LEC_1:;
    hasStepHit = 1;
LED:;
    sCheckedBody = NULL;
    v55 = field<s32>(v55, 0x4);
    if (v55 != v52) goto LDB;
LF1:;
    v50 = field<s32>(v50, v49 + 0x4) - v49;
    goto LF4;
LF8:;
    data_007AF404 = 0;
    vector3f = (sead::Vector3f*)field<s32>(work, 0x78);
    if (!vector3f) goto L102;
LFD:;
    ((CollisionMgr*)field<s32>(work, 0x1B8))->collectCells(vector3f, (sead::PtrArrayImpl*)&data_007AF404, field<s32>(work, 0x1BC));
L102:;
    v61 = data_007AF404;
    j = 0;
    if (v61 <= 0) goto L12C;
L106:;
    v62 = data_007AF404;
    v63 = (u32)v62 > (u32)j ? data_007AF40C[j].unk0 : 0;
    v64 = field<s32>((u32)v62 > (u32)j ? data_007AF40C[j].unk0 : 0, 0x4);
    if (v64 == v63) goto L129;
L113:;
    v65 = field<s32>(v64, 0x8);
    sCheckedBody = (CollisionBody*)v65;
    if (field<s32>(work, 0x68) == field<s32>(v65, 0x20) || field<u8>(v65, 0x44) == 0) goto L125;
L11B:;
    v66 = field<s32>(work, 0x5C);
    if (v66 != 0) goto L120_1;
    goto L121;
L120_1:;
    v66 = (s32)work + 0x138;
L121:;
    v67 = vcall<s32>(v65, 0x8, v66, (s32)work + 0x5C, (s32)work + 0x98);
    if (v67 != 0) goto L124_1;
    goto L125;
L124_1:;
    hasStepHit = 1;
L125:;
    sCheckedBody = NULL;
    v64 = field<s32>(v64, 0x4);
    if (v64 != v63) goto L113;
L129:;
    j++;
    if (j < v61) goto L106;
L12C:;
    if (field<s32>(work, 0x5C) == 0) goto L149;
L12F:;
    v69 = field<s32>(work, 0x1BC);
    if (v69 > 2 || v69 <= 0) goto L149;
L134:;
    ((sead::Vector3f*)((s32)work + 0x194))->setAdd(*(sead::Vector3f*)((s32)work + 0x8C), *(sead::Vector3f*)((s32)work + 0xF4));
    copy<3>((void*)((s32)work + 0x9C), (void*)((s32)work + 0x194));
    ((sead::Vector3f*)((s32)work + 0x9C))->setAdd(*(sead::Vector3f*)((s32)work + 0x9C), *(sead::Vector3f*)((s32)work + 0x138));
    ((sead::Vector3f*)((s32)work + 0x9C))->setAdd(*(sead::Vector3f*)((s32)work + 0x9C), *(sead::Vector3f*)((s32)work + 0x144));
    ((CollisionShape*)((s32)work + 0x98))->update();
L149:;
    v72 = field<s32>(work, 0x1BC) - 1;
    field<s32>(work, 0x1BC) = v72;
    if (v72 >= 0) goto LBB;
L14D:;
    if (hasStepHit == 0) goto L168;
    goto L14F;
L168:;
    if (!(field<f32>(work, 0x80) <= stepped)) goto L90;
    goto L163;
L14F:;
    if (field<s32>(work, 0x5C) == 0) goto L163;
L152:;
    ((sead::Vector3f*)((s32)work + 0x98))->setSub(*(sead::Vector3f*)((s32)work + 0xF4), *(sead::Vector3f*)((s32)work + 0x184));
    vector3f2 = (sead::Vector3f*)field<s32>(work, 0x5C);
    vector3f2->setAdd(*vector3f2, *(sead::Vector3f*)((s32)work + 0x138));
    vector3f3 = (sead::Vector3f*)field<s32>(work, 0x5C);
    vector3f3->setAdd(*vector3f3, *(sead::Vector3f*)((s32)work + 0x144));
    vector3f4 = (sead::Vector3f*)field<s32>(work, 0x5C);
    vector3f4->setAdd(*vector3f4, *(sead::Vector3f*)((s32)work + 0x98));
L163:;
    result = hasStepHit;
L164:;
    return result;
}

// The query begins like a HitQuery; at 1C and 20 it has the end and the start of the line.
bool CollisionMgr::checkLine(SweepQuery* query, s32 layerMask)
{
    s32 corrections[10];
    sead::Vector3f* end;
    s32 cellNum;
    s32 cellIndex;
    s32 v22;
    s32 listEnd2;
    s32 node2;
    s32 body2;
    sead::Vector3f* correction2;
    s32 isHit2;
    u8 v28;
    s32 hasHit;
    s32 nextLayer;
    s32 v2;
    sead::Vector3f* correction3;
    sead::Vector3f* correction4;
    sead::ListImpl* listImpl;
    s32 v5;
    s32 v6;
    s32 cell;
    s32 v8;
    s32 v9;
    s32 listEnd;
    s32 v12;
    s32 v10;
    s32 v13;
    s32 node;
    s32 body;
    sead::Vector3f* correction;
    s32 isHit;
    u8 v18;
L0_0:;
    ((sead::BoundBox3f*)corrections)->set(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    if (((s32&)data_00709D48 & 1) != 0) goto L1D;
    goto L10;
L1D:;
    hasHit = 0;
    mIsCheckStopped = false;
    field<s32>(corrections, 0x18) = hasHit;
    listImpl = &mCells[675].mBodies[1];
    field<s32>(corrections, 0x20) = (s32)&mActiveLists;
    if ((layerMask & lsl(1, field<s32>(corrections, 0x18))) == 0) goto L9F;
    goto L2E;
L10:;
    v2 = __cxa_guard_acquire((s32*)data_00709D48);
    if (v2 == 0) goto L1D_100;
    goto L14;
L1D_100:;
    hasHit = 0;
    mIsCheckStopped = false;
    field<s32>(corrections, 0x18) = hasHit;
    listImpl = &mCells[675].mBodies[1];
    field<s32>(corrections, 0x20) = (s32)&mActiveLists;
    if ((layerMask & lsl(1, field<s32>(corrections, 0x18))) == 0) goto L9F;
    goto L2E;
L14:;
    data_007342FC = 0;
    data_00734300 = 0;
    data_00734304 = NULL;
    ((sead::PtrArrayImpl*)&data_007342FC)->setBuffer(0x64, (void*)data_00734308);
    hasHit = 0;
    mIsCheckStopped = false;
    field<s32>(corrections, 0x18) = hasHit;
    listImpl = &mCells[675].mBodies[1];
    field<s32>(corrections, 0x20) = (s32)&mActiveLists;
    if ((layerMask & lsl(1, field<s32>(corrections, 0x18))) == 0) goto L9F;
L2E:;
    v5 = field<s32>(corrections, 0x20);
    v6 = field<s32>(v5, 0xC);
    cell = field<s32>(v5, 0x4) - v6;
    v8 = field<s32>(corrections, 0x18);
    v9 = v8 * 3;
L5F:;
    v10 = field<s32>(corrections, 0x20);
    if (cell != v10 - field<s32>(v10, 0xC)) goto L37;
    goto L64;
L37:;
    listEnd = cell + 0xB4;
    v12 = field<s32>(corrections, 0x18);
    if ((u32)v12 < 6) goto L3A_1;
    goto L3D;
L3A_1:;
    v10 = v9;
    listEnd = listEnd + (v9 << 2);
L3D:;
    v13 = cell + 0xB4;
    if ((u32)v12 < 6) goto L3E_1;
    goto L3F;
L3E_1:;
    v13 = v13 + (v10 << 2);
L3F:;
    node = field<s32>(v13, 0x4);
    if (node == listEnd) goto L5A;
L42:;
    body = field<s32>(node, 0x8);
    sCheckedBody = (CollisionBody*)body;
    if (query->mOwnerId == field<s32>(body, 0x20) || field<u8>(body, 0x44) == 0) goto L56;
L4A:;
    correction = query->mCorrection;
    if (correction) goto L4E_1;
    goto L4F;
L4E_1:;
    correction = (sead::Vector3f*)corrections;
L4F:;
    isHit = vcall<s32>(body, 0xC, (s32)correction, (s32)query);
    v18 = field<u8>(listImpl, 0x4C);
    if (isHit != 0) goto L53_1;
    goto L54;
L53_1:;
    hasHit = 1;
L54:;
    if (v18 != 0) goto L95;
L56:;
    sCheckedBody = NULL;
    node = field<s32>(node, 0x4);
    if (node != listEnd) goto L42;
L5A:;
    cell = field<s32>(v6, cell + 0x4) - v6;
    goto L5F;
L64:;
    data_007342FC = 0;
    end = query->mEnd;
    if (!end) goto L6F;
L69:;
    collectCells(query->mStart, end, (sead::PtrArrayImpl*)&data_007342FC, field<s32>(corrections, 0x18));
L6F:;
    cellNum = data_007342FC;
    cellIndex = 0;
    if (cellNum <= 0) goto L9F;
L74:;
    v22 = data_007342FC;
    listEnd2 = (u32)v22 > (u32)cellIndex ? data_00734304[cellIndex].unk0 : 0;
    node2 = field<s32>((u32)v22 > (u32)cellIndex ? data_00734304[cellIndex].unk0 : 0, 0x4);
    if (node2 == listEnd2) goto L9B;
L81:;
    body2 = field<s32>(node2, 0x8);
    sCheckedBody = (CollisionBody*)body2;
    if (query->mOwnerId == field<s32>(body2, 0x20) || field<u8>(body2, 0x44) == 0) goto L97;
L89:;
    correction2 = query->mCorrection;
    if (correction2) goto L8D_1;
    goto L8E;
L8D_1:;
    correction2 = (sead::Vector3f*)corrections;
L8E:;
    isHit2 = vcall<s32>(body2, 0xC, (s32)correction2, (s32)query);
    v28 = field<u8>(listImpl, 0x4C);
    if (isHit2 != 0) goto L92_1;
    goto L93;
L92_1:;
    hasHit = 1;
L93:;
    if (v28 == 0) goto L97;
    goto L95;
L97:;
    sCheckedBody = NULL;
    node2 = field<s32>(node2, 0x4);
    if (node2 != listEnd2) goto L81;
L9B:;
    cellIndex++;
    if (cellIndex < cellNum) goto L74;
L9F:;
    nextLayer = field<s32>(corrections, 0x18) + 1;
    field<s32>(corrections, 0x18) = nextLayer;
    if (nextLayer < 6) goto L28_9F0;
    goto LA4;
L28_9F0:;
    if ((layerMask & lsl(1, field<s32>(corrections, 0x18))) == 0) goto L9F;
    goto L2E;
L95:;
    sCheckedBody = NULL;
LA4:;
    if (hasHit != 0) goto LA5_1;
    goto LAF;
LA5_1:;
    correction3 = query->mCorrection;
    if (!correction3) goto LAF;
LA8:;
    correction3->setAdd(*correction3, *(sead::Vector3f*)corrections);
    correction4 = query->mCorrection;
    correction4->setAdd(*correction4, *(sead::Vector3f*)((s32)corrections + 0xC));
LAF:;
    return hasHit;
}

void CollisionMgr::removeBody(CollisionBody* body)
{
    sead::ListImpl* list = body->mListNode.mList;
    CollisionBodyListNode* node = &body->mListNode;
    if (list) {
        node->mList = NULL;
        node->mNode.erase();
        node = (CollisionBodyListNode*)(list->mCount - 1);
        list->mCount = (s32)node;
    }
}

void CollisionMgr::cachePolygons(SweepQuery* query, s32 a2, CollisionShape* shape, s32 layerMask, s32 a5)
{
    s32 node2;
    s32 body2;
    s32 cellIndex;
    s32 layer;
    s32* ownerId;
    sead::ListImpl* allCells;
    s32 v5;
    s32 cell;
    s32 v7;
    s32 listEnd;
    s32 v9;
    s32 listStart;
    s32 node;
    s32 body;
    s32 cellNum;
    s32 v2;
    s32 listEnd2;
L0_0:;
    CollisionShape* collisionShape = shape;
    if (((s32&)data_00709D3C & 1) != 0) goto L16;
    goto L9;
L16:;
    ownerId = &query->mOwnerId;
    layer = 5;
    allCells = &mActiveLists;
    if ((layerMask & lsl(1, layer)) == 0) goto L82;
    goto L23;
L9:;
    v2 = __cxa_guard_acquire((s32*)data_00709D3C);
    if (v2 == 0) goto L16_90;
    goto LD;
L16_90:;
    ownerId = &query->mOwnerId;
    layer = 5;
    allCells = &mActiveLists;
    if ((layerMask & lsl(1, layer)) == 0) goto L82;
    goto L23;
LD:;
    data_0073426C = 0;
    data_00734270 = 0;
    data_00734274 = NULL;
    ((sead::PtrArrayImpl*)&data_0073426C)->setBuffer(9, (void*)data_00734278);
    ownerId = &query->mOwnerId;
    layer = 5;
    allCells = &mActiveLists;
    if ((layerMask & lsl(1, layer)) == 0) goto L82;
L23:;
    v5 = field<s32>(allCells, 0xC);
    cell = (s32)((u8*)allCells->mStartEnd.mNext + -v5);
    v7 = layer * 3;
L4D:;
    if (cell != (s32)((u8*)allCells + -field<s32>(allCells, 0xC))) goto L2A;
    goto L51;
L2A:;
    listEnd = cell + 0xB4;
    v9 = layer;
    if ((u32)v9 < 6) goto L2D_1;
    goto L30;
L2D_1:;
    shape = (CollisionShape*)v7;
    listEnd = listEnd + (v7 << 2);
L30:;
    listStart = cell + 0xB4;
    if ((u32)v9 < 6) goto L31_1;
    goto L32;
L31_1:;
    listStart = listStart + ((s32)shape << 2);
L32:;
    node = field<s32>(listStart, 0x4);
    if (node == listEnd) goto L4A;
L35:;
    body = field<s32>(node, 0x8);
    sCheckedBody = (CollisionBody*)body;
    shape = (CollisionShape*)field<s32>(body, 0x20);
    if ((u32)*ownerId != (u32)(s32)shape) goto L3A_1;
    goto L46;
L3A_1:;
    shape = (CollisionShape*)field<u8>(body, 0x44);
    if (!shape || !((CollisionBody*)body)->hasModel()) goto L46;
L41:;
    ((CollisionBody*)field<s32>(node, 0x8))->checkKclSweep(query, a2, collisionShape, a5);
L46:;
    sCheckedBody = NULL;
    node = field<s32>(node, 0x4);
    if (node != listEnd) goto L35;
L4A:;
    cell = field<s32>(cell, v5 + 0x4) - v5;
    goto L4D;
L51:;
    data_0073426C = 0;
    collectCells(&collisionShape->mPosition, (sead::PtrArrayImpl*)&data_0073426C, layer);
    cellNum = data_0073426C;
    cellIndex = 0;
    if (cellNum <= 0) goto L82;
L5D:;
    shape = (CollisionShape*)data_0073426C;
    listEnd2 = (u32)(s32)shape > (u32)cellIndex ? data_00734274[cellIndex].unk0 : 0;
    node2 = field<s32>((u32)(s32)shape > (u32)cellIndex ? data_00734274[cellIndex].unk0 : 0, 0x4);
    if (node2 == listEnd2) goto L7F;
L6A:;
    body2 = field<s32>(node2, 0x8);
    sCheckedBody = (CollisionBody*)body2;
    shape = (CollisionShape*)field<s32>(body2, 0x20);
    if ((u32)*ownerId != (u32)(s32)shape) goto L6F_1;
    goto L7B;
L6F_1:;
    shape = (CollisionShape*)field<u8>(body2, 0x44);
    if (!shape || !((CollisionBody*)body2)->hasModel()) goto L7B;
L76:;
    ((CollisionBody*)field<s32>(node2, 0x8))->checkKclSweep(query, a2, collisionShape, a5);
L7B:;
    sCheckedBody = NULL;
    node2 = field<s32>(node2, 0x4);
    if (node2 != listEnd2) goto L6A;
L7F:;
    cellIndex++;
    if (cellIndex < cellNum) goto L5D;
L82:;
    s32 v23 = layer;
    layer--;
    if (v23 - 1 >= 0) goto L1D_820;
    goto L86;
L1D_820:;
    if ((layerMask & lsl(1, layer)) == 0) goto L82;
    goto L23;
L86:;
}

// The polygons near the way are looked up once, so several checks of the same frame can use them.
void CollisionMgr::cachePolygonsForSweep(SphereSweepQuery* query, s32 layerMask, s32 a3)
{
    s32 sphereAndQuery[41];
    f32 x;
    new (sphereAndQuery) CollisionShapeSphere();
    ((sead::Vector3f*)((s32)sphereAndQuery + 0x98))->setAdd(query->mOrigin, *query->mEnd);
    copy<3>((void*)((s32)sphereAndQuery + 4), (void*)((s32)sphereAndQuery + 0x98));
    ((sead::Vector3f*)((s32)sphereAndQuery + 0x98))->setAdd(query->mOrigin, *query->mStart);
    s32 v = field<s32>(sphereAndQuery, 0x98);
    s32 v2 = field<s32>(sphereAndQuery, 0x9C);
    s32 v3 = field<s32>(sphereAndQuery, 0xA0);
    field<s32>(sphereAndQuery, 0x1C) = v;
    field<s32>(sphereAndQuery, 0x20) = v2;
    field<s32>(sphereAndQuery, 0x24) = v3;
    field<s32>(sphereAndQuery, 0x10) = v;
    field<s32>(sphereAndQuery, 0x14) = v2;
    field<s32>(sphereAndQuery, 0x18) = v3;
    field<s32>(sphereAndQuery, 0x58) = bits(query->mRadius);
    f32 contactDelegate = flt((s32)query->mContactDelegate);
    f32 filterDelegate = flt((s32)query->mFilterDelegate);
    f32 ownerId = flt(query->mOwnerId);
    f32 x9 = field<f32>(query, 0x10);
    f32 codeMask = flt(query->mCodeMask);
    f32 hitAttr = flt((s32)query->mHitAttr);
    f32 end = flt((s32)query->mEnd);
    field<f32>(sphereAndQuery, 0x5C) = flt((s32)query->mCorrection);
    field<f32>(sphereAndQuery, 0x60) = contactDelegate;
    field<f32>(sphereAndQuery, 0x64) = filterDelegate;
    field<f32>(sphereAndQuery, 0x68) = ownerId;
    field<f32>(sphereAndQuery, 0x6C) = x9;
    field<f32>(sphereAndQuery, 0x70) = codeMask;
    field<f32>(sphereAndQuery, 0x74) = hitAttr;
    field<f32>(sphereAndQuery, 0x78) = end;
    f32 length = query->mLength;
    f32 x10 = field<f32>(query, 0x28);
    f32 radius = query->mRadius;
    f32 x11 = query->mOrigin.x;
    f32 y = query->mOrigin.y;
    f32 z = query->mOrigin.z;
    field<f32>(sphereAndQuery, 0x7C) = flt((s32)query->mStart);
    field<f32>(sphereAndQuery, 0x80) = length;
    field<f32>(sphereAndQuery, 0x84) = x10;
    field<f32>(sphereAndQuery, 0x88) = radius;
    field<f32>(sphereAndQuery, 0x8C) = x11;
    field<f32>(sphereAndQuery, 0x90) = y;
    field<f32>(sphereAndQuery, 0x94) = z;
    cachePolygons((SweepQuery*)((s32)sphereAndQuery + 0x5C), 1, (CollisionShape*)sphereAndQuery, layerMask, a3);
}

// The world is cut into 26 x 26 cells; the one the position is in and those around it are collected.
void CollisionMgr::collectCells(sead::Vector3f* position, sead::PtrArrayImpl* out, s32 layer)
{
    s32 ptrNum9;
    s32 listBehindRight;
    s32 ptrNum2;
    s32 cell = getCellIndex(position, sMapMgr->mRooms->mCurrentRoom);
    CollisionCell* list = &mCells[safeIndex(cell, 0x2A4)];
    s32 ptrNum = out->mPtrNum;
    s32 ptrNumMax = out->mPtrNumMax;
    s32 layerOffset = layer * 3;
    if ((u32)layer < 6) list = (CollisionCell*)((u8*)list + layerOffset * 4);
    if (ptrNum < ptrNumMax) {
        out->mPtrs[ptrNum] = list;
        out->mPtrNum++;
    }
    s32 cellBehind = cell - 0x1A;
    if (cell - 0x1A < 0) {
        if (cellBehind + 1 < 0) goto L55;
        ptrNum2 = out->mPtrNum;
        s32 ptrNumMax2 = out->mPtrNumMax;
        listBehindRight = (s32)((u8*)this + ((u32)(cellBehind + 1) < 0x2A4 ? cellBehind + (cellBehind + 1) * 8 + 1 : 0) * 8 + ((u32)layer < 6 ? layerOffset : 0) * 4 + 0x11C);
        if (ptrNum2 >= ptrNumMax2) goto L55;
    } else {
        s32 ptrNum3 = out->mPtrNum;
        s32 ptrNumMax3 = out->mPtrNumMax;
        if (ptrNum3 < ptrNumMax3) {
            out->mPtrs[ptrNum3] = (u8*)this + safeIndex(cellBehind, 0x2A4) * 72 + ((u32)layer < 6 ? layerOffset : 0) * 4 + 0x11C;
            out->mPtrNum++;
        }
        if (cellBehind - 1 >= 0) {
            s32 ptrNum4 = out->mPtrNum;
            s32 ptrNumMax4 = out->mPtrNumMax;
            if (ptrNum4 < ptrNumMax4) {
                out->mPtrs[ptrNum4] = (u8*)this + ((u32)(cellBehind - 1) < 0x2A4 ? cellBehind + (cellBehind - 1) * 8 - 1 : 0) * 8 + ((u32)layer < 6 ? layerOffset : 0) * 4 + 0x11C;
                out->mPtrNum++;
            }
        }
        ptrNum2 = out->mPtrNum;
        s32 ptrNumMax5 = out->mPtrNumMax;
        listBehindRight = (s32)((u8*)this + ((u32)(cellBehind + 1) < 0x2A4 ? cellBehind + (cellBehind + 1) * 8 + 1 : 0) * 8 + ((u32)layer < 6 ? layerOffset : 0) * 4 + 0x11C);
        if (ptrNum2 >= ptrNumMax5) goto L55;
    }
    out->mPtrs[ptrNum2] = (void*)listBehindRight;
    out->mPtrNum++;
L55:;
    s32 cellLeft = cell - 1;
    if (cell - 1 >= 0) {
        s32 ptrNum5 = out->mPtrNum;
        s32 ptrNumMax6 = out->mPtrNumMax;
        if (ptrNum5 < ptrNumMax6) {
            out->mPtrs[ptrNum5] = (u8*)this + safeIndex(cellLeft, 0x2A4) * 72 + ((u32)layer < 6 ? layerOffset : 0) * 4 + 0x11C;
            out->mPtrNum++;
        }
    }
    if (cellLeft + 2 < 0x2A4) {
        s32 ptrNum6 = out->mPtrNum;
        s32 ptrNumMax7 = out->mPtrNumMax;
        if (ptrNum6 < ptrNumMax7) {
            out->mPtrs[ptrNum6] = (u8*)this + ((u32)(cellLeft + 2) < 0x2A4 ? cellLeft + (cellLeft + 2) * 8 + 2 : 0) * 8 + ((u32)layer < 6 ? layerOffset : 0) * 4 + 0x11C;
            out->mPtrNum++;
        }
    }
    s32 cellInFront = cell + 0x1A;
    if (cellInFront < 0x2A4) {
        s32 ptrNum7 = out->mPtrNum;
        s32 ptrNumMax8 = out->mPtrNumMax;
        if (ptrNum7 < ptrNumMax8) {
            out->mPtrs[ptrNum7] = (u8*)this + safeIndex(cellInFront, 0x2A4) * 72 + ((u32)layer < 6 ? layerOffset : 0) * 4 + 0x11C;
            out->mPtrNum++;
        }
        if (cellInFront + 1 < 0x2A4) {
            s32 ptrNum8 = out->mPtrNum;
            s32 ptrNumMax9 = out->mPtrNumMax;
            if (ptrNum8 < ptrNumMax9) {
                out->mPtrs[ptrNum8] = (u8*)this + ((u32)(cellInFront + 1) < 0x2A4 ? cellInFront + (cellInFront + 1) * 8 + 1 : 0) * 8 + ((u32)layer < 6 ? layerOffset : 0) * 4 + 0x11C;
                out->mPtrNum++;
            }
        }
        cell = (s32)((u8*)this + ((u32)(cellInFront - 1) < 0x2A4 ? cellInFront + (cellInFront - 1) * 8 - 1 : 0) * 8 + ((u32)layer < 6 ? layerOffset : 0) * 4 + 0x11C);
        ptrNum9 = out->mPtrNum;
        if (ptrNum9 >= out->mPtrNumMax) return;
    } else {
        if (cellInFront - 1 >= 0x2A4) return;
        cell = (s32)((u8*)this + ((u32)(cellInFront - 1) < 0x2A4 ? cellInFront + (cellInFront - 1) * 8 - 1 : 0) * 8 + ((u32)layer < 6 ? layerOffset : 0) * 4 + 0x11C);
        ptrNum9 = out->mPtrNum;
        if (ptrNum9 >= out->mPtrNumMax) return;
    }
    out->mPtrs[ptrNum9] = (void*)cell;
    cell = out->mPtrNum + 1;
    out->mPtrNum = cell;
}

void PlayerModel::setLightSet(s32 lightSet)
{
    mModel->setLightSet(lightSet, false, false);
}

void PlayerModel::setBracelet(bool isVisible, s32 level)
{
    AnimTrack* tracks = mBraceletAnimator->mTracks;
    if (tracks->mFrame != (f32)(u32)level) {
        tracks->mFrame = (f32)(u32)level;
        tracks->mIsFrameSet = true;
    }
    mBraceletAnimator->update();
    mModel->setMeshVisible(isVisible, mBraceletMesh);
}

void ActorModel::setMeshVisible(bool isVisible, s32 mesh)
{
    u16 material = field<u16>(field<s32>(mDrawables.at(mesh), 0x90), 0x4);
    if (isVisible && (mNodeVisibility[(material >> 3)] & lsl(1, material & 7)) == 0) {
        u16 v2 = field<u16>(field<s32>(mDrawables.at(mesh), 0x90), 0x0);
        s32 v3 = v2 * 0x11;
        s32 state = (s32)((u8*)mMaterialStates->mStates + v3 * 20);
        u16 v5 = field<u16>(state, 0x0);
        if ((v5 & 1) != 0) field<u16>(state, 0x0) = v5 | 0x100;
    }
    u8* visibleBits = mNodeVisibility;
    u8 oldBits = visibleBits[(material >> 3)];
    s32 bit = lsl(1, material & 7);
    visibleBits[(material >> 3)] = isVisible ? oldBits | bit : oldBits & ~bit;
}

void MapDungeon::setVisible(bool isVisible)
{
    unk558 = true;
    mBody->mIsEnabled = isVisible;
    mModel->setVisible(isVisible);
    mModel->updateMatrix();
}

// Position, rotation and scale into the matrix that the model is drawn with.
void ActorModel::updateMatrix()
{
    sead::Vector3f vector;
    sead::Matrix34f* matrix34f;
    JointCallback* jointCallback;
    H3dSkeletonState* skeletonState;
    f32 x;
    f32 y;
    f32 z;
    s32 m;
    if (!(mTiltBackRate > 0.0f)) {
        if ((s32)(mFlags & 0x40000000) != 0) {
            x = mScale.x;
            y = mScale.y;
            f32 x2 = mMatrix.m[0][0] * x;
            f32 x3 = mMatrix.m[1][0] * x;
            z = mScale.z;
            f32 x4 = mMatrix.m[2][0] * x;
            f32 x5 = mMatrix.m[0][1] * y;
            m = bits(mMatrix.m[1][3]);
            f32 m2 = mMatrix.m[1][2];
            f32 m3 = mMatrix.m[2][2];
            f32 x6 = mMatrix.m[1][1] * y;
            s32 m4 = bits(mMatrix.m[2][3]);
            f32 x7 = mMatrix.m[2][1] * y;
            f32 x8 = mMatrix.m[0][2] * z;
            field<s32>(this, 0xBC) = bits(mMatrix.m[0][3]);
            field<s32>(this, 0xCC) = m;
            field<s32>(this, 0xDC) = m4;
            field<f32>(this, 0xB0) = x2;
            field<f32>(this, 0xC0) = x3;
            field<f32>(this, 0xD0) = x4;
            field<f32>(this, 0xB4) = x5;
            field<f32>(this, 0xC4) = x6;
            field<f32>(this, 0xD4) = x7;
            field<f32>(this, 0xB8) = x8;
            field<f32>(this, 0xC8) = m2 * z;
            field<f32>(this, 0xD8) = m3 * z;
            mFlags &= ~0x40000000;
        }
        copyMatrix(&mViewMatrix, (sead::Matrix34f*)((u8*)this + 0xB0));
        if (!mUsesBoneMatrix) goto L111;
        if ((s32)(mFlags & 0x1000000) == 0) {
            H3dBoneTransform* transforms = mSkeletonState->mTransforms;
            transforms->mFlags |= 2;
            jointCallback = mJointCallback;
            skeletonState = mSkeletonState;
            matrix34f = &mViewMatrix;
            if (!jointCallback) goto L10F;
        } else {
            jointCallback = mJointCallback;
            skeletonState = mSkeletonState;
            matrix34f = &mViewMatrix;
            if (!jointCallback) goto L10F;
        }
    } else {
        vector.x = mMatrix.m[0][2];
        vector.y = mMatrix.m[1][2];
        vector.z = mMatrix.m[2][2];
        sWorldRenderer->makeTiltMatrix((sead::Matrix33f*)((u8*)this + 0xE0), &vector, mTiltBackRate, mTiltFrontRate);
        matrix34f = &mViewMatrix;
        if ((s32)(mFlags & 0x40000000) != 0) {
            f32 x17 = mScale.x;
            f32 y2 = mScale.y;
            f32 z2 = mScale.z;
            f32 x18 = mMatrix.m[0][0] * x17;
            f32 x19 = mMatrix.m[1][0] * x17;
            f32 x20 = mMatrix.m[2][0] * x17;
            f32 x21 = mMatrix.m[0][1] * y2;
            s32 m5 = bits(mMatrix.m[1][3]);
            f32 m6 = mMatrix.m[1][2];
            f32 m7 = mMatrix.m[2][2];
            f32 x22 = mMatrix.m[1][1] * y2;
            s32 m8 = bits(mMatrix.m[2][3]);
            f32 x23 = mMatrix.m[2][1] * y2;
            f32 x24 = mMatrix.m[0][2] * z2;
            field<s32>(this, 0xBC) = bits(mMatrix.m[0][3]);
            field<s32>(this, 0xCC) = m5;
            field<s32>(this, 0xDC) = m8;
            field<f32>(this, 0xB0) = x18;
            field<f32>(this, 0xC0) = x19;
            field<f32>(this, 0xD0) = x20;
            field<f32>(this, 0xB4) = x21;
            field<f32>(this, 0xC4) = x22;
            field<f32>(this, 0xD4) = x23;
            field<f32>(this, 0xB8) = x24;
            field<f32>(this, 0xC8) = m6 * z2;
            field<f32>(this, 0xD8) = m7 * z2;
            mFlags &= ~0x40000000;
        }
        f32 x25 = field<f32>(this, 0xB0);
        f32 x26 = field<f32>(this, 0xE0);
        f32 x27 = field<f32>(this, 0xB4);
        f32 x28 = field<f32>(this, 0xEC);
        f32 x29 = field<f32>(this, 0xF8);
        f32 x30 = field<f32>(this, 0xB8);
        f32 x31 = field<f32>(this, 0xC8);
        f32 x32 = field<f32>(this, 0xF0);
        f32 x33 = field<f32>(this, 0xC0);
        f32 x34 = field<f32>(this, 0xFC);
        f32 x35 = field<f32>(this, 0xC4);
        f32 x36 = field<f32>(this, 0xE4);
        f32 x37 = field<f32>(this, 0xD8);
        f32 x38 = field<f32>(this, 0xF4);
        f32 x39 = field<f32>(this, 0xD0);
        f32 x40 = field<f32>(this, 0x100);
        f32 x41 = field<f32>(this, 0xD4);
        f32 x42 = field<f32>(this, 0xE8);
        matrix34f->m[1][2] = x28 * x30 + x32 * x31 + x38 * x37;
        matrix34f->m[2][0] = x29 * x25 + x34 * x33 + x40 * x39;
        matrix34f->m[2][1] = x29 * x27 + x34 * x35 + x40 * x41;
        matrix34f->m[2][2] = x29 * x30 + x34 * x31 + x40 * x37;
        matrix34f->m[0][0] = x26 * x25 + x36 * x33 + x42 * x39;
        matrix34f->m[0][1] = x26 * x27 + x36 * x35 + x42 * x41;
        matrix34f->m[0][2] = x26 * x30 + x36 * x31 + x42 * x37;
        matrix34f->m[1][0] = x28 * x25 + x32 * x33 + x38 * x39;
        matrix34f->m[1][1] = x28 * x27 + x32 * x35 + x38 * x41;
        if ((s32)(mFlags & 0x40000000) != 0) {
            f32 y3 = mScale.y;
            f32 x43 = mScale.x;
            f32 z3 = mScale.z;
            f32 x44 = mMatrix.m[0][0] * x43;
            f32 x45 = mMatrix.m[1][0] * x43;
            f32 x46 = mMatrix.m[2][0] * x43;
            f32 x47 = mMatrix.m[0][1] * y3;
            s32 m9 = bits(mMatrix.m[2][3]);
            f32 m10 = mMatrix.m[1][2];
            f32 m11 = mMatrix.m[2][2];
            f32 x48 = mMatrix.m[1][1] * y3;
            s32 m12 = bits(mMatrix.m[0][3]);
            f32 x49 = mMatrix.m[2][1] * y3;
            f32 x50 = mMatrix.m[0][2] * z3;
            field<s32>(this, 0xCC) = bits(mMatrix.m[1][3]);
            field<s32>(this, 0xDC) = m9;
            field<s32>(this, 0xBC) = m12;
            field<f32>(this, 0xB0) = x44;
            field<f32>(this, 0xC0) = x45;
            field<f32>(this, 0xD0) = x46;
            field<f32>(this, 0xB4) = x47;
            field<f32>(this, 0xC4) = x48;
            field<f32>(this, 0xD4) = x49;
            field<f32>(this, 0xB8) = x50;
            field<f32>(this, 0xC8) = m10 * z3;
            field<f32>(this, 0xD8) = m11 * z3;
            mFlags &= ~0x40000000;
        }
        matrix34f->m[0][3] = field<f32>(this, 0xBC);
        matrix34f->m[1][3] = field<f32>(this, 0xCC);
        matrix34f->m[2][3] = field<f32>(this, 0xDC);
        if (!mUsesBoneMatrix) goto L111;
        if ((s32)(mFlags & 0x1000000) == 0) {
            H3dBoneTransform* transforms2 = mSkeletonState->mTransforms;
            transforms2->mFlags |= 2;
            jointCallback = mJointCallback;
            skeletonState = mSkeletonState;
            if (!jointCallback) goto L10F;
        } else {
            jointCallback = mJointCallback;
            skeletonState = mSkeletonState;
            if (!jointCallback) goto L10F;
        }
    }
    skeletonState->updateMatricesWithCallback(matrix34f, jointCallback);
    goto L111;
L10F:;
    skeletonState->updateMatrices(matrix34f);
L111:;
    mFlags |= 0x8000000;
}

void PlayerFresco::setMeshLayer(u8 layer)
{
    mModel->setMeshLayer(layer);
}

void ActorModel::setGroundKind(s32 kind)
{
    f32 x = (f32)kind;
    if (x < 0.0f) {
        x = 0.0f;
    } else if (x > 4.0f) {
        x = 4.0f;
    }
    mGroundColors->mColors[1].mNextColor = toInt(x);
}

void FissureModel::enterSleep()
{
    mModel->setRegistered(false, -1);
    mModel->setVisible(false);
    mModel->setGlowFlag(false);
}

void slerp(sead::Vector3f* out, sead::Vector3f* from, sead::Vector3f* to, sead::Vector3f* up, f32 rate)
{
    sead::Vector3f fromDirection;
    sead::Vector3f side;
    f32 x17;
    f32 x18;
    f32 x19;
    f32 outZ;
    f32 y;
    f32 z;
    f32 t_ = rate;
    if (!(t_ <= 0.0f)) {
        if (t_ < 1.0f) {
            f32 x2 = from->x;
            y = from->y;
            z = from->z;
            f32 fromLength = __builtin_sqrtf(x2 * x2 + y * y + z * z);
            if (0.0f < fromLength) {
                f32 x4 = 1.0f / fromLength;
                fromDirection.x = x2 * x4;
                fromDirection.y = from->y * x4;
                fromDirection.z = from->z * x4;
            }
            if (fromLength == 0.0f) {
                fromDirection.x = 0.0f;
                fromDirection.y = 0.0f;
                fromDirection.z = 0.0f;
            }
            f32 x5 = to->x;
            f32 y2 = to->y;
            f32 z2 = to->z;
            f32 toLength = __builtin_sqrtf(x5 * x5 + y2 * y2 + z2 * z2);
            if (toLength > 0.0f) {
                f32 x7 = 1.0f / toLength;
                x18 = y2 * x7;
                x19 = z2 * x7;
                x17 = x5 * x7;
            }
            if (toLength == 0.0f) {
                x17 = 0.0f;
                x18 = x17;
                x19 = x17;
            }
            f32 fromRate = 1.0f - t_;
            f32 toRate = t_;
            f32 cosine = fromDirection.x * x17 + fromDirection.y * x18 + fromDirection.z * x19;
            if (cosine <= 0.999999f) {
                if (cosine >= -0.999999f) {
                    f32 angle = acosF(cosine);
                    f32 sine = sinF(angle);
                    fromRate = sinF(fromRate * angle) / sine;
                    toRate = sinF(t_ * angle) / sine;
                } else if (up) {
                    crossProduct(&side, up, &fromDirection);
                    f32 x32 = side.x;
                    f32 y3 = side.y;
                    f32 z3 = side.z;
                    f32 sideLength = __builtin_sqrtf(x32 * x32 + y3 * y3 + z3 * z3);
                    if (sideLength > 0.0f) {
                        f32 x34 = 1.0f / sideLength;
                        x32 *= x34;
                        z3 *= x34;
                        y3 *= x34;
                        side.x = x32;
                        side.y = y3;
                        side.z = z3;
                    }
                    if (sideLength != 0.0f) {
                        if (t_ > 0.5f) {
                            fromDirection.x = x32;
                            fromDirection.y = side.y;
                            fromDirection.z = z3;
                            t_ = (t_ - 0.5f) * 2.0f;
                        } else {
                            t_ *= 2.0f;
                            x17 = x32;
                            x18 = y3;
                            x19 = z3;
                        }
                        fromRate = sinF(1.5707964f * (1.0f - t_));
                        toRate = sinF(1.5707964f * t_);
                    }
                }
            }
            f32 length = (1.0f - t_) * fromLength + t_ * toLength;
            out->x = (fromDirection.x * fromRate + toRate * x17) * length;
            out->y = (fromDirection.y * fromRate + toRate * x18) * length;
            out->z = (fromDirection.z * fromRate + toRate * x19) * length;
            return;
        }
        out->x = to->x;
        out->y = to->y;
        outZ = to->z;
    } else {
        out->x = from->x;
        out->y = from->y;
        outZ = from->z;
    }
    out->z = outZ;
}

void turnVectorTo(sead::Vector3f* out, sead::Vector3f* from, sead::Vector3f* to, sead::Vector3f* up, f32 rate, f32 maxAngle)
{
    f32 x = angleBetween(from, to);
    if (!(x > 0.0f)) x = -x;
    f32 angle = x;
    if (x <= 0.0f) {
        out->x = from->x;
        out->y = from->y;
        out->z = from->z;
        return;
    }
    f32 turn = angle * rate;
    if (turn > maxAngle) turn = maxAngle;
    slerp(out, from, to, up, turn / angle);
}

f32 angleBetween(sead::Vector3f* a, sead::Vector3f* b)
{
    f32 x10;
    f32 x5;
    f32 x6;
    f32 x7;
    f32 x8;
    f32 x9;
    f32 x = a->x;
    f32 angle = 0.0f;
    f32 y = a->y;
    f32 z = a->z;
    f32 lengthA = __builtin_sqrtf(x * x + y * y + z * z);
    if (lengthA > angle) {
        f32 x4 = 1.0f / lengthA;
        x7 = x * x4;
        x5 = y * x4;
        x9 = z * x4;
    }
    if (lengthA != angle) {
        f32 x11 = b->x;
        f32 y2 = b->y;
        f32 z2 = b->z;
        f32 lengthB = __builtin_sqrtf(x11 * x11 + y2 * y2 + z2 * z2);
        if (lengthB > angle) {
            f32 x13 = 1.0f / lengthB;
            x8 = x11 * x13;
            x6 = y2 * x13;
            x10 = z2 * x13;
        }
        if (lengthB != angle) {
            f32 cosine = x7 * x8 + x5 * x6 + x9 * x10;
            if (cosine < 1.0f) {
                if (cosine > -1.0f) return acosF(cosine);
                angle = 3.1415927f;
            }
        }
    }
    return angle;
}

void SoundMgr::setGroundMaterial(s32 material)
{
    if (material == 0) return;
    nw::snd::SequenceSoundHandle::writeGlobalVariable(1, (s16)material);
}

// The player is under the moving room and inside its box.
bool MapPartsMoveBase::isPlayerBelow()
{
    sead::Vector3f up;
    sead::Vector3f point;
    f32 x;
    f32 y;
    f32 z;
    s32 isBelow;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    if (playerPosition->y < mPosition.y - 0.5f) {
        CollisionBody* body = mCollisionBody;
        if (body) {
            sead::BoundBox3f* box = body->getBounds();
            up.x = 0.0f;
            up.y = 0.2f;
            up.z = 0.0f;
            point.setAdd(*playerPosition, up);
            f32 x5 = point.x;
            y = point.y;
            z = point.z;
            if (box->mMin.x <= x5 && x5 <= box->mMax.x && box->mMin.y <= y && y <= box->mMax.y && box->mMin.z <= z && box->mMax.z >= z) {
                isBelow = 1;
                return isBelow;
            }
        }
    }
    isBelow = 0;
    return isBelow;
}

bool PlayerObject::hasNoGround(sead::Vector3f* position, bool a2, f32 depth)
{
    sead::Vector3f temp3;
    sead::Vector3f temp2;
    s32 query[11];
    sead::Vector3f down;
    sead::Vector3f up;
    sead::Vector3f start;
    sead::Vector3f end;
    sead::Vector3f temp;
    f32 x;
    up.x = 0.0f;
    up.y = 0.05f;
    up.z = 0.0f;
    temp.setAdd(*position, up);
    start = temp;
    temp2.setMul(sead::Vector3f::ey, depth);
    down = temp2;
    temp3.setSub(*position, down);
    end = temp3;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0x14) = 0xFF;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<s32>(query, 0x1C) = 0;
    field<s32>(query, 0x20) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0xC) = mId;
    field<s32>(query, 0x20) = (s32)&start;
    field<s32>(query, 0x1C) = (s32)&end;
    field<s32>(query, 0x14) = 0x5BF;
    if (!a2) field<s32>(query, 0x14) = 7;
    return sCollisionMgr->checkLine((SweepQuery*)query, 0xF) ^ 1;
}

bool PlayerObject::isShieldUp()
{
    if (!mStateMgr->showsShield() || mStateMgr->getStateGroup() != cPlayerStateGroup_Shield || (mStateMgr->getPrevStateGroup() == cPlayerStateGroup_Sword && (u32)mStateMgr->mStateTimer < 0x14)) return false;
    return true;
}

bool PlayerObject::hasItemOnButton(ItemId item)
{
    s32 slot = 0;
    while (mItemSlots[slot].mItem != item) {
        slot++;
        if (slot >= 3) return false;
    }
    return true;
}

bool PlayerObject::canEnterWall(bool ignoresGround)
{
    sead::Vector3f temp2;
    sead::Vector3f normal;
    sead::Vector3f offset;
    sead::Vector3f feet;
    sead::Vector3f temp;
    bool result;
    if (!mIsWallInDisabled && !mIsWallInDisabledByArea) {
        result = PlayerObject::canMerge();
        if (!result) return result;
        if (bits(mWallScaleGoal) == 0x3F800000) {
            if (!ignoresGround) {
                PlayerMover* mover = mMover;
                u8 flags = mover->mGround.mFlags;
                if (((flags & 1) == 0 && (flags & 8) == 0 && !mover->mCountsAsOnGround && mVelocity.y < 0.0f) || hasNoGround(&mPosition, true, 1.0f)) goto L62;
            }
            PlayerMover* mover2 = mMover;
            if ((mover2->mGround.mCodes & 128) == 0 || mover2->mGround.mMaterial != cMaterial_Water) {
                sead::Vector3f* wall = &mWallTracer->mPosition;
                if (field<u8>(wall, 0x6E) == 1) {
                    if (!ignoresGround) {
                        f32 x = field<f32>(wall, 0x28);
                        f32 x2 = field<f32>(wall, 0x2C);
                        normal.x = field<f32>(wall, 0x24);
                        normal.y = x;
                        normal.z = x2;
                        if (x != 0.0f) {
                            normal.y = 0.0f;
                            normal.normalize();
                        }
                        PlayerMover* mover3 = mMover;
                        f32 depth = (mover3->mGround.mCodes & 2) != 0 && mover3->mGround.mMaterial == cMaterial_Water ? 0.15f : 0.1f;
                        temp.setMul(normal, 0.1f);
                        offset = temp;
                        temp2.setAdd(*wall, offset);
                        feet = temp2;
                        bool isAtEdge = hasNoGround(&feet, true, depth);
                        if (isAtEdge) goto L62;
                    }
                    return true;
                }
            }
        }
    }
L62:;
    result = false;
    return result;
}

// The blue and the red tunic take half and a quarter of the damage; in hero mode everything hurts four times as much.
s32 PlayerObject::getDamage(s32 damage)
{
    s32 result = damage;
    if (result != 0) {
        s32 clothes = mItems.mLevels[31];
        if (clothes == 3) {
            result = (s32)(result + ((u32)result >> 0x1F)) >> 1;
        } else {
            if (clothes != 4) goto LF;
            result = (s32)(result + ((u32)(result >> 0x1F) >> 0x1E)) >> 2;
        }
        if (result == 0) result = -1;
    LF:;
        SaveFile* file = sSaveMgr->mFile;
        if (file && file->mPlayerInfo.mIsHardMode) result <<= 2;
    }
    return result;
}

bool PlayerObject::isCarryingInState(s32 state)
{
    s32 isCarrying;
    if (mCarriedId != 0 && !mStateMgr->isGetDemoState(state)) {
        isCarrying = 1;
    } else {
        isCarrying = 0;
    }
    return isCarrying;
}

bool PlayerObject::isNotInDemoState()
{
    s32 v;
    if (mStateMgr->getStateGroup() != cPlayerStateGroup_Demo) {
        v = 1;
    } else {
        v = 0;
    }
    return v;
}

// The player only watches in these stages and holds an item the stage chooses.
bool PlayerObject::isMiniGameStage()
{
    StageMgr* sStageMgr2 = sStageMgr;
    s32 v = field<s32>(sStageMgr2, 0x18);
    s32 stage = sStageMgr2->mLocation.mStage;
    return ((s8)v != 0x2F || stage != 3) && ((s8)v != 1 || stage != 0x25) ? 0 : 1;
}

bool PlayerObject::hasFlippers()
{
    s32 levels = mItems.mLevels[28];
    if (levels != 0) levels = 1;
    return levels;
}

// How few hearts count as low depends on how many there are.
bool PlayerObject::isLifeLow()
{
    u8 lifeMax = mLife.mLifeMax;
    u8 life = mLife.mLife;
    s32 lowLife = 0xC;
    if (lifeMax != 0x18) {
        if (lifeMax <= 0x18) {
            if (lifeMax == 0xC) {
                lowLife = 4;
                return life <= (u32)lowLife ? 1 : 0;
            }
            if (lifeMax != 16 && lifeMax != 0x14) return life <= (u32)lowLife ? 1 : 0;
            lowLife = 6;
            return life <= (u32)lowLife ? 1 : 0;
        }
        if (lifeMax != 0x1C) {
            if (lifeMax != 32 && lifeMax != 0x24) return life <= (u32)lowLife ? 1 : 0;
            lowLife = 0xA;
            return life <= (u32)lowLife ? 1 : 0;
        }
    }
    lowLife = 8;
    return life <= (u32)lowLife ? 1 : 0;
}

s32 PlayerItems::getLevel(ItemId item)
{
    return item >= cItem_Sword && item != cItem_Num ? mLevels[item] : 6;
}

// Ravio's bracelet works once this event flag is set.
bool PlayerObject::canMerge()
{
    return sEventMgr->isFlagOn(0xFA);
}

sead::Matrix34f* PlayerModel::getMatrix()
{
    return &mModel->mMatrix;
}

sead::Matrix34f* PlayerModel::getCenterMatrix()
{
    s32 centerJoint = mCenterJoint;
    return &mModel->mSkeletonState->mMatrices[centerJoint];
}

// Half of the time while the player blinks after being hit.
bool PlayerStateMgr::isBlinkedOut()
{
    s32 isOut;
    u8 blinkFrames = mBlinkFrames;
    if (blinkFrames != 0 && !sEventMgr->mCurrent) {
        s32 cycles = -((u32)(s32)(((s64)((u64)(u32)0x38E38E39 * (u32)blinkFrames)) >> 32) >> 2);
        if (blinkFrames + cycles * 0x12 < 0xA) {
            isOut = 1;
            return (mNoBlinkFrames == 0 ? 1 : 0) & isOut;
        }
    }
    isOut = 0;
    return (mNoBlinkFrames == 0 ? 1 : 0) & isOut;
}

bool PlayerMgr::isCutting()
{
    return mStateMgr->isCutting();
}

bool PlayerStateMgr::isCutting()
{
    return sPlayerStateInfos[mState].mGroup == cPlayerStateGroup_Sword && field<s8>(mCurrentState, 0x74) != -1 ? 1 : 0;
}

bool PlayerStateMgr::isInEvent()
{
    s32 v;
    Event* event = sEventMgr->mCurrent;
    if (!event) {
        v = sPlayerStateInfos[mState].mFlags & 64;
        if (v == 0) return v;
    }
    v = 1;
    return v;
}

PlayerStateGroup PlayerStateMgr::getStateGroup()
{
    return sPlayerStateInfos[mState].mGroup;
}

PlayerStateGroup PlayerStateMgr::getPrevStateGroup()
{
    return sPlayerStateInfos[mPrevState].mGroup;
}

bool PlayerStateMgr::canSearchWall()
{
    PlayerObject* player = mPlayer;
    if (!player->mIsWallInDisabled && !player->mIsWallInDisabledByArea) {
        s16 state = mState;
        if (sPlayerStateInfos[state].mGroup == cPlayerStateGroup_Move) {
            if (bits(player->mWallInfo.mScale) == 0x3F800000 && !mMover->isOnGround() && mPlayer->mVelocity.y < 0.0f) return false;
        } else if (state != 0x62) {
            if (state > 0x62) {
                if (state == 0xAB || state == 0xAC) return true;
            } else if (state == 0x4E || state == 0x51 || state == 0x61) {
                return true;
            }
            if (state != 0x5F || bits(player->mWallInfo.mScale) == 0x3F800000) return false;
        }
        return true;
    }
    return false;
}

bool PlayerStateMgr::isPressedToGround()
{
    s32 v;
    s16 state = mState;
    if (state != 0x51) {
        if (state > 0x51) {
            if (state == 0x68 || state == 0x69 || state == 0x89) goto LD;
        } else if (state == 2 || state == 0x41 || state == 0x4E) {
            goto LD;
        }
        if (sPlayerStateInfos[state].mGroup != cPlayerStateGroup_Die) {
            v = 1;
            return v;
        }
    }
LD:;
    v = 0;
    return v;
}

bool PlayerStateMgr::isInAir()
{
    s32 v2;
    if ((u16)mState != 0x43 && mMover->isOnGround()) {
        v2 = 0;
    } else {
        v2 = 1;
    }
    return v2;
}

s32 PlayerStateMgr::getCameraTarget(sead::Vector3f* outPosition)
{
    PlayerState* currentState = mCurrentState;
    return currentState->getCameraTarget(outPosition);
}

bool PlayerStateMgr::showsBoomerang()
{
    s32 v2;
    if (sPlayerStateInfos[mState].mGroup == cPlayerStateGroup_Boomerang) {
        PlayerState* currentState = mCurrentState;
        if (currentState && ((PlayerStateBoomerang*)currentState)->showsBoomerang()) {
            v2 = 1;
            return v2;
        }
    }
    v2 = 0;
    return v2;
}

bool PlayerMgr::isInvincible()
{
    return mStateMgr->isInvincible();
}

bool PlayerStateMgr::isInvincible()
{
    return mModelEffect.mIsInvincible;
}

bool PlayerStateMgr::isNotFalling()
{
    return (u16)mState != 0x11 ? 1 : 0;
}

// What the player does while nothing is asked of them: with little life left they are out of breath.
PlayerAnimId PlayerStateMgr::getIdleAnim()
{
    s32 anim3;
    if (mIsEatingApple) {
        anim3 = 0x87;
    } else {
        PlayerObject* player = mPlayer;
        PlayerMover* mover = player->mMover;
        if ((mover->mGround.mCodes & 128) != 0 && mover->mGround.mMaterial == cMaterial_Water) {
            anim3 = 0x63;
        } else {
            if (!player->isCarryingInState(0xB2)) {
                if (mPlayer->isLifeLow() && !sEventMgr->mCurrent) {
                    PlayerModel* model = mModel;
                    PlayerAnimId anim = model->mLowerAnim.mAnim;
                    if (anim == cPlayerAnim_WaitAtoB) {
                        if (!model->mLowerAnim.isFinished()) return (PlayerAnimId)-2;
                    } else if (anim != cPlayerAnim_WaitB) {
                        anim3 = 0x4F;
                        return (PlayerAnimId)anim3;
                    }
                    anim3 = 0x50;
                    return (PlayerAnimId)anim3;
                }
                anim3 = 0;
                Course course = sStageMgr->mLocation.mCourse;
                Course v5 = course;
                s32 v6 = 7;
                if (v5 != v6) {
                    v5 = course;
                    v6 = 0x25;
                }
                PlayerObject* player2 = mPlayer;
                if (v5 == v6) anim3 = 1;
                if (!player2->mIsInFightStance && anim3 == 0) return (PlayerAnimId)anim3;
                PlayerModel* model2 = mModel;
                PlayerAnimId anim2 = model2->mLowerAnim.mAnim;
                if (anim2 == cPlayerAnim_WaitAtoFight) {
                    if (!model2->mLowerAnim.isFinished()) return (PlayerAnimId)-2;
                } else if (mWasPeaceful && (anim2 == cPlayerAnim_Wait || anim2 == cPlayerAnim_WaitS || anim2 == cPlayerAnim_WaitK)) {
                    anim3 = 3;
                    return (PlayerAnimId)anim3;
                }
                return cPlayerAnim_WaitFight;
            }
            anim3 = 0x59;
        }
    }
    return (PlayerAnimId)anim3;
}

// Stage changes, stairs, brooms and rails move the player along without the usual checks.
bool PlayerStateMgr::ignoresCollision()
{
    s32 v = sPlayerStateInfos[mState].mFlags & 2;
    if (v != 0) v = 1;
    return v;
}

s32 PlayerStateMgr::getNextState()
{
    return mCurrentState->mNextState;
}

bool PlayerStateMgr::canRunOutOfMagic()
{
    s32 v = sPlayerStateInfos[mState].mFlags & 128;
    if (v != 0) v = 1;
    return v;
}

bool PlayerMgr::isUsingHintGlasses()
{
    return mStateMgr->isUsingHintGlasses();
}

bool PlayerStateMgr::isUsingHintGlasses()
{
    return mIsUsingHintGlasses;
}

bool PlayerStateMgr::showsFins()
{
    s32 isShown = mPlayer->hasFlippers();
    if (isShown != 0) {
        s16 state = mState;
        isShown = state != 0x3F && state != 64 && state != 0x41 && state != 0x42 && mModel->mUpperAnim.mAnim != cPlayerAnim_SwimWait ? 0 : 1;
    }
    return isShown;
}

bool PlayerStateMgr::isWalking()
{
    s32 v = sPlayerStateInfos[mState].mFlags & 0x8000;
    if (v != 0) v = 1;
    return v;
}

bool PlayerStateMgr::canSetSafePoint()
{
    if (mCanSetSafePoint && mCurrentState->mNextState == -2 && (u32)mStateTimer >= 2) {
        PlayerMover* mover = mPlayer->mMover;
        if ((mover->mGround.mCodes & 128) == 0 || mover->mGround.mMaterial != cMaterial_Water || sPlayerStateInfos[mState].mGroup == cPlayerStateGroup_Swim) {
            s32 v = sPlayerStateInfos[mState].mFlags & 0x20000;
            if (v != 0) v = 1;
            return v ^ 1;
        }
    }
    return true;
}

// The sword, fire rod and hammer lean the body forward, so the check for the body follows it.
bool PlayerStateMgr::isReachingOut()
{
    s16 state = mState;
    return state != 0x2A && state != 0x34 && state != 0x38 ? 0 : 1;
}

// The player stays exactly where they were while they neither move nor are moved.
bool PlayerStateMgr::canStandStill()
{
    s16 state;
    s32 v;
    PlayerStateGroup group = sPlayerStateInfos[mState].mGroup;
    if (group == cPlayerStateGroup_Damage) {
        if (mCurrentState->isBoyoyon()) goto L2A;
    } else if (group == cPlayerStateGroup_Sword) {
        if (field<s32>(mCurrentState, 0x160) != 0) goto L2A;
    } else if (group == cPlayerStateGroup_Hammer && field<s32>(mCurrentState, 0x144) != 0) {
        goto L2A;
    }
    state = mState;
    if (state != 0x74 && state != 0x75 && state != 0x77 && state != 0x45 && state != 0x46 && state != 0x43 && state != 0x4E && sPlayerStateInfos[state].mGroup != cPlayerStateGroup_Damage) {
        v = 1;
        return v;
    }
L2A:;
    v = 0;
    return v;
}

bool PlayerStateMgr::showsShield()
{
    s32 isShown;
    if (!mIsGettingSword) {
        PlayerObject* player = mPlayer;
        if (player->mItems.mLevels[1] != 0 && bits(player->mWallInfo.mScale) == 0x3F800000 && (u8)mHeldItem == 0) {
            isShown = 1;
            return isShown;
        }
    }
    isShown = 0;
    return isShown;
}

bool PlayerStateMgr::canChangeItems()
{
    switch (mState - 0x4D) {
    case 0: case 1: case 2: case 3: case 5:
        return false;
    case 4: default:
        return true;
    }
}

// False on stairs and brooms, where the player moves past the ground.
bool PlayerStateMgr::followsGround()
{
    s16 state = mState;
    if (state != 0x64) {
        if (state > 0x64) {
            if (state == 0x65 || state == 0x66 || state == 0x89) return false;
        } else if (state == 0x59 || state == 0x5D || state == 0x63) {
            return false;
        }
        return true;
    }
    return false;
}

bool PlayerStateMgr::showsPaper()
{
    s16 state = mState;
    if (state == 0xA9) {
        PlayerState* currentState = mCurrentState;
        if (!currentState || field<s32>(currentState, 0x168) != 0xB) return false;
    } else if (state != 0xA3) {
        return false;
    }
    return true;
}

void PlayerInput::readStick(sead::Vector2f* stick, f32* outPower, s32* outAngle, s32* outStickAngle)
{
    f32 power2;
    f32 y;
    if (mStickLockTimer != 0) {
        power2 = 0.0f;
    } else {
        f32 x2 = stick->x;
        y = stick->y;
        f32 x3 = __builtin_sqrtf(x2 * x2 + y * y);
        *outPower = x3;
        if (x3 > 1.0f) x3 = 1.0f;
        *outPower = x3;
        s32 lockFrames = mStickReturnTimer;
        if (lockFrames == 0) goto L1F;
        s32 lockLength = mStickReturnFrames;
        if ((u32)lockFrames > (u32)lockLength) goto L1F;
        power2 = (f32)(u32)(lockLength - lockFrames) / (f32)(u32)lockLength * x3;
    }
    *outPower = power2;
L1F:;
    *outStickAngle = getAngle(stick->y, stick->x) + 0x40000000;
    *outAngle = sCameraMgr->mCamera->mAngleY + *outStickAngle;
}

bool PlayerMover::isBelowFloatRoom()
{
    if (bits(mWallInfo->mScale) == 0x3F800000) {
        StageMgr* sStageMgr2 = sStageMgr;
        if (sStageMgr2->mLocation.mCourse == cCourse_DungeonWind && sStageMgr2->mLocation.mStage == 0 && sMapMgr->getCurrentRoom() == 3) {
            ActorMgr* sActorMgr2 = sActorMgr;
            ActorBase** it = sActorMgr2->findNextActor(cActorId_MapFloatRoom, sActorMgr2->mTable.mActors);
            if (sActorMgr->mTable.mEnd != it) {
                for (;;) {
                    ActorBase* actor = *it;
                    ActorBase* actorBase = actor;
                    actor = sead::DynamicCast<MapPartsMoveBase>(actor);
                    ActorBase* actorBase2 = actor;
                    if (actorBase2 && ((MapPartsMoveBase*)actorBase2)->isPlayerBelow()) break;
                    it = sActorMgr->findNextActor(cActorId_MapFloatRoom, &it[1]);
                    if (sActorMgr->mTable.mEnd == it) return false;
                }
                return true;
            }
        }
    }
    return false;
}

// The player bounces off something springy.
bool PlayerState::isBoyoyon()
{
    return (u16)mStateMgr->mState == 0x17 ? 1 : 0;
}

bool DeadTimer::isOver()
{
    return mFrames >= 0x96 ? 1 : 0;
}

s32 GroundContact::getSlopeAngle()
{
    s32 angle;
    s32 slope;
    f32 x = mNormal.x;
    f32 z = mNormal.z;
    if (x == 0.0f && z == 0.0f) {
        slope = 0;
    } else {
        f32 y = mNormal.y;
        f32 side = __builtin_sqrtf(x * x + z * z);
        if (side == 0.0f && y == 0.0f) {
            angle = 0;
        } else if (!(side >= 0.0f)) {
            if (!(y >= 0.0f)) {
                if (!(side <= y)) {
                    angle = (s32)(s32)0xC0000000 - atanTable(side / y);
                } else {
                    angle = atanTable(y / side) + (s32)(s32)0x80000000;
                }
            } else if (!(-side >= y)) {
                angle = atanTable(-side / y) + 0x40000000;
            } else {
                angle = (s32)(s32)0x80000000 - atanTable(y / -side);
            }
        } else if (!(y >= 0.0f)) {
            if (!(side >= -y)) {
                angle = atanTable(side / -y) + (s32)(s32)0xC0000000;
            } else {
                angle = -atanTable(-y / side);
            }
        } else if (!(side >= y)) {
            angle = 0x40000000 - atanTable(side / y);
        } else {
            angle = atanTable(y / side);
        }
        slope = 0x40000000 - angle;
    }
    return slope;
}

// The scale of a bone reaches its children the way the model was made: the plain one, Maya's or Softimage's.
void H3dSkeletonState::updateMatrices(sead::Matrix34f* root)
{
    sead::Matrix34f* localMatrix;
    sead::Matrix34f* worldMatrix;
    f32 x;
    f32 m;
    sead::Matrix34f* parentMatrix;
    f32 y;
    f32 z;
    u8 boneScaling = mBoneScaling;
    if (boneScaling != 0) {
        if (boneScaling == 1) {
            updateMatricesMaya(root);
            return;
        }
        if (boneScaling == 2) updateMatricesSoftimage(root);
        return;
    }
    s32 parentNum = mParentNum;
    H3dBoneTransform* transforms = mTransforms;
    sead::Matrix34f* matrices = mMatrices;
    for (s32 i = 0; i < parentNum; i++) {
        H3dBoneTransform* bone = &mTransforms[i];
        s16* p = &mParents[i];
        s32 v = bone->mFlags & ~4;
        bone->mFlags = v;
        s32 parent = (u16)*p;
        if (parentNum <= parent) {
            s32 v2 = 2 & ~v;
            if (v2 != 0) goto L75;
            H3dBoneTransform* rootBone = &transforms[i];
            parentMatrix = root;
            sead::Matrix34f* rootMatrix = &matrices[i];
            if ((s32)(0xC000000 & ~rootBone->mFlags) == 0) {
                if (parentMatrix) {
                    f32 m11 = parentMatrix->m[0][1];
                    f32 m12 = parentMatrix->m[0][2];
                    f32 m13 = parentMatrix->m[0][3];
                    f32 m14 = parentMatrix->m[1][0];
                    f32 m15 = parentMatrix->m[1][1];
                    f32 m16 = parentMatrix->m[1][2];
                    f32 m17 = parentMatrix->m[1][3];
                    rootMatrix->m[0][0] = parentMatrix->m[0][0];
                    rootMatrix->m[0][1] = m11;
                    rootMatrix->m[0][2] = m12;
                    rootMatrix->m[0][3] = m13;
                    rootMatrix->m[1][0] = m14;
                    rootMatrix->m[1][1] = m15;
                    rootMatrix->m[1][2] = m16;
                    rootMatrix->m[1][3] = m17;
                    f32 m18 = parentMatrix->m[2][0];
                    f32 m19 = parentMatrix->m[2][1];
                    f32 m20 = parentMatrix->m[2][2];
                    rootMatrix->m[2][3] = parentMatrix->m[2][3];
                    rootMatrix->m[2][0] = m18;
                    rootMatrix->m[2][1] = m19;
                    rootMatrix->m[2][2] = m20;
                    goto L71;
                }
                sead::Matrix34f* identity = nn::math::MTX34Identity();
                m = identity->m[0][1];
                f32 m2 = identity->m[0][2];
                f32 m3 = identity->m[0][3];
                f32 m4 = identity->m[1][0];
                f32 m5 = identity->m[1][1];
                f32 m6 = identity->m[1][2];
                f32 m7 = identity->m[1][3];
                rootMatrix->m[0][0] = identity->m[0][0];
                rootMatrix->m[0][1] = m;
                rootMatrix->m[0][2] = m2;
                rootMatrix->m[0][3] = m3;
                rootMatrix->m[1][0] = m4;
                rootMatrix->m[1][1] = m5;
                rootMatrix->m[1][2] = m6;
                rootMatrix->m[1][3] = m7;
                f32 m8 = identity->m[2][0];
                f32 m9 = identity->m[2][1];
                f32 m10 = identity->m[2][2];
                rootMatrix->m[2][3] = identity->m[2][3];
                rootMatrix->m[2][0] = m8;
                rootMatrix->m[2][1] = m9;
                rootMatrix->m[2][2] = m10;
                goto L71;
            }
            if (!parentMatrix) {
                f32 m21 = rootBone->mMatrix.m[0][1];
                f32 m22 = rootBone->mMatrix.m[0][2];
                f32 m23 = rootBone->mMatrix.m[0][3];
                f32 m24 = rootBone->mMatrix.m[1][0];
                f32 m25 = rootBone->mMatrix.m[1][1];
                f32 m26 = rootBone->mMatrix.m[1][2];
                f32 m27 = rootBone->mMatrix.m[1][3];
                rootMatrix->m[0][0] = rootBone->mMatrix.m[0][0];
                rootMatrix->m[0][1] = m21;
                rootMatrix->m[0][2] = m22;
                rootMatrix->m[0][3] = m23;
                rootMatrix->m[1][0] = m24;
                rootMatrix->m[1][1] = m25;
                rootMatrix->m[1][2] = m26;
                rootMatrix->m[1][3] = m27;
                f32 m28 = rootBone->mMatrix.m[2][0];
                f32 m29 = rootBone->mMatrix.m[2][1];
                f32 m30 = rootBone->mMatrix.m[2][2];
                rootMatrix->m[2][3] = rootBone->mMatrix.m[2][3];
                rootMatrix->m[2][0] = m28;
                rootMatrix->m[2][1] = m29;
                rootMatrix->m[2][2] = m30;
                goto L71;
            }
            localMatrix = &rootBone->mMatrix;
            worldMatrix = rootMatrix;
        } else {
            s32 v4 = ((u32)parentNum >= (u32)parent);
            s32 v5 = 2 & ~v;
            if (v5 != 0) {
                v4 = (v4 != 0);
                v5 = 4 & ~mTransforms[parent].mFlags;
                if (v5 != 0) goto L75;
            }
            H3dBoneTransform* childBone = &transforms[i];
            s32 parents = (u16)mParents[i];
            worldMatrix = &matrices[i];
            H3dBoneTransform* parentBone = &transforms[parents];
            u32 flags = parentBone->mFlags;
            parentMatrix = &matrices[parents];
            if ((s32)(0x2800000 & ~flags) == 0 || (s32)((flags & 4) >> 2) == 0) {
                localMatrix = &childBone->mMatrix;
            } else {
                f32 m31 = parentMatrix->m[0][3];
                f32 m32 = parentMatrix->m[1][3];
                f32 m33 = parentMatrix->m[2][3];
                f32 x5 = parentBone->mScale.x;
                y = parentBone->mScale.y;
                z = parentBone->mScale.z;
                localMatrix = &childBone->mMatrix;
                f32 x6 = parentMatrix->m[0][0] * x5;
                f32 x7 = parentMatrix->m[1][0] * x5;
                f32 x8 = parentMatrix->m[1][2] * z;
                f32 x9 = parentMatrix->m[0][1] * y;
                f32 x10 = parentMatrix->m[1][1] * y;
                f32 x11 = parentMatrix->m[2][2] * z;
                f32 x12 = parentMatrix->m[2][0] * x5;
                f32 x13 = parentMatrix->m[2][1] * y;
                worldMatrix->m[0][2] = parentMatrix->m[0][2] * z;
                worldMatrix->m[0][3] = m31;
                worldMatrix->m[1][2] = x8;
                worldMatrix->m[1][3] = m32;
                worldMatrix->m[2][3] = m33;
                parentMatrix = worldMatrix;
                worldMatrix->m[2][0] = x12;
                worldMatrix->m[2][1] = x13;
                worldMatrix->m[2][2] = x11;
                worldMatrix->m[1][0] = x7;
                worldMatrix->m[1][1] = x10;
                worldMatrix->m[0][0] = x6;
                worldMatrix->m[0][1] = x9;
            }
        }
        nn::math::MTX34Mult(worldMatrix, parentMatrix, localMatrix);
    L71:;
        bone->mFlags = bone->mFlags & ~2 | 4;
    L75:;
    }
    s32 parentNum2 = mParentNum;
    s32 j = 0;
    s32 v7 = parentNum2;
    s32 v8 = 0;
    if (v7 <= v8) return;
    do {
        H3dBoneTransform* scaledBone = &transforms[j];
        u32 flags2 = scaledBone->mFlags;
        s32 v9 = ((u32)v7 >= (u32)v8);
        s32 v10 = 0x2800000 & ~flags2;
        if (v10 != 0 && (s32)(4 & ~flags2) == 0) {
            sead::Matrix34f* scaledMatrix = &matrices[j];
            f32 x18 = scaledBone->mScale.x;
            f32 y2 = scaledBone->mScale.y;
            f32 z2 = scaledBone->mScale.z;
            f32 x19 = scaledMatrix->m[0][1] * y2;
            f32 x20 = scaledMatrix->m[0][2] * z2;
            f32 x21 = scaledMatrix->m[1][0] * x18;
            f32 x22 = scaledMatrix->m[2][0] * x18;
            f32 x23 = scaledMatrix->m[1][1] * y2;
            f32 x24 = scaledMatrix->m[1][2] * z2;
            f32 x25 = scaledMatrix->m[2][1] * y2;
            f32 x26 = scaledMatrix->m[2][2] * z2;
            scaledMatrix->m[0][0] *= x18;
            scaledMatrix->m[0][1] = x19;
            scaledMatrix->m[0][2] = x20;
            scaledMatrix->m[1][0] = x21;
            scaledMatrix->m[1][1] = x23;
            scaledMatrix->m[1][2] = x24;
            scaledMatrix->m[2][0] = x22;
            scaledMatrix->m[2][1] = x25;
            scaledMatrix->m[2][2] = x26;
        }
        j++;
        v7 = j;
        v8 = parentNum2;
    } while (v7 < v8);
}

void H3dSkeletonState::updateMatricesWithCallback(sead::Matrix34f* root, JointCallback* callback)
{
    s32 v2;
    f32 x;
    f32 m;
    sead::Matrix34f* matrix34f4;
    H3dBoneTransform* childBone;
    s32 parents;
    sead::Matrix34f* parentMatrix;
    H3dBoneTransform* parentBone;
    u32 flags;
    sead::Matrix34f* matrix34f5;
    f32 y;
    f32 z;
    u8 boneScaling = mBoneScaling;
    if (boneScaling == 0) {
        s32 parentNum = mParentNum;
        H3dBoneTransform* transforms = mTransforms;
        sead::Matrix34f* matrices = mMatrices;
        for (s32 i = 0; i < parentNum; i++) {
            H3dBoneTransform* bone = &mTransforms[i];
            s16* p = &mParents[i];
            bone->mFlags &= ~4;
            s32 parent = (u16)*p;
            if (parentNum <= parent) {
                s32 v = 2 & ~bone->mFlags;
                if (v != 0) {
                    if ((s32)(16 & ~bone->mFlags) != 0) goto LB9;
                } else {
                    H3dBoneTransform* rootBone = &transforms[i];
                    sead::Matrix34f* rootMatrix = &matrices[i];
                    if ((s32)(0xC000000 & ~rootBone->mFlags) == 0) {
                        v2 = 0;
                        if ((u32)(s32)root == (u32)v2) {
                            sead::Matrix34f* identity = nn::math::MTX34Identity();
                            m = identity->m[0][1];
                            f32 m2 = identity->m[0][2];
                            f32 m3 = identity->m[0][3];
                            f32 m4 = identity->m[1][0];
                            f32 m5 = identity->m[1][1];
                            f32 m6 = identity->m[1][2];
                            f32 m7 = identity->m[1][3];
                            rootMatrix->m[0][0] = identity->m[0][0];
                            rootMatrix->m[0][1] = m;
                            rootMatrix->m[0][2] = m2;
                            rootMatrix->m[0][3] = m3;
                            rootMatrix->m[1][0] = m4;
                            rootMatrix->m[1][1] = m5;
                            rootMatrix->m[1][2] = m6;
                            rootMatrix->m[1][3] = m7;
                            f32 m8 = identity->m[2][0];
                            f32 m9 = identity->m[2][1];
                            f32 m10 = identity->m[2][2];
                            rootMatrix->m[2][3] = identity->m[2][3];
                            rootMatrix->m[2][0] = m8;
                            rootMatrix->m[2][1] = m9;
                            rootMatrix->m[2][2] = m10;
                        } else {
                            f32 m11 = root->m[0][1];
                            f32 m12 = root->m[0][2];
                            f32 m13 = root->m[0][3];
                            f32 m14 = root->m[1][0];
                            f32 m15 = root->m[1][1];
                            f32 m16 = root->m[1][2];
                            f32 m17 = root->m[1][3];
                            rootMatrix->m[0][0] = root->m[0][0];
                            rootMatrix->m[0][1] = m11;
                            rootMatrix->m[0][2] = m12;
                            rootMatrix->m[0][3] = m13;
                            rootMatrix->m[1][0] = m14;
                            rootMatrix->m[1][1] = m15;
                            rootMatrix->m[1][2] = m16;
                            rootMatrix->m[1][3] = m17;
                            f32 m18 = root->m[2][0];
                            f32 m19 = root->m[2][1];
                            f32 m20 = root->m[2][2];
                            rootMatrix->m[2][3] = root->m[2][3];
                            rootMatrix->m[2][0] = m18;
                            rootMatrix->m[2][1] = m19;
                            rootMatrix->m[2][2] = m20;
                        }
                    } else {
                        v2 = 0;
                        if ((u32)(s32)root == (u32)v2) {
                            f32 m21 = rootBone->mMatrix.m[0][1];
                            f32 m22 = rootBone->mMatrix.m[0][2];
                            f32 m23 = rootBone->mMatrix.m[0][3];
                            f32 m24 = rootBone->mMatrix.m[1][0];
                            f32 m25 = rootBone->mMatrix.m[1][1];
                            f32 m26 = rootBone->mMatrix.m[1][2];
                            f32 m27 = rootBone->mMatrix.m[1][3];
                            rootMatrix->m[0][0] = rootBone->mMatrix.m[0][0];
                            rootMatrix->m[0][1] = m21;
                            rootMatrix->m[0][2] = m22;
                            rootMatrix->m[0][3] = m23;
                            rootMatrix->m[1][0] = m24;
                            rootMatrix->m[1][1] = m25;
                            rootMatrix->m[1][2] = m26;
                            rootMatrix->m[1][3] = m27;
                            f32 m28 = rootBone->mMatrix.m[2][0];
                            f32 m29 = rootBone->mMatrix.m[2][1];
                            f32 m30 = rootBone->mMatrix.m[2][2];
                            rootMatrix->m[2][3] = rootBone->mMatrix.m[2][3];
                            rootMatrix->m[2][0] = m28;
                            rootMatrix->m[2][1] = m29;
                            rootMatrix->m[2][2] = m30;
                        } else {
                            nn::math::MTX34Mult(rootMatrix, root, &rootBone->mMatrix);
                        }
                    }
                    bone->mFlags = bone->mFlags & ~2 | 4;
                    if ((s32)(16 & ~bone->mFlags) != 0) goto LB9;
                }
                if (!callback->onJoint(this, i)) goto LB9;
            } else {
                s32 v6 = ((u32)parentNum >= (u32)parent);
                s32 v7 = 2 & ~bone->mFlags;
                if (v7 != 0) {
                    v6 = (v6 != 0);
                    v7 = 4 & ~mTransforms[parent].mFlags;
                    if (v7 != 0) goto L5F;
                }
                childBone = &transforms[i];
                parents = (u16)mParents[i];
                parentMatrix = &matrices[i];
                parentBone = &transforms[parents];
                flags = parentBone->mFlags;
                matrix34f4 = &matrices[parents];
                if ((s32)(0x2800000 & ~flags) == 0) {
                    nn::math::MTX34Mult(parentMatrix, matrix34f4, &childBone->mMatrix);
                } else {
                    if ((s32)((flags & 4) >> 2) == 0) {
                        matrix34f5 = &childBone->mMatrix;
                    } else {
                        f32 m31 = matrix34f4->m[0][3];
                        f32 m32 = matrix34f4->m[1][3];
                        f32 m33 = matrix34f4->m[2][3];
                        f32 x17 = parentBone->mScale.x;
                        y = parentBone->mScale.y;
                        z = parentBone->mScale.z;
                        matrix34f5 = &childBone->mMatrix;
                        f32 x18 = matrix34f4->m[0][0] * x17;
                        f32 x19 = matrix34f4->m[1][0] * x17;
                        f32 x20 = matrix34f4->m[1][2] * z;
                        f32 x21 = matrix34f4->m[0][1] * y;
                        f32 x22 = matrix34f4->m[1][1] * y;
                        f32 x23 = matrix34f4->m[2][2] * z;
                        f32 x24 = matrix34f4->m[2][0] * x17;
                        f32 x25 = matrix34f4->m[2][1] * y;
                        parentMatrix->m[0][2] = matrix34f4->m[0][2] * z;
                        parentMatrix->m[0][3] = m31;
                        parentMatrix->m[1][2] = x20;
                        parentMatrix->m[1][3] = m32;
                        parentMatrix->m[2][3] = m33;
                        matrix34f4 = parentMatrix;
                        parentMatrix->m[2][0] = x24;
                        parentMatrix->m[2][1] = x25;
                        parentMatrix->m[2][2] = x23;
                        parentMatrix->m[1][0] = x19;
                        parentMatrix->m[1][1] = x22;
                        parentMatrix->m[0][0] = x18;
                        parentMatrix->m[0][1] = x21;
                    }
                    nn::math::MTX34Mult(parentMatrix, matrix34f4, matrix34f5);
                }
                bone->mFlags = bone->mFlags & ~2 | 4;
            L5F:;
                if ((s32)(16 & ~bone->mFlags) != 0 || !callback->onJoint(this, i)) goto LB9;
            }
            bone->mFlags = bone->mFlags & 0x33FFFFFF | 4;
        LB9:;
        }
        s32 parentNum2 = mParentNum;
        s32 j = 0;
        s32 v11 = parentNum2;
        s32 v12 = 0;
        if (v11 > v12) {
            do {
                H3dBoneTransform* scaledBone = &transforms[j];
                s32 v13 = ((u32)v11 >= (u32)v12);
                s32 v14 = 0x2800000 & ~scaledBone->mFlags;
                if (v14 != 0 && (s32)(4 & ~scaledBone->mFlags) == 0) {
                    sead::Matrix34f* scaledMatrix = &matrices[j];
                    f32 x34 = scaledBone->mScale.x;
                    f32 z2 = scaledBone->mScale.z;
                    f32 y2 = scaledBone->mScale.y;
                    f32 x35 = scaledMatrix->m[0][2] * z2;
                    f32 x36 = scaledMatrix->m[1][0] * x34;
                    f32 x37 = scaledMatrix->m[0][1] * y2;
                    f32 x38 = scaledMatrix->m[2][0] * x34;
                    f32 x39 = scaledMatrix->m[1][1] * y2;
                    f32 x40 = scaledMatrix->m[2][1] * y2;
                    f32 x41 = scaledMatrix->m[1][2] * z2;
                    f32 x42 = scaledMatrix->m[2][2] * z2;
                    scaledMatrix->m[0][0] *= x34;
                    scaledMatrix->m[1][0] = x36;
                    scaledMatrix->m[1][1] = x39;
                    scaledMatrix->m[1][2] = x41;
                    scaledMatrix->m[2][0] = x38;
                    scaledMatrix->m[2][1] = x40;
                    scaledMatrix->m[2][2] = x42;
                    scaledMatrix->m[0][1] = x37;
                    scaledMatrix->m[0][2] = x35;
                }
                j++;
                v11 = j;
                v12 = parentNum2;
            } while (v11 < v12);
        }
    } else {
        if (boneScaling == 1) {
            updateMatricesMayaWithCallback(root, callback);
            return;
        }
        if (boneScaling == 2) updateMatricesSoftimageWithCallback(root, callback);
    }
}

// Maya: a child bone is not scaled by its parent when it says so.
void H3dSkeletonState::updateMatricesMaya(sead::Matrix34f* root)
{
    s32 b68[12];
    sead::Matrix34f* parentMatrix;
    f32 y;
    f32 z;
    sead::Matrix34f* localMatrix;
    sead::Matrix34f* worldMatrix;
    f32 x;
    f32 m;
    s32 parentNum = mParentNum;
    H3dBoneTransform* transforms = mTransforms;
    sead::Matrix34f* matrices = mMatrices;
    for (s32 i = 0; i < parentNum; i++) {
        H3dBoneTransform* bone = &mTransforms[i];
        s16* p = &mParents[i];
        s32 v = bone->mFlags & ~4;
        bone->mFlags = v;
        s32 parent = (u16)*p;
        if (parentNum <= parent) {
            s32 v2 = 2 & ~v;
            if (v2 != 0) goto LB4;
            H3dBoneTransform* rootBone = &transforms[i];
            parentMatrix = root;
            sead::Matrix34f* rootMatrix = &matrices[i];
            if ((s32)(0xC000000 & ~rootBone->mFlags) == 0) {
                if (parentMatrix) {
                    f32 m11 = parentMatrix->m[0][1];
                    f32 m12 = parentMatrix->m[0][2];
                    f32 m13 = parentMatrix->m[0][3];
                    f32 m14 = parentMatrix->m[1][0];
                    f32 m15 = parentMatrix->m[1][1];
                    f32 m16 = parentMatrix->m[1][2];
                    f32 m17 = parentMatrix->m[1][3];
                    rootMatrix->m[0][0] = parentMatrix->m[0][0];
                    rootMatrix->m[0][1] = m11;
                    rootMatrix->m[0][2] = m12;
                    rootMatrix->m[0][3] = m13;
                    rootMatrix->m[1][0] = m14;
                    rootMatrix->m[1][1] = m15;
                    rootMatrix->m[1][2] = m16;
                    rootMatrix->m[1][3] = m17;
                    f32 m18 = parentMatrix->m[2][0];
                    f32 m19 = parentMatrix->m[2][1];
                    f32 m20 = parentMatrix->m[2][2];
                    rootMatrix->m[2][3] = parentMatrix->m[2][3];
                    rootMatrix->m[2][0] = m18;
                    rootMatrix->m[2][1] = m19;
                    rootMatrix->m[2][2] = m20;
                    goto LB0;
                }
                sead::Matrix34f* identity = nn::math::MTX34Identity();
                m = identity->m[0][1];
                f32 m2 = identity->m[0][2];
                f32 m3 = identity->m[0][3];
                f32 m4 = identity->m[1][0];
                f32 m5 = identity->m[1][1];
                f32 m6 = identity->m[1][2];
                f32 m7 = identity->m[1][3];
                rootMatrix->m[0][0] = identity->m[0][0];
                rootMatrix->m[0][1] = m;
                rootMatrix->m[0][2] = m2;
                rootMatrix->m[0][3] = m3;
                rootMatrix->m[1][0] = m4;
                rootMatrix->m[1][1] = m5;
                rootMatrix->m[1][2] = m6;
                rootMatrix->m[1][3] = m7;
                f32 m8 = identity->m[2][0];
                f32 m9 = identity->m[2][1];
                f32 m10 = identity->m[2][2];
                rootMatrix->m[2][3] = identity->m[2][3];
                rootMatrix->m[2][0] = m8;
                rootMatrix->m[2][1] = m9;
                rootMatrix->m[2][2] = m10;
                goto LB0;
            }
            if (!parentMatrix) {
                f32 m21 = rootBone->mMatrix.m[0][1];
                f32 m22 = rootBone->mMatrix.m[0][2];
                f32 m23 = rootBone->mMatrix.m[0][3];
                f32 m24 = rootBone->mMatrix.m[1][0];
                f32 m25 = rootBone->mMatrix.m[1][1];
                f32 m26 = rootBone->mMatrix.m[1][2];
                f32 m27 = rootBone->mMatrix.m[1][3];
                rootMatrix->m[0][0] = rootBone->mMatrix.m[0][0];
                rootMatrix->m[0][1] = m21;
                rootMatrix->m[0][2] = m22;
                rootMatrix->m[0][3] = m23;
                rootMatrix->m[1][0] = m24;
                rootMatrix->m[1][1] = m25;
                rootMatrix->m[1][2] = m26;
                rootMatrix->m[1][3] = m27;
                f32 m28 = rootBone->mMatrix.m[2][0];
                f32 m29 = rootBone->mMatrix.m[2][1];
                f32 m30 = rootBone->mMatrix.m[2][2];
                rootMatrix->m[2][3] = rootBone->mMatrix.m[2][3];
                rootMatrix->m[2][0] = m28;
                rootMatrix->m[2][1] = m29;
                rootMatrix->m[2][2] = m30;
                goto LB0;
            }
            localMatrix = &rootBone->mMatrix;
            worldMatrix = rootMatrix;
        } else {
            s32 v4 = ((u32)parentNum >= (u32)parent);
            s32 v5 = 2 & ~v;
            if (v5 != 0) {
                v4 = (v4 != 0);
                v5 = 4 & ~mTransforms[parent].mFlags;
                if (v5 != 0) goto LB4;
            }
            H3dBoneTransform* childBone = &transforms[i];
            s32 parents = (u16)mParents[i];
            worldMatrix = &matrices[i];
            H3dBoneTransform* parentBone = &transforms[parents];
            u32 flags = parentBone->mFlags;
            parentMatrix = &matrices[parents];
            if ((s32)(0x2800000 & ~flags) != 0) {
                if ((s32)(childBone->mFlags & 0x400000) != 0) {
                    f32 m34 = childBone->mMatrix.m[0][3];
                    f32 m35 = childBone->mMatrix.m[1][0];
                    f32 m36 = childBone->mMatrix.m[0][0];
                    f32 m37 = childBone->mMatrix.m[0][1];
                    f32 m38 = childBone->mMatrix.m[0][2];
                    f32 m39 = childBone->mMatrix.m[1][1];
                    f32 m40 = childBone->mMatrix.m[1][2];
                    f32 m41 = childBone->mMatrix.m[1][3];
                    worldMatrix->m[0][3] = m34;
                    worldMatrix->m[1][0] = m35;
                    worldMatrix->m[0][0] = m36;
                    worldMatrix->m[0][1] = m37;
                    worldMatrix->m[0][2] = m38;
                    worldMatrix->m[1][1] = m39;
                    worldMatrix->m[1][2] = m40;
                    worldMatrix->m[1][3] = m41;
                    f32 m42 = childBone->mMatrix.m[2][2];
                    f32 m43 = childBone->mMatrix.m[2][3];
                    f32 m44 = childBone->mMatrix.m[2][0];
                    f32 m45 = childBone->mMatrix.m[2][1];
                    worldMatrix->m[2][3] = m43;
                    worldMatrix->m[2][2] = m42;
                    worldMatrix->m[2][0] = m44;
                    worldMatrix->m[2][1] = m45;
                    f32 x14 = m41 * parentBone->mScale.y;
                    f32 x15 = m43 * parentBone->mScale.z;
                    worldMatrix->m[0][3] = m34 * parentBone->mScale.x;
                    worldMatrix->m[1][3] = x14;
                    worldMatrix->m[2][3] = x15;
                    s32 v6 = parentBone->mFlags & 4;
                    if ((s32)((u32)v6 >> 2) != 0) {
                        localMatrix = worldMatrix;
                        goto L97;
                    }
                    f32 z2 = parentBone->mScale.z;
                    f32 y2 = parentBone->mScale.y;
                    localMatrix = worldMatrix;
                    f32 m46 = parentMatrix->m[0][3];
                    f32 m47 = parentMatrix->m[1][3];
                    f32 x16 = 1.0f / parentBone->mScale.x;
                    f32 m48 = parentMatrix->m[1][1];
                    f32 m49 = parentMatrix->m[1][2];
                    f32* p3 = &parentMatrix->m[2][0];
                    f32 m50 = parentMatrix->m[2][3];
                    f32 m51 = parentMatrix->m[0][0];
                    f32 m52 = parentMatrix->m[0][1];
                    f32 m53 = parentMatrix->m[0][2];
                    f32 x17 = parentMatrix->m[1][0] * x16;
                    parentMatrix = (sead::Matrix34f*)b68;
                    f32 p34 = *p3;
                    f32 p32 = p3[1];
                    f32 p33 = p3[2];
                    field<f32>(b68, 0xC) = m46;
                    field<f32>(b68, 0x1C) = m47;
                    f32 x18 = 1.0f / y2;
                    field<f32>(b68, 0x20) = p34 * x16;
                    field<f32>(b68, 0x2C) = m50;
                    f32 x19 = 1.0f / z2;
                    field<f32>(b68, 0x24) = p32 * x18;
                    field<f32>(b68, 0x28) = p33 * x19;
                    field<f32>(b68, 0x0) = m51 * x16;
                    field<f32>(b68, 0x4) = m52 * x18;
                    field<f32>(b68, 0x8) = m53 * x19;
                    field<f32>(b68, 0x10) = x17;
                    field<f32>(b68, 0x14) = m48 * x18;
                    field<f32>(b68, 0x18) = m49 * x19;
                    goto L97;
                }
                if ((s32)((flags & 4) >> 2) != 0) {
                    f32 m31 = parentMatrix->m[0][3];
                    f32 m32 = parentMatrix->m[1][3];
                    f32 m33 = parentMatrix->m[2][3];
                    f32 x5 = parentBone->mScale.x;
                    y = parentBone->mScale.y;
                    z = parentBone->mScale.z;
                    localMatrix = &childBone->mMatrix;
                    f32 x6 = parentMatrix->m[1][0] * x5;
                    f32 x7 = parentMatrix->m[1][1] * y;
                    f32 x8 = parentMatrix->m[0][2] * z;
                    f32 x9 = parentMatrix->m[1][2] * z;
                    f32 x10 = parentMatrix->m[2][2] * z;
                    f32 x11 = parentMatrix->m[0][1] * y;
                    f32 x12 = parentMatrix->m[2][0] * x5;
                    f32 x13 = parentMatrix->m[2][1] * y;
                    worldMatrix->m[0][0] = parentMatrix->m[0][0] * x5;
                    worldMatrix->m[0][3] = m31;
                    worldMatrix->m[1][0] = x6;
                    worldMatrix->m[1][3] = m32;
                    worldMatrix->m[2][3] = m33;
                    parentMatrix = worldMatrix;
                    worldMatrix->m[2][0] = x12;
                    worldMatrix->m[2][1] = x13;
                    worldMatrix->m[2][2] = x10;
                    worldMatrix->m[0][1] = x11;
                    worldMatrix->m[0][2] = x8;
                    worldMatrix->m[1][1] = x7;
                    worldMatrix->m[1][2] = x9;
                    goto L97;
                }
            }
            localMatrix = &childBone->mMatrix;
        }
    L97:;
        nn::math::MTX34Mult(worldMatrix, parentMatrix, localMatrix);
    LB0:;
        bone->mFlags = bone->mFlags & ~2 | 4;
    LB4:;
    }
    s32 parentNum2 = mParentNum;
    s32 j = 0;
    s32 v8 = parentNum2;
    s32 v9 = 0;
    if (v8 > v9) {
        do {
            H3dBoneTransform* h3dBoneTransform5 = &transforms[j];
            u32 flags2 = h3dBoneTransform5->mFlags;
            s32 v10 = ((u32)v8 >= (u32)v9);
            s32 v11 = 0x2800000 & ~flags2;
            if (v11 != 0 && (s32)(4 & ~flags2) == 0) {
                sead::Matrix34f* matrix34f6 = &matrices[j];
                f32 x24 = h3dBoneTransform5->mScale.x;
                f32 y3 = h3dBoneTransform5->mScale.y;
                f32 z3 = h3dBoneTransform5->mScale.z;
                f32 x25 = matrix34f6->m[0][1] * y3;
                f32 x26 = matrix34f6->m[0][2] * z3;
                f32 x27 = matrix34f6->m[1][0] * x24;
                f32 x28 = matrix34f6->m[2][0] * x24;
                f32 x29 = matrix34f6->m[1][1] * y3;
                f32 x30 = matrix34f6->m[1][2] * z3;
                f32 x31 = matrix34f6->m[2][1] * y3;
                f32 x32 = matrix34f6->m[2][2] * z3;
                matrix34f6->m[0][0] *= x24;
                matrix34f6->m[0][1] = x25;
                matrix34f6->m[0][2] = x26;
                matrix34f6->m[1][0] = x27;
                matrix34f6->m[1][1] = x29;
                matrix34f6->m[1][2] = x30;
                matrix34f6->m[2][0] = x28;
                matrix34f6->m[2][1] = x31;
                matrix34f6->m[2][2] = x32;
            }
            j++;
            v8 = j;
            v9 = parentNum2;
        } while (v8 < v9);
    }
}

void H3dSkeletonState::updateMatricesMayaWithCallback(sead::Matrix34f* root, JointCallback* callback)
{
    s32 b68[12];
    sead::Matrix34f* matrix34f5;
    sead::Matrix34f* matrix34f4;
    f32 y;
    f32 z;
    s32 v3;
    f32 x;
    f32 m;
    H3dBoneTransform* childBone;
    s32 parents;
    sead::Matrix34f* parentMatrix;
    H3dBoneTransform* parentBone;
    u32 flags;
    s32 parentNum = mParentNum;
    H3dBoneTransform* transforms = mTransforms;
    sead::Matrix34f* matrices = mMatrices;
    for (s32 i = 0; i < parentNum; i++) {
        H3dBoneTransform* bone = &mTransforms[i];
        s16* p = &mParents[i];
        s32 v = bone->mFlags & ~4;
        bone->mFlags = v;
        s32 parent = (u16)*p;
        if (parentNum <= parent) {
            s32 v2 = 2 & ~v;
            if (v2 != 0) {
                if ((s32)(16 & ~bone->mFlags) != 0) goto LEF;
            } else {
                H3dBoneTransform* rootBone = &transforms[i];
                sead::Matrix34f* rootMatrix = &matrices[i];
                if ((s32)(0xC000000 & ~rootBone->mFlags) == 0) {
                    v3 = 0;
                    if ((u32)(s32)root == (u32)v3) {
                        sead::Matrix34f* identity = nn::math::MTX34Identity();
                        m = identity->m[0][1];
                        f32 m2 = identity->m[0][2];
                        f32 m3 = identity->m[0][3];
                        f32 m4 = identity->m[1][0];
                        f32 m5 = identity->m[1][1];
                        f32 m6 = identity->m[1][2];
                        f32 m7 = identity->m[1][3];
                        rootMatrix->m[0][0] = identity->m[0][0];
                        rootMatrix->m[0][1] = m;
                        rootMatrix->m[0][2] = m2;
                        rootMatrix->m[0][3] = m3;
                        rootMatrix->m[1][0] = m4;
                        rootMatrix->m[1][1] = m5;
                        rootMatrix->m[1][2] = m6;
                        rootMatrix->m[1][3] = m7;
                        f32 m8 = identity->m[2][0];
                        f32 m9 = identity->m[2][1];
                        f32 m10 = identity->m[2][2];
                        rootMatrix->m[2][3] = identity->m[2][3];
                        rootMatrix->m[2][0] = m8;
                        rootMatrix->m[2][1] = m9;
                        rootMatrix->m[2][2] = m10;
                    } else {
                        f32 m11 = root->m[0][1];
                        f32 m12 = root->m[0][2];
                        f32 m13 = root->m[0][3];
                        f32 m14 = root->m[1][0];
                        f32 m15 = root->m[1][1];
                        f32 m16 = root->m[1][2];
                        f32 m17 = root->m[1][3];
                        rootMatrix->m[0][0] = root->m[0][0];
                        rootMatrix->m[0][1] = m11;
                        rootMatrix->m[0][2] = m12;
                        rootMatrix->m[0][3] = m13;
                        rootMatrix->m[1][0] = m14;
                        rootMatrix->m[1][1] = m15;
                        rootMatrix->m[1][2] = m16;
                        rootMatrix->m[1][3] = m17;
                        f32 m18 = root->m[2][0];
                        f32 m19 = root->m[2][1];
                        f32 m20 = root->m[2][2];
                        rootMatrix->m[2][3] = root->m[2][3];
                        rootMatrix->m[2][0] = m18;
                        rootMatrix->m[2][1] = m19;
                        rootMatrix->m[2][2] = m20;
                    }
                } else {
                    v3 = 0;
                    if ((u32)(s32)root == (u32)v3) {
                        f32 m21 = rootBone->mMatrix.m[0][1];
                        f32 m22 = rootBone->mMatrix.m[0][2];
                        f32 m23 = rootBone->mMatrix.m[0][3];
                        f32 m24 = rootBone->mMatrix.m[1][0];
                        f32 m25 = rootBone->mMatrix.m[1][1];
                        f32 m26 = rootBone->mMatrix.m[1][2];
                        f32 m27 = rootBone->mMatrix.m[1][3];
                        rootMatrix->m[0][0] = rootBone->mMatrix.m[0][0];
                        rootMatrix->m[0][1] = m21;
                        rootMatrix->m[0][2] = m22;
                        rootMatrix->m[0][3] = m23;
                        rootMatrix->m[1][0] = m24;
                        rootMatrix->m[1][1] = m25;
                        rootMatrix->m[1][2] = m26;
                        rootMatrix->m[1][3] = m27;
                        f32 m28 = rootBone->mMatrix.m[2][0];
                        f32 m29 = rootBone->mMatrix.m[2][1];
                        f32 m30 = rootBone->mMatrix.m[2][2];
                        rootMatrix->m[2][3] = rootBone->mMatrix.m[2][3];
                        rootMatrix->m[2][0] = m28;
                        rootMatrix->m[2][1] = m29;
                        rootMatrix->m[2][2] = m30;
                    } else {
                        nn::math::MTX34Mult(rootMatrix, root, &rootBone->mMatrix);
                    }
                }
                bone->mFlags = bone->mFlags & ~2 | 4;
                if ((s32)(16 & ~bone->mFlags) != 0) goto LEF;
            }
            if (!callback->onJoint(this, i)) goto LEF;
        } else {
            s32 v7 = ((u32)parentNum >= (u32)parent);
            s32 v8 = 2 & ~v;
            if (v8 != 0) {
                v7 = (v7 != 0);
                v8 = 4 & ~mTransforms[parent].mFlags;
                if (v8 != 0) goto L75;
            }
            childBone = &transforms[i];
            parents = (u16)mParents[i];
            parentMatrix = &matrices[i];
            parentBone = &transforms[parents];
            flags = parentBone->mFlags;
            matrix34f4 = &matrices[parents];
            if ((s32)(0x2800000 & ~flags) == 0) {
                nn::math::MTX34Mult(parentMatrix, matrix34f4, &childBone->mMatrix);
            } else {
                if ((s32)(childBone->mFlags & 0x400000) == 0) {
                    if ((s32)((flags & 4) >> 2) == 0) {
                        matrix34f5 = &childBone->mMatrix;
                    } else {
                        f32 m31 = matrix34f4->m[0][3];
                        f32 m32 = matrix34f4->m[1][3];
                        f32 m33 = matrix34f4->m[2][3];
                        f32 x17 = parentBone->mScale.x;
                        y = parentBone->mScale.y;
                        z = parentBone->mScale.z;
                        matrix34f5 = &childBone->mMatrix;
                        f32 x18 = matrix34f4->m[1][0] * x17;
                        f32 x19 = matrix34f4->m[1][1] * y;
                        f32 x20 = matrix34f4->m[0][2] * z;
                        f32 x21 = matrix34f4->m[1][2] * z;
                        f32 x22 = matrix34f4->m[2][2] * z;
                        f32 x23 = matrix34f4->m[0][1] * y;
                        f32 x24 = matrix34f4->m[2][0] * x17;
                        f32 x25 = matrix34f4->m[2][1] * y;
                        parentMatrix->m[0][0] = matrix34f4->m[0][0] * x17;
                        parentMatrix->m[0][3] = m31;
                        parentMatrix->m[1][0] = x18;
                        parentMatrix->m[1][3] = m32;
                        parentMatrix->m[2][3] = m33;
                        matrix34f4 = parentMatrix;
                        parentMatrix->m[2][0] = x24;
                        parentMatrix->m[2][1] = x25;
                        parentMatrix->m[2][2] = x22;
                        parentMatrix->m[0][1] = x23;
                        parentMatrix->m[0][2] = x20;
                        parentMatrix->m[1][1] = x19;
                        parentMatrix->m[1][2] = x21;
                    }
                } else {
                    f32 m34 = childBone->mMatrix.m[0][1];
                    f32 m35 = childBone->mMatrix.m[0][2];
                    f32 m36 = childBone->mMatrix.m[0][3];
                    f32 m37 = childBone->mMatrix.m[1][0];
                    f32 m38 = childBone->mMatrix.m[1][1];
                    f32 m39 = childBone->mMatrix.m[1][2];
                    f32 m40 = childBone->mMatrix.m[1][3];
                    parentMatrix->m[0][0] = childBone->mMatrix.m[0][0];
                    parentMatrix->m[0][1] = m34;
                    parentMatrix->m[0][2] = m35;
                    parentMatrix->m[0][3] = m36;
                    parentMatrix->m[1][0] = m37;
                    parentMatrix->m[1][1] = m38;
                    parentMatrix->m[1][2] = m39;
                    parentMatrix->m[1][3] = m40;
                    f32 m41 = childBone->mMatrix.m[2][1];
                    f32 m42 = childBone->mMatrix.m[2][2];
                    f32 m43 = childBone->mMatrix.m[2][3];
                    parentMatrix->m[2][0] = childBone->mMatrix.m[2][0];
                    parentMatrix->m[2][1] = m41;
                    parentMatrix->m[2][2] = m42;
                    parentMatrix->m[2][3] = m43;
                    f32 x26 = m40 * parentBone->mScale.y;
                    f32 x27 = parentMatrix->m[2][3] * parentBone->mScale.z;
                    parentMatrix->m[0][3] *= parentBone->mScale.x;
                    parentMatrix->m[1][3] = x26;
                    parentMatrix->m[2][3] = x27;
                    s32 v10 = parentBone->mFlags & 4;
                    if ((s32)((u32)v10 >> 2) != 0) {
                        matrix34f5 = parentMatrix;
                    } else {
                        f32 z2 = parentBone->mScale.z;
                        f32 y2 = parentBone->mScale.y;
                        matrix34f5 = parentMatrix;
                        f32 m44 = matrix34f4->m[0][3];
                        f32 m45 = matrix34f4->m[1][3];
                        f32 x28 = 1.0f / parentBone->mScale.x;
                        f32 m46 = matrix34f4->m[1][1];
                        f32 m47 = matrix34f4->m[1][2];
                        f32* p3 = &matrix34f4->m[2][0];
                        f32 m48 = matrix34f4->m[2][3];
                        f32 m49 = matrix34f4->m[0][0];
                        f32 m50 = matrix34f4->m[0][1];
                        f32 m51 = matrix34f4->m[0][2];
                        f32 x29 = matrix34f4->m[1][0] * x28;
                        matrix34f4 = (sead::Matrix34f*)b68;
                        f32 p34 = *p3;
                        f32 p32 = p3[1];
                        f32 p33 = p3[2];
                        field<f32>(b68, 0xC) = m44;
                        f32 x30 = 1.0f / y2;
                        f32 x31 = 1.0f / z2;
                        field<f32>(b68, 0x18) = m47 * x31;
                        field<f32>(b68, 0x1C) = m45;
                        field<f32>(b68, 0x20) = p34 * x28;
                        field<f32>(b68, 0x24) = p32 * x30;
                        field<f32>(b68, 0x28) = p33 * x31;
                        field<f32>(b68, 0x2C) = m48;
                        field<f32>(b68, 0x0) = m49 * x28;
                        field<f32>(b68, 0x4) = m50 * x30;
                        field<f32>(b68, 0x8) = m51 * x31;
                        field<f32>(b68, 0x10) = x29;
                        field<f32>(b68, 0x14) = m46 * x30;
                    }
                }
                nn::math::MTX34Mult(parentMatrix, matrix34f4, matrix34f5);
            }
            bone->mFlags = bone->mFlags & ~2 | 4;
        L75:;
            if ((s32)(16 & ~bone->mFlags) != 0 || !callback->onJoint(this, i)) goto LEF;
        }
        bone->mFlags = bone->mFlags & 0x33FFFFFF | 4;
    LEF:;
    }
    s32 parentNum2 = mParentNum;
    s32 j = 0;
    s32 v13 = parentNum2;
    s32 v14 = 0;
    if (v13 > v14) {
        do {
            H3dBoneTransform* scaledBone = &transforms[j];
            s32 v15 = ((u32)v13 >= (u32)v14);
            s32 v16 = 0x2800000 & ~scaledBone->mFlags;
            if (v16 != 0 && (s32)(4 & ~scaledBone->mFlags) == 0) {
                sead::Matrix34f* scaledMatrix = &matrices[j];
                f32 x40 = scaledBone->mScale.x;
                f32 y3 = scaledBone->mScale.y;
                f32 z3 = scaledBone->mScale.z;
                f32 x41 = scaledMatrix->m[1][0] * x40;
                f32 x42 = scaledMatrix->m[0][1] * y3;
                f32 x43 = scaledMatrix->m[0][2] * z3;
                f32 x44 = scaledMatrix->m[2][0] * x40;
                f32 x45 = scaledMatrix->m[1][1] * y3;
                f32 x46 = scaledMatrix->m[1][2] * z3;
                f32 x47 = scaledMatrix->m[2][1] * y3;
                f32 x48 = scaledMatrix->m[2][2] * z3;
                scaledMatrix->m[0][0] *= x40;
                scaledMatrix->m[0][1] = x42;
                scaledMatrix->m[0][2] = x43;
                scaledMatrix->m[1][0] = x41;
                scaledMatrix->m[1][1] = x45;
                scaledMatrix->m[1][2] = x46;
                scaledMatrix->m[2][0] = x44;
                scaledMatrix->m[2][1] = x47;
                scaledMatrix->m[2][2] = x48;
            }
            j++;
            v13 = j;
            v14 = parentNum2;
        } while (v13 < v14);
    }
}

// Softimage: scales are multiplied from bone to bone apart from the matrices.
void H3dSkeletonState::updateMatricesSoftimage(sead::Matrix34f* root)
{
    s32 b80[18];
    s32 v4;
    f32 x;
    f32 m;
    f32* p7;
    f32* p8;
    s32 parentNum = mParentNum;
    H3dBoneTransform* transforms = mTransforms;
    sead::Matrix34f* matrices = mMatrices;
    sead::Vector3f* scales = mScales;
    for (s32 i = 0; i < parentNum; i++) {
        H3dBoneTransform* bone = &mTransforms[i];
        s16* p = &mParents[i];
        s32 v = bone->mFlags & ~4;
        bone->mFlags = v;
        s32 parent = (u16)*p;
        if (parentNum <= parent) {
            s32 v2 = 2 & ~v;
            if (v2 != 0) goto LDB;
            H3dBoneTransform* rootBone = &transforms[i];
            s32 v3 = i * 3;
            f32* p3 = &matrices->m[v3][0];
            if ((s32)(0xC000000 & ~rootBone->mFlags) == 0) {
                v4 = 0;
                if ((u32)(s32)root == (u32)v4) {
                    sead::Matrix34f* identity = nn::math::MTX34Identity();
                    m = identity->m[0][1];
                    f32 m2 = identity->m[0][2];
                    f32 m3 = identity->m[0][3];
                    f32 m4 = identity->m[1][0];
                    f32 m5 = identity->m[1][1];
                    f32 m6 = identity->m[1][2];
                    f32 m7 = identity->m[1][3];
                    *p3 = identity->m[0][0];
                    p3[1] = m;
                    p3[2] = m2;
                    p3[3] = m3;
                    p3[4] = m4;
                    p3[5] = m5;
                    p3[6] = m6;
                    p3[7] = m7;
                    f32 m9 = identity->m[2][0];
                    f32 m10 = identity->m[2][1];
                    f32 m8 = identity->m[2][2];
                    p3[11] = identity->m[2][3];
                    p3[8] = m9;
                    p3[9] = m10;
                    p3[10] = m8;
                } else {
                    f32 m11 = root->m[0][1];
                    f32 m12 = root->m[0][2];
                    f32 m13 = root->m[0][3];
                    f32 m14 = root->m[1][0];
                    f32 m15 = root->m[1][1];
                    f32 m16 = root->m[1][2];
                    f32 m17 = root->m[1][3];
                    *p3 = root->m[0][0];
                    p3[1] = m11;
                    p3[2] = m12;
                    p3[3] = m13;
                    p3[4] = m14;
                    p3[5] = m15;
                    p3[6] = m16;
                    p3[7] = m17;
                    f32 m19 = root->m[2][0];
                    f32 m20 = root->m[2][1];
                    f32 m18 = root->m[2][2];
                    p3[11] = root->m[2][3];
                    p3[8] = m19;
                    p3[9] = m20;
                    p3[10] = m18;
                }
            } else {
                v4 = 0;
                if ((u32)(s32)root == (u32)v4) {
                    f32 m21 = rootBone->mMatrix.m[0][1];
                    f32 m22 = rootBone->mMatrix.m[0][2];
                    f32 m23 = rootBone->mMatrix.m[0][3];
                    f32 m24 = rootBone->mMatrix.m[1][0];
                    f32 m25 = rootBone->mMatrix.m[1][1];
                    f32 m26 = rootBone->mMatrix.m[1][2];
                    f32 m27 = rootBone->mMatrix.m[1][3];
                    *p3 = rootBone->mMatrix.m[0][0];
                    p3[1] = m21;
                    p3[2] = m22;
                    p3[3] = m23;
                    p3[4] = m24;
                    p3[5] = m25;
                    p3[6] = m26;
                    p3[7] = m27;
                    f32 m29 = rootBone->mMatrix.m[2][0];
                    f32 m30 = rootBone->mMatrix.m[2][1];
                    f32 m28 = rootBone->mMatrix.m[2][2];
                    p3[11] = rootBone->mMatrix.m[2][3];
                    p3[8] = m29;
                    p3[9] = m30;
                    p3[10] = m28;
                } else {
                    nn::math::MTX34Mult((sead::Matrix34f*)p3, root, &rootBone->mMatrix);
                }
            }
            H3dBoneTransform* freeBone = &transforms[i];
            if ((s32)(0x2800000 & ~freeBone->mFlags) == 0) {
                s32 v7 = (s32)((u8*)scales + v3 * 4);
                field<f32>(v7, 0x0) = 1.0f;
                field<f32>(v7, 0x4) = 1.0f;
                field<f32>(v7, 0x8) = 1.0f;
            } else {
                s32 v8 = (s32)((u8*)scales + v3 * 4);
                field<s32>(v8, 0x0) = bits(freeBone->mScale.x);
                field<s32>(v8, 0x4) = bits(freeBone->mScale.y);
                field<s32>(v8, 0x8) = bits(freeBone->mScale.z);
            }
        } else {
            s32 v9 = ((u32)parentNum >= (u32)parent);
            s32 v10 = 2 & ~v;
            if (v10 != 0) {
                v9 = (v9 != 0);
                v10 = 4 & ~mTransforms[parent].mFlags;
                if (v10 != 0) goto LDB;
            }
            H3dBoneTransform* childBone = &transforms[i];
            s32 v11 = i * 3;
            u32 flags = childBone->mFlags;
            s16* p4 = &mParents[i];
            field<s32>(b80, 0x34) = (s32)((u8*)scales + v11 * 4);
            s32 p42 = (u16)*p4;
            f32* p5 = &matrices->m[v11][0];
            H3dBoneTransform* parentBone = &transforms[p42];
            s32 v12 = p42 * 3;
            u32 flags2 = parentBone->mFlags;
            field<s32>(b80, 0x38) = (s32)((u8*)scales + v12 * 4);
            f32* p6 = &matrices->m[v12][0];
            childBone->mFlags = flags & 0x17FFFFFF | flags2 & (flags & 0x17FFFFFF) << 4 & (s32)0xE8000000;
            if ((s32)(0x28000000 & ~parentBone->mFlags) == 0) {
                nn::math::MTX34Mult((sead::Matrix34f*)p5, (sead::Matrix34f*)p6, &childBone->mMatrix);
            } else {
                f32 m31 = childBone->mMatrix.m[0][1];
                f32 m32 = childBone->mMatrix.m[0][2];
                f32 m33 = childBone->mMatrix.m[0][3];
                f32 m34 = childBone->mMatrix.m[1][0];
                f32 m35 = childBone->mMatrix.m[1][1];
                f32 m36 = childBone->mMatrix.m[1][2];
                f32 m37 = childBone->mMatrix.m[1][3];
                *p5 = childBone->mMatrix.m[0][0];
                p5[1] = m31;
                p5[2] = m32;
                p5[3] = m33;
                p5[4] = m34;
                p5[5] = m35;
                p5[6] = m36;
                p5[7] = m37;
                f32 m38 = childBone->mMatrix.m[2][1];
                f32 m39 = childBone->mMatrix.m[2][2];
                f32 m40 = childBone->mMatrix.m[2][3];
                p5[8] = childBone->mMatrix.m[2][0];
                p5[9] = m38;
                p5[10] = m39;
                p5[11] = m40;
                f32 x13 = m40 * parentBone->mScale.z;
                f32 x14 = m37 * parentBone->mScale.y;
                p5[3] *= parentBone->mScale.x;
                p5[7] = x14;
                p5[11] = x13;
                s32 v14 = parentBone->mFlags & 4;
                if ((s32)((u32)v14 >> 2) != 0) {
                    p7 = p5;
                    p8 = p7;
                } else {
                    s32 v15 = field<s32>(b80, 0x38);
                    f32 p62 = p6[3];
                    f32 p63 = p6[7];
                    f32 p64 = p6[11];
                    f32 x15 = field<f32>(v15, 0x8);
                    f32 x16 = field<f32>(v15, 0x4);
                    p7 = p5;
                    f32 p65 = p6[4];
                    f32 p66 = p6[5];
                    f32 p67 = p6[6];
                    f32 x17 = 1.0f / field<f32>(v15, 0x0);
                    f32* p9 = &p6[8];
                    f32 p68 = *p6;
                    f32 p69 = p6[1];
                    f32 p610 = p6[2];
                    p6 = (f32*)b80;
                    f32 p94 = *p9;
                    f32 p92 = p9[1];
                    f32 p93 = p9[2];
                    field<f32>(b80, 0xC) = p62;
                    field<f32>(b80, 0x1C) = p63;
                    field<f32>(b80, 0x2C) = p64;
                    p8 = p7;
                    f32 x18 = 1.0f / x16;
                    f32 x19 = 1.0f / x15;
                    field<f32>(b80, 0x20) = p94 * x17;
                    field<f32>(b80, 0x24) = p92 * x18;
                    field<f32>(b80, 0x28) = p93 * x19;
                    field<f32>(b80, 0x0) = p68 * x17;
                    field<f32>(b80, 0x4) = p69 * x18;
                    field<f32>(b80, 0x8) = p610 * x19;
                    field<f32>(b80, 0x10) = p65 * x17;
                    field<f32>(b80, 0x14) = p66 * x18;
                    field<f32>(b80, 0x18) = p67 * x19;
                }
                nn::math::MTX34Mult((sead::Matrix34f*)p8, (sead::Matrix34f*)p6, (sead::Matrix34f*)p7);
            }
            if ((s32)(0x2800000 & ~childBone->mFlags) == 0) {
                copy<3>((void*)field<s32>(b80, 0x34), (void*)field<s32>(b80, 0x38));
            } else {
                s32 v17 = field<s32>(b80, 0x38);
                s32 v18 = field<s32>(b80, 0x34);
                field<f32>(v18, 0x0) = field<f32>(v17, 0x0) * childBone->mScale.x;
                field<f32>(v18, 0x4) = field<f32>(v17, 0x4) * childBone->mScale.y;
                field<f32>(v18, 0x8) = field<f32>(v17, 0x8) * childBone->mScale.z;
            }
        }
        bone->mFlags = bone->mFlags & ~2 | 4;
    LDB:;
    }
    s32 parentNum2 = mParentNum;
    s32 j = 0;
    s32 v19 = parentNum2;
    s32 v20 = 0;
    if (v19 > v20) {
        do {
            u32 flags3 = transforms[j].mFlags;
            s32 v21 = ((u32)v19 >= (u32)v20);
            s32 v22 = 0x28000000 & ~flags3;
            if (v22 != 0 && (s32)(4 & ~flags3) == 0) {
                s32 v23 = j * 3;
                f32* p10 = &matrices->m[v23][0];
                s32 v24 = (s32)((u8*)scales + v23 * 4);
                f32 x24 = field<f32>(v24, 0x0);
                f32 x25 = field<f32>(v24, 0x4);
                f32 x26 = field<f32>(v24, 0x8);
                f32 x27 = p10[1] * x25;
                f32 x28 = p10[2] * x26;
                f32 x29 = p10[4] * x24;
                f32 x30 = p10[8] * x24;
                f32 x31 = p10[5] * x25;
                f32 x32 = p10[9] * x25;
                f32 x33 = p10[6] * x26;
                f32 x34 = p10[10] * x26;
                *p10 *= x24;
                p10[1] = x27;
                p10[2] = x28;
                p10[4] = x29;
                p10[5] = x31;
                p10[6] = x33;
                p10[10] = x34;
                p10[8] = x30;
                p10[9] = x32;
            }
            j++;
            v19 = j;
            v20 = parentNum2;
        } while (v19 < v20);
    }
}

void H3dSkeletonState::updateMatricesSoftimageWithCallback(sead::Matrix34f* root, JointCallback* callback)
{
    s32 b98[24];
    s32 v5;
    f32 x;
    f32 m;
    H3dBoneTransform* childBone;
    H3dBoneTransform* parentBone;
    s32 v14;
    u32 flags2;
    f32* p6;
    s32 v13;
    u32 flags;
    s16* p4;
    s32 p42;
    f32* p5;
    f32* p7;
    f32* p8;
    s32 parentNum = mParentNum;
    H3dBoneTransform* transforms = mTransforms;
    sead::Matrix34f* matrices = mMatrices;
    sead::Vector3f* scales = mScales;
    for (s32 i = 0; i < parentNum; i++) {
        H3dBoneTransform* bone = &mTransforms[i];
        s16* p = &mParents[i];
        s32 v = bone->mFlags & ~4;
        bone->mFlags = v;
        s32 parent = (u16)*p;
        if (parentNum <= parent) {
            s32 v2 = ((u32)parentNum >= (u32)parent);
            s32 v3 = 2 & ~v;
            if (v3 == 0) {
                H3dBoneTransform* rootBone = &transforms[i];
                s32 v4 = i * 3;
                f32* p3 = &matrices->m[v4][0];
                if ((s32)(0xC000000 & ~rootBone->mFlags) == 0) {
                    v5 = 0;
                    if ((u32)(s32)root == (u32)v5) {
                        sead::Matrix34f* identity = nn::math::MTX34Identity();
                        m = identity->m[0][1];
                        f32 m2 = identity->m[0][2];
                        f32 m3 = identity->m[0][3];
                        f32 m4 = identity->m[1][0];
                        f32 m5 = identity->m[1][1];
                        f32 m6 = identity->m[1][2];
                        f32 m7 = identity->m[1][3];
                        *p3 = identity->m[0][0];
                        p3[1] = m;
                        p3[2] = m2;
                        p3[3] = m3;
                        p3[4] = m4;
                        p3[5] = m5;
                        p3[6] = m6;
                        p3[7] = m7;
                        f32 m9 = identity->m[2][0];
                        f32 m10 = identity->m[2][1];
                        f32 m8 = identity->m[2][2];
                        p3[11] = identity->m[2][3];
                        p3[8] = m9;
                        p3[9] = m10;
                        p3[10] = m8;
                    } else {
                        f32 m11 = root->m[0][1];
                        f32 m12 = root->m[0][2];
                        f32 m13 = root->m[0][3];
                        f32 m14 = root->m[1][0];
                        f32 m15 = root->m[1][1];
                        f32 m16 = root->m[1][2];
                        f32 m17 = root->m[1][3];
                        *p3 = root->m[0][0];
                        p3[1] = m11;
                        p3[2] = m12;
                        p3[3] = m13;
                        p3[4] = m14;
                        p3[5] = m15;
                        p3[6] = m16;
                        p3[7] = m17;
                        f32 m19 = root->m[2][0];
                        f32 m20 = root->m[2][1];
                        f32 m18 = root->m[2][2];
                        p3[11] = root->m[2][3];
                        p3[8] = m19;
                        p3[9] = m20;
                        p3[10] = m18;
                    }
                } else {
                    v5 = 0;
                    if ((u32)(s32)root == (u32)v5) {
                        f32 m21 = rootBone->mMatrix.m[0][1];
                        f32 m22 = rootBone->mMatrix.m[0][2];
                        f32 m23 = rootBone->mMatrix.m[0][3];
                        f32 m24 = rootBone->mMatrix.m[1][0];
                        f32 m25 = rootBone->mMatrix.m[1][1];
                        f32 m26 = rootBone->mMatrix.m[1][2];
                        f32 m27 = rootBone->mMatrix.m[1][3];
                        *p3 = rootBone->mMatrix.m[0][0];
                        p3[1] = m21;
                        p3[2] = m22;
                        p3[3] = m23;
                        p3[4] = m24;
                        p3[5] = m25;
                        p3[6] = m26;
                        p3[7] = m27;
                        f32 m29 = rootBone->mMatrix.m[2][0];
                        f32 m30 = rootBone->mMatrix.m[2][1];
                        f32 m28 = rootBone->mMatrix.m[2][2];
                        p3[11] = rootBone->mMatrix.m[2][3];
                        p3[8] = m29;
                        p3[9] = m30;
                        p3[10] = m28;
                    } else {
                        nn::math::MTX34Mult((sead::Matrix34f*)p3, root, &rootBone->mMatrix);
                    }
                }
                H3dBoneTransform* freeBone = &transforms[i];
                v2 = ((u32)(s32)root >= (u32)v5);
                v3 = 0x2800000 & ~freeBone->mFlags;
                if (v3 == 0) {
                    s32 v8 = (s32)((u8*)scales + v4 * 4);
                    field<f32>(v8, 0x0) = 1.0f;
                    field<f32>(v8, 0x4) = 1.0f;
                    field<f32>(v8, 0x8) = 1.0f;
                } else {
                    s32 v9 = (s32)((u8*)scales + v4 * 4);
                    field<s32>(v9, 0x0) = bits(freeBone->mScale.x);
                    field<s32>(v9, 0x4) = bits(freeBone->mScale.y);
                    field<s32>(v9, 0x8) = bits(freeBone->mScale.z);
                }
                bone->mFlags = bone->mFlags & ~2 | 4;
            }
            if ((s32)(16 & ~bone->mFlags) != 0 || !callback->onJoint(this, i)) goto L10F;
        } else {
            s32 v11 = ((u32)parentNum >= (u32)parent);
            s32 v12 = 2 & ~v;
            if (v12 != 0) {
                v11 = (v11 != 0);
                v12 = 4 & ~mTransforms[parent].mFlags;
                if (v12 != 0) goto L9C;
            }
            childBone = &transforms[i];
            v13 = i * 3;
            flags = childBone->mFlags;
            p4 = &mParents[i];
            field<s32>(b98, 0x4C) = (s32)((u8*)scales + v13 * 4);
            p42 = (u16)*p4;
            p5 = &matrices->m[v13][0];
            parentBone = &transforms[p42];
            v14 = p42 * 3;
            flags2 = parentBone->mFlags;
            field<s32>(b98, 0x50) = (s32)((u8*)scales + v14 * 4);
            p6 = &matrices->m[v14][0];
            childBone->mFlags = flags & 0x17FFFFFF | flags2 & (flags & 0x17FFFFFF) << 4 & (s32)0xE8000000;
            if ((s32)(0x28000000 & ~parentBone->mFlags) == 0) {
                nn::math::MTX34Mult((sead::Matrix34f*)p5, (sead::Matrix34f*)p6, &childBone->mMatrix);
            } else {
                f32 m31 = childBone->mMatrix.m[0][0];
                f32 m32 = childBone->mMatrix.m[0][1];
                f32 m33 = childBone->mMatrix.m[0][2];
                f32 m34 = childBone->mMatrix.m[0][3];
                f32 m35 = childBone->mMatrix.m[1][1];
                f32 m36 = childBone->mMatrix.m[1][2];
                f32 m37 = childBone->mMatrix.m[1][3];
                p5[4] = childBone->mMatrix.m[1][0];
                *p5 = m31;
                p5[1] = m32;
                p5[2] = m33;
                p5[3] = m34;
                p5[5] = m35;
                p5[6] = m36;
                p5[7] = m37;
                f32 m38 = childBone->mMatrix.m[2][3];
                f32 m39 = childBone->mMatrix.m[2][0];
                f32 m40 = childBone->mMatrix.m[2][1];
                f32 m41 = childBone->mMatrix.m[2][2];
                p5[11] = m38;
                p5[8] = m39;
                p5[9] = m40;
                p5[10] = m41;
                f32 x17 = m37 * parentBone->mScale.y;
                f32 x18 = m38 * parentBone->mScale.z;
                p5[3] = m34 * parentBone->mScale.x;
                p5[7] = x17;
                p5[11] = x18;
                s32 v16 = parentBone->mFlags & 4;
                if ((s32)((u32)v16 >> 2) != 0) {
                    p7 = p5;
                    p8 = p7;
                } else {
                    s32 v17 = field<s32>(b98, 0x50);
                    f32 p62 = p6[3];
                    f32 p63 = p6[7];
                    f32 p64 = p6[11];
                    f32 x19 = field<f32>(v17, 0x8);
                    f32 x20 = field<f32>(v17, 0x4);
                    p7 = p5;
                    f32 p65 = p6[4];
                    f32 p66 = p6[5];
                    f32 p67 = p6[6];
                    f32 x21 = 1.0f / field<f32>(v17, 0x0);
                    f32* p9 = &p6[8];
                    f32 p68 = *p6;
                    f32 p69 = p6[1];
                    f32 p610 = p6[2];
                    p6 = (f32*)b98;
                    f32 p94 = *p9;
                    f32 p92 = p9[1];
                    f32 p93 = p9[2];
                    field<f32>(b98, 0xC) = p62;
                    field<f32>(b98, 0x1C) = p63;
                    p8 = p7;
                    f32 x22 = 1.0f / x20;
                    field<f32>(b98, 0x20) = p94 * x21;
                    field<f32>(b98, 0x2C) = p64;
                    f32 x23 = 1.0f / x19;
                    field<f32>(b98, 0x24) = p92 * x22;
                    field<f32>(b98, 0x28) = p93 * x23;
                    field<f32>(b98, 0x0) = p68 * x21;
                    field<f32>(b98, 0x4) = p69 * x22;
                    field<f32>(b98, 0x8) = p610 * x23;
                    field<f32>(b98, 0x10) = p65 * x21;
                    field<f32>(b98, 0x14) = p66 * x22;
                    field<f32>(b98, 0x18) = p67 * x23;
                }
                nn::math::MTX34Mult((sead::Matrix34f*)p8, (sead::Matrix34f*)p6, (sead::Matrix34f*)p7);
            }
            v11 = 0;
            v12 = 0x2800000 & ~childBone->mFlags;
            if (v12 == 0) {
                copy<3>((void*)field<s32>(b98, 0x4C), (void*)field<s32>(b98, 0x50));
            } else {
                s32 v19 = field<s32>(b98, 0x50);
                s32 v20 = field<s32>(b98, 0x4C);
                field<f32>(v20, 0x0) = field<f32>(v19, 0x0) * childBone->mScale.x;
                field<f32>(v20, 0x4) = field<f32>(v19, 0x4) * childBone->mScale.y;
                field<f32>(v20, 0x8) = field<f32>(v19, 0x8) * childBone->mScale.z;
            }
            bone->mFlags = bone->mFlags & ~2 | 4;
        L9C:;
            if ((s32)(16 & ~bone->mFlags) != 0 || !callback->onJoint(this, i)) goto L10F;
        }
        bone->mFlags = bone->mFlags & 0x33FFFFFF | 4;
    L10F:;
    }
    s32 parentNum2 = mParentNum;
    s32 j = 0;
    s32 v22 = parentNum2;
    s32 v23 = 0;
    if (v22 > v23) {
        do {
            u32 flags3 = transforms[j].mFlags;
            s32 v24 = ((u32)v22 >= (u32)v23);
            s32 v25 = 0x28000000 & ~flags3;
            if (v25 != 0 && (s32)(4 & ~flags3) == 0) {
                s32 v26 = j * 3;
                f32* p10 = &matrices->m[v26][0];
                s32 v27 = (s32)((u8*)scales + v26 * 4);
                f32 x32 = field<f32>(v27, 0x0);
                f32 x33 = field<f32>(v27, 0x4);
                f32 x34 = field<f32>(v27, 0x8);
                f32 x35 = p10[1] * x33;
                f32 x36 = p10[2] * x34;
                f32 x37 = p10[4] * x32;
                f32 x38 = p10[5] * x33;
                f32 x39 = p10[6] * x34;
                f32 x40 = p10[8] * x32;
                f32 x41 = p10[10] * x34;
                f32 x42 = p10[9] * x33;
                *p10 *= x32;
                p10[1] = x35;
                p10[2] = x36;
                p10[4] = x37;
                p10[5] = x38;
                p10[6] = x39;
                p10[8] = x40;
                p10[9] = x42;
                p10[10] = x41;
            }
            j++;
            v22 = j;
            v23 = parentNum2;
        } while (v22 < v23);
    }
}
