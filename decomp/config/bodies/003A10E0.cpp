void setup2DDraw(RenderViewport* viewport)
{
    sead::PrimitiveRenderer* renderer = sPrimitiveRenderer;
    sead::OrthoProjection projection(viewport, 0.0f, 1.0f);
    sead::OrthoCamera camera(&projection);
    camera.doUpdateMatrix(&camera.mMatrix);
    viewport->apply();
    renderer->setProjection(projection);
    renderer->setCamera(camera);
    renderer->setModelMatrix(&sIdentityMatrix);
}
