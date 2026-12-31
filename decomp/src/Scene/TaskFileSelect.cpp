#include "Scene/TaskFileSelect.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/ActorCallbacks4.hpp"
#include "Actor/ActorParam.hpp"
#include "Actor/AreaLoad.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Boss/ObjMediumGanonTrident.hpp"
#include "Actor/Npc/NpcCrossOldMan.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraRequest.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Collision/WallTracerSteps.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Event/Event.hpp"
#include "Event/EventDelegateTypes.hpp"
#include "Event/EventReceiver.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Field/CourseInfoKinStaFound.hpp"
#include "Field/MapEntrance.hpp"
#include "Field/MapField.hpp"
#include "Field/MapFieldParts.hpp"
#include "Field/MapMgrAnim.hpp"
#include "Field/MapRooms.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/H3dAnimElement.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightTables.hpp"
#include "Gfx/NameTree.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Heap/Heap.hpp"
#include "Layout/FileSelectLayoutMgr.hpp"
#include "Layout/FileSelectLayoutMgrDisposer.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/Crc32.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Library/ThreadStart.hpp"
#include "Math/Angle.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Crc.hpp"
#include "Math/FloatFunctions.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Menu/CtpkFile.hpp"
#include "Menu/FileSelectB.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/FileSelectT.hpp"
#include "Menu/KeyBoardGuide.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/SelectFrame.hpp"
#include "Menu/TitleB.hpp"
#include "Menu/TitleLogo.hpp"
#include "Menu/TitleLogoPhase.hpp"
#include "Menu/TitleT.hpp"
#include "Net/ShadowLinkList.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveFileLocation.hpp"
#include "Save/SaveState.hpp"
#include "Scene/ColorFadeColor.hpp"
#include "Scene/FaderBase.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/FileSelectBackgroundFlags.hpp"
#include "Scene/FileSelectBackgroundStates.hpp"
#include "Scene/FileSelectBgmInfo.hpp"
#include "Scene/FileSelectCamera.hpp"
#include "Scene/FileSelectStep.hpp"
#include "Scene/LoadingFader.hpp"
#include "Scene/S_006A4A54.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/SimpleFader.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskCreators.hpp"
#include "Scene/TaskFileFormatCheck.hpp"
#include "Scene/TaskFileSelectCalcDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Scene/TaskStage.hpp"
#include "Scene/TitleTriforce.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "System/BitFlag32.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/SleepState.hpp"
#include "System/Startup.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

extern f32 data_0069E0B8;
extern f32 data_0069E0BC;
extern f32 data_0069E0C0;
extern f32 data_0069E0C4;
extern f32 data_0069E0C8;
extern f32 data_0069E0CC;
extern f32 data_0069E0D0;
extern f32 data_0069E0D4;
extern f32 data_0069E0D8;
extern f32 data_0069E0DC;
extern f32 data_0069E0E0;
extern f32 data_0069E0E4;
extern f32 data_0069E0E8;
extern f32 data_0069E0EC;
extern f32 data_0069E0F0;
extern f32 data_0069E0F4;
extern const char* data_006A4A50;
extern S_006A4A54* data_006A4A54;
extern u8 data_006DD908[];
extern u8 data_006EF770[];

void CameraAnimPlayer::setAnimation(s32 index, ModelResource* resource)
{
    f32 x;
    if (!resource) return;
    H3dCamera* cameras = resource->mH3dResource->mContents->mCameras[index];
    if (cameras) {
        f32 y = cameras->mPosition.y;
        f32 z = cameras->mPosition.z;
        mBasePosition.x = cameras->mPosition.x;
        mBasePosition.y = y;
        mBasePosition.z = z;
        u8 viewType = cameras->mViewType;
        if (viewType == 0) {
            memcpy((void*)mBaseView, cameras->mView, 16);
        } else if (viewType != 1 && viewType == 2) {
            memcpy((void*)mBaseView, cameras->mView, 0xC);
        }
        memcpy((void*)mBaseProjection, cameras->mProjection, 16);
    }
    mAnimation = resource->mH3dResource->mContents->mCameraAnims[index];
    mFrame = 0.0f;
}

void CameraAnimPlayer::rewind()
{
    if (mAnimation) mFrame = 0.0f;
}

