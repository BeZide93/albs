namespace {

void initToken(sead::TokenIterator* token, sead::SafeString* string, s32 index, const char* delimiter)
{
    token->mString = string;
    token->mIndex = index;
    token->mDelimiter = delimiter;
}

bool contains(const sead::SafeString& string, char letter)
{
    const char* top = string.cstr();
    for (s32 i = 0; i <= sead::SafeString::cMaximumLength && top[i] != '\0'; i++) {
        if (top[i] == letter) return true;
    }
    return false;
}

void forwardToken(sead::TokenIterator* token)
{
    s32 index = token->mIndex;
    s32 length = token->mString->calcLength();
    if (index < 0 || length < index) return;
    while (token->mString->mStringTop[index] != '\0' && !contains(token->mDelimiter, token->mString->mStringTop[index])) index++;
    token->mIndex = index + 1;
}

const char* getPart(const sead::SafeString& string, s32 start)
{
    s32 length = string.calcLength();
    return start < 0 || length < start ? sEmptyString.mStringTop : &string.mStringTop[start];
}

void getToken(const sead::TokenIterator& token, sead::BufferedSafeString* out)
{
    sead::TokenIterator next = token;
    forwardToken(&next);
    s32 length = next.mIndex - token.mIndex - 1;
    sead::SafeString part = getPart(*token.mString, token.mIndex);
    if (length < 0) length = part.calcLength();
    if (length >= out->bufferSize()) length = out->bufferSize() - 1;
    memcpy(out->buffer(), part.cstr(), length);
    out->buffer()[length] = '\0';
}

enum { cAnimFrame_Loop = -2, cAnimFrame_Once = -1 };

// At a frame of its own the animation stands still.
void startAnim(Animator* animator, s32 frame)
{
    AnimRequest request(0, 10, false);
    animator->play(&request);
    if (frame == cAnimFrame_Loop) {
        animator->setFrame(0.0f, 1.0f);
        animator->mTracks[0].mIsLoop = true;
    } else if (frame == cAnimFrame_Once) {
        animator->setFrame(0.0f, 1.0f);
        animator->mTracks[0].mIsLoop = false;
    } else if (frame >= 0) {
        animator->setFrame(frame, 0.0f);
        animator->mTracks[0].mIsLoop = false;
    }
}

} // namespace

void GetItemModel::load()
{
    sead::SafeString path = mParam->mModelName;
    if (path.mStringTop[0] == '\0') return;

    // The last part of the path is the name of the file.
    sead::FixedSafeString<64> name;
    sead::TokenIterator token;
    sead::TokenIterator end;
    initToken(&token, &path, 0, "/");
    initToken(&end, &path, path.calcLength() + 1, "/");
    for (; token.mIndex != end.mIndex; forwardToken(&token)) getToken(token, &name);
    sead::FixedSafeString<128> filePath("GetItem/");
    filePath.append(name, -1);

    ModelLoadArg loadArg;
    loadArg.mArchive = -1;
    loadArg.mCopiesData = true;
    loadArg.mIsUnlisted = true;
    loadArg.mName = filePath.mStringTop;
    loadArg.mHeap = sGameResourceMgr->resetGetItemHeap();
    ModelResource* resource = sModelResourceMgr->load(&loadArg);

    ModelCreateArg createArg;
    createArg.mModelData = (ModelData*)resource->mModels.at(0);
    createArg.mSource = NULL;
    createArg.mFlags = 1;
    createArg.mModelKind = 1;
    createArg.unk1D = 0;
    createArg.mMaterialHeap = NULL;
    createArg.mCommandHeap = NULL;
    createArg.unk28 = 0;
    createArg.unk2C = 0;
    createArg.mSkeletonState = NULL;
    createArg.mMaterialStates = NULL;
    createArg.mSharesMaterials = true;
    createArg.unk39 = 0xC4;
    mModel = createActorModel(&createArg);

    if (mParam->mSkeletalAnimName.mStringTop[0] != '\0') {
        mSkeletalAnimator = new Animator(1, mParam->mSkeletalAnimName.cstr(), 1);
        mSkeletalAnimator->loadResource_00169688(0, mParam->mSkeletalAnimName.cstr(), resource);
        mSkeletalAnimator->createBuffers(-1, -1, NULL);
        startAnim(mSkeletalAnimator, mParam->mSkeletalAnimFrame);
    }
    for (s32 i = 0; i < 2; i++) {
        if (mParam->mMaterialAnimNames[i].mStringTop[0] == '\0') continue;
        mMaterialAnimators[i] = new Animator(1, mParam->mMaterialAnimNames[i].cstr(), 1);
        mMaterialAnimators[i]->loadResource(0, mParam->mMaterialAnimNames[i].cstr(), resource);
        mMaterialAnimators[i]->createBuffers(-1, -1, NULL);
        startAnim(mMaterialAnimators[i], mParam->mMaterialAnimFrames[i]);
    }

    LightSlot* slot = sLightMgr->mCommonTransition.mSlots[0];
    u16 lightSet = slot != NULL ? slot->mIndex : 0;
    mModel->setLightSet(lightSet, true, false);
    sLightMgr->mEnvironment.mLightSets[lightSet].mFlags |= 1;
    if (mModel != NULL) {
        mWobbleAngle = 0;
        mWobble = 0.6f;
    }
    updateModel();
    mModel->setVisible(false);
}
