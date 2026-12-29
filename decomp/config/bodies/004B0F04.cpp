static void trimEnd(sead::BufferedSafeString* text)
{
    s32 last = text->calcLength() - 1;
    for (s32 i = last; i >= 0; i--) {
        s8 c = text->buffer()[i];
        if (c > ' ' && c != 0x7F) break;
        text->buffer()[i] = '\0';
    }
}

static void resetActor(DemoActor* actor)
{
    actor->mResource = NULL;
    actor->mModel = NULL;
    actor->mBaseAnimator = NULL;
    actor->mVisibilityAnimator = NULL;
    actor->mMaterialAnimator = NULL;
    actor->mNextBaseAnim = -1;
    actor->mNextBaseAnimBlend = 0;
    actor->mNextMaterialAnim = -1;
    actor->mFrontTilt = 0;
    actor->mCenterNode = -1;
    actor->mBackTilt = 0;
    actor->mIsMaterialPlaying = false;
    actor->mIsVisibilityPlaying = false;
    actor->mIsBasePlaying = false;
    actor->mShadowVolume = NULL;
    actor->mSoundSource = NULL;
    actor->mTransModel = NULL;
    actor->mTransAnimator = NULL;
    actor->mPosition.x = 0.0f;
    actor->mPosition.y = 0.0f;
    actor->mPosition.z = 0.0f;
    copyText_00689894(&actor->mEventPlayerName, "Demo", -1);
    actor->mSoundPrefix.buffer()[0] = '\0';
    actor->mTransAnimMask = 0;
    actor->mTransNode = -1;
    actor->mIsTransPlaying = false;
    actor->mFollowsTransNode = true;
    actor->mFadeStart = 1.0f;
    actor->mFadeEnd = 1.0f;
    actor->mFade = 1.0f;
    actor->mFadeFrameNum = 0;
    actor->mFadeFrame = 0;
    actor->mIsFading = false;
}

void DemoMgr::readCreate(DemoScript* script, sead::TokenIterator* token, sead::TokenIterator* end)
{
    sead::FixedSafeString<16> name;
    token->getAndForward(&name);
    if (isEqual(name, "Link")) {
        if (isEqual(script->mActorNames[15], "Link")) return;
        copyText_00689894(&script->mActorNames[15], name, -1);
    } else {
        for (s32 i = 0; i < script->mActorNum; i++) {
            if (isEqual(name, script->mActorNames[safeIndex(i, 16)])) return;
        }
        copyText_00689894(&script->mActorNames[safeIndex(script->mActorNum, 16)], name, -1);
        script->mActorNum++;
    }

    sead::FixedSafeString<64> resourceName;
    token->getAndForward(&resourceName);
    sead::FixedSafeString<24> modelName;
    token->getAndForward(&modelName);
    trimEnd(&modelName);

    bool isLink = isEqual(name, "Link");
    s32 index = script->findActor(name);
    DemoActor* actor = isLink ? &mLink : &mActorBuffer[safeIndex(index, 15)];
    resetActor(actor);
    actor->loadModel(resourceName);
    if (!actor->mResource || !actor->createModel(modelName) || !actor->createTransModel(mResource)) return;

    if (isLink) {
        mActors[15] = actor;
    } else {
        mActors[safeIndex(mActorNum, 16)] = actor;
        mActorNum++;
    }
    if (end->mIndex <= token->mIndex) return;

    sead::FixedSafeString<16> shapeName;
    token->getAndForward(&shapeName);
    if (shapeName.mStringTop[0] == '\0') return;
    s32 shape;
    if (isEqual(shapeName, "Cone")) {
        shape = 0;
    } else if (isEqual(shapeName, "Pyramid")) {
        shape = 1;
    } else if (isEqual(shapeName, "Cube")) {
        shape = 2;
    } else if (isEqual(shapeName, "Cylinder")) {
        shape = 3;
    } else {
        return;
    }

    sead::FixedSafeString<16> value;
    sead::Vector3f size;
    token->getAndForward(&value);
    parseF32(&size.x, value);
    token->getAndForward(&value);
    parseF32(&size.y, value);
    token->getAndForward(&value);
    parseF32(&size.z, value);
    actor->createShadowVolume(shape, &size);
}