void CameraAnimPlayer::updateParam()
{
    s32 vectors[41];
    s32 baseView;
    s32 baseView2;
    H3dCameraAnimation* animation = mAnimation;
    if (animation) {
        f32 frame = mFrame;
        f32 x = 0.0f;
        if ((animation->mFlags & 1) == 0) {
            f32 frameNum = animation->mFrameNum;
            if (frameNum < frame) {
                frame = frameNum;
            } else if (frame < x) {
                frame = x;
            }
        } else {
            if (x > frame) {
                f32 frameNum2 = animation->mFrameNum;
                frame = frame + (floorF(-frame / frameNum2) + 1.0f) * frameNum2;
            }
            frame = fmodF(frame, animation->mFrameNum);
        }
        field<f32>(vectors, 0x60) = 3.40282347e38f;
        field<f32>(vectors, 0x64) = 3.40282347e38f;
        field<f32>(vectors, 0x68) = 3.40282347e38f;
        H3dCameraAnimation* animation2 = mAnimation;
        u8 positionElement = animation2->mPositionElement;
        if (positionElement != 0xFF) {
            animation2->mElements[positionElement]->evaluateTransform((H3dTransform*)((s32)vectors + 0x48), frame);
            if (field<s32>(vectors, 0x60) == 0x7F7FFFFF) field<s32>(vectors, 0x60) = bits(mBasePosition.x);
            if (field<s32>(vectors, 0x64) == 0x7F7FFFFF) field<s32>(vectors, 0x64) = bits(mBasePosition.y);
            if (field<s32>(vectors, 0x68) == 0x7F7FFFFF) field<s32>(vectors, 0x68) = bits(mBasePosition.z);
        } else {
            field<s32>(vectors, 0x60) = bits(mBasePosition.x);
            field<s32>(vectors, 0x64) = bits(mBasePosition.y);
            field<s32>(vectors, 0x68) = bits(mBasePosition.z);
        }
        field<s32>(vectors, 0x9C) = bits(mBaseProjection[3]);
        H3dCameraAnimation* animation3 = mAnimation;
        u8 fovyElement = animation3->mFovyElement;
        if (fovyElement != 0xFF) animation3->mElements[fovyElement]->evaluateFloat((f32*)((s32)vectors + 0x9C), frame);
        mParam.mFovy = field<f32>(vectors, 0x9C) * 57.295776f;
        mParam.mAtOffset.x = x;
        mParam.mAtOffset.y = x;
        mParam.mAtOffset.z = x;
        mParam.mStartFrames = 0;
        mParam.mEndFrames = 0;
        u8 viewType = mAnimation->mViewType;
        if (viewType == 0) {
            field<f32>(vectors, 0x0) = 3.40282347e38f;
            field<f32>(vectors, 0x4) = 3.40282347e38f;
            field<f32>(vectors, 0x8) = 3.40282347e38f;
            H3dCameraAnimation* animation4 = mAnimation;
            u8 targetElement = animation4->mTargetElement;
            if (targetElement != 0xFF) {
                animation4->mElements[targetElement]->evaluateVector3((sead::Vector3f*)vectors, frame);
                if (field<s32>(vectors, 0x0) == 0x7F7FFFFF) field<s32>(vectors, 0x0) = bits(mBaseView[0]);
                if (field<s32>(vectors, 0x4) == 0x7F7FFFFF) field<s32>(vectors, 0x4) = bits(mBaseView[1]);
                baseView = field<s32>(vectors, 0x8);
                if (baseView == 0x7F7FFFFF) {
                    baseView = bits(mBaseView[2]);
                    field<s32>(vectors, 0x8) = baseView;
                }
            } else {
                field<s32>(vectors, 0x0) = bits(mBaseView[0]);
                field<s32>(vectors, 0x4) = bits(mBaseView[1]);
                baseView = bits(mBaseView[2]);
                field<s32>(vectors, 0x8) = baseView;
            }
            f32 x19 = field<f32>(vectors, 0x0);
            f32 x20 = field<f32>(vectors, 0x4);
            mAt.z = flt(baseView);
            mAt.x = x19;
            mAt.y = x20;
            DemoMgr* sDemoMgr2 = sDemoMgr;
            mAt.setAdd(mAt, *(sDemoMgr2 ? &sDemoMgr2->mOffset : (sead::Vector3f*)&sead::Vector3f::zero));
            f32 x25 = field<f32>(vectors, 0x60) - field<f32>(vectors, 0x0);
            f32 x26 = field<f32>(vectors, 0x64) - field<f32>(vectors, 0x4);
            f32 x27 = field<f32>(vectors, 0x68) - field<f32>(vectors, 0x8);
            field<f32>(vectors, 0x3C) = x25;
            field<f32>(vectors, 0x40) = x26;
            field<f32>(vectors, 0x44) = x27;
            mParam.mDistance = __builtin_sqrtf(x25 * x25 + x26 * x26 + x27 * x27);
            f32 x28 = field<f32>(vectors, 0x44);
            mParam.mAngleX = getAngle(field<f32>(vectors, 0x40), __builtin_sqrtf(x25 * x25 + x28 * x28));
            f32 x29 = x;
            mParam.mAngleY = getAngle(field<f32>(vectors, 0x3C), field<f32>(vectors, 0x44));
            field<f32>(vectors, 0x6C) = x29;
            H3dCameraAnimation* animation5 = mAnimation;
            u8 twistElement = animation5->mTwistElement;
            if (twistElement != 0xFF) animation5->mElements[twistElement]->evaluateFloat((f32*)((s32)vectors + 0x6C), frame);
            makeQuat((sead::Quatf*)((s32)vectors + 0x74), (sead::Vector3f*)((s32)vectors + 0x3C), field<f32>(vectors, 0x6C));
            makeRotation((sead::Matrix34f*)((s32)vectors + 0xC), (sead::Quatf*)((s32)vectors + 0x74));
            mUp.x = x29;
            mUp.y = 1.0f;
            mUp.z = x29;
            rotateVector(&mUp, (sead::Matrix34f*)((s32)vectors + 0xC), &mUp);
        } else if (viewType == 1) {
            mParam.mFovy = 20.0f;
            mParam.mDistance = 40.0f;
            mParam.mAngleX = 0;
            mParam.mAngleY = 0;
        } else if (viewType == 2) {
            field<f32>(vectors, 0x4) = 3.40282347e38f;
            field<f32>(vectors, 0x8) = 3.40282347e38f;
            field<f32>(vectors, 0xC) = 3.40282347e38f;
            H3dCameraAnimation* animation6 = mAnimation;
            u8 rotationElement = animation6->mRotationElement;
            if (rotationElement != 0xFF) {
                animation6->mElements[rotationElement]->evaluateVector3((sead::Vector3f*)((s32)vectors + 4), frame);
                if (field<s32>(vectors, 0x4) == 0x7F7FFFFF) field<s32>(vectors, 0x4) = bits(mBaseView[0]);
                if (field<s32>(vectors, 0x8) == 0x7F7FFFFF) field<s32>(vectors, 0x8) = bits(mBaseView[1]);
                baseView2 = field<s32>(vectors, 0xC);
                if (baseView2 == 0x7F7FFFFF) {
                    baseView2 = bits(mBaseView[2]);
                    field<s32>(vectors, 0xC) = baseView2;
                }
            } else {
                field<s32>(vectors, 0x4) = bits(mBaseView[0]);
                field<s32>(vectors, 0x8) = bits(mBaseView[1]);
                baseView2 = bits(mBaseView[2]);
                field<s32>(vectors, 0xC) = baseView2;
            }
            f32 x50 = field<f32>(vectors, 0x4);
            f32 x51 = field<f32>(vectors, 0x8);
            f32 x55 = sinF(x50);
            f32 x59 = sinF(x51);
            f32 x63 = sinF(flt(baseView2));
            f32 x67 = cosF(x50);
            f32 x71 = cosF(x51);
            f32 x75 = cosF(flt(baseView2));
            field<f32>(vectors, 0x7C) = x67 * x63;
            field<f32>(vectors, 0x8C) = x55 * (x71 * x63) - x59 * x75;
            field<f32>(vectors, 0x80) = x67 * x75;
            field<f32>(vectors, 0x90) = x59 * x63 + x55 * (x71 * x75);
            field<f32>(vectors, 0x74) = x67 * x59;
            field<f32>(vectors, 0x84) = -x55;
            field<f32>(vectors, 0x94) = x67 * x71;
            field<f32>(vectors, 0x78) = x;
            field<f32>(vectors, 0x88) = x;
            field<f32>(vectors, 0x98) = x;
            field<f32>(vectors, 0x6C) = x71 * x75 + x55 * (x59 * x63);
            field<f32>(vectors, 0x70) = x55 * (x59 * x75) - x71 * x63;
            mParam.mDistance = 2.0f;
            mAt.x = x;
            mAt.y = x;
            mAt.z = -2.0f;
            rotateVector(&mAt, (sead::Matrix34f*)((s32)vectors + 0x6C), &mAt);
            f32 x80 = field<f32>(vectors, 0x68) + mAt.z;
            f32 x81 = field<f32>(vectors, 0x64) + mAt.y;
            mAt.x = field<f32>(vectors, 0x60) + mAt.x;
            mAt.y = x81;
            mAt.z = x80;
            DemoMgr* sDemoMgr3 = sDemoMgr;
            mAt.setAdd(mAt, *(sDemoMgr3 ? &sDemoMgr3->mOffset : (sead::Vector3f*)&sead::Vector3f::zero));
            mParam.mAngleX = (s32)(s64)(-(683565248.0f * field<f32>(vectors, 0x4)));
            mParam.mAngleY = radToAngle(field<f32>(vectors, 0x8));
            mUp.x = x;
            mUp.y = 1.0f;
            mUp.z = x;
            rotateVector(&mUp, (sead::Matrix34f*)((s32)vectors + 0x6C), &mUp);
        }
        f32 angleX = (f32)mParam.mAngleX;
        if (!(angleX <= 656175552.0f)) x = angleX >= 1014089472.0f ? 1.0f : 1.0f * (angleX - 656175552.0f) / 357913920.0f + x;
        mSteepness = x;
    }
}

void FileSelectLayoutMgr::openFileSelect()
{
    FileSelectB* fileSelectB = mFileSelectB;
    if ((u8)fileSelectB->mState == 0 && (u8)fileSelectB->mNextState == 0) fileSelectB->mNextState = 1;
    FileSelectT* fileSelectT = mFileSelectT;
    if ((u8)fileSelectT->mState == 0 && (u8)fileSelectT->mNextState == 0) fileSelectT->mNextState = 1;
    mTitleT->requestClose();
    mTitleB->requestClose();
    mTitleLogoT->requestClose();
}

void TaskFileSelect::calcScene()
{
    bool isFading = sFaderMgr->isFading();
    if (!isFading) {
        PadMgr* sPadMgr2 = sPadMgr;
        if ((s32)(sPadMgr2->mPads[3].mBase.mPadTrig & 0x81B) != 0 || (s32)(sPadMgr2->mPads[3].mBase.mPointerFlag & 2) != 0) {
            s8 state = mStateMachine.mState;
            if (state >= 2) {
                if (state <= 2) {
                    sSoundMgr->playSE(sead::SafeString("SE_S_START_FILE_SELECT"), NULL);
                    mStateMachine.change(cState_LogoFadeOut);
                }
            } else {
                mTriForce->startWait(1);
                mStateMachine.change(cState_Wait);
            }
        }
    }
    TitleTriforce* triForce = mTriForce;
    triForce->calc();
    mStateMachine.execute();
    if (mStateMachine.mState >= 1) {
        mCameraAnim->mSpeed = mBackground->mIsCameraFast ? 15.0f : 1.0f;
        mCameraAnim->calc();
        FileSelectBackground* background = mBackground;
        background->mStateMachine.execute();
    }
    if (mTriForce->mIsCameraStarting) {
        mCameraAnim->mIsPaused = false;
        sWorldRenderer->mCanUseCullingThread = false;
    }
    TaskMainGame::calcScene();
}

