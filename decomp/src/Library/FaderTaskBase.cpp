#include "Library/FaderTaskBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Effect/Emitter.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/Drawable.hpp"
#include "Gfx/GraphicsContext.hpp"
#include "Gfx/H3dCurveEvaluate.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightFixedPoint.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/MosaicCapture.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/PrimitiveRendererDestructor.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/Viewport.hpp"
#include "Gfx/WorldCapture.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Heap/AllocateAligned.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Library/CmdlistParameter.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Library/FallbackFont.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/NngxMoveCommandbufferPointer.hpp"
#include "Library/TreeNodeDetachAll.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Menu/StringIterator.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/CapFaderUraOmote.hpp"
#include "Scene/CaptureFader.hpp"
#include "Scene/FaderBase.hpp"
#include "Scene/MosaicFader.hpp"
#include "Scene/SceneCreatedDelegate.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/SimpleFader.hpp"
#include "Scene/StageMosaicFader.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/SoundLink.hpp"
#include "System/CalculateTaskTypes.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/MethodTreeNode.hpp"
#include "System/PauseEventDelegate.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/TaskBase.hpp"
#include "System/TaskClassId.hpp"
#include "System/TaskMgr.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern s32 data_006A8AD0;
extern s32 data_006A8AD4;
extern s32 data_006A8AD8;
extern s32 data_006A8ADC;
extern s32 data_006A8AE0;
extern s32 data_006A8AE4;
extern s32 data_006A8AF0;
extern s32 data_006A8AF4;
extern u8 data_006A8AF8[];
extern u8 data_006F7810[];
extern u8 data_006F7C08[];
extern u8 data_006F7E00[];

void WorldCapture::update()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void FaderBase::attachDrawImpl()
{

}

void FaderBase::detachDrawImpl()
{

}

void FaderBase::startFrame()
{

}

void FaderBase::pauseDraw(bool isPaused)
{

}

void MosaicFader::startFrame()
{
    mCapture->showStep();
}

void CaptureFader::startFrame()
{
    convertCapture();
}

void MosaicFader::waitForMosaic()
{

}

void MosaicFader::startFade()
{
    setFadeFrames(0x1E, 5, 0x1E);
}

void MosaicFader::drawFade(FaderDrawInfo* info)
{
    s32 black[4];
    s32 white[4];
    f32 doubleRate = mRate * 2.0f;
    f32 alpha = 1.0f;
    u8 screen = info->mScreen;
    if (doubleRate < alpha) alpha = doubleRate;
    MosaicCapture* capture = mCapture;
    if (screen != 2 && mFrame != 0 && (u8)capture->mStateMachine.mState == 2) {
        alpha = 1.0f;
        s32 stepNum = capture->mStepNum;
        if (capture->mStep == stepNum) {
            if (mFadeState == 3) {
                stepNum = 8;
                alpha = (f32)mCapture->mStripsLeft / (f32)stepNum;
            } else {
                stepNum = (u8)capture->mStripsLeft;
                if (stepNum == 0) goto L33;
            }
        }
        u8 screen2 = info->mScreen;
        MosaicCapture* capture2 = mCapture;
        if (screen2 == 0) stepNum = 1;
        if (screen2 != 0) stepNum = 0;
        capture2->draw(stepNum, alpha);
        return;
    }
L33:;
    RenderViewport* viewport = info->mViewport;
    if (!capture->mFadesToBlack) {
        ((sead::Color4f*)white)->r = 0.9f;
        ((sead::Color4f*)white)->g = 0.91f;
        ((sead::Color4f*)white)->b = 0.9f;
        ((sead::Color4f*)white)->a = alpha;
        drawFill(viewport, ((sead::Color4f*)white));
        return;
    }
    ((sead::Color4f*)black)->r = 0.0f;
    ((sead::Color4f*)black)->g = 0.0f;
    ((sead::Color4f*)black)->b = 0.0f;
    ((sead::Color4f*)black)->a = alpha;
    drawFill(viewport, ((sead::Color4f*)black));
}

void MosaicFader::updateFade()
{
    mCapture->update();
    waitForMosaic();
}

void MosaicFader::pauseCalc(bool isPaused)
{

}

void CapFaderUraOmote::convertCapture()
{

}

