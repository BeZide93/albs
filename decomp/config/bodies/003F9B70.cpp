static void initCamera(RenderEnvironmentCamera* camera)
{
    if (camera == NULL) return;
    camera->mFlags = 0;
    camera->mProjectionKind = 0;
    nn::math::MTX34Copy(&camera->mProjection, nn::math::MTX34Identity());
    nn::math::MTX34Copy(&camera->mView, nn::math::MTX34Identity());
    camera->mNear = 0.0f;
    camera->mFar = 0.0f;
}

static u32* writeRenderState(nn::gr::RenderState* state, u32* commands)
{
    commands = writeCullMode(&state->mCullingTest, commands, false);
    commands = writeBlend(state, commands, false);
    commands = writeLogicOp(&state->mLogicOp, commands, false);
    commands = writeShadowMap(&state->mShadowMap, commands, false, true);
    commands = writeAlphaTest(&state->mAlphaTest, commands, false);
    commands = writeStencilTest(&state->mStencilTest, commands, false);
    commands = writeDepthTest(&state->mDepthTest, commands, false);
    return writeBufferAccess(&state->mFrameBufferAccess, commands, true);
}

void RenderEnvironment::initialize(void* buffer, RenderEnvironmentArg* arg)
{
    u8* next = (u8*)buffer;
    if (arg->mHasLightCommands) {
        // Behind the commands of two buffers for both eyes, their ranges and the lights.
        s32 commandSize = arg->mLightSetNum * 0xD0 + ((arg->mExtraCommandSize + 15) & ~15);
        next += commandSize * 4 + arg->mLightSetNum * (2 * sizeof(LightCommandRange) + 8 * sizeof(RecordedLight));
        mLightCommands = new (next) LightCommands;
        next += sizeof(LightCommands);
        mLightCommands->initialize(buffer, arg->mLightSetNum, arg->mExtraCommandSize, arg->mIsRightEye);
    }

    u32 cameraSize = (arg->mCameraNum + 1) * sizeof(RenderEnvironmentCamera);
    mCameras = (RenderEnvironmentCamera*)next;
    mCameraNum = cameraSize / sizeof(RenderEnvironmentCamera);
    for (u32 i = 0; i < (u32)mCameraNum; i++) initCamera(&mCameras[i]);
    next += cameraSize;

    u32 lightSetSize = arg->mLightSetNum * sizeof(RenderLightSet);
    mLightSets = (RenderLightSet*)next;
    mLightSetNum = lightSetSize / sizeof(RenderLightSet);
    for (u32 i = 0; i < (u32)mLightSetNum; i++) new (&mLightSets[i]) RenderLightSet;
    next += lightSetSize;

    u32 fogSize = arg->mFogNum * sizeof(RenderFog);
    mFogs = (RenderFog*)next;
    mFogNum = fogSize / sizeof(RenderFog);
    for (u32 i = 0; i < (u32)mFogNum; i++) new (&mFogs[i]) RenderFog;
    next += fogSize;

    if (arg->mHasDefaults) {
        mDefaults = new (next) RenderDefaults;

        u32* commands = (u32*)((s32)(mDefaults + 1) + 15 & ~15);
        u32* end = nn::gr::makeDisableTextureCommand(commands, true);
        end = nn::gr::FragmentLight::makeDisableCommand(end, true);
        nn::gr::Combiner combiner;
        combiner.mUnits[5].mRgbSources[0] = 0;
        combiner.mUnits[5].mAlphaSources[0] = 0;
        end = combiner.makeCommand(end);
        nn::gr::RenderState renderState;
        renderState.mCullingTest.mIsEnabled = false;
        if (arg->mIsBlendEnabled) renderState.mIsBlendEnabled = true;
        end = writeRenderState(&renderState, end);

        // The jump at the end, two words, has to end at a multiple of four words.
        while ((end - commands + 2) % 4 != 0) *end++ = 0;
        end = writeCommandJump(end, true);
        mDefaults->mCommands = commands;
        mDefaults->mCommandNum = end - commands;
    }
}