void TaskFileSelect::exitScene()
{
    mCameraAnim->stop();
    u8* p = &sWorldRenderer->mFlags;
    *p &= ~1;
    sLayoutMgr->skipCaptureOut(true);
    sFileSelectLayoutMgr->skipOut();
    TaskMainGame::exitScene();
}

void TaskFileSelect::enterScene()
{
    sead::Vector3f vector;
    f32 x;
    TaskMainGame::enterScene();
    vector.x = 1000.0f;
    vector.y = 1000.0f;
    vector.z = 1000.0f;
    sPlayerMgr->setPositionWithoutUpdate(&vector, 0);
    mBackground->setFlags(&mLocation);
    sEventMgr->forceAddReceiver(&mReceiver);
    startCameraAnimation();
}

void TaskFileSelect::executeStanby()
{
    if (!sFaderMgr->isCovering()) mStateMachine.change(cState_TriForce);
}

void TaskFileSelect::startCameraAnimation()
{
    ActorBase* mapField;
    s32 cameraKind;
    bool isLarge;
    f32 x;
    StageEntrance* stageEntrance = &sMapMgr->mRooms->mEntrances[0];
    s32 fieldStage = getFieldStage(getFieldScreen(stageEntrance->mPosition.x, stageEntrance->mPosition.z));
    if (fieldStage != 4) {
        if (fieldStage > 4) {
            if (fieldStage == 0xF) {
                mCameraKind = cFileSelectCamera_LargeTown;
                goto L28;
            }
            if (fieldStage == 0x13) {
                if (mLocation.mCourse != cCourse_FieldDark) goto L21;
                cameraKind = 5;
                goto L27;
            }
        } else if (fieldStage == 2 || fieldStage == 3) {
            cameraKind = mLocation.mCourse == cCourse_FieldDark ? 6 : 2;
            goto L27;
        }
        isLarge = isLargeFieldStage(fieldStage);
        if (!isLarge) {
            mCameraKind = cFileSelectCamera_SmallNormal;
            goto L28;
        }
    L21:;
        mCameraKind = cFileSelectCamera_LargeNormal;
        goto L28;
    }
    cameraKind = 3;
L27:;
    mCameraKind = (FileSelectCamera)cameraKind;
L28:;
    const char* cameraName = (const char*)((s32*)&data_006A4A50)[mCameraKind * 2];
    H3dCamera*** p2 = &mCameraResource->mH3dResource->mContents->mCameras;
    s32 cameraIndex = ((NameTree*)&p2[1])->find(cameraName, getStringLength(cameraName));
    CameraAnimPlayer* cameraAnim = mCameraAnim;
    s32 v5 = cameraIndex;
    cameraAnim->mAnimation = NULL;
    cameraAnim->mRequest.~CameraRequest();
    cameraAnim->mParam.mStereoParam.mLevelDistance = 4.0f;
    cameraAnim->mParam.mStereoParam.mFactor = 0.5f;
    field<s32>(cameraAnim, 0x24) = 0;
    cameraAnim->mBaseView[0] = 0.0f;
    cameraAnim->mBaseView[1] = 0.0f;
    cameraAnim->mBaseView[2] = 0.0f;
    cameraAnim->mBaseView[3] = 0.0f;
    cameraAnim->mBasePosition.x = 0.0f;
    cameraAnim->mBasePosition.y = 0.0f;
    cameraAnim->mBasePosition.z = 0.0f;
    cameraAnim->mAt.x = 0.0f;
    cameraAnim->mAt.y = 0.0f;
    cameraAnim->mAt.z = 0.0f;
    cameraAnim->mUp.x = 0.0f;
    cameraAnim->mUp.y = 0.0f;
    cameraAnim->mUp.z = 0.0f;
    cameraAnim->mOffset.x = 0.0f;
    cameraAnim->mOffset.y = 0.0f;
    cameraAnim->mOffset.z = 0.0f;
    cameraAnim->mBaseProjection[0] = 0.0f;
    cameraAnim->mBaseProjection[1] = 0.0f;
    cameraAnim->mBaseProjection[2] = 0.0f;
    cameraAnim->mBaseProjection[3] = 0.0f;
    cameraAnim->mSteepness = 1.0f;
    cameraAnim->mFrame = 0.0f;
    cameraAnim->mSpeed = 1.0f;
    cameraAnim->mIsPaused = true;
    mCameraAnim->setAnimation(v5, mCameraResource);
    CameraAnimPlayer* cameraAnim2 = mCameraAnim;
    cameraAnim2->mParam.mStereoParam.mLevelDistance = field<f32>(((s32*)&data_006A4A54)[mCameraKind * 2], 0x0);
    cameraAnim2->mParam.mStereoParam.mFactor = 0.5f;
    field<s32>(cameraAnim2, 0x24) = 0;
    mCameraAnim->mSpeed = 1.0f;
    mCameraAnim->updateParam();
    sWorldRenderer->mCanUseCullingThread = false;
    ActorMgr* sActorMgr2 = sActorMgr;
    CameraAnimPlayer* cameraAnim3 = mCameraAnim;
    cameraAnim3->mOffset = sead::Vector3f::zero;
    ActorBase** p3 = sActorMgr2->findNextActor(cActorId_MapField, sActorMgr2->mTable.mActors);
    ActorBase** end = sActorMgr2->mTable.mEnd;
    if (p3 != end) {
        for (;;) {
            mapField = *p3;
            if (mapField) {
                mapField = sead::DynamicCast<MapField>(mapField);
                if (field<u8>(mapField, 0x564) == 0) break;
            }
            ActorBase** p4 = sActorMgr2->findNextActor(cActorId_MapField, &p3[1]);
            p3 = p4;
            if (p4 == end) return;
        }
        CameraAnimPlayer* cameraAnim4 = mCameraAnim;
        cameraAnim4->mOffset.x = field<f32>(mapField, 0x3D0);
        cameraAnim4->mOffset.y = field<f32>(mapField, 0x3D4);
        cameraAnim4->mOffset.z = field<f32>(mapField, 0x3D8);
    }
}

void FileSelectBackground::executeSleep()
{
    if (mTask->mStateMachine.mState < 1) return;
    mStateMachine.change(1);
}

void FileSelectBackground::executeChange()
{
    if ((s32)mStateMachine.mTimer > 2 && !sStageMgr->mIsStageLoading) {
        mTask->mCameraAnim->stop();
        mTask->startCameraAnimation();
        mTask->mCameraAnim->mIsPaused = false;
        if ((u32)mTask->mStep < 4) sLayoutMgr->hideCapture();
        mStateMachine.change(1);
    }
}

