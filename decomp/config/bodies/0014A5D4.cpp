void FaderMgr::setupDraw(RenderViewport* viewport)
{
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
}
