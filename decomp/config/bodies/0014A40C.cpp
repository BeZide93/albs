void FaderMgr::draw(FaderDrawInfo* info)
{
    s32 v = 0;
    LayoutMgr* sLayoutMgr2 = sLayoutMgr;
    if (sLayoutMgr2) {
        if (info->mScreen == 2) {
            sLayoutMgr2->drawBottomOverlay();
        } else {
            sLayoutMgr2->drawTopOverlay();
        }
    }
    for (s32 i = 0; (u32)i < 0xF; i++) {
        if (mFaders[i]->mFadeState != 0) {
            if (v == 0) {
                RenderViewport* viewport = info->mViewport;
                sead::PrimitiveRenderer* sPrimitiveRenderer2 = sPrimitiveRenderer;
                sPrimitiveRenderer2->setViewport(viewport);
                sead::OrthoProjection orthoProjection(viewport, 0.0f, 1.0f);
                sPrimitiveRenderer2->setProjection(orthoProjection);
                sead::OrthoCamera orthoCamera(&orthoProjection);
                sPrimitiveRenderer2->setCamera(orthoCamera);
                sPrimitiveRenderer2->setModelMatrix(&sIdentityMatrix);
                sead::Graphics* sGraphics2 = sGraphics;
                sGraphics2->setDepthTestEnableImpl(false);
                sGraphics2->setDepthWriteEnableImpl(true);
                sead::Graphics* sGraphics3 = sGraphics;
                sGraphics3->setBlendEnableImpl(true);
                v = 1;
            }
            sead::FaderTaskBase* faders = mFaders[i];
            vcall<void>(faders, 0x6C, (s32)info);
        }
    }
    if (v == 0) return;
    sead::Graphics* sGraphics4 = sGraphics;
    sGraphics4->setDepthTestEnableImpl(true);
    sGraphics4->setDepthWriteEnableImpl(true);
}