// The map looks as the save file left it: the flags that matter for the place are set from the file.
void FileSelectBackground::setFlags(StageLocation* location)
{
    s32 eventFlags[33];
    SaveFile* saveFile = &sSaveMgr->mSaveData.mFiles[mTask->mFile];
    __aeabi_memclr(eventFlags, 128);
    for (s32 i = 0; i < 0x1B; i++) {
        FileSelectBackgroundFlags* entry = &sFileSelectBackgroundFlags[i];
        if (entry->mLocation.mStage == location->mStage && entry->mLocation.mCourse == location->mCourse) {
            for (s32 j = 0; (u32)j < 5; j++) {
                s32 eventFlagIndex = getEventFlagIndex(entry->mProgressFlags[j]);
                if ((s32)(saveFile->mEventFlags[((u32)eventFlagIndex >> 5)] & lsl(1, eventFlagIndex & 0x1F)) != 0) {
                    s32 k = 0;
                    if (eventFlagIndex + 1 <= 0) break;
                    for (;;) {
                        s32 v3 = (u32)k >> 5;
                        s32 v4 = k & 0x1F;
                        k++;
                        field<s32>(eventFlags, v3 * 4) |= lsl(1, v4);
                        if (eventFlagIndex + 1 <= k) goto L34;
                    }
                }
            }
        L34:;
            for (s32 m = 0; (u32)m < 5; m++) {
                s32 eventFlagIndex3 = getEventFlagIndex(entry->mEventFlags[m]);
                s32 mask = lsl(1, eventFlagIndex3 & 0x1F);
                if ((s32)(saveFile->mEventFlags[((u32)eventFlagIndex3 >> 5)] & mask) != 0) field<s32>(eventFlags, ((u32)eventFlagIndex3 >> 5) * 4) = mask | field<s32>(eventFlags, ((u32)eventFlagIndex3 >> 5) * 4);
            }
            EventMgr* sEventMgr2 = sEventMgr;
            if (sEventMgr2) memcpy((void*)sEventMgr2->mFlags, eventFlags, 128);
            MapMgr* sMapMgr2 = sMapMgr;
            if (sMapMgr2) sMapMgr2->clearMapFlags();
            for (s32 n = 0; (u32)n < 5; n++) {
                s32 mapFlag = entry->mMapFlags[n];
                if (mapFlag >= 0 && (s32)(saveFile->mMapFlags[entry->mLocation.mCourse * 16 + ((u32)mapFlag >> 5)] & lsl(1, mapFlag & 0x1F)) != 0) {
                    MapMgr* sMapMgr3 = sMapMgr;
                    if (sMapMgr3) sMapMgr3->setFlag(mapFlag, 3, true);
                }
            }
        }
    }
    ShadowLinkList* shadowLinkList = getShadowLinkList();
    if (shadowLinkList) shadowLinkList->load(&saveFile->mShadowLinkList);
}

void FileSelectBackground::setEventFlags(StageLocation* location)
{
    s32 eventFlags[33];
    SaveFile* saveFile = &sSaveMgr->mSaveData.mFiles[mTask->mFile];
    __aeabi_memclr(eventFlags, 128);
    for (s32 i = 0; i < 0x1B; i++) {
        FileSelectBackgroundFlags* entry = &sFileSelectBackgroundFlags[i];
        if (entry->mLocation.mStage == location->mStage && entry->mLocation.mCourse == location->mCourse) {
            for (s32 j = 0; (u32)j < 5; j++) {
                s32 eventFlagIndex = getEventFlagIndex(entry->mProgressFlags[j]);
                if ((s32)(saveFile->mEventFlags[((u32)eventFlagIndex >> 5)] & lsl(1, eventFlagIndex & 0x1F)) != 0) {
                    s32 k = 0;
                    if (eventFlagIndex + 1 <= 0) break;
                    for (;;) {
                        s32 v3 = (u32)k >> 5;
                        s32 v4 = k & 0x1F;
                        k++;
                        field<s32>(eventFlags, v3 * 4) |= lsl(1, v4);
                        if (eventFlagIndex + 1 <= k) goto L34;
                    }
                }
            }
        L34:;
            for (s32 m = 0; (u32)m < 5; m++) {
                s32 eventFlagIndex3 = getEventFlagIndex(entry->mEventFlags[m]);
                s32 v5 = lsl(1, eventFlagIndex3 & 0x1F);
                if ((s32)(saveFile->mEventFlags[((u32)eventFlagIndex3 >> 5)] & v5) != 0) field<s32>(eventFlags, ((u32)eventFlagIndex3 >> 5) * 4) = v5 | field<s32>(eventFlags, ((u32)eventFlagIndex3 >> 5) * 4);
            }
            EventMgr* sEventMgr2 = sEventMgr;
            if (sEventMgr2) memcpy((void*)sEventMgr2->mFlags, eventFlags, 128);
        }
    }
}

void FileSelectBackground::enterPreFileChange()
{
    mFade.start(0x14, 2, 0x14, cColorFadeColor_LightGray, 1, true);
}

void FileSelectBackground::executeWait()
{
    sead::TaskClassId taskClassId;
    s32 r6;
    s32 r7;
    CameraAnimPlayer* cameraAnim = (CameraAnimPlayer*)mTask->mCameraAnim->isFinished();
    if (cameraAnim) {
        TaskFileSelect* task = mTask;
        if ((u32)task->mStep >= 4) {
            task->mCameraAnim->rewind();
            return;
        }
        if (task->mStateMachine.mState > 2) {
            mStateMachine.change(2);
            return;
        }
        sead::FaderTaskBase* fader = sFaderMgr->startFader(cFaderKind_SimpleBlack);
        FaderBase* faderBase = sead::DynamicCast<FaderBase>(fader);
        if (faderBase) ((SimpleFader*)faderBase)->setFrames(0x78, 2, 0x1E);
        SceneMgr* sSceneMgr2 = sSceneMgr;
        field<s32>(sSceneMgr2, 0x1138) = r6 & ~0xFF | 8;
        sSceneMgr2->mStartLocation.mStage = 9;
        field<s32>(sSceneMgr2, 0x1140) = (u32)r7 >> 16 << 16 & ~0xFF0000 | 0x10000 & 0xFF0000;
        taskClassId.mType = 2;
        taskClassId.mFactory = (s32)&createTaskMainGame;
        cameraAnim = (CameraAnimPlayer*)sSceneMgr2->requestScene(taskClassId, cFaderKind_SimpleBlack);
        if (cameraAnim) {
            cameraAnim = mTask->mCameraAnim;
            cameraAnim->rewind();
        }
        if (faderBase) {
            cameraAnim = (CameraAnimPlayer*)faderBase;
            ((SimpleFader*)cameraAnim)->resetFrames();
        }
    }
}

FileSelectBackground::FileSelectBackground(TaskFileSelect* task)
    : mFade(3)
{
    mTask = task;
    mStateMachine.mOwner = NULL;
    mLocations = NULL;
    mLocationNumMax = 0;
    mFirstLocation = 0;
    mLocationNum = 0;
    if (mLocationBuffer) {
        mLocationNum = 0;
        mLocations = &mLocationBuffer[0];
        mLocationNumMax = 0xA;
        mFirstLocation = 0;
    }
    mIsCameraFast = false;
    field<u8>(this, 0xE9) = 0;
    mLocationNum = 0;
    mFirstLocation = 0;
    s32 locationNumMax = mLocationNumMax;
    StageLocation* stageLocation = &mTask->mLocation;
    if (locationNumMax > 0) {
        mLocationNum = 1;
        s32 v2 = locationNumMax <= 0 ? -locationNumMax : 0;
        s32 v3 = field<s32>(stageLocation, 0x0);
        s32 stage = stageLocation->mStage;
        StageLocation* stageLocation2 = &mLocations[v2];
        field<s32>(stageLocation2, 0x8) = field<s32>(stageLocation, 0x8);
        field<s32>(stageLocation2, 0x0) = v3;
        stageLocation2->mStage = stage;
    }
    mStateMachine.initialize(this, 7);
    mStateMachine.registerState(0, "cState_Sleep", NULL, &FileSelectBackground::executeSleep, NULL);
    mStateMachine.registerState(1, "cState_Wait", &FileSelectBackground::enterWait, &FileSelectBackground::executeWait, NULL);
    mStateMachine.registerState(2, "cState_FadeOut", &FileSelectBackground::enterFadeOut, &FileSelectBackground::executeFadeOut, NULL);
    mStateMachine.registerState(3, "cState_FadeOut2", &FileSelectBackground::enterFadeOut2, &FileSelectBackground::executeFadeOut2, NULL);
    mStateMachine.registerState(4, "cState_Change", &FileSelectBackground::enterChange, &FileSelectBackground::executeChange, NULL);
    mStateMachine.registerState(5, "cState_PreFileChange", &FileSelectBackground::enterPreFileChange, &FileSelectBackground::executePreFileChange, NULL);
    mStateMachine.registerState(6, "cState_FileChange", &FileSelectBackground::enterFileChange, &FileSelectBackground::executeFileChange, NULL);
    mStateMachine.change(0);
}