void CapFaderUraOmote::drawModel(s32 eye)
{
    s32 newAddress;
    CommandWriter commandWriter;
    s32 address;
    sead::Matrix34f* viewMatrix = NULL;
    sead::Matrix44f* projectionMatrix = NULL;
    if (eye == 0) {
        H3dMaterialState* states = mModel->mMaterialStates->mStates;
        copy<2>(&states->mTexture0Commands, (void*)mTextureCommands);
        states->mEtc1Textures &= ~1;
        LayoutMgr* sLayoutMgr2 = sLayoutMgr;
        viewMatrix = &sLayoutMgr2->mEyeViewMatrices[0];
        projectionMatrix = &sLayoutMgr2->mEyeProjections[0];
    } else if (eye == 1) {
        H3dMaterialState* states2 = mModel->mMaterialStates->mStates;
        copy<2>(&states2->mTexture0Commands, &mTextureCommands[1]);
        states2->mEtc1Textures &= ~1;
        LayoutMgr* sLayoutMgr3 = sLayoutMgr;
        viewMatrix = &sLayoutMgr3->mEyeViewMatrices[1];
        projectionMatrix = &sLayoutMgr3->mEyeProjections[1];
    }
    WorldRenderer* sWorldRenderer2 = sWorldRenderer;
    sWorldRenderer2->mRenderContext.mShaderBinary = NULL;
    sWorldRenderer2->mRenderContext.mVertexProgram = -1;
    sWorldRenderer2->mRenderContext.mGeometryProgram = -1;
    sWorldRenderer2->mRenderContext.mLastDrawable = NULL;
    sWorldRenderer2->mRenderContext.mHasMaterialChanges = false;
    sWorldRenderer2->mRenderContext.mFogIndex = -1;
    sWorldRenderer2->mRenderContext.mLightSetIndex = -1;
    sWorldRenderer2->mRenderContext.mMaterialId = 0;
    sWorldRenderer2->mRenderContext.mEnvironment = &sLightMgr->mEnvironment;
    sWorldRenderer2->mRenderContext.mViewMatrix = viewMatrix;
    clearFrameBuffer(sSceneMgr->mFramework, 2, 0);
    nngxFlush3DCommandNoCacheFlush();
    nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &address);
    beginCommands((u32**)&commandWriter, (u32*)address);
    sWorldRenderer2->writeCamera(viewMatrix, projectionMatrix, (u32**)&commandWriter);
    s32 i = 0;
    s32 ptrNum = mModel->mDrawables.mPtrNum;
    s32 v9 = ptrNum;
    s32 v10 = 0;
    if (v9 > v10) {
        do {
            ActorModel* model = mModel;
            Drawable* drawable = model->mDrawables.at(i);
            drawable->draw(7, &commandWriter);
            i++;
            v9 = i;
            v10 = ptrNum;
        } while (v9 < v10);
    }
    s32 v13 = (s32)((u8*)commandWriter.mCurrent + -(s32)commandWriter.mStart) & ~3;
    if (v13 != 0) {
        nngxMoveCommandbufferPointer(v13);
        s32 firstBlockSize = commandWriter.mFirstBlockSize;
        if (firstBlockSize != 0) nngxFlush3DCommandPartially(firstBlockSize);
        nngxGetCmdlistParameteri(cCmdlistParameter_CurrentBufferAddress, &newAddress);
        restartCommands((u32**)&commandWriter, (u32*)newAddress);
    }
}

void CapFaderUraOmote::onFadeChange(s32* change)
{
    if (*change == 2) {
        sead::Heap* const cUnchanged = (sead::Heap*)1;
        sead::Heap* heap = mCapture->start(mTiming, mCaptureKind, mAllocatesTextures);
        sead::Heap* previousHeap = heap != NULL ? sHeapMgr->setCurrentHeap(heap) : cUnchanged;
        loadResources(heap);
        mCapture->adjustHeap();
        if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);
    }
    vcall<void>(this, 0x80, change); // onCaptureFadeChange
}

