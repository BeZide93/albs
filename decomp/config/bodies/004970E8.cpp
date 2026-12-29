// The shader's commands, in memory that has just the size for them.
static u32* createCommand(nn::gr::Shader* shader, sead::Heap* heap, s32* outSize)
{
    sead::Heap* commandHeap = heap != NULL ? heap : sead::Heap::getCurrent();
    u32* command = (u32*)commandHeap->tryAlloc(commandHeap->getMaxAllocatableSize(4), 4);
    *outSize = shader->makeFullCommand(command) - command;
    return command;
}

void sead::PrimitiveRendererCtr::prepareFromBinaryImpl(sead::Heap* heap, void* binary)
{
    nn::gr::Shader* shader = new (heap, -0x20) nn::gr::Shader();
    shader->setupBinary(binary, 0, -1);
    shader->searchBindSymbol(&mWvpSymbol, "wvp");
    shader->searchBindSymbol(&mUserSymbol, "user");
    shader->searchBindSymbol(&mColor0Symbol, "color0");
    shader->searchBindSymbol(&mColor1Symbol, "color1");
    shader->searchBindSymbol(&mTexCoordStartSymbol, "uv_src");
    shader->searchBindSymbol(&mTexCoordSizeSymbol, "uv_size");
    shader->searchBindSymbol(&mVertexSymbol, "Vertex");
    shader->searchBindSymbol(&mTexCoordSymbol, "TexCoord0");
    shader->searchBindSymbol(&mColorRateSymbol, "ColorRate");
    mCommand = createCommand(shader, heap, &mCommandSize);
    mCommand = (u32*)(heap != NULL ? heap : sead::Heap::getCurrent())->resizeBack(mCommand, mCommandSize * sizeof(u32));

    shader->setupBinary(binary, 0, 1);
    shader->searchBindSymbol(&mLineWvpSymbol, "wvp");
    shader->searchBindSymbol(&mLineUserSymbol, "user");
    shader->searchBindSymbol(&mLineColor0Symbol, "color0");
    shader->searchBindSymbol(&mLineColor1Symbol, "color1");
    shader->searchBindSymbol(&mLineTexCoordStartSymbol, "uv_src");
    shader->searchBindSymbol(&mLineTexCoordSizeSymbol, "uv_size");
    shader->searchBindSymbol(&mLineVertexSymbol, "Vertex");
    shader->searchBindSymbol(&mLineTexCoordSymbol, "TexCoord0");
    shader->searchBindSymbol(&mLineColorRateSymbol, "ColorRate");
    shader->searchBindSymbol(&mLineWidthSymbol, "dmp_Line.width");
    mLineCommand = createCommand(shader, heap, &mLineCommandSize);
    mLineCommand = (u32*)(heap != NULL ? heap : sead::Heap::getCurrent())->resizeBack(mLineCommand, mLineCommandSize * sizeof(u32));

    allocBuffer(heap, &mQuad, 4, 6);
    {
        sead::PrimitiveVertex vertices[4];
        sead::setQuadVertex(vertices, mQuad.mIndices);
        setupBuffer(&mQuad, vertices, 4, 6);
    }

    createLine(heap);

    mBoxIndices = new (heap, 4) u16[5];
    mBoxIndices[0] = 0;
    mBoxIndices[1] = 1;
    mBoxIndices[2] = 3;
    mBoxIndices[3] = 2;
    mBoxIndices[4] = 0;
    mBoxIndexStream.mAddress = nngxGetPhysicalAddr(mBoxIndices);
    mBoxIndexStream.mCount = 5;
    mBoxIndexStream.mIsByte = 0;

    createWireCubeIndices(heap);

    allocBuffer(heap, &mCube, 8, 36);
    {
        sead::PrimitiveVertex vertices[8];
        sead::setCubeVertex(vertices, mCube.mIndices);
        setupBuffer(&mCube, vertices, 8, 36);
    }

    allocBuffer(heap, &mSphere4x8, 34, 192);
    {
        sead::PrimitiveVertex vertices[130];
        sead::setSphereVertex(vertices, mSphere4x8.mIndices, 8, 4);
        setupBuffer(&mSphere4x8, vertices, 34, 192);
    }

    allocBuffer(heap, &mSphere8x16, 130, 768);
    {
        sead::PrimitiveVertex vertices[130];
        sead::setSphereVertex(vertices, mSphere8x16.mIndices, 16, 8);
        setupBuffer(&mSphere8x16, vertices, 130, 768);
    }

    allocBuffer(heap, &mDisk16, 17, 48);
    {
        sead::PrimitiveVertex vertices[33];
        sead::setDiskVertex(vertices, mDisk16.mIndices, 16);
        setupBuffer(&mDisk16, vertices, 17, 48);
    }

    allocBuffer(heap, &mDisk32, 33, 96);
    {
        sead::PrimitiveVertex vertices[33];
        sead::setDiskVertex(vertices, mDisk32.mIndices, 32);
        setupBuffer(&mDisk32, vertices, 33, 96);
    }

    mCircle16Indices = new (heap, 4) u16[17];
    for (s32 i = 0; i < 16; i++) mCircle16Indices[i] = i;
    mCircle16Indices[16] = 0;
    mCircle16IndexStream.mAddress = nngxGetPhysicalAddr(mCircle16Indices);
    mCircle16IndexStream.mCount = 17;
    mCircle16IndexStream.mIsByte = 0;

    mCircle32Indices = new (heap, 4) u16[33];
    for (s32 i = 0; i < 32; i++) mCircle32Indices[i] = i;
    mCircle32Indices[32] = 0;
    mCircle32IndexStream.mAddress = nngxGetPhysicalAddr(mCircle32Indices);
    mCircle32IndexStream.mCount = 33;
    mCircle32IndexStream.mIsByte = 0;

    allocBuffer(heap, &mCylinder16, 34, 192);
    {
        sead::PrimitiveVertex vertices[66];
        sead::setCylinderVertex(vertices, mCylinder16.mIndices, 16);
        setupBuffer(&mCylinder16, vertices, 34, 192);
    }

    allocBuffer(heap, &mCylinder32, 66, 384);
    {
        sead::PrimitiveVertex vertices[66];
        sead::setCylinderVertex(vertices, mCylinder32.mIndices, 32);
        setupBuffer(&mCylinder32, vertices, 66, 384);
    }

    mNoTexture.mType = cTextureType_Disabled;
    mTexture.mMinFilter = cTextureFilter_Linear;
    mTexture.mMagFilter = 1;
    mTexture.mType = cTextureType_2D;
    mColorCombiner.mUnits[0].setPrimaryColor();
    mTextureCombiner.mUnits[0].setModulate();
    deleteObject(shader);
}