void TaskFileSelect::enterWait()
{
    sFileSelectLayoutMgr->showTitle();
    mCameraAnim->mIsPaused = false;
    sWorldRenderer->mCanUseCullingThread = false;
}

void TaskFileSelect::executeTriForce()
{
    if (mTriForce->mIsLogoStarting) sFileSelectLayoutMgr->openTitleLogo();
    if (sFileSelectLayoutMgr->isTitleLogoShown()) {
        mTriForce->startWait(0);
        mStateMachine.change(cState_Wait);
    }
}

void TaskFileSelect::executeFileSelect()
{
    sead::TaskClassId taskClassId;
    FileSelectBgmInfo* r7;
    s32 nextStep;
    sead::FaderTaskBase* faderTaskBase;
    s32 isTimeUp;
    s32 decidedFile;
    SaveFile* file;
    s32 stage2;
    s32 entrance2;
    u16* startLocation;
    SaveMgr* sSaveMgr2;
    FileSelectStep step = mStep;
    if (step != cFileSelectStep_ChangeScene && step != cFileSelectStep_Done) {
        r7 = &sFileSelectBgmInfo;
        if (sSoundMgr->isBgmPlaying(sead::SafeString(r7->mTitleName))) {
            if (0x927C0 <= sSoundMgr->getBgmPosition(r7->mTitleName)) {
                isTimeUp = 1;
            } else {
                isTimeUp = 0;
            }
            if (isTimeUp != 0) {
                sSoundMgr->stopBgm(0x78);
                sSoundMgr->playBgm(r7->mSelectName, 0x78);
            }
        }
    }
    switch (mStep) {
    case cFileSelectStep_Open:
        sFileSelectLayoutMgr->openFileSelect();
        mStep = cFileSelectStep_Select;
        return;
    case cFileSelectStep_Select:
        decidedFile = sFileSelectLayoutMgr->getDecidedFile();
        if (decidedFile <= -1) {
            if (sStageMgr->mIsStageLoading) return;
            s32 selectedFile = sFileSelectLayoutMgr->getSelectedFile();
            if (mFile != selectedFile && selectedFile >= 0) {
                mFile = selectedFile;
                mIsFileChanged = true;
            }
            if (!mIsFileChanged) return;
            FileSelectBackground* background = mBackground;
            if ((u8)background->mStateMachine.mState != cState_TriForce) return;
            background->mStateMachine.change(5);
            SaveFile* saveFile = &sSaveMgr->mSaveData.mFiles[mFile];
            if (!saveFile->isNew()) {
                s32 entrance = saveFile->mEntrance;
                s32 stage = saveFile->mStage;
                mLocation.mCourse = (Course)saveFile->mCourse;
                mLocation.mStage = stage;
                mLocation.mEntrance = entrance;
                mLocation.mHasEntrance = (entrance >> 0x1F) + 1;
            } else {
                mLocation.mEntrance = 0;
                mLocation.mHasEntrance = true;
                mLocation.mCourse = cCourse_FieldLight;
                mLocation.mStage = 0x11;
            }
            mIsFileChanged = false;
            return;
        }
        sSaveMgr->selectFile(decidedFile);
        sSaveMgr2 = sSaveMgr;
        sSaveMgr2->mFile->mIsInactive = false;
        file = sSaveMgr2->mFile;
        stage2 = file->mStage;
        entrance2 = file->mEntrance;
        startLocation = &sSceneMgr->mSettings.mAddress.mAreaNames[950];
        field<s32>(startLocation, 0x138) = (s32)&sFileSelectLayoutMgr & ~0xFF | (u8)file->mCourse;
        field<s32>(startLocation, 0x13C) = stage2;
        field<s32>(startLocation, 0x140) = ((entrance2 >> 0x1F) + 1) * 0x10000 & 0xFF0000 | ((u16)entrance2 | (s32)r7 >> 16 << 16) & ~0xFF0000;
        if (sSaveMgr2->mSaveData.mFiles[decidedFile].isNew()) {
            mFaderKind = 5;
            sead::FaderTaskBase* faderTaskBase2 = sFaderMgr->startFader(cFaderKind_SimpleBlack);
            if (faderTaskBase2) {
                FaderBase* faderBase2 = sead::DynamicCast<FaderBase>(faderTaskBase2);
                mFader = faderBase2;
                if (faderBase2) ((SimpleFader*)faderBase2)->setFrames(0x28, 2, 0x5A);
            }
            nextStep = 2;
            goto L104;
        }
        mFaderKind = 0;
        faderTaskBase = sFaderMgr->startFader(cFaderKind_Loading);
        if (faderTaskBase) {
            FaderBase* faderBase = sead::DynamicCast<FaderBase>(faderTaskBase);
            if (faderBase) ((LoadingFader*)faderBase)->setCourse((Course)sSaveMgr->mFile->mCourse);
        }
        break;
    case cFileSelectStep_Save:
        if (!sSaveMgr->requestSave()) return;
        nextStep = 3;
        goto L104;
    case cFileSelectStep_WaitSave:
        if ((u32)sSaveMgr->mState > 1) return;
        break;
    case cFileSelectStep_ChangeScene:
        if ((u8)mBackground->mStateMachine.mState != cState_TriForce) return;
        taskClassId.mType = 2;
        taskClassId.mFactory = (s32)&createTaskMainGame;
        if (!sSceneMgr->requestScene(taskClassId, (FaderKind)mFaderKind)) return;
        if (mFaderKind == 5) {
            void* fader = mFader;
            if (fader) {
                ((SimpleFader*)fader)->resetFrames();
                mFader = NULL;
            }
        }
        nextStep = 5;
        goto L104;
    default:
        return;
    }
    nextStep = 4;
L104:;
    mStep = (FileSelectStep)nextStep;
    return;
}

void TaskFileSelect::enterStanby()
{

}

void TaskFileSelect::executeLogoFadeOut()
{
    if ((u8)mTriForce->mStateMachine.mState != cState_Stanby) return;
    mStateMachine.change(cState_FileSelect);
}

void TaskFileSelect::enterTriForce()
{
    TitleTriforce* triForce = mTriForce;
    if ((u8)triForce->mStateMachine.mState == cState_Stanby) triForce->mStateMachine.change(TitleTriforce::cState_Playing);
    sSoundMgr->playBgm(sFileSelectBgmInfo.mTitleName, 0x3C);
}

void TaskFileSelect::requestStage(Event* event)
{
    if ((u32)mStep >= 4 || (mIsStageRequested && sStageMgr->requestChange(&mLocation, cFaderKind_None, false))) mIsStageRequested = false;
}

void TaskFileSelect::enterFileSelect()
{
    mStep = cFileSelectStep_Open;
}

void TaskFileSelect::enterLogoFadeOut()
{
    TitleTriforce* triForce = mTriForce;
    if ((u8)triForce->mStateMachine.mState == cState_Wait) triForce->mStateMachine.change(TitleTriforce::cState_FadeOut);
    sFileSelectLayoutMgr->closeTitle();
}

