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
