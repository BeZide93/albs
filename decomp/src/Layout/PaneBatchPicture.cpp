#include "Layout/PaneBatchPicture.hpp"

#include "Layout/GameDrawer.hpp"
#include "Layout/MaterialMemory.hpp"
#include "Layout/PaneBatch.hpp"
#include "Library/Gfx/NngxCommand.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/LayoutPicture.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

nngx::Command* drawBatchPicture(nw::lyt::Drawer* drawer, nngx::Command* command, nw::lyt::Picture* picture, PaneBatch* batch, s32 paneIndex, nw::lyt::DrawInfo* drawInfo)
{
    s32 ba8[31];
    s32 v;
    F2 q1;
    u8 rectNum = drawer->mRectNum;
    if ((u32)(rectNum + 1) > 0x17 || (u32)(drawer->mSharedUniformNum + 8) > 32 || (u32)(drawer->mRectUniformNum + 7) > 32) {
        if (rectNum != 0) command = drawer->flushRects(command);
        drawer->mSharedUniformNum = 0;
        drawer->mSharedUniformStart = 0;
    }
    nw::lyt::Material* material6 = picture->nw::lyt::Pane::getMaterial();
    f32 m = picture->mGlobalMtx.m[0][1];
    f32 m2 = picture->mGlobalMtx.m[0][2];
    f32 m3 = picture->mGlobalMtx.m[0][3];
    drawInfo->mModelViewMtx.m[0][0] = picture->mGlobalMtx.m[0][0];
    f32 m4 = picture->mGlobalMtx.m[1][0];
    drawInfo->mModelViewMtx.m[0][1] = m;
    f32 m5 = picture->mGlobalMtx.m[1][1];
    drawInfo->mModelViewMtx.m[0][2] = m2;
    f32 m6 = picture->mGlobalMtx.m[1][2];
    drawInfo->mModelViewMtx.m[0][3] = m3;
    f32 m7 = picture->mGlobalMtx.m[1][3];
    drawInfo->mModelViewMtx.m[1][0] = m4;
    f32 m8 = picture->mGlobalMtx.m[2][0];
    drawInfo->mModelViewMtx.m[1][1] = m5;
    f32 m9 = picture->mGlobalMtx.m[2][1];
    drawInfo->mModelViewMtx.m[1][2] = m6;
    f32 m10 = picture->mGlobalMtx.m[2][2];
    f32 m11 = picture->mGlobalMtx.m[2][3];
    drawInfo->mModelViewMtx.m[1][3] = m7;
    drawInfo->mModelViewMtx.m[2][0] = m8;
    drawInfo->mModelViewMtx.m[2][1] = m9;
    drawInfo->mModelViewMtx.m[2][2] = m10;
    drawInfo->mModelViewMtx.m[2][3] = m11;
    drawInfo->mIsModelViewMtxLoaded = false;
    drawer->setRectFlags(0);
    nngx::Command* command2 = drawer->setUpTexCoords(drawer->setUpTextures(drawer->setUpTexEnv(command, material6), material6), drawInfo, picture, material6, picture->mTexCoords.mQuads);
    drawer->setModelViewMtx(&drawInfo->mModelViewMtx);
    q1 = picture->getVtxPos();
    f32 vtxPos2 = q1.v[0];
    f32 vtxPos3 = q1.v[1];
    field<f32>(ba8, 0x70) = vtxPos2;
    field<f32>(ba8, 0x74) = vtxPos3;
    drawer->setRect(&picture->mSize, (sead::Vector2f*)((s32)ba8 + 0x70));
    drawer->setVtxColors(&picture->mVtxColors[0], picture->mGlobalAlpha);
    f32 colorIndex = drawer->mColorIndex;
    if (colorIndex > 1.0f) memcpy((void*)((s32)ba8 + 0x30), &drawer->mSharedUniforms[toInt(colorIndex)], 64);
    drawer->addRect();
    s32 ptrNum = batch->mMembers.mPtrNum;
    for (s32 i = 0; i < ptrNum; i++) {
        f32 m12 = drawInfo->mModelViewMtx.m[0][1];
        f32 m13 = drawInfo->mModelViewMtx.m[0][2];
        f32 m14 = drawInfo->mModelViewMtx.m[0][3];
        f32 m15 = drawInfo->mModelViewMtx.m[1][0];
        f32 m16 = drawInfo->mModelViewMtx.m[1][1];
        f32 m17 = drawInfo->mModelViewMtx.m[1][2];
        f32 m18 = drawInfo->mModelViewMtx.m[1][3];
        field<f32>(ba8, 0x0) = drawInfo->mModelViewMtx.m[0][0];
        field<f32>(ba8, 0x4) = m12;
        field<f32>(ba8, 0x8) = m13;
        field<f32>(ba8, 0xC) = m14;
        field<f32>(ba8, 0x10) = m15;
        field<f32>(ba8, 0x14) = m16;
        field<f32>(ba8, 0x18) = m17;
        field<f32>(ba8, 0x1C) = m18;
        copy<4>((void*)((s32)ba8 + 32), (void*)drawInfo->mModelViewMtx.m[2]);
        if (batch->shiftToMember((sead::Matrix34f*)ba8, i, paneIndex)) {
            u8 rectNum2 = drawer->mRectNum;
            nngx::Command* command3 = command2;
            if ((u32)(rectNum2 + 1) > 0x17 || (u32)(drawer->mSharedUniformNum + 7) > 32 || drawer->mRectUniformNum > 32) {
                if (rectNum2 != 0) command3 = drawer->flushRects(command3);
                drawer->mSharedUniformNum = 0;
                drawer->mSharedUniformStart = 0;
            }
            command2 = command3;
            drawer->setModelViewMtx((sead::Matrix34f*)ba8);
            if (colorIndex <= 1.0f) {
                drawer->mColorIndex = colorIndex;
            } else {
                u8 sharedUniformNum = drawer->mSharedUniformNum;
                drawer->mColorIndex = (f32)(u32)sharedUniformNum;
                memcpy(&drawer->mSharedUniforms[sharedUniformNum], (void*)((s32)ba8 + 0x30), 64);
                drawer->mSharedUniformNum += 4;
            }
            drawer->addRect();
        }
    }
    return command2;
}
