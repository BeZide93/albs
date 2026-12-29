#include "Gfx/Vector4f.hpp"
#include "Layout/GameDrawer.hpp"
#include "Library/Gfx/NngxCommand.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::lyt::Drawer::setModelViewMtx(sead::Matrix34f* mtx)
{
    f32 m = mtx->m[0][1];
    s32 uniforms = (s32)((u8*)this + mSharedUniformNum * 16);
    f32 m2 = mtx->m[0][3];
    f32 m3 = mtx->m[1][0];
    f32 m4 = mtx->m[1][1];
    f32 m5 = mtx->m[1][2];
    f32 m6 = mtx->m[0][2];
    f32 m7 = mtx->m[1][3];
    field<f32>(uniforms, 0x1F8) = mtx->m[0][0];
    f32 m8 = mtx->m[2][0];
    field<f32>(uniforms, 0x1FC) = m;
    f32 m9 = mtx->m[2][1];
    field<f32>(uniforms, 0x200) = m6;
    f32 m10 = mtx->m[2][2];
    f32 m11 = mtx->m[2][3];
    field<f32>(uniforms, 0x214) = m7;
    field<f32>(uniforms, 0x218) = m8;
    field<f32>(uniforms, 0x21C) = m9;
    field<f32>(uniforms, 0x220) = m10;
    field<f32>(uniforms, 0x224) = m11;
    field<f32>(uniforms, 0x204) = m2;
    field<f32>(uniforms, 0x208) = m3;
    field<f32>(uniforms, 0x20C) = m4;
    field<f32>(uniforms, 0x210) = m5;
    u8 sharedUniformNum = mSharedUniformNum;
    mMatrixIndex = (f32)(u32)sharedUniformNum;
    mSharedUniformNum = sharedUniformNum + 3;
}

nngx::Command* nw::lyt::Drawer::drawEnd(nngx::Command* command, nw::lyt::DrawInfo* drawInfo, s32 flags)
{
    nngx::Command* command2 = drawEnd(command, flags);
    drawInfo->mDrawer = NULL;
    drawInfo->mLayout = NULL;
    return command2;
}

void nw::lyt::Drawer::setRect(sead::Vector2f* size, sead::Vector2f* position)
{
    u8 rectUniformNum = mRectUniformNum;
    f32 width = size->x;
    f32 height = size->y;
    f32 positionX = position->x;
    f32 positionY = position->y;
    sead::Vector4f* rect = &mRectUniforms[rectUniformNum];
    mRectIndex = (f32)(u32)((u8)rectUniformNum + 32);
    rect->x = width;
    rect->y = height;
    rect->z = positionX;
    rect->w = positionY;
    mRectUniformNum = (u8)rectUniformNum + 1;
}