void TaskFileSelect::prepareGame()
{
    s32 triForceArg[20];
    s32 cameraArg[20];
    if (!sFileSelectShadowLinks) FileSelectShadowLinkList::createInstance(NULL);
    FileSelectLayoutMgr::createInstance(NULL);
    sFileSelectLayoutMgr->createLayouts();
    SaveMgr* sSaveMgr2 = sSaveMgr;
    s32 lastFile = sSaveMgr2->mSaveData.mLastFile;
    sSaveMgr2->selectFile(lastFile);
    sSaveMgr->load();
    mFile = lastFile;
    SaveFile* file = sSaveMgr->mFile;
    if (!file->isNew()) {
        s32 entrance = file->mEntrance;
        s32 stage = file->mStage;
        mLocation.mCourse = (Course)file->mCourse;
        mLocation.mStage = stage;
        mLocation.mEntrance = entrance;
        mLocation.mHasEntrance = (entrance >> 0x1F) + 1;
    } else {
        mLocation.mEntrance = 0;
        mLocation.mHasEntrance = true;
        mLocation.mCourse = cCourse_FieldLight;
        mLocation.mStage = 0x11;
    }
    mBackground->setEventFlags(&mLocation);
    field<s32>(triForceArg, 0x8) = 0;
    field<s32>(triForceArg, 0xC) = 0;
    field<s32>(triForceArg, 0x10) = 32;
    field<s32>(triForceArg, 0x14) = 0;
    field<s32>(triForceArg, 0x18) = 0;
    field<s32>(triForceArg, 0x1C) = 0;
    field<s32>(triForceArg, 0x20) = 0;
    field<s32>(triForceArg, 0x24) = 0;
    field<s32>(triForceArg, 0x28) = 0;
    new (triForceArg) sead::SafeString((const char*)data_006C57E0);
    field<u8>(triForceArg, 0x34) = 7;
    new ((void*)((s32)triForceArg + 0x2C)) sead::SafeString("World");
    field<u8>(triForceArg, 0x36) = 0;
    new ((void*)((s32)triForceArg + 0x3C)) sead::SafeString("Environment/TitleLogo.bch");
    field<s32>(triForceArg, 0x44) = 0;
    field<s32>(triForceArg, 0x48) = 0;
    field<u8>(triForceArg, 0x4C) = 0;
    field<u8>(triForceArg, 0x37) = 1;
    field<u8>(triForceArg, 0x38) = 1;
    field<u8>(triForceArg, 0x35) = 0xFF;
    ModelResource* cameraArg2 = sModelResourceMgr->load((ModelLoadArg*)triForceArg);
    TitleTriforce* p = new TitleTriforce();
    mTriForce = p;
    vcall<void>(p, 0x5C, (s32)cameraArg2);
    field<s32>(cameraArg, 0x8) = 0;
    field<s32>(cameraArg, 0xC) = 0;
    field<s32>(cameraArg, 0x10) = 32;
    field<s32>(cameraArg, 0x14) = 0;
    field<s32>(cameraArg, 0x18) = 0;
    field<s32>(cameraArg, 0x1C) = 0;
    field<s32>(cameraArg, 0x20) = 0;
    field<s32>(cameraArg, 0x24) = 0;
    field<s32>(cameraArg, 0x28) = 0;
    new (cameraArg) sead::SafeString((const char*)data_006C57E0);
    field<u8>(cameraArg, 0x34) = 7;
    new ((void*)((s32)cameraArg + 0x2C)) sead::SafeString("World");
    field<u8>(cameraArg, 0x36) = 0;
    new ((void*)((s32)cameraArg + 0x3C)) sead::SafeString("Environment/TitleCamera.bch");
    field<s32>(cameraArg, 0x44) = 0;
    field<s32>(cameraArg, 0x48) = 0;
    field<u8>(cameraArg, 0x4C) = 0;
    field<u8>(cameraArg, 0x37) = 1;
    field<u8>(cameraArg, 0x38) = 1;
    field<u8>(cameraArg, 0x35) = 0xFF;
    mCameraResource = sModelResourceMgr->load((ModelLoadArg*)cameraArg);
}

void TaskFileSelect::executeWait()
{

}

TaskFileSelect::TaskFileSelect(sead::TaskConstructArg* a1)
    : TaskMainGame(a1, "TaskFileSelect"),
      mTriForce(NULL),
      mStep(cFileSelectStep_Open),
      mCameraAnim(new CameraAnimPlayer()),
      mCameraResource(NULL),
      mFile(0),
      unk140(1),
      mCameraKind(cFileSelectCamera_SmallNormal),
      unk142(0),
      mIsStageRequested(false),
      mIsFileChanged(false),
      mFaderKind(5)
{
    mLocation.mCourse = cCourse_FieldLight;
    mLocation.mStage = 17;
    mLocation.mEntrance = 0;
    mLocation.mHasEntrance = true;

    mReceiver.mSelf = &mReceiver;
    mReceiver.mList = NULL;
    mReceiver.mIsRegistered = false;
    TaskFileSelectCalcDelegate* calcDelegate = new (&mReceiver.mDefaultDelegate) TaskFileSelectCalcDelegate(this, &TaskFileSelect::requestStage);
    mReceiver.mDelegate = (EventDelegate*)calcDelegate;

    mBackground = new FileSelectBackground(this);
    sSceneMgr->mSceneKind = cSceneKind_FileSelect;
    sSleepMgr->startScenePreparation();

    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Stanby, "cState_Stanby", &TaskFileSelect::enterStanby, &TaskFileSelect::executeStanby, NULL);
    mStateMachine.registerState(cState_TriForce, "cState_TriForce", &TaskFileSelect::enterTriForce, &TaskFileSelect::executeTriForce, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &TaskFileSelect::enterWait, &TaskFileSelect::executeWait, NULL);
    mStateMachine.registerState(cState_LogoFadeOut, "cState_LogoFadeOut", &TaskFileSelect::enterLogoFadeOut, &TaskFileSelect::executeLogoFadeOut, NULL);
    mStateMachine.registerState(cState_FileSelect, "cState_FileSelect", &TaskFileSelect::enterFileSelect, &TaskFileSelect::executeFileSelect, NULL);
    mStateMachine.change(cState_Stanby);

    sSaveMgr->start(sSceneMgr->mSaveThread);
}

TaskFileSelect::~TaskFileSelect()
{
    if (mReceiver.mIsRegistered) {
        sead::ListImpl* list = mReceiver.mList;
        if (list) {
            mReceiver.mList = NULL;
            mReceiver.mListNode.erase();
            list->mCount--;
        }
        mReceiver.mIsRegistered = false;
    }
}

void FileSelectLayoutMgr::openTitleLogo()
{
    mTitleLogoT->mNextState = 1;
}

void FileSelectLayoutMgr::openCursor()
{
    SelectFrame* cursor = mCursor;
    if ((u8)cursor->mState == 0 && (u8)cursor->mNextState == 0) cursor->mNextState = 1;
}

FileSelectLayoutMgr* FileSelectLayoutMgr::createInstance(sead::Heap* heap)
{
    if (!sFileSelectLayoutMgr) {
        void* p = operator new[](0x30, heap, 4);
        sead::IDisposer* iDisposer = (sead::IDisposer*)((u8*)p + 0x4);
        if (iDisposer) new (iDisposer) FileSelectLayoutMgrDisposer(heap, sead::HeapNullOption_UseCurrentHeap);
        sFileSelectLayoutMgrDisposer = iDisposer;
        if (p) {
            field<s32>(p, 0x14) = 0;
            field<s32>(p, 0x1C) = 0;
            field<s32>(p, 0x0) = (s32)data_006DD908;
            field<s32>(p, 0x20) = 0;
            field<s32>(p, 0x24) = 0;
            field<s32>(p, 0x28) = 0;
            field<s32>(p, 0x2C) = 0;
        }
        sFileSelectLayoutMgr = (FileSelectLayoutMgr*)p;
    }
    return sFileSelectLayoutMgr;
}

void FileSelectLayoutMgr::closeTitle()
{
    TitleT* titleT = mTitleT;
    s8 state = titleT->mState;
    if (state == 1 || (state == 3 && (u8)titleT->mNextState == 3)) titleT->requestOut();
    TitleB* titleB = mTitleB;
    titleB->mShowAnim.mMode = 2;
    titleB->mShowAnim.play(1.0f);
    titleB->mWaitAnim.stop();
}

