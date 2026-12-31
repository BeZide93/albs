void AppFramework::initializeGraphics(sead::Heap* heap, const sead::Vector2f& topSize, const sead::Vector2f& bottomSize)
{
    sead::Vector2f vector2;
    sead::Vector2f vector;
    f32 y;
    f32 x;
    sead::DefaultGfxMemoryMgrCtr* gfxMemoryMgr = mGfxMemoryMgr;
    if (!gfxMemoryMgr) {
        sead::ExpHeap* expHeap = sead::ExpHeap::tryCreate(mGfxMemoryMgrHeapSize, sead::SafeString("sead::DefaultGfxMemoryMgrCtr"), heap, 1, false);
        sead::DefaultGfxMemoryMgrCtr* memoryMgr = new (expHeap, 4) sead::DefaultGfxMemoryMgrCtr(expHeap);
        field<u8>(memoryMgr, 0x4) = 1;
        setGraphicsMemoryMgr(memoryMgr);
        field<u8>(memoryMgr, 0x4) = 0;
    } else {
        gfxMemoryMgr->mIsInitializing = true;
        setGraphicsMemoryMgr(mGfxMemoryMgr);
        mGfxMemoryMgr->mIsInitializing = false;
    }
    s32 i = 0;
    mResumeCmdlist = createCmdlist(128, 8);
    do {
        s32 v9 = (s32)((u8*)this + i * 4);
        i++;
        field<s32>(v9, 0x128) = createCmdlist(mCmdlistBufferSize, mMaxCmdlistRequests);
    } while (i < 2);
    for (s32 j = 0; j < 2; j++) {
        nngxBindCmdlist(mCmdlists[j]);
        nngxSetCmdlistCallback((void*)&::onCmdlistDone);
        nngxEnableCmdlistCallback(-1);
    }
    nngxBindCmdlist(mCmdlists[0]);
    s32 v17 = mDisplayBufferFormat;
    s32 v18 = mTopBufferWidth;
    s32 v19 = mTopBufferHeight;
    nngxGenDisplaybuffers(3, &mTopTripleBuffers[0]);
    nngxActiveDisplay(cGxDisplay_Upper);
    for (s32 k = 0; (u32)k < 3; k++) {
        nngxBindDisplaybuffer(mTopTripleBuffers[k]);
        nngxDisplaybufferStorage(v17, v18, v19, (GxMemoryArea)sTopDisplayBufferAreas[k]);
    }
    s32 v28 = mDisplayBufferFormat;
    s32 v29 = mTopBufferWidth;
    s32 v30 = mTopBufferHeight;
    nngxGenDisplaybuffers(3, &mTopRightDisplayBuffers[0]);
    nngxActiveDisplay(cGxDisplay_UpperRight);
    for (s32 m = 0; (u32)m < 3; m++) {
        nngxBindDisplaybuffer(mTopRightDisplayBuffers[m]);
        nngxDisplaybufferStorage(v28, v29, v30, (GxMemoryArea)sTopRightDisplayBufferAreas[m]);
    }
    s32 v39 = mDisplayBufferFormat;
    s32 v40 = mBottomBufferWidth;
    s32 v41 = mBottomBufferHeight;
    nngxGenDisplaybuffers(3, &mBottomTripleBuffers[0]);
    nngxActiveDisplay(cGxDisplay_Lower);
    for (s32 n = 0; (u32)n < 3; n++) {
        nngxBindDisplaybuffer(mBottomTripleBuffers[n]);
        nngxDisplaybufferStorage(v39, v40, v41, (GxMemoryArea)sBottomDisplayBufferAreas[n]);
    }
    s32 topBufferWidth = mTopBufferWidth;
    s32 width = mBottomBufferWidth;
    s32 height = mTopBufferHeight;
    if (topBufferWidth > width) width = topBufferWidth;
    s32 bottomHeight = mBottomBufferHeight;
    if (height <= bottomHeight) height = bottomHeight;
    mRenderBuffer.allocate(width, height, cGxMemoryArea_VramA, 3, cGxMemoryArea_VramB, 3);
    void* p3 = operator new(0x64, heap, 4);
    void* p4 = p3;
    if (p4) {
        y = topSize.y;
        vector.y = topSize.x;
        vector.x = y;
        new (p4) sead::FrameBufferCtr(&mRenderBuffer, &vector, p4, (f32)mTopX, (f32)mTopY, 240.0f, 400.0f);
        p3 = p4;
    }
    mTopFrameBuffer = (sead::FrameBuffer*)p3;
    void* p6 = operator new(0x64, heap, 4);
    void* p7 = p6;
    if (p7) {
        f32 y2 = bottomSize.y;
        vector2.y = bottomSize.x;
        vector2.x = y2;
        new (p7) sead::FrameBufferCtr(&mRenderBuffer, &vector2, p7, (f32)mBottomX, (f32)mBottomY, 240.0f, 320.0f);
        p6 = p7;
    }
    mBottomFrameBuffer = (sead::FrameBuffer*)p6;
    mTopFrameBuffer->bind();
    sead::GraphicsCtr* graphics = new (heap, 4) sead::GraphicsCtr();
    sGraphics = (sead::Graphics*)graphics;
    ((sead::Graphics*)graphics)->initialize();
    s32 screen = 0;
    s32 v63 = screen;
    do {
        CommandBuffer* commandBuffer = &mFrameBufferCommands[safeIndex(screen, 2)];
        void* buffer = operator new[](128, heap, 4);
        if (buffer) {
            commandBuffer->mCommands = (s32*)buffer;
            commandBuffer->mMax = 32;
            commandBuffer->mNum = v63;
        }
        screen++;
    } while (screen < 2);
    s32* commands = mFrameBufferCommands[0].mCommands;
    s32 topCommandNum = mTopFrameBuffer->unk1C.makeBindCommands((s32)commands, 7, true) - (s32)commands >> 2;
    if ((u32)mFrameBufferCommands[0].mMax >= (u32)topCommandNum) mFrameBufferCommands[0].mNum = topCommandNum;
    s32* commands2 = mFrameBufferCommands[1].mCommands;
    s32 bottomCommandNum = mBottomFrameBuffer->unk1C.makeBindCommands((s32)commands2, 7, true) - (s32)commands2 >> 2;
    if ((u32)mFrameBufferCommands[1].mMax >= (u32)bottomCommandNum) mFrameBufferCommands[1].mNum = bottomCommandNum;
}
