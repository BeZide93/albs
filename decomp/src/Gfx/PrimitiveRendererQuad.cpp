#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/PrimitiveRendererDestructor.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/RayPlane.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void sead::PrimitiveRenderer::drawQuad(sead::QuadArg* arg)
{
    sead::Vector3f rotation;
    sead::Matrix34f quadMatrix;
    sead::Matrix34f matrix;
    sead::Vector3f scale;
    sead::Vector3f turnedScale;
    f32 y = arg->mSize.y;
    f32 x = arg->mSize.x;
    if (!arg->mIsHorizontal) {
        scale.y = y;
        scale.x = x;
        scale.z = 1.0f;
        makeScaleTranslationMatrix(&quadMatrix, &scale, &arg->mCenter);
    } else {
        turnedScale.x = y;
        turnedScale.y = x;
        turnedScale.z = 1.0f;
        rotation.x = 0.0f;
        rotation.y = 0.0f;
        rotation.z = 1.5707964f;
        makeSrtMatrix(&quadMatrix, &turnedScale, &rotation, &arg->mCenter);
    }
    multiplyMatrix(&matrix, &mModelMatrix, &quadMatrix);
    sead::PrimitiveRendererCtr* renderer = mRenderer;
    renderer->drawQuadImpl(matrix, arg->mColor0, arg->mColor1);
}