void FileSelectLayoutMgr::skipOut()
{
    FileSelectT* fileSelectT = mFileSelectT;
    if ((u8)fileSelectT->mState != 0 || (u8)fileSelectT->mNextState != 0) {
        fileSelectT->requestClose();
        mFileSelectT->skipOut();
    }
    FileSelectB* fileSelectB = mFileSelectB;
    if ((u8)fileSelectB->mState != 0 || (u8)fileSelectB->mNextState != 0) {
        fileSelectB->requestClose();
        mFileSelectB->skipOut();
    }
    SelectFrame* cursor = mCursor;
    if ((u8)cursor->mState != 0 || (u8)cursor->mNextState != 0) {
        cursor->requestClose();
        mCursor->skipOut();
    }
    KeyBoardGuide* keyBoardGuide = mKeyBoardGuide;
    if ((u8)keyBoardGuide->mState == 0 && (u8)keyBoardGuide->mNextState == 0) return;
    keyBoardGuide->requestClose();
    mKeyBoardGuide->skipOut();
}

void FileSelectLayoutMgr::createLayouts()
{
    sLayoutArchiveMgr->load(0xA, NULL);
    FileSelectB* p = new FileSelectB();
    mFileSelectB = p;
    ((LayoutWindow*)p)->addToDrawList(4);
    SelectFrame* p2 = new SelectFrame();
    mCursor = p2;
    ((LayoutWindow*)p2)->addToDrawList(4);
    TitleB* p3 = new TitleB();
    mTitleB = p3;
    ((LayoutWindow*)p3)->addToDrawList(4);
    FileSelectT* p4 = new FileSelectT();
    mFileSelectT = p4;
    ((LayoutWindow*)p4)->addToDrawList(2);
    TitleT* p5 = new TitleT();
    mTitleT = p5;
    ((LayoutWindow*)p5)->addToDrawList(2);
    TitleLogo* p6 = new TitleLogo();
    mTitleLogoT = p6;
    ((LayoutWindow*)p6)->addToDrawList(2);
    KeyBoardGuide* p7 = new KeyBoardGuide();
    mKeyBoardGuide = p7;
    ((LayoutWindow*)p7)->addToDrawList(2);
    mTitleB->mNextState = 1;
    mTitleT->mNextState = 1;
}

void FileSelectLayoutMgr::showTitle()
{
    mTitleT->mCopyrightInAnim.play(1.0f);
    TitleB* titleB = mTitleB;
    titleB->mShowAnim.play(1.0f);
    titleB->mWaitAnim.play(1.0f);
    TitleLogo* titleLogoT = mTitleLogoT;
    titleLogoT->mNextState = 3;
    if (titleLogoT->mPhase != cTitleLogoPhase_In) return;
    titleLogoT->mPhase = cTitleLogoPhase_Skip;
    titleLogoT->updateWait();
}

s32 getFieldStage(s32 screen)
{
    s32 b40[16];
    f32 x = data_0069E0BC;
    f32 x2 = data_0069E0C0;
    f32 x3 = data_0069E0C4;
    f32 x4 = data_0069E0C8;
    f32 x5 = data_0069E0CC;
    f32 x6 = data_0069E0D0;
    f32 x7 = data_0069E0D4;
    field<f32>(b40, 0x0) = data_0069E0B8;
    field<f32>(b40, 0x4) = x;
    field<f32>(b40, 0x8) = x2;
    field<f32>(b40, 0xC) = x3;
    field<f32>(b40, 0x10) = x4;
    field<f32>(b40, 0x14) = x5;
    field<f32>(b40, 0x18) = x6;
    field<f32>(b40, 0x1C) = x7;
    f32 x8 = data_0069E0DC;
    f32 x9 = data_0069E0E0;
    f32 x10 = data_0069E0E4;
    f32 x11 = data_0069E0E8;
    f32 x12 = data_0069E0EC;
    f32 x13 = data_0069E0F0;
    f32 x14 = data_0069E0F4;
    field<f32>(b40, 0x20) = data_0069E0D8;
    field<f32>(b40, 0x24) = x8;
    field<f32>(b40, 0x28) = x9;
    field<f32>(b40, 0x2C) = x10;
    field<f32>(b40, 0x30) = x11;
    field<f32>(b40, 0x34) = x12;
    field<f32>(b40, 0x38) = x13;
    field<f32>(b40, 0x3C) = x14;
    return field<u8>(b40, screen);
}