void CapFaderUraOmote::loadModel(const sead::SafeString& name, sead::Heap* heap)
{
    sead::FixedSafeString<64> path("Environment/");
    path.append(name, -1);

    ModelLoadArg loadArg;
    loadArg.mArchive = -1;
    loadArg.mCopiesData = true;
    loadArg.mIsUnlisted = true;
    loadArg.mName = path.mStringTop;
    loadArg.mHeap = heap;
    ModelResource* resource = sModelResourceMgr->load(&loadArg);

    ModelCreateArg createArg;
    createArg.mModelData = (ModelData*)resource->mModels.at(0);
    createArg.mSource = NULL;
    createArg.mFlags = 1;
    createArg.mModelKind = 1;
    createArg.unk1D = 1;
    createArg.mMaterialHeap = NULL;
    createArg.mCommandHeap = NULL;
    createArg.unk28 = 0;
    createArg.unk2C = 0;
    createArg.mSkeletonState = NULL;
    createArg.mMaterialStates = NULL;
    createArg.mSharesMaterials = true;
    createArg.unk39 = 0xC4;
    mModel = createActorModel(&createArg);
    mModel->mFlags |= 1;

    // The commands that put the picture of the capture, one for each eye, in place of the model's texture.
    nn::gr::TextureUnit texture;
    texture.mWidth = 256;
    texture.mHeight = 512;
    texture.mFormat = 3;
    for (s32 i = 0; i < 2; ++i) {
        texture.mAddress = nngxGetPhysicalAddr(mCapture->mTextures[i * 2]->mPixels);
        u32 commands[256];
        commands[0] = texture.mWidth << 16 | texture.mHeight;
        commands[1] = 0xF0082;
        commands[2] = 0;
        commands[3] = 0xF0084;
        commands[4] = (u32)texture.mAddress >> 3;
        commands[5] = 0xF0085;
        commands[6] = texture.mFormat;
        commands[7] = 0xF008E;
        commands[8] = 0; // the jump has to end at 16 bytes
        commands[9] = 0;
        u32* end = writeCommandJump(&commands[10], true);

        CommandBlock& block = mTextureCommands[i];
        block.mCommandNum = end - commands;
        block.mCommands = (u32*)allocateAligned(block.mCommandNum * sizeof(u32), 16);
        memcpy(block.mCommands, commands, block.mCommandNum * sizeof(u32));
    }
}

void CapFaderUraOmote::updateFade()
{
    mCapture->update();
    if ((u8)mCapture->mStateMachine.mState != 2) return;
    sLayoutMgr->updateStereoMatrices();
    updateCapture();
}

CapFaderUraOmote::CapFaderUraOmote(sead::TaskConstructArg* arg, const sead::SafeString& name)
    : CaptureFader(arg, ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(name.cstr()))->cstr())
{
    mCapture = new WorldCapture();
    mTiming = 1;
    mCaptureKind = 1;
    mAllocatesTextures = true;
    mModel = NULL;
    mAnimator = NULL;
    unk1FC = 0;
    mTiming = 1;
    mCaptureKind = 0;
    mAllocatesTextures = true;
}

void StageMosaicFader::waitForMosaic()
{
    if (mFadeState == 2) {
        MosaicCapture* capture = mCapture;
        if ((u8)capture->mStateMachine.mState != 2 || capture->mStep != capture->mStepNum) mFrame = mWaitEnd;
    }
}

void SimpleFader::startFade()
{
    setFadeFrames(mFadeOutFrames, mWaitFrames, mFadeInFrames);
}

void SimpleFader::drawFade(FaderDrawInfo* info)
{
    s32 color[5];
    RenderViewport* viewport = info->mViewport;
    sead::GraphicsContext graphicsContext;
    graphicsContext.apply();
    f32 alpha = mRate * 2.0f;
    (*(sead::Color4f*)color) = mColor;
    if (!(alpha < 1.0f)) alpha = 1.0f;
    ((sead::Color4f*)color)->a = alpha;
    drawFill(viewport, ((sead::Color4f*)color));
}

void sead::FaderTaskBase::onFadeChange(s32* change)
{

}

void sead::FaderTaskBase::pauseCalcRec(bool isPaused)
{
    s32 v;
    sead::PauseEventDelegate* pauseEventDelegate;
    if (!isPaused) {
        v = 0;
        mCalcNode.lock();
        pauseEventDelegate = mCalcNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L16;
    } else {
        v = 3;
        mCalcNode.lock();
        pauseEventDelegate = mCalcNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L16;
    }
    vcall<void>(pauseEventDelegate, 0x0, (s32)&mCalcNode, v);
L16:;
    mCalcNode.mPauseFlag = v;
    mCalcNode.unlock();
}

