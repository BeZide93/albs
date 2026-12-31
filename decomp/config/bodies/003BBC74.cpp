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
