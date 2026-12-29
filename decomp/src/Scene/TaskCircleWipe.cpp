#include "Scene/TaskCircleWipe.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/Graphics.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/OrthoCamera.hpp"
#include "Gfx/OrthoProjection.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/PrimitiveRendererDestructor.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/Viewport.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/FaderTaskBase.hpp"
#include "Library/FallbackFont.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Menu/StringIterator.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Scene/FaderBase.hpp"
#include "System/SafeString.hpp"
#include "System/TaskClassId.hpp"
#include "Types.hpp"

void TaskCircleWipe::drawFade(FaderDrawInfo* info)
{
    if (mRate == 1.0f || info->mScreen == 2) {
        sead::Color4f color;
        color.r = 0.0f;
        color.g = 0.0f;
        color.b = 0.0f;
        color.a = mRate;
        drawFill(info->mViewport, &color);
        return;
    }
    f32 closeRate = 1.0f;
    if (mRate * 2.0f < closeRate) closeRate = mRate * 2.0f;
    sead::Graphics* graphics = sGraphics;
    sead::PrimitiveRenderer* renderer = sPrimitiveRenderer;

    // a ball around the player marks what stays visible
    graphics->setStencilTestEnableImpl(true);
    graphics->setDepthTestEnableImpl(false);
    graphics->setDepthWriteEnableImpl(false);
    graphics->setColorMaskImpl(false, false, false, false);
    sead::Vector3f position = *sPlayerMgr->mPlayerPosition;
    sead::Color4f sphereColor;
    sphereColor.r = 1.0f;
    sphereColor.g = 1.0f;
    sphereColor.b = 1.0f;
    sphereColor.a = 1.0f;
    graphics->setStencilTestFuncImpl(1, 128, 128);
    graphics->setStencilTestOpImpl(0, 2, 2);
    sead::Matrix34f matrix;
    makeIdentity(&matrix);
    scaleMatrix(&matrix, (1.0f - closeRate) * 15.0f);
    matrix.m[0][3] = position.x;
    matrix.m[1][3] = position.y + 1.0f;
    matrix.m[2][3] = position.z;
    renderer->setModelMatrix(&matrix);
    renderer->setProjection(*sWorldRenderer->mProjection);
    renderer->setCamera(*sWorldRenderer->mViewCamera);
    renderer->begin();
    renderer->drawSphere8x16(&sphereColor, &sphereColor);
    renderer->end();
    graphics->setColorMaskImpl(true, true, true, true);

    // and everything else gets black
    sead::OrthoProjection projection;
    sead::OrthoCamera camera;
    renderer->setProjection(projection);
    renderer->setCamera(camera);
    renderer->setModelMatrix(&sIdentityMatrix);
    sead::Color4f black;
    black.r = 0.0f;
    black.g = 0.0f;
    black.b = 0.0f;
    black.a = 1.0f;
    sGraphics->setStencilTestFuncImpl(3, 128, 128);
    sGraphics->setStencilTestOpImpl(0, 0, 0);
    renderer->begin();
    sead::QuadArg quad;
    quad.mColor0 = sWhite;
    quad.mColor1 = sWhite;
    quad.mIsHorizontal = false;
    quad.mCenter.x = 0.0f;
    quad.mCenter.y = 0.0f;
    quad.mCenter.z = 0.0f;
    quad.mSize.x = 1.0f;
    quad.mSize.y = 1.0f;
    quad.setColorVertical(&black, &black);
    renderer->drawQuad(&quad);
    renderer->end();
    graphics->setDepthTestEnableImpl(true);
    graphics->setDepthWriteEnableImpl(true);
    graphics->setStencilTestEnableImpl(false);
}

TaskCircleWipe::TaskCircleWipe(sead::TaskConstructArg* arg)
    : FaderBase(arg, ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("TaskCircleWipe"))->cstr())
{

}

TaskCircleWipe::~TaskCircleWipe()
{

}

void TaskCircleWipe::startFade()
{
    setFadeFrames(0x28, 2, 0x1E);
}

void sead::PrimitiveRenderer::drawSphere8x16(sead::Color4f* color0, sead::Color4f* color1)
{
    sead::PrimitiveRendererCtr* renderer = mRenderer;
    renderer->drawSphere8x16Impl(mModelMatrix, *color0, *color1);
}

sead::Matrix34f* sead::PrimitiveRenderer::setModelMatrix(sead::Matrix34f* matrix)
{
    copyMatrix(&mModelMatrix, matrix);
    return &mModelMatrix;
}