void sead::FaderTaskBase::onNextCreated(sead::CalculateTask* task)
{
    mNextTask = task;
    field<s32>(task, 0x30) |= 1;
    u8 request = mRequest;
    if (request == 0 || request == 1 || request == 3) mIsNextReady = true;
}

void sead::FaderTaskBase::attachCalcImpl()
{
    mTaskMgr->mCalcNode.pushBackChild(&mCalcCoreNode);
    attachMethod(1, &mCalcNode);
    mCalcNode.lock();
    sead::PauseEventDelegate* pauseEventDelegate = mCalcNode.mPauseEventDelegate;
    if (pauseEventDelegate) vcall<void>(pauseEventDelegate, 0x0, (s32)&mCalcNode, 0);
    mCalcNode.mPauseFlag = 0;
    mCalcNode.unlock();
}

void sead::FaderTaskBase::detachCalcImpl()
{
    mCalcNode.detachAll();
}

// There is nothing to fade out: starts dark, waits for the task and fades in.
bool sead::FaderTaskBase::createTask(sead::TaskCreateArg* arg)
{
    sead::CriticalSection* criticalSection = &mTaskMgr->mCriticalSection;
    criticalSection->lock();
    if (mFadeState == 0) {
        mRequest = 0;
        memcpy(&unk74, arg, 128);
        sead::CriticalSection* criticalSection2 = &mTaskMgr->mCriticalSection;
        criticalSection2->lock();
        if (mRequest == 1) {
            mTaskMgr->doDestroyTask(mPrevTask);
            mPrevTask = NULL;
        }
        s32 v9 = mTaskMgr->pushCreateRequest(&unk74, &mNextCreatedSlot);
        criticalSection2->unlock();
        if (v9 != 0) {
            mPrevTask = NULL;
            mFrame = mFadeOutEnd;
            mFadeState = 2;
            mIsNextReady = false;
            mRate = 1.0f;
            func_0049F8C4((S_0048D9D0*)this);
            criticalSection->unlock();
            return true;
        }
    }
    criticalSection->unlock();
    return false;
}

bool sead::FaderTaskBase::changeTask(sead::CalculateTask* prev, sead::TaskCreateArg* arg)
{
    s32 b20[3];
    sead::CriticalSection* criticalSection = &mTaskMgr->mCriticalSection;
    criticalSection->lock();
    if (mFadeState == 0) {
        mRequest = 1;
        if (mTaskMgr->changeTaskState(prev, 5)) {
            mPrevTask = prev;
            field<s32>(prev, 0x30) |= 1;
            field<s32>(b20, 0x0) = (s32)data_006F7E00;
            field<u8>(b20, 0x4) = 3;
            sead::CalculateTask* prevTask = mPrevTask;
            vcall<void>(prevTask, 0x38, (s32)b20);
            memcpy(&unk74, arg, 128);
            mFrame = 0;
            mFadeState = 1;
            mIsNextReady = false;
            mRate = 0.0f;
            func_0049F8C4((S_0048D9D0*)this);
            criticalSection->unlock();
            return true;
        }
    }
    criticalSection->unlock();
    return false;
}

sead::MethodTreeNode* sead::FaderTaskBase::getMethodTreeNode(s32 methodType)
{
    return methodType == 0 || methodType == 1 ? &mCalcNode : NULL;
}

void sead::FaderTaskBase::calcFade()
{
    s32 b18[2];
    u8 fadeState = mFadeState;
    if (fadeState != 0) {
        if (fadeState == 1) {
            s32 fadeOutEnd = mFadeOutEnd;
            s32 v = mFrame;
            mRate = fadeOutEnd <= 0 ? 0.0f : (f32)mFrame / (f32)(fadeOutEnd + 1);
            if (v == 0) {
                field<s32>(b18, 0x0) = 2;
                onFadeChange((s32*)b18);
            }
            updateFade();
        } else if (fadeState == 2) {
            updateFade();
            mRate = 1.0f;
        } else {
            if (fadeState != 3) return;
            updateFade();
            s32 waitEnd = mWaitEnd;
            s32 fadeInEnd = mFadeInEnd;
            if (fadeInEnd != waitEnd) mRate = 1.0f - (f32)(mFrame - waitEnd) / (f32)(fadeInEnd - waitEnd);
        }
        mFrame++;
    }
}

void sead::FaderTaskBase::enter()
{
    mFadeState = 0;
    detachCalcImpl();
    detachDrawImpl();
}

