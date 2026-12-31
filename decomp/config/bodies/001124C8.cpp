static nw::eft::Primitive* findPrimitive(const nw::eft::ResEmitterSet& emitterSet, s32 index)
{
    for (u32 i = 0; i < (u32)emitterSet.mPrimitiveNum; i++) {
        if (emitterSet.mPrimitives[i] != NULL && i == index) return emitterSet.mPrimitives[i];
    }
    return NULL;
}

static nn::gr::BindSymbol attributeSymbol(u8 index)
{
    nn::gr::BindSymbol symbol;
    symbol.mShaderType = 0;
    symbol.mSymbolType = 1;
    symbol.mStart = index;
    symbol.mEnd = index;
    symbol.mName = NULL;
    return symbol;
}

// Makes the commands that draw a particle or a child (kind 1) as a model.
static void makePrimitiveCommands(nw::eft::EmitterInstance* emitter, s32 kind)
{
    nw::eft::Primitive* primitive = emitter->mPrimitives[kind];
    nn::gr::Vertex& vertex = primitive->mVertex;
    if (primitive->mUsedPositions != NULL) vertex.enableAttribute(attributeSymbol(0), nngxGetPhysicalAddr(primitive->mUsedPositions), 11);
    if (primitive->mUsedColors != NULL) {
        vertex.enableAttribute(attributeSymbol(2), nngxGetPhysicalAddr(primitive->mUsedColors), 15);
    } else {
        const sead::Vector4f white = { 1.0f, 1.0f, 1.0f, 1.0f };
        vertex.enableAttribute(attributeSymbol(2), 4, white);
    }
    if (primitive->mUsedTexCoords != NULL) vertex.enableAttribute(attributeSymbol(1), nngxGetPhysicalAddr(primitive->mUsedTexCoords), 7);
    if (primitive->mUsedIndices != NULL) {
        primitive->mIndexStream.mAddress = nngxGetPhysicalAddr(primitive->mUsedIndices);
        primitive->mIndexStream.mIsByte = false;
        primitive->mIndexStream.mCount = primitive->mIndexNum;
    }

    u32 commands[630];
    memset(commands, 0, sizeof(commands));
    if (vertex.mCommandSize == 0) vertex.mCommandSize = vertex.makeFullCommand(vertex.mCommand) - vertex.mCommand;
    const s32 vertexCommandNum = vertex.mCommandSize;
    memcpy(commands, vertex.mCommand, vertexCommandNum * sizeof(u32));
    const s32 commandNum = vertex.makeDrawCommand(&commands[vertexCommandNum], primitive->mIndexStream) - commands;
    emitter->mCommands.allocate(commandNum, kind);
    emitter->mCommands.copyFrom(commands, commandNum, kind);
}

void nw::eft::System::initializeEmitter(nw::eft::EmitterInstance* emitter, nw::eft::EmitterData* data, s32 resourceId, s32 emitterSetId, u32 seed, bool keepsCreateId)
{
    // -1: all emitters of the set begin with the same number, 0: each with one of its own.
    sead::Random* random = nw::eft::getRandom();
    u32 start = data->mRandomSeed;
    if (start == -1) {
        start = seed;
    } else if (start == 0) {
        start = random->getU32();
    }
    emitter->mVelocityRandomIndex = start;
    emitter->mPositionRandomIndex = start >> 16;
    emitter->mRandom = start;
    if (!keepsCreateId) emitter->mCreateId = mCreateId;

    emitter->init(data);
    emitter->mCalc = (emitter->mData->mFlags & 0x400000) != 0 ? mCompactEmitterCalc : mEmitterCalcs[emitter->mData->mType];
    emitter->mController->setFollowType(data->mFollowType);

    emitter->mShaderPrograms[0] = mResources[resourceId]->getShaderProgram(emitterSetId, emitter->mData->mShaderIndex);
    emitter->mCommands.init(mHeap);
    if (data->mDrawsParent) {
        const s32 textures = mResources[resourceId]->mEmitterSets[emitterSetId].mTextures;
        emitter->mCommands.setTexture((nw::eft::ResTexture*)&data->unk150, textures + data->mMaterialCommandsOffset + 12, 0);
    }
    nw::eft::EmitterData* ownData = emitter->mData;
    if (ownData->mType == 1 && (ownData->mChildFlags & 1) != 0) {
        emitter->mShaderPrograms[1] = mResources[resourceId]->getShaderProgram(emitterSetId, ownData->mChildShaderIndex);
        const s32 textures = mResources[resourceId]->mEmitterSets[emitterSetId].mTextures;
        emitter->mCommands.setTexture((nw::eft::ResTexture*)&ownData->unk70C, textures + ownData->mChildMaterialCommandsOffset + 8, 1);
    }
    emitter->updateResInfo();

    emitter->mPrimitives[0] = NULL;
    ownData = emitter->mData;
    if (ownData->mMeshType == 1) {
        emitter->mPrimitives[0] = findPrimitive(mResources[resourceId]->mEmitterSets[emitterSetId], ownData->mPrimitiveIndex);
        emitter->mCommands.setHasPrimitive(true, 0);
        if (emitter->mPrimitives[0] != NULL && emitter->mShaderPrograms[0] != NULL) makePrimitiveCommands(emitter, 0);
    }

    emitter->mPrimitives[1] = NULL;
    ownData = emitter->mData;
    if (ownData->mType == 1 && (ownData->mChildFlags & 1) != 0 && ownData->mChildMeshType == 1) {
        emitter->mPrimitives[1] = findPrimitive(mResources[resourceId]->mEmitterSets[emitterSetId], ownData->mChildPrimitiveIndex);
        emitter->mCommands.setHasPrimitive(true, 1);
        if (emitter->mPrimitives[1] != NULL && emitter->mShaderPrograms[1] != NULL) makePrimitiveCommands(emitter, 1);
    }
}
