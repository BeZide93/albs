void sead::PrimitiveRenderer::drawTexturedQuad(sead::DirectTextureCtr* texture, sead::QuadArg* arg, sead::UVArg* uv)
{
    sead::Vector3f turnedSize;
    sead::Vector3f size;
    sead::Matrix34f quadMatrix;
    sead::Matrix34f matrix;
    sead::Vector3f rotation;
    f32 x = arg->mSize.x;
    f32 y = arg->mSize.y;
    if (!arg->mIsHorizontal) {
        size.y = y;
        size.x = x;
        size.z = 1.0f;
        makeScaleTranslationMatrix(&quadMatrix, &size, &arg->mCenter);
    } else {
        turnedSize.x = y;
        turnedSize.y = x;
        turnedSize.z = 1.0f;
        rotation.x = 0.0f;
        rotation.y = 0.0f;
        rotation.z = 1.5707964f;
        makeSrtMatrix(&quadMatrix, &turnedSize, &rotation, &arg->mCenter);
    }
    multiplyMatrix(&matrix, &mModelMatrix, &quadMatrix);
    sead::PrimitiveRendererCtr* renderer = mRenderer;
    renderer->drawTexturedQuadImpl(matrix, texture, arg->mColor0, arg->mColor1, uv->mMin, (&uv->mMin)[1]);
}
