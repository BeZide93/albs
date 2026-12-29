enum { cTriangleNumMax = 90, cIndexNum = cTriangleNumMax * 3 };
enum { cAttribute_Position = 0, cAttribute_Normal = 1, cAttribute_TexCoord = 4 };
enum { cDataType_Vector2f = 7, cDataType_Vector3f = 11 };
enum { cRegister_VertexNum = 0x228, cRegister_BoolUniforms = 0x2B0 };

static inline void setAttribute(nn::gr::BindSymbol* symbol, u8 attribute)
{
    symbol->mStart = attribute;
    symbol->mEnd = attribute;
}

// The shader's vectors 6 to 8, and its switches.
static u32* writeUniforms(u32* command)
{
    *command++ = 0x80000006;
    *command++ = 0x804F02C0;
    for (s32 i = 0; i < 4; i++) *command++ = 0;

    if ((sDynamicMeshUniformsGuard & 1) == 0 && __cxa_guard_acquire(&sDynamicMeshUniformsGuard) != 0) {
        sDynamicMeshUniforms[0].x = 1.0f;
        sDynamicMeshUniforms[0].y = 1.0f;
        sDynamicMeshUniforms[0].z = 0.0f;
        sDynamicMeshUniforms[0].w = 0.0f;
        sDynamicMeshUniforms[1].x = 1.0f;
        sDynamicMeshUniforms[1].y = 0.0f;
        sDynamicMeshUniforms[1].z = 0.0f;
        sDynamicMeshUniforms[1].w = 0.0f;
    }
    *command++ = 0x80000007;
    *command++ = 0x000F02C0;
    *command++ = (u32&)sDynamicMeshUniforms[0].w;
    *command++ = 0x007F02C1;
    *command++ = (u32&)sDynamicMeshUniforms[0].z;
    *command++ = (u32&)sDynamicMeshUniforms[0].y;
    *command++ = (u32&)sDynamicMeshUniforms[0].x;
    *command++ = (u32&)sDynamicMeshUniforms[1].w;
    *command++ = (u32&)sDynamicMeshUniforms[1].z;
    *command++ = (u32&)sDynamicMeshUniforms[1].y;
    *command++ = (u32&)sDynamicMeshUniforms[1].x;
    *command++ = 0;

    *command++ = 0x7FFF0000;
    *command++ = 0x000F02B0;
    return command;
}

// Turns the vertices' attributes off again.
static u32* writeDisableCommands(u32* command, const nn::gr::Vertex& vertex)
{
    for (s32 i = 0; i < 12; i++) {
        *command++ = 0;
        if (vertex.mInterleaveInfos[i].mAddress == 0) {
            *command++ = 0x000F0205 + i * 3;
        } else {
            *command++ = 0x802F0203 + i * 3;
            *command++ = 0;
            *command++ = 0;
        }
        if (vertex.mConstAttributes[i].mDimension != 0) {
            *command++ = i;
            *command++ = 0x803F0232;
            for (s32 j = 0; j < 4; j++) *command++ = 0;
        }
    }
    return command;
}

DynamicMeshModel::DynamicMeshModel()
    : mMesh(new DynamicMesh()),
      mCurrentBuffer(0),
      mIndexNum(0),
      mIndices(NULL)
{
    sead::Heap* const cUnchanged = (sead::Heap*)1;

    mMeshMatrix = sIdentityMatrix;
    mFlags |= 0x90000;

    sead::Heap* heap = sGameResourceMgr->mCurrentHeap;
    sead::Heap* previousHeap = heap != NULL ? sHeapMgr->setCurrentHeap(heap) : cUnchanged;

    u16* indices = new (heap, 16) u16[cIndexNum];
    if (indices != NULL) {
        mIndices = indices;
        mIndexNum = cIndexNum;
    }
    for (s32 i = 0; i < cIndexNum; i++) mIndices[i < mIndexNum ? i : 0] = i;
    mIndexStream.mCount = 0;
    mIndexStream.mIsByte = false;
    mIndexStream.mAddress = nngxGetPhysicalAddr(mIndices);

    for (s32 i = 0; i < 2; i++) {
        DynamicMeshBuffer* buffer = &mBuffers[i];
        DynamicMeshTriangle* triangles = new (heap, 16) DynamicMeshTriangle[cTriangleNumMax];
        if (triangles != NULL) {
            buffer->mTriangles = triangles;
            buffer->mTriangleNumMax = cTriangleNumMax;
        }
        DynamicMeshTriangle* normals = new (heap, 16) DynamicMeshTriangle[cTriangleNumMax];
        if (normals != NULL) {
            buffer->mNormals = normals;
            buffer->mNormalNumMax = cTriangleNumMax;
        }
        DynamicMeshTexCoords* texCoords = new (heap, 16) DynamicMeshTexCoords[cTriangleNumMax];
        if (texCoords != NULL) {
            buffer->mTexCoords = texCoords;
            buffer->mTexCoordNumMax = cTriangleNumMax;
        }

        nn::gr::BindSymbol symbol(cShaderType_Vertex, cSymbolType_Input);
        nn::gr::Vertex vertex;
        setAttribute(&symbol, cAttribute_Position);
        vertex.enableAttribute(symbol, nngxGetPhysicalAddr(buffer->mTriangles), cDataType_Vector3f);
        setAttribute(&symbol, cAttribute_TexCoord);
        vertex.enableAttribute(symbol, nngxGetPhysicalAddr(buffer->mTexCoords), cDataType_Vector2f);
        setAttribute(&symbol, cAttribute_Normal);
        vertex.enableAttribute(symbol, nngxGetPhysicalAddr(buffer->mNormals), cDataType_Vector3f);
        if (vertex.mCommandSize == 0) vertex.mCommandSize = vertex.makeFullCommand(vertex.mCommand) - vertex.mCommand;

        // Put together here first; its size is known only afterwards.
        u32 commands[512];
        memcpy(commands, vertex.mCommand, vertex.mCommandSize * sizeof(u32));
        u32* command = writeUniforms(&commands[vertex.mCommandSize]);
        command = vertex.makeDrawCommand(command, mIndexStream);
        command = writeDisableCommands(command, vertex);
        while ((command - commands + 2) % 4 != 0) *command++ = 0;
        buffer->mCommandNum = writeCommandJump(command, true) - commands;
        buffer->mCommands = (u32*)new (heap, 16) u8[buffer->mCommandNum * sizeof(u32)];
        memcpy(buffer->mCommands, commands, buffer->mCommandNum * sizeof(u32));

        // The words that change with each frame.
        CommandReader reader;
        reader.mStart = buffer->mCommands;
        reader.mNum = buffer->mCommandNum;
        reader.mCurrent = buffer->mCommands;
        for (reader.next(); reader.mIsValid; reader.next()) {
            if (reader.mRegister == cRegister_BoolUniforms) buffer->mBoolUniforms = reader.mValue;
            if (reader.mRegister == cRegister_VertexNum) {
                buffer->mVertexNum = reader.mValue;
                break;
            }
        }
    }

    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);
    mMesh->set(mBuffers[0].mTriangles, mBuffers[0].mNormals, mBuffers[0].mTexCoords, cTriangleNumMax, 0);
}