void sead::FaderTaskBase::updateFade()
{

}

// Runs after the fade itself and switches between its phases and the tasks.
void sead::FaderTaskBase::calcCore_()
{
    s32 b38[2];
    s32 b30;
    s32 b2c[3];
    s32 b20[2];
    sead::TaskBase* r5;
    sead::CalculateTask* nextTask5;
    u8 fadeState = mFadeState;
    if (fadeState == 1) {
        s32 fadeOutEnd = mFadeOutEnd;
        if (mFrame > fadeOutEnd) {
            sead::TaskMgr* taskMgr = mTaskMgr;
            mFrame = fadeOutEnd + 1;
            if (taskMgr->mCriticalSection.tryLock()) {
                field<s32>(b2c, 0x0) = 3;
                onFadeChange((s32*)b2c);
                mFadeState = 2;
                u8 request = mRequest;
                if (request == 1) {
                    sead::CriticalSection* criticalSection = &mTaskMgr->mCriticalSection;
                    criticalSection->lock();
                    if (mRequest == 1) {
                        mTaskMgr->doDestroyTask(mPrevTask);
                        mPrevTask = NULL;
                    }
                    mTaskMgr->pushCreateRequest(&unk74, &mNextCreatedSlot);
                    criticalSection->unlock();
                } else if (request == 2) {
                    sead::CalculateTask* prevTask = mPrevTask;
                    prevTask->pauseCalc(true);
                    sead::CalculateTask* prevTask2 = mPrevTask;
                    prevTask2->pauseDraw(true);
                    sead::CalculateTask* nextTask = mNextTask;
                    nextTask->pauseCalc(false);
                    sead::CalculateTask* nextTask2 = mNextTask;
                    nextTask2->pauseDraw(false);
                    b38[0] = (s32)data_006F7E00;
                    field<u8>(b38, 0x4) = 1;
                    sead::CalculateTask* prevTask3 = mPrevTask;
                    vcall<void>(prevTask3, 0x38, (s32)b38);
                    b38[0] = (s32)data_006F7E00;
                    field<u8>(b38, 0x4) = 2;
                    sead::CalculateTask* nextTask3 = mNextTask;
                    vcall<void>(nextTask3, 0x38, (s32)b38);
                    mIsNextReady = true;
                } else if (request == 3) {
                    sead::CalculateTask* prevTask4 = mPrevTask;
                    prevTask4->pauseCalc(true);
                    sead::CalculateTask* prevTask5 = mPrevTask;
                    prevTask5->pauseDraw(true);
                } else if (request == 4) {
                    sead::CalculateTask* prevTask6 = mPrevTask;
                    sead::TreeNode* parentNode = prevTask6->mParentNode;
                    if (parentNode) r5 = parentNode->mObject;
                    sead::CalculateTask* nextTask4 = mNextTask;
                    if (!parentNode) r5 = NULL;
                    sead::TaskMgr* taskMgr2 = mTaskMgr;
                    if (!nextTask4) {
                        taskMgr2->doDestroyTask(prevTask6);
                    } else {
                        taskMgr2->doDestroyTask(prevTask6);
                        if (mNextTask != r5) {
                            do {
                                mTaskMgr->doDestroyTask(r5);
                                sead::TreeNode* parentNode2 = r5->mParentNode;
                                if (parentNode2) r5 = parentNode2->mObject;
                                nextTask5 = mNextTask;
                                if (!parentNode2) r5 = NULL;
                            } while (nextTask5 != r5);
                        }
                    }
                    r5->pauseCalc(false);
                    r5->pauseDraw(false);
                    field<s32>(b20, 0x0) = (s32)data_006F7E00;
                    field<u8>(b20, 0x4) = 0;
                    vcall<void>(r5, 0x38, (s32)b20);
                    mIsNextReady = true;
                }
                taskMgr->mCriticalSection.unlock();
            }
        }
    } else if (fadeState == 2) {
        s32 waitEnd = mWaitEnd;
        if (mFrame > waitEnd) {
            mFrame = waitEnd + 1;
            if (mIsNextReady) {
                if (mRequest == 1) {
                    b38[0] = (s32)data_006F7E00;
                    field<u8>(b38, 0x4) = 4;
                    sead::CalculateTask* nextTask6 = mNextTask;
                    vcall<void>(nextTask6, 0x38, (s32)b38);
                }
                b30 = 0;
                onFadeChange(&b30);
                mFadeState = 3;
            }
        }
    } else if (fadeState == 3 && mFrame > mFadeInEnd) {
        b38[1] = 1;
        onFadeChange(&b38[1]);
        mFrame = mFadeInEnd + 1;
        mFadeState = 0;
        detachCalcImpl();
        detachDrawImpl();
        sead::CalculateTask* prevTask7 = mPrevTask;
        if (prevTask7) field<s32>(prevTask7, 0x30) &= ~1;
        sead::CalculateTask* nextTask7 = mNextTask;
        if (nextTask7) field<s32>(nextTask7, 0x30) &= ~1;
    }
}

