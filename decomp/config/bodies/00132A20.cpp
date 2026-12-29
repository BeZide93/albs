struct CommandListSize {
    s32 mSize;
    s32 mRequestNum;
};
static const CommandListSize cCommandListSizes[3] = {{0x57000, 32}, {0x10000, 32}, {0x8000, 32}};

static void initSymbol(nn::gr::BindSymbol* symbol)
{
    symbol->mShaderType = 0;
    symbol->mSymbolType = 2;
    symbol->mStart = 0xFF;
    symbol->mEnd = 0xFF;
    symbol->mName = NULL;
}

template <class T, s32 N>
static sead::PtrArray<T> makePtrArray(T* (&buffer)[N])
{
    sead::PtrArray<T> array;
    array.mPtrNum = 0;
    array.mPtrNumMax = 0;
    array.mPtrs = NULL;
    array.setBuffer(N, buffer);
    return array;
}

// Each place says where the next one is.
template <class T, s32 N>
static T* linkPlaces(T (&places)[N])
{
    for (s32 i = 0; i < N - 1; i++) *(T**)&places[i] = &places[i + 1];
    *(T**)&places[N - 1] = NULL;
    return places;
}

static sead::Matrix33f rotationOf(const sead::Matrix34f& matrix)
{
    sead::Matrix33f rotation;
    copyRotation(&rotation, &matrix);
    return rotation;
}

static s32 countWords(const u32* start, const u32* end)
{
    return (u8*)end - (u8*)start >> 2;
}

static u32* alignCommands(u32* end, const u32* start)
{
    while ((countWords(start, end) & 3) != 0) *end++ = 0;
    return end;
}

// The jump behind the commands takes two words and ends at 16 bytes.
static u32* endCommands(u32* end, const u32* start)
{
    while ((countWords(start, end) + 2 & 3) != 0) *end++ = 0;
    return writeCommandJump(end, true);
}

static u32* takeCommands(u8** memory, s32 num)
{
    s32 size = num * sizeof(u32);
    if (size == 0) return NULL;
    u8* commands = (u8*)((u32)(*memory + 15) & ~15);
    *memory = commands + size;
    return (u32*)commands;
}

static u32* copyCommands(const u32* commands, s32 num)
{
    void* copy = allocateAligned(num * sizeof(u32), 16);
    memcpy(copy, commands, num * sizeof(u32));
    return (u32*)copy;
}

// All vertex attributes and their buffers, unused.
static u32* writeVertexReset(u32* commands)
{
    commands[0] = 0;
    commands[1] = 0xF0201;
    commands[2] = 0;
    commands[3] = 0xF0202;
    memset(&commands[4], 0, 38 * sizeof(u32));
    commands[5] = 0x823F0203;
    commands += 42;
    for (s32 i = 0; i < 12; i++) {
        commands[0] = i;
        commands[1] = 0x803F0232;
        commands[2] = 0;
        commands[3] = 0;
        commands[4] = 0;
        commands[5] = 0;
        commands += 6;
    }
    return commands;
}