// What was changed in a field or cave stage is kept as long as it is among the last ones; the oldest is forgotten.
void MapMgr::addRecentStage(StageLocation* location)
{
    s32 firstRecentStage;
    s32 recentStageNumMax;
    s32* recentStages6;
    s32* recentStages;
    s32* recentStages3;
    Course course = location->mCourse;
    if ((u32)course > 5 && (u32)(course - 0x16) > 4) return;
    s32 stage = location->mStage;
    if (mRecentStageNum == 0) {
        if (mRecentStageNumMax > 0) {
            mRecentStageNum = 1;
            firstRecentStage = mFirstRecentStage;
            recentStageNumMax = mRecentStageNumMax;
            if (recentStageNumMax > firstRecentStage) goto LC3;
            goto L6A;
        }
    } else {
        s32 recentStageNum = mRecentStageNum;
        s32 i = 0;
        s32 v = i;
        if (recentStageNum != 0) {
            s32 firstRecentStage2 = mFirstRecentStage;
            for (;;) {
                s32 recentStageNumMax2 = mRecentStageNumMax;
                s32 v2 = firstRecentStage2 + i;
                if (recentStageNumMax2 <= v2) v2 -= recentStageNumMax2;
                if (mRecentStages[v2] == stage) break;
                i++;
                if (&mRecentStages == &mRecentStages && i == recentStageNum) goto L88;
            }
            s32 v3 = recentStageNum;
            if (recentStageNum == 1) return;
            if (v3 <= 0) {
                recentStages = mRecentStages;
            } else {
                s32 firstRecentStage3 = mFirstRecentStage;
                s32 recentStageNumMax3 = mRecentStageNumMax;
                if (recentStageNumMax3 <= firstRecentStage3) firstRecentStage3 -= recentStageNumMax3;
                recentStages = &mRecentStages[firstRecentStage3];
            }
            s32 recentStages2 = *recentStages;
            if (v3 > 0) {
                v3--;
                s32 v4 = mFirstRecentStage + 1;
                s32 v5 = mRecentStageNumMax;
                mFirstRecentStage = v4;
                if (v4 >= v5) mFirstRecentStage = v;
                mRecentStageNum = v3;
            }
            s32 v6 = v3;
            if (v3 <= 0) {
                recentStages3 = mRecentStages;
            } else {
                s32 firstRecentStage4 = mFirstRecentStage;
                s32 recentStageNumMax4 = mRecentStageNumMax;
                if (recentStageNumMax4 <= firstRecentStage4) firstRecentStage4 -= recentStageNumMax4;
                recentStages3 = &mRecentStages[firstRecentStage4];
            }
            s32 recentStages32 = *recentStages3;
            if (v6 > 0) {
                v6--;
                s32 v7 = mFirstRecentStage + 1;
                s32 v8 = mRecentStageNumMax;
                mFirstRecentStage = v7;
                if (v7 >= v8) mFirstRecentStage = v;
                mRecentStageNum = v6;
            }
            s32 recentStageNumMax5 = mRecentStageNumMax;
            s32 v9 = v6;
            if (recentStages2 != stage) {
                if (recentStageNumMax5 > v9) {
                    mRecentStageNum = v9 + 1;
                    s32 v10 = v9 + mFirstRecentStage;
                    s32* recentStages4 = mRecentStages;
                    if (recentStageNumMax5 <= v10) v10 -= recentStageNumMax5;
                    recentStages4[v10] = recentStages2;
                }
                s32 recentStageNum2 = mRecentStageNum;
                s32 recentStageNumMax6 = mRecentStageNumMax;
                if (recentStageNum2 >= recentStageNumMax6) return;
                mRecentStageNum = recentStageNum2 + 1;
                s32 v11 = recentStageNum2 + mFirstRecentStage;
                if (v11 >= recentStageNumMax6) v11 -= recentStageNumMax6;
                mRecentStages[v11] = recentStages32;
                return;
            }
            if (v9 < recentStageNumMax5) {
                mRecentStageNum = v9 + 1;
                s32 v12 = v9 + mFirstRecentStage;
                s32* recentStages5 = mRecentStages;
                if (v12 >= recentStageNumMax5) v12 -= recentStageNumMax5;
                recentStages5[v12] = recentStages32;
            }
            s32 recentStageNum3 = mRecentStageNum;
            s32 recentStageNumMax7 = mRecentStageNumMax;
            if (recentStageNum3 >= recentStageNumMax7) return;
            mRecentStageNum = recentStageNum3 + 1;
            s32 v13 = recentStageNum3 + mFirstRecentStage;
            if (v13 >= recentStageNumMax7) v13 -= recentStageNumMax7;
            mRecentStages[v13] = recentStages2;
            return;
        }
    L88:;
        s32 recentStageNumMax8 = mRecentStageNumMax;
        if (recentStageNum >= recentStageNumMax8) {
            if (recentStageNum <= 0) {
                recentStages6 = mRecentStages;
            } else {
                s32 firstRecentStage5 = mFirstRecentStage;
                if (recentStageNumMax8 <= firstRecentStage5) firstRecentStage5 -= recentStageNumMax8;
                recentStages6 = &mRecentStages[firstRecentStage5];
            }
            s32 recentStages62 = *recentStages6;
            StageRemovedFlags* stageRemovedFlags = (u32)mRemovedFlagsNum > (u32)recentStages62 ? &mRemovedFlags[recentStages62] : mRemovedFlags;
            stageRemovedFlags->mFlags[0] = v;
            stageRemovedFlags->mFlags[1] = v;
            stageRemovedFlags->mFlags[2] = v;
            stageRemovedFlags->mFlags[3] = v;
            stageRemovedFlags->mFlags[4] = v;
            stageRemovedFlags->mFlags[5] = v;
            stageRemovedFlags->mFlags[6] = v;
            stageRemovedFlags->mFlags[7] = v;
            stageRemovedFlags->mFlags[8] = v;
            stageRemovedFlags->mFlags[9] = v;
            stageRemovedFlags->mFlags[10] = v;
            stageRemovedFlags->mFlags[11] = v;
            stageRemovedFlags->mFlags[12] = v;
            stageRemovedFlags->mFlags[13] = v;
            if (mRecentStageNum > 0) {
                s32 v14 = mFirstRecentStage + 1;
                s32 v15 = mRecentStageNumMax;
                mFirstRecentStage = v14;
                if (v14 >= v15) mFirstRecentStage = v;
                mRecentStageNum--;
            }
            forgetStage(recentStages62);
        }
        s32 recentStageNum4 = mRecentStageNum;
        if (recentStageNum4 < mRecentStageNumMax) {
            mRecentStageNum = recentStageNum4 + 1;
            recentStageNumMax = mRecentStageNumMax;
            firstRecentStage = recentStageNum4 + mFirstRecentStage;
            if (firstRecentStage >= recentStageNumMax) goto L6A;
            goto LC3;
        }
    }
    return;
L6A:;
    firstRecentStage -= recentStageNumMax;
LC3:;
    mRecentStages[firstRecentStage] = stage;
}

void MapMgr::forgetStage(s32 stage)
{
    MassRemovedFlags** it = mMassFlags;
    MassRemovedFlags** end = &it[mMassFlagsNum];
    while (it != end) {
        MassRemovedFlags* list = *it;
        it = &it[1];
        StageMassFlags* entry = list->mStageFlags;
        if ((u32)list->mStageNum > (u32)stage) entry = &entry[stage];
        entry->mFlags[0] = 0;
        entry->mFlags[1] = 0;
        entry->mFlags[2] = 0;
    }
}

// Whether the stage has four screens instead of one.
bool isLargeFieldStage(s32 stage)
{
    return stage != 0 && stage != 2 && stage != 3 && stage != 0xF && stage != 0x11 && stage != 0x13 && stage != 0x1E && stage != 0x22 ? 0 : 1;
}

void MapMgr::clearMapFlags()
{
    CourseInfo* courseInfo = mCourseInfo;
    courseInfo->mSavedFlags[0] = 0;
    courseInfo->mSavedFlags[1] = 0;
    courseInfo->mSavedFlags[2] = 0;
    courseInfo->mSavedFlags[3] = 0;
    courseInfo->mSavedFlags[4] = 0;
    courseInfo->mSavedFlags[5] = 0;
    courseInfo->mSavedFlags[6] = 0;
    courseInfo->mSavedFlags[7] = 0;
}

void SaveMgr::selectFile(s32 file)
{
    mFileNum = file;
    mFile = &mSaveData.mFiles[file];
    if (mIsMounted) {
        ShadowLinkList* shadowLinkList = getShadowLinkList();
        if (shadowLinkList) {
            shadowLinkList->load(&mFile->mShadowLinkList);
            applyFile();
        }
    }
}

bool SaveMgr::load()
{
    bool isMounted = mIsMounted;
    if (isMounted) {
        ShadowLinkList* shadowLinkList = getShadowLinkList();
        if (shadowLinkList) {
            shadowLinkList->load(&mFile->mShadowLinkList);
            if (applyFile()) {
                isMounted = true;
                return isMounted;
            }
        }
        isMounted = false;
    }
    return isMounted;
}

bool SaveMgr::requestSave()
{
    SaveFile* file = mFile;
    if (!file->mIsInactive) {
        if (sSleepMgr->mState != cSleepState_None || !mThread || !mIsMounted || (u32)mState > 1) return false;
        s32 checksum = file->mChecksum;
        s32 newChecksum = calcCrc32(file, 0xDFC);
        file->mChecksum = newChecksum;
        if (newChecksum != checksum) {
            sead::BitFlag32* fileFlags = &mSaveData.mFileFlags[mFileNum];
            fileFlags->mBits |= 1;
            mState = cSaveState_Save;
            return true;
        }
    }
    return true;
}

// addReceiver does nothing during the file selection.
void EventMgr::forceAddReceiver(EventReceiver* receiver)
{
    if (receiver->mIsRegistered) {
        sead::ListImpl* list = receiver->mList;
        if (list) {
            receiver->mList = NULL;
            receiver->mListNode.erase();
            list->mCount--;
        }
        receiver->mIsRegistered = false;
    }
    sead::ListImpl* list2 = receiver->mList;
    if (list2) {
        receiver->mList = NULL;
        receiver->mListNode.erase();
        list2->mCount--;
    }
    receiver->mList = &mReceivers;
    mReceivers.mStartEnd.insertFront(&receiver->mListNode);
    mReceivers.mCount++;
    receiver->mIsRegistered = true;
}

bool CameraAnimPlayer::isFinished()
{
    H3dCameraAnimation* animation = mAnimation;
    return animation && animation->mFrameNum <= mFrame ? 1 : 0;
}

s32 SoundMgr::getBgmPosition(const sead::SafeString& name)
{
    return mBgmMgr->getBgmPosition(name);
}

s32 FileSelectLayoutMgr::getSelectedFile()
{
    return mFileSelectB->mSelectedFile;
}

bool FileSelectLayoutMgr::isTitleLogoShown()
{
    return mTitleLogoT->mPhase == cTitleLogoPhase_Flash ? 1 : 0;
}

// -1 as long as none is decided.
s32 FileSelectLayoutMgr::getDecidedFile()
{
    return mFileSelectB->getDecidedFile();
}