void FaderBase::pauseCalc(bool isPaused)
{
    sead::FaderTaskBase::pauseCalc(isPaused);
}

void sead::FaderTaskBase::pauseCalc(bool isPaused)
{
    s32 v;
    sead::PauseEventDelegate* pauseEventDelegate;
    if (!isPaused) {
        v = 0;
        mCalcNode.lock();
        pauseEventDelegate = mCalcNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L16;
    } else {
        v = 1;
        mCalcNode.lock();
        pauseEventDelegate = mCalcNode.mPauseEventDelegate;
        if (!pauseEventDelegate) goto L16;
    }
    vcall<void>(pauseEventDelegate, 0x0, (s32)&mCalcNode, v);
L16:;
    mCalcNode.mPauseFlag = v;
    mCalcNode.unlock();
}

void sead::FaderTaskBase::setFadeFrames(s32 fadeOut, s32 wait, s32 fadeIn)
{
    mFadeOutEnd = fadeOut;
    mWaitEnd = fadeOut + wait;
    mFadeInEnd = fadeOut + wait + fadeIn;
}

sead::FaderTaskBase::FaderTaskBase(sead::TaskConstructArg* arg, const char* name)
    : sead::TaskBase(arg, name)
{
    mRequest = 5;
    mNextTask = NULL;
    s32 v3 = data_006A8AD0;
    s32 v4 = data_006A8AD4;
    mNextCreatedSlot.mListNode.mPrev = NULL;
    mNextCreatedSlot.mListNode.mNext = NULL;
    mNextCreatedSlot.mSelf = &mNextCreatedSlot;
    mNextCreatedSlot.mList = NULL;
    SceneCreatedDelegate* sceneCreatedDelegate = &mNextCreatedSlot.mDefaultDelegate;
    mNextCreatedSlot.mDelegate = NULL;
    mNextCreatedSlot.mIsConnected = false;
    if (!&mNextCreatedSlot.mDefaultDelegate) {
        sceneCreatedDelegate = NULL;
    } else {
        field<s32>(sceneCreatedDelegate, 0x0) = (s32)data_006F7C08;
        sceneCreatedDelegate->mOwner = (SceneMgr*)this;
        sceneCreatedDelegate->mFunction[0] = v3;
        sceneCreatedDelegate->mFunction[1] = v4;
    }
    mNextCreatedSlot.mDelegate = sceneCreatedDelegate;
    ((sead::TreeNode*)((u8*)this + 0x144))->clearLinks();
    mCalcNode.mName.mStringTop = (const char*)data_006A8AF8;
    mCalcNode.mNodeObject = &mCalcNode;
    field<s32>(this, 0x158) = (s32)data_006F5988;
    mCalcNode.mCriticalSection = NULL;
    mCalcNode.mPauseFlag = 0;
    mCalcNode.mPauseEventDelegate = NULL;
    mCalcNode.unk4C = 0;
    if (&mCalcNode.mDelegate) {
        mCalcNode.mDelegate.mObject = NULL;
        s32 v8 = data_006A8AF0;
        s32 v9 = data_006A8AF4;
        field<s32>(this, 0x160) = (s32)data_006F7830;
        mCalcNode.mDelegateFunction[0] = v8;
        mCalcNode.mDelegateFunction[1] = v9;
    }
    ((sead::TreeNode*)((u8*)this + 0x194))->clearLinks();
    mCalcCoreNode.mName.mStringTop = (const char*)data_006A8AF8;
    mCalcCoreNode.mNodeObject = &mCalcCoreNode;
    field<s32>(this, 0x1A8) = (s32)data_006F5988;
    mCalcCoreNode.mCriticalSection = NULL;
    mCalcCoreNode.mPauseFlag = 0;
    mCalcCoreNode.mPauseEventDelegate = NULL;
    mCalcCoreNode.unk4C = 0;
    if (&mCalcCoreNode.mDelegate) {
        mCalcCoreNode.mDelegate.mObject = NULL;
        s32 v12 = data_006A8AF0;
        s32 v13 = data_006A8AF4;
        field<s32>(this, 0x1B0) = (s32)data_006F7830;
        mCalcCoreNode.mDelegateFunction[0] = v12;
        mCalcCoreNode.mDelegateFunction[1] = v13;
    }
    mFadeState = 0;
    mPrevTask = NULL;
    mFrame = 0;
    mFadeOutEnd = 0x1E;
    mWaitEnd = 0x1F;
    mFadeInEnd = 0x3D;
    mIsNextReady = false;
    mRate = 0.0f;
    mCalcNode.mName.mStringTop = name;
    mCalcNode.lock();
    sead::PauseEventDelegate* pauseEventDelegate = mCalcNode.mPauseEventDelegate;
    if (pauseEventDelegate) vcall<void>(pauseEventDelegate, 0x0, (s32)&mCalcNode, 3);
    mCalcNode.mPauseFlag = 3;
    mCalcNode.unlock();
    s32 v20 = data_006A8ADC;
    s32 v21 = data_006A8AD8;
    mCalcNode.lock();
    if (&mCalcNode.mDelegate) {
        field<s32>(this, 0x160) = (s32)data_006F7810;
        mCalcNode.mDelegateFunction[1] = v20;
        mCalcNode.mDelegate.mObject = this;
        mCalcNode.mDelegateFunction[0] = v21;
    }
    mCalcNode.unlock();
    if (name) mCalcNode.mName.mStringTop = name;
    s32 v26 = data_006A8AE0;
    s32 v27 = data_006A8AE4;
    mCalcCoreNode.lock();
    if (&mCalcCoreNode.mDelegate) {
        field<s32>(this, 0x1B0) = (s32)data_006F7810;
        mCalcCoreNode.mDelegateFunction[1] = v27;
        mCalcCoreNode.mDelegate.mObject = this;
        mCalcCoreNode.mDelegateFunction[0] = v26;
    }
    mCalcCoreNode.unlock();
    mCalcCoreNode.mName.mStringTop = "calcCore_";
}

