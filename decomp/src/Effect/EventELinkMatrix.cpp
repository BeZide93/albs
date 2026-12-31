#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/ObjMediumThunder.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void xlink::EventELink::setMatrix(sead::Matrix34f* matrix, f32 scale)
{
    sead::Vector3f offset;
    sead::Vector3f scales;
    sead::Vector3f scaledOffset;
    sead::Matrix34f localMatrix;
    sead::Matrix34f worldMatrix;
    xlink::ResAssetELink* asset = mAsset;
    if (asset) {
        f32 assetScale = asset->mScale * scale;
        scales.x = assetScale;
        scales.y = assetScale;
        scales.z = assetScale;
        scaledOffset.setMul(asset->mOffset, scale);
        offset = scaledOffset;
        makeSrtMatrix(&localMatrix, &scales, &asset->mRotation, &offset);
        multiplyMatrix(&worldMatrix, matrix, &localMatrix);
        nw::eft::EmitterSet* emitterSet = mEffect.mEmitterSet;
        if (emitterSet && mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->setMatrix(&worldMatrix);
    }
    mFlags &= ~1;
}

void xlink::EventELink::setPosition(sead::Vector3f* position)
{
    sead::Matrix34f matrix;
    sead::Vector3f scales;
    sead::Matrix34f localMatrix;
    f32 x;
    xlink::ResAssetELink* asset = mAsset;
    if (asset) {
        f32 scale = asset->mScale;
        scales.x = scale;
        scales.y = scale;
        scales.z = scale;
        makeSrtMatrix(&localMatrix, &scales, &asset->mRotation, &asset->mOffset);
        matrix.m[0][0] = 1.0f;
        matrix.m[0][1] = 0.0f;
        matrix.m[0][2] = 0.0f;
        matrix.m[1][0] = 0.0f;
        matrix.m[1][1] = 1.0f;
        matrix.m[1][2] = 0.0f;
        matrix.m[2][0] = 0.0f;
        matrix.m[2][1] = 0.0f;
        matrix.m[2][2] = 1.0f;
        matrix.m[0][3] = position->x;
        matrix.m[1][3] = position->y;
        matrix.m[2][3] = position->z;
        multiplyMatrix(&matrix, &matrix, &localMatrix);
        nw::eft::EmitterSet* emitterSet = mEffect.mEmitterSet;
        if (emitterSet && mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->setMatrix(&matrix);
    }
    mFlags &= ~1;
}