WorldRenderer::WorldRenderer()
    : mCmdlistDelegate(this, &WorldRenderer::copyLightCommands),
      mCurrentCommandList(NULL),
      mModels(makePtrArray(mModelBuffer)),
      mFreeModels(linkPlaces(mModelPlaces)),
      mModelMemory(mModelPlaces),
      mDrawables(makePtrArray(mDrawableBuffer)),
      mOffscreenDrawables(makePtrArray(mOffscreenDrawableBuffer)),
      mCurrentDrawables(NULL),
      mCurrentList(NULL),
      mFrame(0),
      mCurrentCamera(NULL),
      mCullingThread(new CullingThread),
      mLastLookPosition(sead::Vector3f::zero),
      mCullingMargin(2.0f),
      mViewCamera(NULL),
      mProjection(NULL),
      mTiltAxis(sead::Vector3f::ex),
      mTiltFront(sead::Vector3f::ez),
      mTiltAngle(0),
      mTiltMatrix(rotationOf(sIdentityMatrix)),
      unk2BA8(0),
      mWorldModel(NULL),
      mBlendCommands(NULL),
      mBlendCommandNum(0),
      mDepthCommands(NULL),
      mDepthCommandNum(0),
      mStateCommands(NULL),
      mStateCommandNum(0),
      mVertexResetCommands(NULL),
      mVertexResetCommandNum(0),
      mNear(0.1f),
      mFar(1000.0f),
      mIsTilted(false),
      unk2C19(false),
      mIsCullingEnabled(true),
      mCanUseCullingThread(true),
      mIsWorldHidden(false),
      mIsPaused(false),
      mListSkipFlags(0),
      mFlags(0),
      mUraHeap(NULL),
      mStencilSphere(NULL),
      mStencilPlane(NULL)
{
    mRenderContext.mShaderBinary = NULL;
    mRenderContext.mVertexProgram = -1;
    mRenderContext.mGeometryProgram = -1;
    new (&mActorModels) sead::ListImpl;
    initSymbol(&mViewSymbol);
    initSymbol(&mProjectionSymbol);
    mProjectionSymbol.mStart = 0x56;
    mProjectionSymbol.mEnd = 0x59;
    mViewSymbol.mStart = 0x5A;
    mViewSymbol.mEnd = 0x5C;

    for (s32 i = 0; i < 3; i++) {
        mCameras[i] = new StereoRenderCamera;
        mBottomCameras[i] = new RenderCamera;
    }
    for (s32 i = 0; i < 3; i++) {
        mCommandLists[i] = new CommandList;
        mCommandLists[i]->initialize(cCommandListSizes[i].mSize, cCommandListSizes[i].mRequestNum);
    }

    u32 commands[256];
    u32* end = endCommands(nn::gr::makeDefaultShaderPrologueCommand(commands), commands);
    s32 stateNum = countWords(commands, end);
    u32* vertexReset = end;
    end = endCommands(writeVertexReset(vertexReset), vertexReset);
    s32 vertexResetNum = countWords(vertexReset, end);

    s32 size = stateNum * sizeof(u32) + vertexResetNum * sizeof(u32);
    u8* vram = (u8*)sGfxMemoryMgr->allocateVram(size, 16, 2);
    u8* memory = vram;
    mStateCommands = takeCommands(&memory, stateNum);
    mStateCommandNum = stateNum;
    mVertexResetCommands = takeCommands(&memory, vertexResetNum);
    mVertexResetCommandNum = vertexResetNum;
    ModelResourceMgr::copyToVram(commands, vram, size);

    {
        // Fading models: only where they are the nearest, mixed by the constant alpha.
        nn::gr::RenderState state;
        state.mIsBlendEnabled = true;
        state.mBlendEquationRgb = 0;
        state.mBlendEquationAlpha = 0;
        state.mBlendSourceRgb = 12;
        state.mBlendDestinationRgb = 13;
        state.mBlendSourceAlpha = 0;
        state.mBlendDestinationAlpha = 0;
        state.mDepthTest.mIsEnabled = true;
        state.mDepthTest.mIsWriting = false;
        state.mDepthTest.mFunction = 2;
        end = writeBlend(&state, commands, false);
        end = writeDepthTest(&state.mDepthTest, end, true);
        end = endCommands(alignCommands(end, commands), commands);
        mBlendCommandNum = countWords(commands, end);
        mBlendCommands = copyCommands(commands, mBlendCommandNum);
        mBlendColorCommand = &mBlendCommands[6];
    }
    {
        // Their depth first, without colors.
        nn::gr::RenderState state;
        state.mDepthTest.mIsEnabled = true;
        state.mDepthTest.mIsWriting = true;
        state.mDepthTest.mFunction = 4;
        state.mColorMask = 0;
        end = writeDepthTest(&state.mDepthTest, commands, true);
        end = endCommands(alignCommands(end, commands), commands);
        mDepthCommandNum = countWords(commands, end);
        mDepthCommands = copyCommands(commands, mDepthCommandNum);
    }

    mUraTextures[0] = NULL;
    mUraTextures[1] = NULL;
    mCullingThread->start();
    mCullingThread->mIsEnabled = false;
    sead::DynamicCast<AppFramework>(sSceneMgr->mFramework)->mCmdlistDoneCallback = (CmdlistDoneCallback*)&mCmdlistDelegate;
}