void func_0049F8C4(S_0048D9D0* a0)
{
    vcall<void>(a0, 0x3C);
    vcall<void>(a0, 0x40);
}

// The screens are at least half covered.
bool FaderBase::isCovering()
{
    return mRate >= 0.5f ? 1 : 0;
}

void sead::FaderTaskBase::drawFill(sead::Viewport* viewport, sead::Color4f* color)
{
    s32 b103c[2];
    sead::QuadArg quadArg;
    f32 x;
    sead::PrimitiveRenderer* sPrimitiveRenderer2 = sPrimitiveRenderer;
    sPrimitiveRenderer2->begin();
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    quadArg.mCenter.z = sead::Vector3f::zero.z;
    quadArg.mCenter.x = x5;
    quadArg.mCenter.y = y;
    copy<2>(b103c, (void*)&sead::Vector3f::ones);
    f32 x6 = flt((s32)data_0079DFD0);
    f32 x7 = data_0079DFD4;
    f32 x8 = data_0079DFD8;
    quadArg.mColor0.r = sWhite.r;
    quadArg.mColor0.g = x6;
    quadArg.mColor0.b = x7;
    quadArg.mColor0.a = x8;
    f32 x9 = flt((s32)data_0079DFD0);
    f32 x10 = data_0079DFD4;
    f32 x11 = data_0079DFD8;
    quadArg.mColor1.r = sWhite.r;
    quadArg.mColor1.g = x9;
    quadArg.mColor1.b = x10;
    quadArg.mColor1.a = x11;
    quadArg.mIsHorizontal = false;
    f32 x12 = viewport->mMax.y - viewport->mMin.y;
    quadArg.mSize.x = viewport->mMax.x - viewport->mMin.x;
    quadArg.mSize.y = x12;
    quadArg.setColorVertical(color, color);
    sPrimitiveRenderer2->drawQuad(&quadArg);
    sPrimitiveRenderer2->end();
}

bool MosaicFader::isCovering()
{
    return mFadeState == 2 ? 1 : 0;
}
