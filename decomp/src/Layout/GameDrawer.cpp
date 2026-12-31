#include "Layout/GameDrawer.hpp"

#include "Gfx/Color4u8.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/Vector4f.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/MaterialCommands.hpp"
#include "Layout/MaterialMemory.hpp"
#include "Layout/TextBox.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Library/Font/CommandCallState.hpp"
#include "Library/FontStringDrawer.hpp"
#include "Library/Gfx/NngxCommand.hpp"
#include "Library/GxLowRequests.hpp"
#include "Library/Layout/TexCoordQuad.hpp"
#include "Library/Layout/TexMtx.hpp"
#include "Library/Layout/WindowFrame.hpp"
#include "Library/Layout/WindowFrameSize.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/LayoutPicture.hpp"
#include "Library/LayoutWindow.hpp"
#include "Library/PaneVisitor.hpp"
#include "Library/TexEnvKind.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Library/Vector2fConstruct.hpp"
#include "Library/WindowKind.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/FramebufferState.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMojBarrierIbara.hpp"
#include "Types.hpp"

void func_003E6760();
extern void* sGameDrawVisitorFunctions[6];
extern u8 data_006A803C[];
extern nngx::Command sDrawRectsCommands[8];
extern nngx::Command sInitialTextureCommands[12];
extern nngx::Command sNoTextureTexEnv[3];
extern u8 data_006A8624[];
extern u8 data_006A863C[];
extern u8 data_006A8654[];
extern u8 data_006A866C[];
extern u8 data_006A8684[];
extern u8 data_006A869C[];
extern u8 data_006A86B4[];
extern u8 data_006A86CC[];
extern u8 data_006A86E4[];
extern u8 data_006A86FC[];
extern u8 data_006A8714[];
extern nngx::Command sDefaultBlendCommands[2];
extern u8 data_006A873C[];
extern f32 data_006A874C;
extern f32 data_006A8750;
extern f32 data_006A8754;
extern f32 data_006A8758;
extern f32 data_006A875C;
extern f32 data_006A8760;
extern f32 data_006A8764;
extern f32 data_006A8768;
extern f32 data_006A876C;
extern f32 data_006A8770;
extern f32 data_006A8774;
extern f32 data_006A8778;
extern f32 data_006A877C;
extern f32 data_006A8780;
extern f32 data_006A8784;
extern f32 data_006A8788;
extern f32 data_006A878C;
extern f32 data_006A8790;
extern f32 data_006A8794;
extern f32 data_006A8798;
extern f32 data_006A879C;
extern f32 data_006A87A0;
extern f32 data_006A87A4;
extern f32 data_006A87A8;
extern f32 data_006A87AC;
extern f32 data_006A87B0;
extern u8 data_006A87B4[];
extern u8 data_006A87C4[];
extern u8 data_006A8808[];
extern f32 data_006A8818;
extern f32 data_006A881C;
extern f32 data_006A8820;
extern f32 data_006A8824;
extern f32 data_006A8828;
extern f32 data_006A882C;
extern f32 data_006A8830;
extern f32 data_006A8834;
extern s32 sAroundTextureFlips[6];
extern s32 sFourFrameFlips[4];
extern s32 sEightFrameTextureFlips[6];
extern s32 sEightFrameFlips[8];
extern s32 sHorizontalTextureFlips[6];
extern s32 sHorizontalFrameFlips[2];
extern s32 sFilledTextureFlips[6];
extern s32 sFilledFrameFlips[2];
extern s32 data_00714C74;
extern f32 data_00714C78;
extern f32 data_00714C7C;

// The texture is projected onto the pane; source 3 places it in the layout, 4 at the pane.
void nw::lyt::calculateProjectionMtx(sead::Vector4f* out, nw::lyt::DrawInfo* drawInfo, nw::lyt::Material* material, s32 textureIndex, s32 source, s32 projectionIndex)
{
    s32 mtx[43];
    f32 width;
    f32 height;
    u8* memory = material->mMemory;
    u32 contentFlags = material->mContentFlags;
    u8* texMap = &memory[textureIndex * 32];
    s32 texSrtOffset = contentFlags << 0x1E >> 0x19;
    s32 texSrtNum = contentFlags << 0x1C >> 0x1E;
    s32 indirectNum = contentFlags << 0x13 >> 0x1F;
    u8* projection = &memory[(0x18 & contentFlags >> 1) + texSrtOffset + texSrtNum * 20 + (8 & contentFlags >> 6) + (0xC & contentFlags >> 8) + indirectNum * 12 + (0x1C & contentFlags >> 4) + projectionIndex * 20];
    if ((projection[16] & 1) == 0) {
        width = (f32)(u32)field<u16>(texMap, 0x4);
        height = (f32)(u32)field<u16>(texMap, 0x6);
    } else {
        sead::Vector2f* vector2f = &drawInfo->mLayout->mSize;
        width = vector2f->x;
        height = vector2f->y;
    }
    f32 halfWidth = width * 0.5f;
    f32 halfHeight = height * 0.5f;
    if (source == 4) {
        f32 scaleX = field<f32>(projection, 0x8);
        f32 scaleY = field<f32>(projection, 0xC);
        f32 texScaleX = 0.5f / scaleX;
        f32 texScaleY = 0.5f / scaleY;
        f32 x8 = 1.0f / (halfWidth + halfWidth);
        f32 inverseHeight = 1.0f / (-halfHeight - halfHeight);
        f32 translateX = 0.5f - (field<f32>(projection, 0x0) + drawInfo->mModelViewMtx.m[0][3]) / scaleX / width + -((halfWidth - halfWidth) * x8) * texScaleX;
        f32 translateY = (field<f32>(projection, 0x4) + drawInfo->mModelViewMtx.m[1][3]) / scaleY / height + 0.5f + -((halfHeight - halfHeight) * inverseHeight) * texScaleY;
        field<f32>(mtx, 0x0) = x8 * 2.0f * texScaleX;
        field<f32>(mtx, 0x4) = 0.0f;
        field<f32>(mtx, 0x8) = 0.0f;
        field<f32>(mtx, 0xC) = translateX;
        field<f32>(mtx, 0x10) = 0.0f;
        field<f32>(mtx, 0x14) = inverseHeight * 2.0f * texScaleY;
        field<f32>(mtx, 0x18) = 0.0f;
        field<f32>(mtx, 0x1C) = translateY;
        field<f32>(mtx, 0x20) = 0.0f;
        field<f32>(mtx, 0x24) = 0.0f;
        field<f32>(mtx, 0x28) = 0.0f;
        field<f32>(mtx, 0x2C) = 1.0f;
    } else {
        f32 scaleX2 = field<f32>(projection, 0x8);
        f32 scaleY2 = field<f32>(projection, 0xC);
        f32 texScaleX2 = 0.5f / scaleX2;
        f32 texScaleY2 = 0.5f / scaleY2;
        f32 inverseWidth2 = 1.0f / (halfWidth + halfWidth);
        f32 inverseHeight2 = 1.0f / (-halfHeight - halfHeight);
        f32 translateX2 = 0.5f - field<f32>(projection, 0x0) / scaleX2 / width + -((halfWidth - halfWidth) * inverseWidth2) * texScaleX2;
        f32 translateY2 = field<f32>(projection, 0x4) / scaleY2 / height + 0.5f + -((halfHeight - halfHeight) * inverseHeight2) * texScaleY2;
        field<f32>(mtx, 0x0) = inverseWidth2 * 2.0f * texScaleX2;
        field<f32>(mtx, 0x4) = 0.0f;
        field<f32>(mtx, 0x8) = 0.0f;
        field<f32>(mtx, 0xC) = translateX2;
        field<f32>(mtx, 0x10) = 0.0f;
        field<f32>(mtx, 0x14) = inverseHeight2 * 2.0f * texScaleY2;
        field<f32>(mtx, 0x18) = 0.0f;
        field<f32>(mtx, 0x1C) = translateY2;
        field<f32>(mtx, 0x20) = 0.0f;
        field<f32>(mtx, 0x24) = 0.0f;
        field<f32>(mtx, 0x28) = 0.0f;
        field<f32>(mtx, 0x2C) = 1.0f;
    }
    nn::math::MTX34Mult((sead::Matrix34f*)mtx, (sead::Matrix34f*)mtx, &drawInfo->mModelViewMtx);
    nw::lyt::makeTexMtx((nw::lyt::TexMtx*)((s32)mtx + 0x48), (nw::lyt::TexSrt*)&memory[texSrtOffset + textureIndex * 20]);
    field<s32>(mtx, 0x60) = field<s32>(mtx, 0x48);
    field<s32>(mtx, 0x64) = field<s32>(mtx, 0x4C);
    field<f32>(mtx, 0x68) = 0.0f;
    field<s32>(mtx, 0x6C) = field<s32>(mtx, 0x50);
    field<s32>(mtx, 0x70) = field<s32>(mtx, 0x54);
    field<s32>(mtx, 0x74) = field<s32>(mtx, 0x58);
    field<f32>(mtx, 0x78) = 0.0f;
    field<s32>(mtx, 0x7C) = field<s32>(mtx, 0x5C);
    field<f32>(mtx, 0x80) = 0.0f;
    field<f32>(mtx, 0x84) = 0.0f;
    field<f32>(mtx, 0x88) = 1.0f;
    field<f32>(mtx, 0x8C) = 0.0f;
    nn::math::MTX34Mult((sead::Matrix34f*)mtx, (sead::Matrix34f*)((s32)mtx + 0x60), (sead::Matrix34f*)mtx);
    out->x = field<f32>(mtx, 0x0);
    out->y = field<f32>(mtx, 0x4);
    out->z = field<f32>(mtx, 0x8);
    out->w = field<f32>(mtx, 0xC);
    field<s32>(out, 0x10) = field<s32>(mtx, 0x10);
    field<s32>(out, 0x14) = field<s32>(mtx, 0x14);
    field<s32>(out, 0x18) = field<s32>(mtx, 0x18);
    field<s32>(out, 0x1C) = field<s32>(mtx, 0x1C);
}

nngx::Command* nw::lyt::Drawer::drawWindow(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo)
{
    sead::Vector2f vector;
    nw::lyt::WindowFrameSize windowFrameSize;
    s32 v;
    nngx::Command* command3;
    nngx::Command* command5;
    f32 x;
    F2 q1;
    nngx::Command* command2 = reserveRects(command, 1, 0xE, 7, true);
    f32 m = window->mGlobalMtx.m[0][0];
    f32 m2 = window->mGlobalMtx.m[0][1];
    f32 m3 = window->mGlobalMtx.m[0][2];
    f32 m4 = window->mGlobalMtx.m[0][3];
    f32 m5 = window->mGlobalMtx.m[1][0];
    drawInfo->mIsModelViewMtxLoaded = false;
    f32 m6 = window->mGlobalMtx.m[1][1];
    drawInfo->mModelViewMtx.m[0][0] = m;
    f32 m7 = window->mGlobalMtx.m[1][2];
    drawInfo->mModelViewMtx.m[0][1] = m2;
    f32 m8 = window->mGlobalMtx.m[1][3];
    drawInfo->mModelViewMtx.m[0][2] = m3;
    f32 m9 = window->mGlobalMtx.m[2][0];
    drawInfo->mModelViewMtx.m[0][3] = m4;
    f32 m10 = window->mGlobalMtx.m[2][1];
    drawInfo->mModelViewMtx.m[1][0] = m5;
    f32 m11 = window->mGlobalMtx.m[2][2];
    f32 m12 = window->mGlobalMtx.m[2][3];
    drawInfo->mModelViewMtx.m[1][3] = m8;
    drawInfo->mModelViewMtx.m[2][0] = m9;
    drawInfo->mModelViewMtx.m[2][1] = m10;
    drawInfo->mModelViewMtx.m[2][2] = m11;
    drawInfo->mModelViewMtx.m[2][3] = m12;
    drawInfo->mModelViewMtx.m[1][1] = m6;
    drawInfo->mModelViewMtx.m[1][2] = m7;
    q1 = window->getVtxPos();
    f32 vtxPos2 = q1.v[0];
    f32 vtxPos3 = q1.v[1];
    vector.x = vtxPos2;
    vector.y = vtxPos3;
    if ((window->mWindowFlags & 1) == 0) {
        f32 m13 = drawInfo->mModelViewMtx.m[0][1];
        s32 v2 = (s32)((u8*)this + mSharedUniformNum * 16);
        f32 m14 = drawInfo->mModelViewMtx.m[0][3];
        f32 m15 = drawInfo->mModelViewMtx.m[1][0];
        f32 m16 = drawInfo->mModelViewMtx.m[1][1];
        f32 m17 = drawInfo->mModelViewMtx.m[0][2];
        f32 m18 = drawInfo->mModelViewMtx.m[1][2];
        field<f32>(v2, 0x1F8) = drawInfo->mModelViewMtx.m[0][0];
        f32 m19 = drawInfo->mModelViewMtx.m[1][3];
        field<f32>(v2, 0x1FC) = m13;
        f32 m20 = drawInfo->mModelViewMtx.m[2][0];
        field<f32>(v2, 0x200) = m17;
        f32 m21 = drawInfo->mModelViewMtx.m[2][1];
        field<f32>(v2, 0x204) = m14;
        f32 m22 = drawInfo->mModelViewMtx.m[2][2];
        f32 m23 = drawInfo->mModelViewMtx.m[2][3];
        field<f32>(v2, 0x218) = m20;
        field<f32>(v2, 0x21C) = m21;
        field<f32>(v2, 0x220) = m22;
        field<f32>(v2, 0x224) = m23;
        field<f32>(v2, 0x208) = m15;
        field<f32>(v2, 0x20C) = m16;
        field<f32>(v2, 0x210) = m18;
        field<f32>(v2, 0x214) = m19;
        mMatrixIndex = (f32)(u32)mSharedUniformNum;
        mSharedUniformNum += 3;
        setVtxColors(NULL, window->mGlobalAlpha);
    } else {
        s32 sizeUniform = (s32)((u8*)this + mSharedUniformNum * 16);
        copy<2>((void*)(sizeUniform + 0x1F8), &window->mSize);
        field<f32>(sizeUniform, 0x200) = vtxPos2;
        field<f32>(sizeUniform, 0x204) = vtxPos3;
        s32 uniformNum = (u8)(mSharedUniformNum + 1);
        mSharedUniformNum = uniformNum;
        s32 matrixUniforms = (s32)((u8*)this + uniformNum * 16);
        field<s32>(matrixUniforms, 0x1F8) = bits(drawInfo->mModelViewMtx.m[0][0]);
        field<s32>(matrixUniforms, 0x1FC) = bits(drawInfo->mModelViewMtx.m[0][1]);
        field<s32>(matrixUniforms, 0x200) = bits(drawInfo->mModelViewMtx.m[0][2]);
        field<s32>(matrixUniforms, 0x204) = bits(drawInfo->mModelViewMtx.m[0][3]);
        field<s32>(matrixUniforms, 0x208) = bits(drawInfo->mModelViewMtx.m[1][0]);
        field<s32>(matrixUniforms, 0x20C) = bits(drawInfo->mModelViewMtx.m[1][1]);
        field<s32>(matrixUniforms, 0x210) = bits(drawInfo->mModelViewMtx.m[1][2]);
        field<s32>(matrixUniforms, 0x214) = bits(drawInfo->mModelViewMtx.m[1][3]);
        field<s32>(matrixUniforms, 0x218) = bits(drawInfo->mModelViewMtx.m[2][0]);
        field<s32>(matrixUniforms, 0x21C) = bits(drawInfo->mModelViewMtx.m[2][1]);
        field<s32>(matrixUniforms, 0x220) = bits(drawInfo->mModelViewMtx.m[2][2]);
        field<s32>(matrixUniforms, 0x224) = bits(drawInfo->mModelViewMtx.m[2][3]);
        mMatrixIndex = (f32)(u32)mSharedUniformNum;
        mSharedUniformNum += 3;
        setVtxColors(&window->mVtxColors[0], window->mGlobalAlpha);
    }
    WindowKind kind = window->mKind;
    if (kind == cWindowKind_Around) {
        command3 = drawAroundWindow(command2, window, drawInfo, &vector);
    } else {
        if (kind != cWindowKind_Horizontal) {
            if (kind != cWindowKind_HorizontalNoContent) return command2;
            nngx::Command* command4 = command2;
            f32 x17 = (f32)(u32)window->mFrameSize[1];
            windowFrameSize.mRight = x17;
            windowFrameSize.mTop = (f32)(u32)window->mFrameSize[2];
            windowFrameSize.mBottom = (f32)(u32)window->mFrameSize[3];
            windowFrameSize.mLeft = window->mSize.x - x17;
            u8 frameNum = window->mFrameNum;
            if (frameNum == 1) {
                command5 = drawFilledFrameOneTexture(command4, window, drawInfo, &vector, &windowFrameSize);
            } else {
                if (frameNum != 2 && frameNum != 4) goto LC3;
                command5 = drawFilledFrameTwoTextures(command4, window, drawInfo, &vector, &windowFrameSize);
            }
            command4 = command5;
        LC3:;
            command2 = command4;
            return command2;
        }
        command3 = drawHorizontalWindow(command2, window, drawInfo, &vector);
    }
    command2 = command3;
    return command2;
}

void nw::lyt::Drawer::initialize(nw::font::RectDrawer* rectDrawer)
{
    s32 r2;
    s32 r3;
    nw::font::StringDrawer::initialize(rectDrawer, r2, r3);
    field<s32>(this, 0x61C) = 0;
    field<s32>(this, 0x620) = 0;
    mTexCoordNum = 0;
    mIsDefaultBlend = true;
    mIsAlphaTestOff = true;
    mTexEnvKind = cTexEnvKind_Unknown;
    field<u8>(this, 0x62B) = 7;
    memcpy((void*)mTextureCommands, (void*)sInitialTextureCommands, 0x60);
}

nngx::Command* nw::lyt::Drawer::drawPicture(nngx::Command* command, nw::lyt::Picture* picture, nw::lyt::DrawInfo* drawInfo)
{
    f32 x;
    s32 v;
    F2 q1;
    nngx::Command* command2 = reserveRects(command, 1, 8, 7, true);
    nw::lyt::Material* material_ = picture->nw::lyt::Pane::getMaterial();
    f32 m = picture->mGlobalMtx.m[0][3];
    f32 m2 = picture->mGlobalMtx.m[0][1];
    f32 m3 = picture->mGlobalMtx.m[0][2];
    drawInfo->mModelViewMtx.m[0][0] = picture->mGlobalMtx.m[0][0];
    f32 m4 = picture->mGlobalMtx.m[1][0];
    drawInfo->mModelViewMtx.m[0][1] = m2;
    f32 m5 = picture->mGlobalMtx.m[1][1];
    drawInfo->mModelViewMtx.m[0][2] = m3;
    f32 m6 = picture->mGlobalMtx.m[1][2];
    drawInfo->mModelViewMtx.m[0][3] = m;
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
    setRectFlags(0);
    nngx::Command* command3 = setUpTexCoords(setUpTextures(setUpTexEnv(command2, material_), material_), drawInfo, picture, material_, picture->mTexCoords.mQuads);
    s32 m12 = bits(drawInfo->mModelViewMtx.m[0][1]);
    s32 m13 = bits(drawInfo->mModelViewMtx.m[0][2]);
    s32 matrixUniforms = (s32)((u8*)this + mSharedUniformNum * 16);
    field<s32>(matrixUniforms, 0x1F8) = bits(drawInfo->mModelViewMtx.m[0][0]);
    s32 m14 = bits(drawInfo->mModelViewMtx.m[0][3]);
    field<s32>(matrixUniforms, 0x1FC) = m12;
    s32 m15 = bits(drawInfo->mModelViewMtx.m[1][0]);
    field<s32>(matrixUniforms, 0x200) = m13;
    s32 m16 = bits(drawInfo->mModelViewMtx.m[1][1]);
    field<s32>(matrixUniforms, 0x204) = m14;
    f32 m17 = drawInfo->mModelViewMtx.m[1][2];
    field<s32>(matrixUniforms, 0x208) = m15;
    f32 m18 = drawInfo->mModelViewMtx.m[1][3];
    field<s32>(matrixUniforms, 0x20C) = m16;
    f32 m19 = drawInfo->mModelViewMtx.m[2][0];
    field<f32>(matrixUniforms, 0x210) = m17;
    f32 m20 = drawInfo->mModelViewMtx.m[2][1];
    field<f32>(matrixUniforms, 0x214) = m18;
    f32 m21 = drawInfo->mModelViewMtx.m[2][2];
    f32 m22 = drawInfo->mModelViewMtx.m[2][3];
    field<f32>(matrixUniforms, 0x218) = m19;
    field<f32>(matrixUniforms, 0x21C) = m20;
    field<f32>(matrixUniforms, 0x220) = m21;
    field<f32>(matrixUniforms, 0x224) = m22;
    mMatrixIndex = (f32)(u32)mSharedUniformNum;
    mSharedUniformNum += 3;
    q1 = picture->getVtxPos();
    f32 positionX = q1.v[0];
    f32 positionY = q1.v[1];
    sead::Vector4f* rect = &mRectUniforms[mRectUniformNum];
    mRectIndex = (f32)(u32)(mRectUniformNum + 32);
    u8 rectUniformNum = mRectUniformNum;
    f32 width = picture->mSize.x;
    f32 height = picture->mSize.y;
    rect->z = positionX;
    rect->w = positionY;
    rect->x = width;
    rect->y = height;
    mRectUniformNum = rectUniformNum + 1;
    setVtxColors(&picture->mVtxColors[0], picture->mGlobalAlpha);
    addRect();
    return command3;
}

nngx::Command* nw::lyt::Drawer::drawTextBox(nngx::Command* command, nw::lyt::TextBox* textBox, nw::lyt::DrawInfo* drawInfo)
{
    nw::font::StringDrawParam param;
    sead::Matrix34f textMtx;
    f32 r;
    f32 g;
    f32 b;
    f32 a;
    nngx::Command* command4;
    if (textBox->mTextLength == 0 || !textBox->mFont || !textBox->nw::lyt::Pane::getMaterial() || !textBox->mDispStringBuffer) {
        command4 = command;
    } else {
        nngx::Command* command2 = command;
        if (mRectNum != 0) command2 = flushRects(command2);
        nngx::Command* command3 = command2;
        if (!textBox->mDispStringBuffer->mAreCommandsMade) textBox->makeTextCommands(this);
        nw::font::DispStringBuffer* dispStringBuffer = textBox->mDispStringBuffer;
        if (dispStringBuffer->mCharNum != 0) {
            nw::lyt::Material* material_ = textBox->nw::lyt::Pane::getMaterial();
            textBox->calculateTextMtx(&textMtx);
            param.mProjectionMtx = NULL;
            param.mModelMtx = NULL;
            param.mBlackColor.r = 0.0f;
            param.mBlackColor.g = 0.0f;
            param.mBlackColor.b = 0.0f;
            param.mBlackColor.a = 0.0f;
            param.mWhiteColor.r = 1.0f;
            param.mWhiteColor.g = 1.0f;
            param.mWhiteColor.b = 1.0f;
            param.mWhiteColor.a = 1.0f;
            param.mShadowBlackColor.r = 0.0f;
            param.mShadowBlackColor.g = 0.0f;
            param.mShadowBlackColor.b = 0.0f;
            param.mShadowBlackColor.a = 0.0f;
            param.mShadowWhiteColor.r = 1.0f;
            param.mShadowWhiteColor.g = 1.0f;
            param.mShadowWhiteColor.b = 1.0f;
            param.mShadowWhiteColor.a = 1.0f;
            param.mTextColors = NULL;
            param.mFlags = 0;
            param.mString = dispStringBuffer;
            param.mViewMtx = &textMtx;
            if ((textBox->mTextFlags & 16) != 0) param.mFlags = 1;
            s32 blackColor = field<s32>(material_, 0x6C);
            u8 globalAlpha = textBox->mGlobalAlpha;
            param.mBlackColor.b = (f32)(u32)((u32)(blackColor << 8) >> 0x18) * 0.003921569f;
            param.mBlackColor.a = (f32)(u32)globalAlpha * 0.003921569f;
            param.mBlackColor.r = (f32)(u32)(u8)blackColor * 0.003921569f;
            param.mBlackColor.g = (f32)(u32)((u32)(blackColor << 16) >> 0x18) * 0.003921569f;
            s32 whiteColor = field<s32>(material_, 0x70);
            param.mWhiteColor.r = (f32)(u32)(u8)whiteColor * 0.003921569f;
            param.mWhiteColor.g = (f32)(u32)((u32)(whiteColor << 16) >> 0x18) * 0.003921569f;
            param.mWhiteColor.b = (f32)(u32)((u32)(whiteColor << 8) >> 0x18) * 0.003921569f;
            param.mWhiteColor.a = (f32)(u32)((u32)whiteColor >> 0x18) * 0.003921569f * ((f32)(u32)globalAlpha * 0.003921569f);
            param.mTextColors = &textBox->mTextColors[0];
            u32 contentFlags = material_->mContentFlags;
            if ((s32)(contentFlags & 0x10000) == 0) {
                f32 alpha = (f32)(u32)globalAlpha * 0.003921569f;
                param.mShadowBlackColor.a = alpha;
                param.mShadowWhiteColor.a = alpha;
            } else {
                s32 texSrtNum = contentFlags << 0x1C >> 0x1E;
                s32 indirectNum = contentFlags << 0x13 >> 0x1F;
                s32 projectionNum = contentFlags << 16 >> 0x1D;
                u8* shadowColors = &material_->mMemory[(contentFlags << 0x1E >> 0x19) + texSrtNum * 20 + (0x18 & contentFlags >> 1) + (8 & contentFlags >> 6) + (0xC & contentFlags >> 8) + indirectNum * 12 + (0x1C & contentFlags >> 4) + projectionNum * 20];
                f32 shadowBlackG = (f32)(u32)shadowColors[1] * 0.003921569f;
                f32 shadowBlackB = (f32)(u32)shadowColors[2] * 0.003921569f;
                param.mShadowBlackColor.r = (f32)(u32)*shadowColors * 0.003921569f;
                param.mShadowBlackColor.g = shadowBlackG;
                param.mShadowBlackColor.b = shadowBlackB;
                param.mShadowBlackColor.a = (f32)(u32)globalAlpha * 0.003921569f;
                f32 shadowWhiteR = (f32)(u32)shadowColors[3] * 0.003921569f;
                f32 shadowWhiteG = (f32)(u32)shadowColors[4] * 0.003921569f;
                f32 shadowWhiteA = (f32)(u32)shadowColors[6] * 0.003921569f * ((f32)(u32)globalAlpha * 0.003921569f);
                param.mShadowWhiteColor.b = (f32)(u32)shadowColors[5] * 0.003921569f;
                param.mShadowWhiteColor.a = shadowWhiteA;
                param.mShadowWhiteColor.r = shadowWhiteR;
                param.mShadowWhiteColor.g = shadowWhiteG;
            }
            mTexEnvKind = cTexEnvKind_Text;
            nngx::Command* command5 = setUpBlend(command3, material_);
            if ((textBox->mTextFlags & 32) != 0) {
                r = param.mWhiteColor.r;
                g = param.mWhiteColor.g;
                b = param.mWhiteColor.b;
                a = param.mWhiteColor.a;
                f32 shadowA = param.mShadowWhiteColor.a;
                f32 shadowR = param.mShadowWhiteColor.r;
                f32 shadowG = param.mShadowWhiteColor.g;
                f32 shadowB = param.mShadowWhiteColor.b;
                param.mWhiteColor.r = param.mBlackColor.r;
                param.mWhiteColor.g = param.mBlackColor.g;
                param.mWhiteColor.b = param.mBlackColor.b;
                param.mShadowWhiteColor.r = param.mShadowBlackColor.r;
                param.mShadowWhiteColor.g = param.mShadowBlackColor.g;
                param.mShadowWhiteColor.b = param.mShadowBlackColor.b;
                param.mFlags &= ~1;
                nngx::Command* command6 = drawString(command5, &param, NULL);
                param.mWhiteColor.r = r;
                param.mWhiteColor.g = g;
                param.mWhiteColor.b = b;
                command5 = command6;
                param.mWhiteColor.a = a;
                param.mShadowWhiteColor.a = shadowA;
                param.mShadowWhiteColor.r = shadowR;
                param.mShadowWhiteColor.g = shadowG;
                param.mShadowWhiteColor.b = shadowB;
                param.mFlags |= 1;
            }
            return resetTextures(drawString(command5, &param, NULL), true);
        }
        command4 = command3;
    }
    return command4;
}

nngx::Command* nw::lyt::Drawer::flushRectsIfAny(nngx::Command* command)
{
    u8 rectNum = mRectNum;
    if (rectNum == 0) return command;
    nngx::Command* command2 = flushRectIndices(command);
    u8 sharedUniformNum = mSharedUniformNum;
    if (sharedUniformNum > mSharedUniformStart) command2 = flushSharedUniforms(command2, sharedUniformNum);
    if (mRectUniformNum > mRectUniformStart) command2 = flushRectUniforms(command2, 0);
    command2->mValue = mTexCoordNum;
    command2->mHeader = 0xF02B1;
    return writeDrawCommands(writeIndexArray((nngx::Command*)((u8*)command2 + 0x8), rectNum));
}

nngx::Command* nw::lyt::Drawer::setUpTexEnv(nngx::Command* command, nw::lyt::Material* material)
{
    nngx::Command* command2 = command;
    if ((material->mFlags & 2) == 0) {
        command2 = setUpBlend(command, material);
        s32 whiteColor = field<s32>(material, 0x70);
        s32 blackColor = field<s32>(material, 0x6C);
        TexEnvKind currentKind = mTexEnvKind;
        if ((u32)currentKind > 4) command2 = setTexEnvColors(flushRectsIfAny(command2), whiteColor, blackColor, true);
        s32 textureNum = material->mUsedFlags & 3;
        if (textureNum == 0) {
            if (mTexEnvKind != cTexEnvKind_NoTexture) {
                nngx::Command* command3 = flushRectsIfAny(command2);
                memcpy(command3, (void*)sNoTextureTexEnv, 0x18);
                field<s32>(command3, 0x18) = 0x1100;
                field<s32>(command3, 0x1C) = 0x200E0;
                nngx::Command* command4 = setTexEnvColors((nngx::Command*)((u8*)command3 + 0x20), whiteColor, blackColor, false);
                mTexEnvKind = cTexEnvKind_NoTexture;
                return command4;
            }
            if ((s32)mWhiteColor == whiteColor && (s32)mBlackColor == blackColor) return command2;
        } else {
            if (textureNum != 1) {
                if (textureNum == 2) return setTexEnvColors(setUpTexEnvTwoTextures(command2, material), whiteColor, blackColor, false);
                if (textureNum != 3) return command2;
                return setTexEnvColors(setUpTexEnvThreeTextures(command2, material), whiteColor, blackColor, false);
            }
            TexEnvKind texEnvKind = mTexEnvKind;
            if (texEnvKind != cTexEnvKind_OneTexture && texEnvKind != cTexEnvKind_OneAlphaTexture) {
                nngx::Command* command7 = flushRectsIfAny(command2);
                memcpy(command7, (void*)data_006A8624, 0x18);
                field<s32>(command7, 0x18) = 0x1100;
                field<s32>(command7, 0x1C) = 0x200E0;
                command2 = setTexEnvColors((nngx::Command*)((u8*)command7 + 0x20), whiteColor, blackColor, false);
                s32 format2 = (u32)(field<s32>(material->mMemory, 0x8) << 16) >> 0x18;
                if (format2 != 1 && format2 != 0x13) {
                    mTexEnvKind = cTexEnvKind_OneTexture;
                    return command2;
                }
                command7->mValue = command7->mValue & ~0xF | 0xE;
                mTexEnvKind = cTexEnvKind_OneAlphaTexture;
                return command2;
            }
            s32 format = (u32)(field<s32>(material->mMemory, 0x8) << 16) >> 0x18;
            if (format == 1 || format == 0x13) {
                if (texEnvKind != cTexEnvKind_OneAlphaTexture) {
                    nngx::Command* command6 = flushRectsIfAny(command2);
                    command2 = (nngx::Command*)((u8*)command6 + 0x8);
                    command6->mValue = 0xEE30E3E;
                    command6->mHeader = 0xF00C0;
                    mTexEnvKind = cTexEnvKind_OneAlphaTexture;
                }
            } else if (texEnvKind != cTexEnvKind_OneTexture) {
                nngx::Command* command5 = flushRectsIfAny(command2);
                command2 = (nngx::Command*)((u8*)command5 + 0x8);
                command5->mHeader = 0xF00C0;
                command5->mValue = 0xEE30E33;
                mTexEnvKind = cTexEnvKind_OneTexture;
            }
            if ((s32)mWhiteColor == whiteColor && (s32)mBlackColor == blackColor) return command2;
        }
        return setTexEnvColors(flushRectsIfAny(command2), whiteColor, blackColor, false);
    }
    TexEnvKind texEnvKind2 = mTexEnvKind;
    if (texEnvKind2 != cTexEnvKind_NoTexture && texEnvKind2 != cTexEnvKind_OneTexture && texEnvKind2 != cTexEnvKind_OneAlphaTexture) command2 = flushRectsIfAny(command);
    return command2;
}

void nw::lyt::Drawer::setRectFlags(s32 flags)
{
    s32 rectFlags = 0;
    s32 vtxColorFlags = rectFlags;
    if ((flags & 2) != 0) rectFlags = 128;
    if (flags == 0) {
        if ((flags & 4) == 0) goto LA;
    } else if ((flags & 0x40000000) == 0) {
        vtxColorFlags = 8;
        if ((flags & 4) == 0) goto LA;
    } else if ((flags & 4) == 0) {
        goto LA;
    }
    rectFlags |= 8;
LA:;
    if ((flags & 8) != 0) rectFlags |= 4;
    if ((flags & 16) != 0) rectFlags |= 32;
    if ((flags & 32) != 0) rectFlags |= 16;
    if ((flags & 0x10000) != 0) rectFlags |= 64;
    if ((flags & 0x20000) != 0) rectFlags |= 2;
    if ((flags & 0x40000) != 0) rectFlags |= 1;
    mRectFlags = rectFlags;
    mVtxColorFlags = vtxColorFlags;
}

void nw::lyt::Drawer::setVtxColors(sead::Color4u8* colors, u8 alpha)
{
    s32 cornerColors[17];
    s32 areAllWhite = 1;
    f32 globalAlpha = (f32)(u32)alpha * 0.003921569f;
    if (colors) {
        for (s32 i = 0; i < 4; i++) {
            s32 color = field<s32>(colors, i * 4);
            if ((s32)(color << 0x18 | (0xFF & (u32)color >> 8) << 16 | (0xFF & (u32)color >> 16) << 8 | (u32)color >> 0x18) == -1) {
                if (areAllWhite == 0) {
                    s32 corner = (s32)cornerColors + (i << 4);
                    field<f32>(corner, 0x0) = 1.0f;
                    field<f32>(corner, 0x4) = 1.0f;
                    field<f32>(corner, 0x8) = 1.0f;
                    field<f32>(corner, 0xC) = globalAlpha;
                }
            } else {
                s32 corner2 = (s32)cornerColors + (i << 4);
                sead::Color4u8* vtxColor = &colors[i];
                field<f32>(corner2, 0x0) = (f32)(u32)colors[i].r * 0.003921569f;
                field<f32>(corner2, 0x4) = (f32)(u32)vtxColor->g * 0.003921569f;
                field<f32>(corner2, 0x8) = (f32)(u32)vtxColor->b * 0.003921569f;
                s32 j = 0;
                field<f32>(corner2, 0xC) = (f32)(u32)vtxColor->a * 0.003921569f;
                while (areAllWhite != 0 && i > j) {
                    s32 previousCorner = (s32)cornerColors + (j << 4);
                    j++;
                    field<f32>(previousCorner, 0x0) = 1.0f;
                    field<f32>(previousCorner, 0x4) = 1.0f;
                    field<f32>(previousCorner, 0x8) = 1.0f;
                    field<f32>(previousCorner, 0xC) = globalAlpha;
                }
                areAllWhite = 0;
                field<f32>(corner2, 0xC) *= globalAlpha;
            }
        }
        if (areAllWhite == 0) {
            u8 sharedUniformNum = mSharedUniformNum;
            mColorIndex = (f32)(u32)sharedUniformNum;
            mSharedUniforms[sharedUniformNum].x = field<f32>(cornerColors, 0x0);
            mSharedUniforms[mSharedUniformNum].y = field<f32>(cornerColors, 0x4);
            mSharedUniforms[mSharedUniformNum].z = field<f32>(cornerColors, 0x8);
            mSharedUniforms[mSharedUniformNum].w = field<f32>(cornerColors, 0xC);
            mSharedUniforms[mSharedUniformNum + 1].x = field<f32>(cornerColors, 0x10);
            mSharedUniforms[mSharedUniformNum + 1].y = field<f32>(cornerColors, 0x14);
            mSharedUniforms[mSharedUniformNum + 1].z = field<f32>(cornerColors, 0x18);
            mSharedUniforms[mSharedUniformNum + 1].w = field<f32>(cornerColors, 0x1C);
            mSharedUniforms[mSharedUniformNum + 2].x = field<f32>(cornerColors, 0x20);
            mSharedUniforms[mSharedUniformNum + 2].y = field<f32>(cornerColors, 0x24);
            mSharedUniforms[mSharedUniformNum + 2].z = field<f32>(cornerColors, 0x28);
            mSharedUniforms[mSharedUniformNum + 2].w = field<f32>(cornerColors, 0x2C);
            mSharedUniforms[mSharedUniformNum + 3].x = field<f32>(cornerColors, 0x30);
            mSharedUniforms[mSharedUniformNum + 3].y = field<f32>(cornerColors, 0x34);
            mSharedUniforms[mSharedUniformNum + 3].z = field<f32>(cornerColors, 0x38);
            mSharedUniforms[mSharedUniformNum + 3].w = field<f32>(cornerColors, 0x3C);
            mSharedUniformNum += 4;
            return;
        }
    }
    mColorIndex = globalAlpha;
}

nngx::Command* nw::lyt::Drawer::setUpBlend(nngx::Command* command, nw::lyt::Material* material)
{
    s32 compareFunctions[9];
    s32 isFlushWritten = 0;
    if ((s32)(material->mContentFlags & 0x200) == 0) {
        if (!mIsAlphaTestOff) {
            nngx::Command* command2 = flushRectsIfAny(command);
            mIsAlphaTestOff = true;
            command2->mHeader = 0xF0111;
            command2->mValue = 1;
            field<s32>(command2, 0x8) = 0;
            field<s32>(command2, 0xC) = 0xF0104;
            isFlushWritten = 1;
            command = (nngx::Command*)((u8*)command2 + 0x10);
        }
    } else {
        nngx::Command* command3 = flushRectsIfAny(command);
        mIsAlphaTestOff = false;
        command3->mValue = 1;
        command3->mHeader = 0xF0111;
        u32 contentFlags = material->mContentFlags;
        isFlushWritten = 1;
        s32 texSrtNum = contentFlags << 0x1C >> 0x1E;
        u8* alphaCompare = &material->mMemory[(0x18 & contentFlags >> 1) + (contentFlags << 0x1E >> 0x19) + texSrtNum * 20];
        f32 reference = 0.5f + field<f32>(alphaCompare, 0x4) * 255.0f;
        f32 x2 = data_006A881C;
        f32 x3 = data_006A8820;
        f32 x4 = data_006A8824;
        f32 x5 = data_006A8828;
        f32 x6 = data_006A882C;
        f32 x7 = data_006A8830;
        f32 x8 = data_006A8834;
        (f32&)compareFunctions[0] = data_006A8818;
        (f32&)compareFunctions[1] = x2;
        (f32&)compareFunctions[2] = x3;
        (f32&)compareFunctions[3] = x4;
        (f32&)compareFunctions[4] = x5;
        (f32&)compareFunctions[5] = x6;
        (f32&)compareFunctions[6] = x7;
        (f32&)compareFunctions[7] = x8;
        command = (nngx::Command*)((u8*)command3 + 0x10);
        field<s32>(command3, 0x8) = compareFunctions[*alphaCompare] << 4 | (u8)toUInt(reference) << 8 | 1;
        field<s32>(command3, 0xC) = 0xF0104;
    }
    if ((s32)(material->mContentFlags & 0xC00) == 0) {
        if (!mIsDefaultBlend) {
            nngx::Command* command4 = flushRectsIfAny(command);
            mIsDefaultBlend = true;
            if (isFlushWritten == 0) {
                command4->mValue = 1;
                command4->mHeader = 0xF0111;
                command4 = (nngx::Command*)((u8*)command4 + 0x8);
            }
            memcpy(command4, (void*)sDefaultBlendCommands, 16);
            command = (nngx::Command*)((u8*)command4 + 0x10);
        }
    } else {
        nngx::Command* command5 = flushRectsIfAny(command);
        nngx::Command* command6 = command5;
        mIsDefaultBlend = false;
        if (isFlushWritten == 0) {
            command5->mValue = 1;
            command5->mHeader = 0xF0111;
            command6 = (nngx::Command*)((u8*)command5 + 0x8);
        }
        command = writeBlendMode(command6, material);
    }
    return command;
}

nngx::Command* nw::lyt::Drawer::setUpTextures(nngx::Command* command, nw::lyt::Material* material)
{
    s32 textureNumValue;
    s32 textureNumMax[2];
    u32 usedFlags = material->mUsedFlags;
    s32 isFirstRect = mRectNum == 0 ? 1 : 0;
    textureNumValue = usedFlags & 3;
    field<s32>(textureNumMax, 0x0) = 3;
    s32 textureNum = field<s32>((usedFlags & 3) > 3 ? textureNumMax : &textureNumValue, 0x0);
    if ((material->mFlags & 4) == 0) {
        s32 orientations = 0;
        s32 textureIndex = orientations;
        if (textureNum != 0) {
            u8* memory = material->mMemory;
            do {
                s32 shift = textureIndex << 1;
                s32 texMapFlags = field<s32>(memory, textureIndex * 32 + 0x8);
                textureIndex++;
                orientations = orientations | lsl((u32)(texMapFlags << 0xE) >> 0x1E, shift);
            } while ((u32)textureNum > (u32)textureIndex);
        }
        material->mTextureOrientations = (-1) & orientations << 1;
    }
    s32 isChanged = 0;
    s32 v8 = textureNum;
    s32 v9 = 0;
    s32 textureMask = isChanged;
    s32 commandIndex = isChanged;
    if ((u32)v8 > (u32)v9) {
        do {
            u8* texMap = &material->mMemory[commandIndex * 32];
            nngx::Command* textureCommand = &mTextureCommands[commandIndex * 4];
            textureMask |= lsl(1, commandIndex);
            if (field<s32>(textureCommand, 0x8) != (s32)((u32)field<s32>(texMap, 0xC) >> 3) || field<s32>(textureCommand, 0x18) != field<s32>(texMap, 0x14)) {
                isChanged = 1;
                textureCommand->mValue = field<s32>(texMap, 0x18);
                field<s32>(textureCommand, 0x8) = (u32)field<s32>(texMap, 0xC) >> 3;
                field<s32>(textureCommand, 0x10) = field<s32>(texMap, 0x1C);
                field<s32>(textureCommand, 0x18) = field<s32>(texMap, 0x14);
            }
            commandIndex++;
            v8 = commandIndex;
            v9 = textureNum;
        } while ((u32)v8 < (u32)v9);
    }
    s32 needsReset = isFirstRect | isChanged;
    if (needsReset != 0) {
        nngx::Command* command3 = flushRectsIfAny(command);
        command3->mValue = 0;
        command3->mHeader = 0x200080;
        field<s32>(command3, 0x8) = 0;
        command = (nngx::Command*)((u8*)command3 + 0x10);
        field<s32>(command3, 0xC) = 0;
    }
    s32 enableValue = textureMask | 0x11000;
    if (isFirstRect != 0) {
        s32 enableCommand = (s32)((u8*)command + 0x8);
        command->mValue = textureMask << 8;
        command->mHeader = 0x2006F;
        command = (nngx::Command*)((u8*)command + 0x10);
        field<s32>(enableCommand, 0x0) = enableValue;
        field<s32>(enableCommand, 0x4) = 0xB0080;
    }
    if (needsReset != 0) {
        nngx::Command* command4 = command;
        command = (nngx::Command*)((u8*)command + 0x8);
        command4->mValue = enableValue;
        command4->mHeader = 0x40080;
    }
    if (isChanged != 0) {
        memcpy(command, (void*)mTextureCommands, textureNum << 5);
        nngx::Command* command5 = &command[textureNum * 4];
        command = (nngx::Command*)((u8*)command5 + 0x8);
        command5->mValue = material->mTextureOrientations | 0x7FFF0000;
        command5->mHeader = 0xF02B0;
    }
    return command;
}

nngx::Command* nw::lyt::Drawer::writeBlendMode(nngx::Command* command, nw::lyt::Material* material)
{
    s32 tables[27];
    u32 contentFlags = material->mContentFlags;
    u8* memory = material->mMemory;
    s32 texSrtNum = contentFlags << 0x1C >> 0x1E;
    s32 blendOffset = (0x18 & contentFlags >> 1) + ((contentFlags << 0x1E >> 0x19) + texSrtNum * 0x14) + (8 & contentFlags >> 6);
    if (memory[blendOffset] == 0) {
        if (memory[blendOffset + 3] == 0) {
            copy<4>(tables, (void*)data_006A873C);
            memcpy(command, tables, 16);
            return (nngx::Command*)((u8*)command + 0x10);
        }
        memcpy(tables, (void*)data_006A87C4, 0x44);
        copy<4>((void*)((s32)tables + 0x48), (void*)data_006A8808);
        field<s32>(tables, 0x50) = field<s32>(tables, memory[blendOffset + 3] * 4);
        memcpy(command, (void*)((s32)tables + 0x48), 16);
        return (nngx::Command*)((u8*)command + 0x10);
    }
    f32 x = data_006A8750;
    f32 x2 = data_006A8754;
    f32 x3 = data_006A8758;
    f32 x4 = data_006A875C;
    f32 x5 = data_006A8760;
    field<f32>(tables, 0x40) = data_006A874C;
    field<f32>(tables, 0x44) = x;
    field<f32>(tables, 0x48) = x2;
    field<f32>(tables, 0x4C) = x3;
    field<f32>(tables, 0x50) = x4;
    field<f32>(tables, 0x54) = x5;
    f32 x6 = data_006A8768;
    f32 x7 = data_006A876C;
    f32 x8 = data_006A8770;
    f32 x9 = data_006A8774;
    f32 x10 = data_006A8778;
    f32 x11 = data_006A877C;
    f32 x12 = data_006A8780;
    field<f32>(tables, 0x0) = data_006A8764;
    field<f32>(tables, 0x4) = x6;
    field<f32>(tables, 0x8) = x7;
    field<f32>(tables, 0xC) = x8;
    field<f32>(tables, 0x10) = x9;
    field<f32>(tables, 0x14) = x10;
    field<f32>(tables, 0x18) = x11;
    field<f32>(tables, 0x1C) = x12;
    f32 x13 = data_006A8788;
    f32 x14 = data_006A878C;
    f32 x15 = data_006A8790;
    f32 x16 = data_006A8794;
    f32 x17 = data_006A8798;
    f32 x18 = data_006A879C;
    f32 x19 = data_006A87A0;
    field<f32>(tables, 0x20) = data_006A8784;
    field<f32>(tables, 0x24) = x13;
    field<f32>(tables, 0x28) = x14;
    field<f32>(tables, 0x2C) = x15;
    field<f32>(tables, 0x30) = x16;
    field<f32>(tables, 0x34) = x17;
    field<f32>(tables, 0x38) = x18;
    field<f32>(tables, 0x3C) = x19;
    if (2 != (s32)(contentFlags << 0x14 >> 0x1E)) {
        copy<4>((void*)((s32)tables + 0x58), (void*)data_006A87B4);
        s32 sourceFactor = field<s32>(tables, memory[blendOffset + 1] * 4);
        s32 equation = field<s32>(tables, memory[blendOffset] * 4 + 0x40);
        s32 destFactor = field<s32>(tables, memory[blendOffset + 2] * 4 + 0x20);
        field<s32>(tables, 0x60) = sourceFactor << 16 | destFactor << 0x14 | (equation | equation << 8) | sourceFactor << 0x18 | destFactor << 0x1C;
        memcpy(command, (void*)((s32)tables + 0x58), 16);
        return (nngx::Command*)((u8*)command + 0x10);
    }
    f32 x20 = data_006A87A8;
    f32 x21 = data_006A87AC;
    f32 x22 = data_006A87B0;
    u8* alphaBlend = &memory[blendOffset + 4];
    field<f32>(tables, 0x58) = data_006A87A4;
    field<f32>(tables, 0x5C) = x20;
    field<f32>(tables, 0x60) = x21;
    field<f32>(tables, 0x64) = x22;
    field<s32>(tables, 0x60) = field<s32>(tables, memory[blendOffset] * 4 + 0x40) | field<s32>(tables, *alphaBlend * 4 + 0x40) << 8 | (field<s32>(tables, memory[blendOffset + 1] * 4) << 16 | field<s32>(tables, memory[blendOffset + 2] * 4 + 0x20) << 0x14) | field<s32>(tables, alphaBlend[1] * 4) << 0x18 | field<s32>(tables, alphaBlend[2] * 4 + 0x20) << 0x1C;
    memcpy(command, (void*)((s32)tables + 0x58), 16);
    return (nngx::Command*)((u8*)command + 0x10);
}

nngx::Command* nw::lyt::Drawer::setUpTexCoords(nngx::Command* command, nw::lyt::DrawInfo* drawInfo, nw::lyt::Pane* pane, nw::lyt::Material* material, nw::lyt::TexCoordQuad* texCoords)
{
    nngx::Command* command2 = command;
    if ((material->mFlags & 4) == 0 || material->mUsesProjection) calculateTexCoords(drawInfo, pane, material, texCoords);
    u8 texCoordUniformNum = material->mTexCoordUniformNum;
    u8 texCoordMode = material->mTexCoordMode;
    if (mTexCoordNum != texCoordUniformNum) {
        nngx::Command* command3 = command2;
        if (mRectNum != 0) command3 = flushRects(command3);
        command2 = command3;
        mTexCoordNum = texCoordUniformNum;
    }
    if (texCoordUniformNum != 0) {
        if (texCoordUniformNum >= 2) {
            nngx::Command* command4 = command2;
            if (mRectNum != 0) command4 = flushRects(command4);
            command2 = command4;
        }
        u8 rectUniformNum = mRectUniformNum;
        mTexCoordIndex = (f32)(u32)(rectUniformNum + 32);
        memcpy(&mRectUniforms[rectUniformNum], (void*)material->mTexCoordUniforms, texCoordUniformNum << 4);
        mRectUniformNum += texCoordUniformNum;
    }
    mTexCoordMode = texCoordMode;
    return command2;
}

nngx::Command* nw::lyt::Drawer::flushRects(nngx::Command* command)
{
    u8 rectNum = mRectNum;
    nngx::Command* command2 = flushRectIndices(command);
    u8 sharedUniformNum = mSharedUniformNum;
    if (sharedUniformNum > mSharedUniformStart) command2 = flushSharedUniforms(command2, sharedUniformNum);
    if (mRectUniformNum > mRectUniformStart) command2 = flushRectUniforms(command2, 0);
    command2->mValue = mTexCoordNum;
    command2->mHeader = 0xF02B1;
    return writeDrawCommands(writeIndexArray((nngx::Command*)((u8*)command2 + 0x8), rectNum));
}

nngx::Command* nw::lyt::Drawer::resetTextures(nngx::Command* command, bool clearsCache)
{
    mTextureCommands[1].mValue = 0;
    mTextureCommands[5].mValue = 0;
    mTextureCommands[9].mValue = 0;
    if (clearsCache) command = nw::font::writeTexturesOff(command);
    return command;
}

nngx::Command* nw::lyt::Drawer::setUpTexEnvTwoTextures(nngx::Command* command, nw::lyt::Material* material)
{
    s32 end;
    void* secondStage;
    s32 combineValue;
    nngx::Command* command2 = flushRectsIfAny(command);
    s32 mode = 0;
    s32 isAlphaMultiplied = mode;
    if ((s32)(material->mUsedFlags & 0x1C0) != 0) {
        u32 contentFlags = material->mContentFlags;
        s32 texSrtNum = contentFlags << 0x1C >> 0x1E;
        s32 indirectNum = contentFlags << 0x13 >> 0x1F;
        u8* texEnvStage = &material->mMemory[(contentFlags << 0x1E >> 0x19) + texSrtNum * 20 + (0x18 & contentFlags >> 1) + (8 & contentFlags >> 6) + (0xC & contentFlags >> 8) + indirectNum * 12];
        mode = *texEnvStage;
        if (mode != 1 && mode != 2) mode = mode == 3 ? 4 : (mode != 5 ? 0 : 3);
        isAlphaMultiplied = texEnvStage[1] == 1 ? 1 : 0;
    }
    if (mode == 1) {
        memcpy(command2, (void*)data_006A8624, 0x18);
        secondStage = (u8*)command2 + 0x18;
        combineValue = (s32)((u8*)command2 + 0x24);
        memcpy(secondStage, (void*)data_006A866C, 0x18);
        end = (s32)((u8*)secondStage + 0x20);
        field<s32>(secondStage, 0x18) = 0x2200;
        field<s32>(secondStage, 0x1C) = 0x200E0;
    } else if (mode == 2) {
        memcpy(command2, (void*)data_006A863C, 0x18);
        secondStage = (u8*)command2 + 0x18;
        combineValue = (s32)((u8*)command2 + 0x24);
        memcpy(secondStage, (void*)data_006A8684, 0x18);
        end = (s32)((u8*)secondStage + 0x20);
        field<s32>(secondStage, 0x18) = 0x2200;
        field<s32>(secondStage, 0x1C) = 0x200E0;
    } else if (mode == 3) {
        memcpy(command2, (void*)data_006A863C, 0x18);
        secondStage = (u8*)command2 + 0x18;
        combineValue = (s32)((u8*)command2 + 0x24);
        memcpy(secondStage, (void*)data_006A869C, 0x18);
        memcpy((u8*)secondStage + 0x18, (void*)data_006A86FC, 0x18);
        end = (s32)((u8*)secondStage + 0x38);
        field<s32>(secondStage, 0x30) = 0x2500;
        field<s32>(secondStage, 0x34) = 0x200E0;
    } else if (mode == 4) {
        memcpy(command2, (void*)data_006A863C, 0x18);
        secondStage = (u8*)command2 + 0x18;
        combineValue = (s32)((u8*)command2 + 0x24);
        memcpy(secondStage, (void*)data_006A869C, 0x18);
        memcpy((u8*)secondStage + 0x18, (void*)data_006A8714, 0x18);
        field<s32>(secondStage, 0x30) = 0x2500;
        field<s32>(secondStage, 0x34) = 0x200E0;
        end = (s32)((u8*)secondStage + 0x38);
    } else {
        memcpy(command2, (void*)data_006A8624, 0x18);
        secondStage = (u8*)command2 + 0x18;
        combineValue = (s32)((u8*)command2 + 0x24);
        memcpy(secondStage, (void*)data_006A8654, 0x18);
        end = (s32)((u8*)secondStage + 0x20);
        field<s32>(secondStage, 0x18) = 0x2200;
        field<s32>(secondStage, 0x1C) = 0x200E0;
    }
    s32 format = (u32)(field<s32>(material->mMemory, 0x8) << 16) >> 0x18;
    if (format == 1 || format == 0x13) command2->mValue = command2->mValue & ~0xF | 0xE;
    s32 format2 = (u32)(field<s32>(material->mMemory, 0x28) << 16) >> 0x18;
    if (format2 == 1 || format2 == 0x13) field<s32>(secondStage, 0x0) = field<s32>(secondStage, 0x0) & ~0xF | 0xE;
    s32 combine = field<s32>(combineValue, 0x0);
    field<s32>(combineValue, 0x0) = isAlphaMultiplied != 1 ? combine | 0x20000 : combine | 0x10000;
    mTexEnvKind = cTexEnvKind_TwoTextures;
    return (nngx::Command*)end;
}

nngx::Command* nw::lyt::Drawer::setUpTexEnvThreeTextures(nngx::Command* command, nw::lyt::Material* material)
{
    void* thirdStage;
    void* secondStage;
    s32 combineValue;
    s32 combineValue2;
    s32 lastStage;
    nngx::Command* command2 = flushRectsIfAny(command);
    u32 usedFlags = material->mUsedFlags;
    s32 mode = 0;
    nngx::Command* command3 = command2;
    s32 isAlphaMultiplied = mode;
    s32 mode2 = mode;
    s32 isAlphaMultiplied2 = mode;
    if ((s32)(usedFlags & 0x1C0) != 0) {
        u32 contentFlags = material->mContentFlags;
        s32 texSrtNum = contentFlags << 0x1C >> 0x1E;
        s32 indirectNum = contentFlags << 0x13 >> 0x1F;
        u8* texEnvStage = &material->mMemory[(contentFlags << 0x1E >> 0x19) + texSrtNum * 20 + (0x18 & contentFlags >> 1) + (8 & contentFlags >> 6) + (0xC & contentFlags >> 8) + indirectNum * 12];
        mode = *texEnvStage;
        if (mode != 1 && mode != 2) mode = mode == 3 ? 4 : (mode != 5 ? 0 : 3);
        isAlphaMultiplied = texEnvStage[1] == 1 ? 1 : 0;
    }
    if (1 < usedFlags << 0x17 >> 0x1D) {
        u32 contentFlags2 = material->mContentFlags;
        s32 texSrtNum2 = contentFlags2 << 0x1C >> 0x1E;
        s32 indirectNum2 = contentFlags2 << 0x13 >> 0x1F;
        u8* texEnvStage2 = &material->mMemory[(8 & contentFlags2 >> 6) + (contentFlags2 << 0x1E >> 0x19) + texSrtNum2 * 20 + (0x18 & contentFlags2 >> 1) + (0xC & contentFlags2 >> 8) + indirectNum2 * 12];
        u8 resMode2 = texEnvStage2[4];
        mode2 = resMode2 == 1 ? 1 : (resMode2 == 2 ? 2 : (resMode2 == 3 ? 4 : (resMode2 != 5 ? 0 : 3)));
        isAlphaMultiplied2 = texEnvStage2[5] == 1 ? 1 : 0;
    }
    if (mode == 1) {
        memcpy(command3, (void*)data_006A8624, 0x18);
        secondStage = (u8*)command3 + 0x18;
        combineValue = (s32)((u8*)command3 + 0x24);
        memcpy(secondStage, (void*)data_006A866C, 0x18);
        thirdStage = (u8*)secondStage + 0x18;
    } else if (mode == 2) {
        memcpy(command3, (void*)data_006A863C, 0x18);
        secondStage = (u8*)command3 + 0x18;
        combineValue = (s32)((u8*)command3 + 0x24);
        memcpy(secondStage, (void*)data_006A8684, 0x18);
        thirdStage = (u8*)secondStage + 0x18;
    } else {
        memcpy(command3, (void*)data_006A8624, 0x18);
        secondStage = (u8*)command3 + 0x18;
        combineValue = (s32)((u8*)command3 + 0x24);
        memcpy(secondStage, (void*)data_006A8654, 0x18);
        thirdStage = (u8*)secondStage + 0x18;
    }
    s32 format = (u32)(field<s32>(material->mMemory, 0x8) << 16) >> 0x18;
    if (format == 1 || format == 0x13) command3->mValue = command3->mValue & ~0xF | 0xE;
    s32 format2 = (u32)(field<s32>(material->mMemory, 0x28) << 16) >> 0x18;
    if (format2 == 1 || format2 == 0x13) field<s32>(secondStage, 0x0) = field<s32>(secondStage, 0x0) & ~0xF | 0xE;
    s32 combine = field<s32>(combineValue, 0x0);
    field<s32>(combineValue, 0x0) = isAlphaMultiplied != 1 ? combine | 0x20000 : combine | 0x10000;
    if (mode2 == 1) {
        combineValue2 = (s32)((u8*)thirdStage + 0xC);
        memcpy(thirdStage, (void*)data_006A86CC, 0x18);
        lastStage = (s32)((u8*)thirdStage + 0x18);
    } else {
        combineValue2 = (s32)((u8*)thirdStage + 0xC);
        if (mode2 == 2) {
            memcpy(thirdStage, (void*)data_006A86E4, 0x18);
            lastStage = (s32)((u8*)thirdStage + 0x18);
        } else {
            memcpy(thirdStage, (void*)data_006A86B4, 0x18);
            lastStage = (s32)((u8*)thirdStage + 0x18);
        }
    }
    s32 format3 = (u32)(field<s32>(material->mMemory, 0x48) << 16) >> 0x18;
    if (format3 == 1 || format3 == 0x13) field<s32>(thirdStage, 0x0) = field<s32>(thirdStage, 0x0) & ~0xF | 0xE;
    s32 combine2 = field<s32>(combineValue2, 0x0);
    field<s32>(combineValue2, 0x0) = isAlphaMultiplied2 != 1 ? combine2 | 0x20000 : combine2 | 0x10000;
    field<s32>(lastStage, 0x0) = 0x4400;
    field<s32>(lastStage, 0x4) = 0x200E0;
    mTexEnvKind = cTexEnvKind_ThreeTextures;
    return (nngx::Command*)(lastStage + 8);
}

nngx::Command* nw::lyt::Drawer::drawFrameOneTexture(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition, nw::lyt::WindowFrameSize* frameSize)
{
    f32 x;
    nngx::Command* command2 = command;
    if (window->mFrameNum != 0) {
        nw::lyt::Material* material = window->mFrames->mMaterial;
        if (material && (s32)(material->mUsedFlags & 3) != 0) {
            nngx::Command* command3 = setUpFrameTexCoords(setUpFrameTextures(setUpTexEnv(command2, material), material), drawInfo, window, material);
            s32 usesVtxColors = window->mWindowFlags & 1;
            s32 rectFlags = sFourFrameFlips[0] | sAroundTextureFlips[0];
            if (usesVtxColors == 0) rectFlags |= 0x40000000;
            setRectFlags(rectFlags);
            u8 rectUniformNum = mRectUniformNum;
            f32 width = window->mSize.x - frameSize->mRight;
            f32 positionX = basePosition->x;
            f32 positionY = basePosition->y;
            f32 top = frameSize->mTop;
            sead::Vector4f* rect = &mRectUniforms[(u8)rectUniformNum];
            mRectIndex = (f32)(u32)(rectUniformNum + 32);
            u8 rectUniformNum2 = mRectUniformNum;
            rect->x = width;
            rect->y = top;
            rect->z = positionX;
            rect->w = positionY;
            mRectUniformNum = rectUniformNum2 + 1;
            addRect();
            nngx::Command* command4 = reserveRects(command3, 1, 0, 1, false);
            s32 rectFlags2 = sAroundTextureFlips[1] | sFourFrameFlips[1];
            if (usesVtxColors == 0) rectFlags2 |= 0x40000000;
            setRectFlags(rectFlags2);
            u8 rectUniformNum3 = mRectUniformNum;
            f32 positionY2 = basePosition->y;
            sead::Vector4f* rect2 = &mRectUniforms[(u8)rectUniformNum3];
            f32 positionX2 = basePosition->x + window->mSize.x - frameSize->mRight;
            f32 height2 = window->mSize.y - frameSize->mBottom;
            f32 right = frameSize->mRight;
            mRectIndex = (f32)(u32)(rectUniformNum3 + 32);
            u8 rectUniformNum4 = mRectUniformNum;
            rect2->x = right;
            rect2->y = height2;
            rect2->z = positionX2;
            rect2->w = positionY2;
            mRectUniformNum = rectUniformNum4 + 1;
            addRect();
            nngx::Command* command5 = reserveRects(command4, 1, 0, 1, false);
            s32 rectFlags3 = sAroundTextureFlips[4] | sFourFrameFlips[3];
            if (usesVtxColors == 0) rectFlags3 |= 0x40000000;
            setRectFlags(rectFlags3);
            u8 rectUniformNum5 = mRectUniformNum;
            f32 positionX3 = basePosition->x + frameSize->mLeft;
            f32 bottom = frameSize->mBottom;
            sead::Vector4f* rect3 = &mRectUniforms[(u8)rectUniformNum5];
            f32 positionY3 = basePosition->y - window->mSize.y + frameSize->mBottom;
            f32 width3 = window->mSize.x - frameSize->mLeft;
            mRectIndex = (f32)(u32)(rectUniformNum5 + 32);
            u8 rectUniformNum6 = mRectUniformNum;
            rect3->x = width3;
            rect3->y = bottom;
            rect3->z = positionX3;
            rect3->w = positionY3;
            mRectUniformNum = rectUniformNum6 + 1;
            addRect();
            nngx::Command* command6 = reserveRects(command5, 1, 0, 1, false);
            s32 rectFlags4 = sAroundTextureFlips[2] | sFourFrameFlips[2];
            if (usesVtxColors == 0) rectFlags4 |= 0x40000000;
            setRectFlags(rectFlags4);
            u8 rectUniformNum7 = mRectUniformNum;
            f32 positionY4 = basePosition->y - frameSize->mTop;
            f32 positionX4 = basePosition->x;
            f32 height4 = window->mSize.y - frameSize->mTop;
            f32 left = frameSize->mLeft;
            sead::Vector4f* rect4 = &mRectUniforms[(u8)rectUniformNum7];
            mRectIndex = (f32)(u32)(rectUniformNum7 + 32);
            u8 rectUniformNum8 = mRectUniformNum;
            rect4->x = left;
            rect4->y = height4;
            rect4->z = positionX4;
            rect4->w = positionY4;
            mRectUniformNum = rectUniformNum8 + 1;
            addRect();
            command2 = command6;
        }
    }
    return command2;
}

nngx::Command* nw::lyt::Drawer::drawFrameFourTextures(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition, nw::lyt::WindowFrameSize* frameSize)
{
    s32 sizes[8];
    s32 positions[9];
    f32 x;
    nngx::Command* command2 = command;
    __aeabi_vec_ctor_nocookie_nodtor(sizes, (void*)&constructVector2f, 8, 4);
    copy<2>(positions, basePosition);
    field<f32>(sizes, 0x0) = window->mSize.x - frameSize->mRight;
    field<s32>(sizes, 0x4) = bits(frameSize->mTop);
    s32 y = bits(basePosition->y);
    field<f32>(positions, 0x8) = basePosition->x + window->mSize.x - frameSize->mRight;
    field<s32>(positions, 0xC) = y;
    field<s32>(sizes, 0x8) = bits(frameSize->mRight);
    field<f32>(sizes, 0xC) = window->mSize.y - frameSize->mBottom;
    f32 leftBottomY = basePosition->y - frameSize->mTop;
    field<s32>(positions, 0x10) = bits(basePosition->x);
    field<f32>(positions, 0x14) = leftBottomY;
    field<s32>(sizes, 0x10) = bits(frameSize->mLeft);
    field<f32>(sizes, 0x14) = window->mSize.y - frameSize->mTop;
    s32 i = 0;
    f32 rightBottomY = basePosition->y - window->mSize.y + frameSize->mBottom;
    field<f32>(positions, 0x18) = basePosition->x + frameSize->mLeft;
    field<f32>(positions, 0x1C) = rightBottomY;
    field<f32>(sizes, 0x18) = window->mSize.x - frameSize->mLeft;
    field<s32>(sizes, 0x1C) = bits(frameSize->mBottom);
    if ((window->mWindowFlags & 2) == 0) {
        do {
            s32 frameIndex = (u8)i;
            if (window->mFrameNum > (u32)frameIndex) {
                nw::lyt::Material* material = window->mFrames[frameIndex].mMaterial;
                if (material && (s32)(material->mUsedFlags & 3) != 0) {
                    u8 rectNum = mRectNum;
                    nngx::Command* command3 = command2;
                    if (((u32)(rectNum + 1) > 0x17 || mSharedUniformNum > 32 || (u32)(mRectUniformNum + 7) > 32) && rectNum != 0) command3 = flushRects(command3);
                    command2 = setUpTexCoords(setUpFrameTextures(setUpTexEnv(command3, material), material), drawInfo, window, material, NULL);
                    s32 textureFlip = (u8)i;
                    s32 frameIndex2 = textureFlip;
                    if ((u32)frameIndex2 < 8) textureFlip = window->mFrames[textureFlip].mTextureFlip;
                    u8 windowFlags = window->mWindowFlags;
                    if ((u32)frameIndex2 >= 8) textureFlip = 0;
                    s32 rectFlags = sFourFrameFlips[(u8)i] | sAroundTextureFlips[textureFlip];
                    if ((windowFlags & 1) == 0) rectFlags |= 0x40000000;
                    setRectFlags(rectFlags);
                    s32 size = (s32)sizes + (i << 3);
                    s32 position = (s32)positions + (i << 3);
                    u8 rectUniformNum = mRectUniformNum;
                    f32 positionX = field<f32>(position, 0x0);
                    f32 positionY = field<f32>(position, 0x4);
                    f32 width = field<f32>(size, 0x0);
                    f32 height = field<f32>(size, 0x4);
                    sead::Vector4f* rect = &mRectUniforms[(u8)rectUniformNum];
                    mRectIndex = (f32)(u32)(rectUniformNum + 32);
                    u8 rectUniformNum2 = mRectUniformNum;
                    rect->z = positionX;
                    rect->w = positionY;
                    rect->x = width;
                    rect->y = height;
                    mRectUniformNum = rectUniformNum2 + 1;
                    addRect();
                }
            }
            i++;
        } while (i <= 3);
    } else {
        s32 isFirst = 1;
        do {
            s32 frameIndex3 = (u8)i;
            if (window->mFrameNum > (u32)frameIndex3) {
                nw::lyt::Material* material2 = window->mFrames[frameIndex3].mMaterial;
                if (material2 && (s32)(material2->mUsedFlags & 3) != 0) {
                    if (isFirst == 0) {
                        u8 rectNum2 = mRectNum;
                        nngx::Command* command4 = command2;
                        if (((u32)(rectNum2 + 1) > 0x17 || mSharedUniformNum > 32 || (u32)(mRectUniformNum + 1) > 32) && rectNum2 != 0) command4 = flushRects(command4);
                        command2 = setUpFrameTextures(command4, material2);
                    } else {
                        command2 = setUpFrameTexCoords(setUpFrameTextures(setUpTexEnv(command2, material2), material2), drawInfo, window, material2);
                        isFirst = 0;
                    }
                    s32 rectFlags2 = sFourFrameFlips[(u8)i] | sAroundTextureFlips[((u8)i < 8 ? window->mFrames[(u8)i].mTextureFlip : 0)];
                    if ((window->mWindowFlags & 1) == 0) rectFlags2 |= 0x40000000;
                    setRectFlags(rectFlags2);
                    s32 size2 = (s32)sizes + (i << 3);
                    u8 rectUniformNum3 = mRectUniformNum;
                    s32 position2 = (s32)positions + (i << 3);
                    f32 width2 = field<f32>(size2, 0x0);
                    f32 height2 = field<f32>(size2, 0x4);
                    f32 positionX2 = field<f32>(position2, 0x0);
                    f32 positionY2 = field<f32>(position2, 0x4);
                    sead::Vector4f* rect2 = &mRectUniforms[(u8)rectUniformNum3];
                    mRectIndex = (f32)(u32)(rectUniformNum3 + 32);
                    u8 rectUniformNum4 = mRectUniformNum;
                    rect2->x = width2;
                    rect2->y = height2;
                    rect2->z = positionX2;
                    rect2->w = positionY2;
                    mRectUniformNum = rectUniformNum4 + 1;
                    addRect();
                }
            }
            i++;
        } while (i <= 3);
    }
    return command2;
}

nngx::Command* nw::lyt::Drawer::drawFrameEightTextures(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition, nw::lyt::WindowFrameSize* frameSize)
{
    s32 rects[33];
    s32 i = 0;
    f32 width = window->mSize.x;
    f32 height = window->mSize.y;
    f32 baseX = basePosition->x;
    f32 baseY = basePosition->y;
    f32 right = frameSize->mRight;
    f32 bottom = frameSize->mBottom;
    f32 left = frameSize->mLeft;
    f32 top = frameSize->mTop;
    field<f32>(rects, 0x0) = baseX;
    field<f32>(rects, 0x4) = baseY;
    f32 rightX = baseX + width - right;
    f32 bottomY = baseY - height + bottom;
    nngx::Command* command2 = command;
    f32 middleHeight = height - top - bottom;
    f32 middleWidth = width - left - right;
    field<f32>(rects, 0x10) = rightX;
    field<f32>(rects, 0x8) = left;
    field<f32>(rects, 0xC) = top;
    field<f32>(rects, 0x24) = bottomY;
    field<f32>(rects, 0x28) = left;
    field<f32>(rects, 0x2C) = bottom;
    field<f32>(rects, 0x30) = rightX;
    field<f32>(rects, 0x34) = bottomY;
    field<f32>(rects, 0x14) = baseY;
    field<f32>(rects, 0x18) = right;
    field<f32>(rects, 0x38) = right;
    field<f32>(rects, 0x3C) = bottom;
    field<f32>(rects, 0x1C) = top;
    field<f32>(rects, 0x20) = baseX;
    field<f32>(rects, 0x40) = baseX;
    field<f32>(rects, 0x44) = baseY - top;
    field<f32>(rects, 0x48) = left;
    field<f32>(rects, 0x4C) = middleHeight;
    field<f32>(rects, 0x50) = rightX;
    field<f32>(rects, 0x54) = baseY - top;
    field<f32>(rects, 0x58) = right;
    field<f32>(rects, 0x5C) = middleHeight;
    field<f32>(rects, 0x60) = baseX + left;
    field<f32>(rects, 0x64) = baseY;
    field<f32>(rects, 0x68) = middleWidth;
    field<f32>(rects, 0x6C) = top;
    field<f32>(rects, 0x70) = baseX + left;
    field<f32>(rects, 0x74) = bottomY;
    field<f32>(rects, 0x78) = middleWidth;
    field<f32>(rects, 0x7C) = bottom;
    if ((window->mWindowFlags & 2) == 0) {
        do {
            s32 frameIndex = (u8)i;
            if (window->mFrameNum > (u32)frameIndex) {
                nw::lyt::Material* material = window->mFrames[frameIndex].mMaterial;
                if (material && (s32)(material->mUsedFlags & 3) != 0) {
                    u8 rectNum = mRectNum;
                    nngx::Command* command3 = command2;
                    if (((u32)(rectNum + 1) > 0x17 || mSharedUniformNum > 32 || (u32)(mRectUniformNum + 7) > 32) && rectNum != 0) command3 = flushRects(command3);
                    command2 = setUpTexCoords(setUpFrameTextures(setUpTexEnv(command3, material), material), drawInfo, window, material, NULL);
                    s32 rectFlags = sEightFrameFlips[(u8)i] | sEightFrameTextureFlips[((u8)i < 8 ? window->mFrames[(u8)i].mTextureFlip : 0)];
                    if ((window->mWindowFlags & 1) == 0) rectFlags |= 0x40000000;
                    setRectFlags(rectFlags);
                    s32 rectData = (s32)rects + (i << 4);
                    u8 rectUniformNum = mRectUniformNum;
                    f32 positionX = field<f32>(rectData, 0x0);
                    f32 positionY = field<f32>(rectData, 0x4);
                    f32 rectWidth = field<f32>(rectData, 0x8);
                    f32 rectHeight = field<f32>(rectData, 0xC);
                    sead::Vector4f* rect = &mRectUniforms[(u8)rectUniformNum];
                    mRectIndex = (f32)(u32)(rectUniformNum + 32);
                    u8 rectUniformNum2 = mRectUniformNum;
                    rect->x = rectWidth;
                    rect->y = rectHeight;
                    rect->z = positionX;
                    rect->w = positionY;
                    mRectUniformNum = rectUniformNum2 + 1;
                    addRect();
                }
            }
            i++;
        } while (i < 8);
    } else {
        s32 isFirst = 1;
        do {
            s32 frameIndex2 = (u8)i;
            if (window->mFrameNum > (u32)frameIndex2) {
                nw::lyt::Material* material2 = window->mFrames[frameIndex2].mMaterial;
                if (material2 && (s32)(material2->mUsedFlags & 3) != 0) {
                    if (isFirst == 0) {
                        u8 rectNum2 = mRectNum;
                        nngx::Command* command4 = command2;
                        if (((u32)(rectNum2 + 1) > 0x17 || mSharedUniformNum > 32 || (u32)(mRectUniformNum + 1) > 32) && rectNum2 != 0) command4 = flushRects(command4);
                        command2 = setUpFrameTextures(command4, material2);
                    } else {
                        command2 = setUpFrameTexCoords(setUpFrameTextures(setUpTexEnv(command2, material2), material2), drawInfo, window, material2);
                        isFirst = 0;
                    }
                    s32 textureFlip = (u8)i;
                    s32 frameIndex3 = textureFlip;
                    s32 frameIndex4 = (u8)i;
                    if ((u32)frameIndex3 < 8) textureFlip = window->mFrames[textureFlip].mTextureFlip;
                    u8 windowFlags = window->mWindowFlags;
                    if ((u32)frameIndex3 >= 8) textureFlip = 0;
                    s32 rectFlags2 = sEightFrameFlips[frameIndex4] | sEightFrameTextureFlips[textureFlip];
                    if ((windowFlags & 1) == 0) rectFlags2 |= 0x40000000;
                    setRectFlags(rectFlags2);
                    u8 rectUniformNum3 = mRectUniformNum;
                    s32 rectData2 = (s32)rects + (i << 4);
                    f32 positionX2 = field<f32>(rectData2, 0x0);
                    f32 positionY2 = field<f32>(rectData2, 0x4);
                    f32 rectWidth2 = field<f32>(rectData2, 0x8);
                    f32 rectHeight2 = field<f32>(rectData2, 0xC);
                    sead::Vector4f* rect2 = &mRectUniforms[(u8)rectUniformNum3];
                    mRectIndex = (f32)(u32)(rectUniformNum3 + 32);
                    u8 rectUniformNum4 = mRectUniformNum;
                    rect2->x = rectWidth2;
                    rect2->y = rectHeight2;
                    rect2->z = positionX2;
                    rect2->w = positionY2;
                    mRectUniformNum = rectUniformNum4 + 1;
                    addRect();
                }
            }
            i++;
        } while (i < 8);
    }
    return command2;
}

nngx::Command* nw::lyt::Drawer::drawWindowContent(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition, nw::lyt::WindowFrameSize* frameSize)
{
    f32 positionX;
    f32 positionY;
    f32 height;
    f32 width;
    window->nw::lyt::Pane::getMaterial();
    if ((window->mWindowFlags & 1) == 0) {
        setRectFlags(0);
    } else {
        setRectFlags(0xD00);
    }
    if ((window->mWindowFlags & 8) == 0) {
        f32 left = frameSize->mLeft;
        positionX = basePosition->x + left;
        positionY = basePosition->y - frameSize->mTop;
        height = window->mSize.y - frameSize->mTop - frameSize->mBottom;
        width = window->mSize.x - left - frameSize->mRight;
    } else {
        f32 top = frameSize->mTop;
        f32 x5 = (f32)window->mInflation[0] * 0.0625f;
        f32 x6 = (f32)window->mInflation[2] * 0.0625f;
        positionX = basePosition->x + frameSize->mLeft - x5;
        positionY = basePosition->y - top + x6;
        height = window->mSize.y - top + x6 - frameSize->mBottom + (f32)window->mInflation[3] * 0.0625f;
        width = window->mSize.x - frameSize->mLeft + x5 - frameSize->mRight + (f32)window->mInflation[1] * 0.0625f;
    }
    u8 rectUniformNum = mRectUniformNum;
    sead::Vector4f* rect = &mRectUniforms[(u8)rectUniformNum];
    mRectIndex = (f32)(u32)(rectUniformNum + 32);
    u8 rectUniformNum2 = mRectUniformNum;
    rect->z = positionX;
    rect->w = positionY;
    rect->x = width;
    rect->y = height;
    mRectUniformNum = rectUniformNum2 + 1;
    addRect();
    return command;
}

nngx::Command* nw::lyt::Drawer::reserveRects(nngx::Command* command, s32 rectNum, s32 sharedUniformNum, s32 rectUniformNum, bool resetsShared)
{
    u8 rectNum2 = mRectNum;
    nngx::Command* command2 = command;
    if ((u32)(rectNum2 + rectNum) > 0x17 || (u32)(mSharedUniformNum + sharedUniformNum) > 32 || (u32)(mRectUniformNum + rectUniformNum) > 32) {
        if (rectNum2 != 0) command2 = flushRects(command2);
        if (resetsShared) {
            mSharedUniformNum = 0;
            mSharedUniformStart = 0;
        }
    }
    return command2;
}

nngx::Command* nw::lyt::Drawer::drawAroundWindow(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition)
{
    nw::lyt::WindowFrameSize frameSize;
    nngx::Command* command2 = command;
    frameSize.mLeft = (f32)(u32)window->mFrameSize[0];
    frameSize.mRight = (f32)(u32)window->mFrameSize[1];
    frameSize.mTop = (f32)(u32)window->mFrameSize[2];
    frameSize.mBottom = (f32)(u32)window->mFrameSize[3];
    u8 frameNum = window->mFrameNum;
    if (frameNum == 1) {
        command2 = drawFrameOneTexture(command2, window, drawInfo, basePosition, &frameSize);
    } else if (frameNum == 4) {
        command2 = drawFrameFourTextures(command2, window, drawInfo, basePosition, &frameSize);
    } else if (frameNum == 8) {
        command2 = drawFrameEightTextures(command2, window, drawInfo, basePosition, &frameSize);
    }
    if ((window->mWindowFlags & 4) == 0 && window->mContentMaterial) {
        nngx::Command* command3 = reserveRects(command2, 1, 0, 7, false);
        if ((window->mWindowFlags & 1) == 0) setVtxColors(&window->mVtxColors[0], window->mGlobalAlpha);
        nw::lyt::Material* contentMaterial = window->mContentMaterial;
        command2 = drawWindowContent(setUpTexCoords(setUpTextures(setUpTexEnv(command3, contentMaterial), contentMaterial), drawInfo, window, contentMaterial, window->mTexCoords.mQuads), window, drawInfo, basePosition, &frameSize);
    }
    return command2;
}

nngx::Command* nw::lyt::Drawer::setTexEnvColors(nngx::Command* command, u32 white, u32 black, bool isForced)
{
    nngx::Command* command2 = command;
    if (isForced || (s32)mWhiteColor != (s32)white) {
        command2->mValue = white;
        command2->mHeader = 0xF00DB;
        command2 = (nngx::Command*)((u8*)command2 + 0x8);
        mWhiteColor = white;
        if (isForced) goto L12;
    }
    if ((s32)mBlackColor == (s32)black) return command2;
L12:;
    nngx::Command* command3 = command2;
    command2 = (nngx::Command*)((u8*)command2 + 0x8);
    command3->mHeader = 0xF00F3;
    command3->mValue = black;
    mBlackColor = black;
    return command2;
}

nngx::Command* nw::lyt::Drawer::setUpFrameTextures(nngx::Command* command, nw::lyt::Material* material)
{
    s32 textureNumValue;
    s32 textureSizes[12];
    s32 textureNumMax;
    nngx::Command* command2 = setUpTextures(command, material);
    s32 textureNumPtr = (s32)&textureNumValue;
    s32 usedTextureNum = material->mUsedFlags & 3;
    if ((u32)usedTextureNum > 3) textureNumPtr = (s32)&textureNumMax;
    textureNumValue = usedTextureNum;
    textureNumMax = 3;
    s32 textureNum = field<s32>(textureNumPtr, 0x0);
    s32 i = 0;
    if (textureNum != 0) {
        do {
            s32 textureSize = (s32)textureSizes + (i << 4);
            u8* texMap = &material->mMemory[i * 32];
            i++;
            u16 width = field<u16>(texMap, 0x4);
            u16 height = field<u16>(texMap, 0x6);
            f32 physicalWidth = (f32)(u32)field<u16>(texMap, 0x10);
            f32 physicalHeight = (f32)(u32)field<u16>(texMap, 0x12);
            field<f32>(textureSize, 0x0) = 1.0f / (f32)(u32)width;
            field<f32>(textureSize, 0x4) = 1.0f / (f32)(u32)height;
            field<f32>(textureSize, 0x8) = (f32)(u32)width / physicalWidth;
            field<f32>(textureSize, 0xC) = (f32)(u32)height / physicalHeight;
        } while ((u32)textureNum > (u32)i);
    }
    return writeUniforms(command2, (sead::Vector4f*)textureSizes, 6, textureNum);
}

nngx::Command* nw::lyt::Drawer::setUpFrameTexCoords(nngx::Command* command, nw::lyt::DrawInfo* drawInfo, nw::lyt::Window* window, nw::lyt::Material* material)
{
    nngx::Command* command2 = command;
    if ((material->mFlags & 4) == 0 || material->mUsesProjection) calculateTexCoords(drawInfo, window, material, NULL);
    u8 texCoordUniformNum = material->mTexCoordUniformNum;
    u8 texCoordMode = material->mTexCoordMode;
    if (mTexCoordNum != texCoordUniformNum) {
        nngx::Command* command3 = command2;
        if (mRectNum != 0) command3 = flushRects(command3);
        command2 = command3;
        mTexCoordNum = texCoordUniformNum;
    }
    if (texCoordUniformNum != 0) {
        if (texCoordUniformNum >= 2) {
            nngx::Command* command4 = command2;
            if (mRectNum != 0) command4 = flushRects(command4);
            command2 = command4;
        }
        u8 sharedUniformNum = mSharedUniformNum;
        mTexCoordIndex = (f32)(u32)sharedUniformNum;
        memcpy(&mSharedUniforms[sharedUniformNum], (void*)material->mTexCoordUniforms, texCoordUniformNum << 4);
        mSharedUniformNum += texCoordUniformNum;
    }
    mTexCoordMode = texCoordMode;
    return command2;
}

nngx::Command* nw::lyt::Drawer::drawHorizontalWindow(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition)
{
    nw::lyt::WindowFrameSize frameSize;
    nngx::Command* command2;
    frameSize.mLeft = (f32)(u32)window->mFrameSize[0];
    frameSize.mRight = (f32)(u32)window->mFrameSize[1];
    frameSize.mTop = (f32)(u32)window->mFrameSize[2];
    frameSize.mBottom = (f32)(u32)window->mFrameSize[3];
    u8 frameNum = window->mFrameNum;
    if (frameNum == 1) {
        command2 = drawHorizontalFrameOneTexture(command, window, drawInfo, basePosition, &frameSize);
    } else {
        if (frameNum != 2 && frameNum != 4) {
            command2 = command;
            return command2;
        }
        command2 = drawHorizontalFrameTwoTextures(command, window, drawInfo, basePosition, &frameSize);
    }
    if ((window->mWindowFlags & 4) == 0 && window->mContentMaterial) {
        nngx::Command* command3 = reserveRects(command2, 1, 0, 7, false);
        if ((window->mWindowFlags & 1) == 0) setVtxColors(&window->mVtxColors[0], window->mGlobalAlpha);
        nw::lyt::Material* contentMaterial = window->mContentMaterial;
        command2 = drawWindowContent(setUpTexCoords(setUpTextures(command3, contentMaterial), drawInfo, window, contentMaterial, window->mTexCoords.mQuads), window, drawInfo, basePosition, &frameSize);
    }
    return command2;
}

nngx::Command* nw::lyt::Drawer::drawHorizontalFrameOneTexture(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition, nw::lyt::WindowFrameSize* frameSize)
{
    f32 x;
    nngx::Command* command2 = command;
    if (window->mFrameNum != 0) {
        nw::lyt::Material* material = window->mFrames->mMaterial;
        if (material && (s32)(material->mUsedFlags & 3) != 0) {
            nngx::Command* command3 = setUpFrameTexCoords(setUpFrameTextures(setUpTexEnv(command2, material), material), drawInfo, window, material);
            s32 usesVtxColors = window->mWindowFlags & 1;
            s32 rectFlags = sHorizontalTextureFlips[0] | sHorizontalFrameFlips[0];
            if (usesVtxColors == 0) rectFlags |= 0x40000000;
            setRectFlags(rectFlags);
            u8 rectUniformNum = mRectUniformNum;
            f32 positionX = basePosition->x;
            f32 positionY = basePosition->y;
            f32 left = frameSize->mLeft;
            f32 height = window->mSize.y;
            sead::Vector4f* rect = &mRectUniforms[(u8)rectUniformNum];
            mRectIndex = (f32)(u32)(rectUniformNum + 32);
            u8 rectUniformNum2 = mRectUniformNum;
            rect->x = left;
            rect->y = height;
            rect->z = positionX;
            rect->w = positionY;
            mRectUniformNum = rectUniformNum2 + 1;
            addRect();
            nngx::Command* command4 = reserveRects(command3, 1, 0, 1, false);
            s32 rectFlags2 = sHorizontalTextureFlips[1] | sHorizontalFrameFlips[1];
            if (usesVtxColors == 0) rectFlags2 |= 0x40000000;
            setRectFlags(rectFlags2);
            u8 rectUniformNum3 = mRectUniformNum;
            f32 right = frameSize->mRight;
            f32 height2 = window->mSize.y;
            f32 positionY2 = basePosition->y;
            f32 positionX2 = basePosition->x + window->mSize.x - right;
            sead::Vector4f* rect2 = &mRectUniforms[(u8)rectUniformNum3];
            mRectIndex = (f32)(u32)(rectUniformNum3 + 32);
            u8 rectUniformNum4 = mRectUniformNum;
            rect2->x = right;
            rect2->y = height2;
            rect2->z = positionX2;
            rect2->w = positionY2;
            mRectUniformNum = rectUniformNum4 + 1;
            addRect();
            command2 = command4;
        }
    }
    return command2;
}

nngx::Command* nw::lyt::Drawer::drawHorizontalFrameTwoTextures(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition, nw::lyt::WindowFrameSize* frameSize)
{
    f32 x;
    nngx::Command* command2 = command;
    if (window->mFrameNum != 0) {
        nw::lyt::Material* material = window->mFrames->mMaterial;
        if (material) {
            nngx::Command* command3 = setUpFrameTexCoords(setUpFrameTextures(setUpTexEnv(command2, material), material), drawInfo, window, material);
            s32 rectFlags = sHorizontalFrameFlips[0] | sHorizontalTextureFlips[window->mFrames->mTextureFlip];
            if ((window->mWindowFlags & 1) == 0) rectFlags |= 0x40000000;
            setRectFlags(rectFlags);
            u8 rectUniformNum = mRectUniformNum;
            s32 positionX = bits(basePosition->x);
            s32 left = bits(frameSize->mLeft);
            f32 positionY = basePosition->y;
            f32 height = window->mSize.y;
            s32 rect = (s32)((u8*)this + (u8)rectUniformNum * 16);
            mRectIndex = (f32)(u32)(rectUniformNum + 32);
            u8 rectUniformNum2 = mRectUniformNum;
            field<s32>(rect, 0x3F8) = left;
            field<f32>(rect, 0x3FC) = height;
            field<s32>(rect, 0x400) = positionX;
            field<f32>(rect, 0x404) = positionY;
            mRectUniformNum = rectUniformNum2 + 1;
            addRect();
            if (window->mFrameNum > 1) {
                nw::lyt::Material* material2 = (nw::lyt::Material*)field<s32>(window->mFrames, 0xC);
                if (material2) {
                    nngx::Command* command4 = setUpFrameTextures(reserveRects(command3, 1, 0, 1, false), material2);
                    s32 rectFlags2 = sHorizontalFrameFlips[1] | sHorizontalTextureFlips[field<u8>(window->mFrames, 0x8)];
                    if ((window->mWindowFlags & 1) == 0) rectFlags2 |= 0x40000000;
                    setRectFlags(rectFlags2);
                    u8 rectUniformNum3 = mRectUniformNum;
                    f32 right = frameSize->mRight;
                    f32 positionY2 = basePosition->y;
                    f32 height2 = window->mSize.y;
                    f32 positionX2 = basePosition->x + window->mSize.x - right;
                    sead::Vector4f* rect2 = &mRectUniforms[(u8)rectUniformNum3];
                    mRectIndex = (f32)(u32)(rectUniformNum3 + 32);
                    u8 rectUniformNum4 = mRectUniformNum;
                    rect2->x = right;
                    rect2->y = height2;
                    rect2->z = positionX2;
                    rect2->w = positionY2;
                    mRectUniformNum = rectUniformNum4 + 1;
                    addRect();
                    command2 = command4;
                    return command2;
                }
            }
            return command3;
        }
    }
    return command2;
}

// A window without content: the frame's two parts fill all of it.
nngx::Command* nw::lyt::Drawer::drawFilledFrameOneTexture(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition, nw::lyt::WindowFrameSize* frameSize)
{
    f32 x;
    nngx::Command* command2 = command;
    if (window->mFrameNum != 0) {
        nw::lyt::Material* material = window->mFrames->mMaterial;
        if (material && (s32)(material->mUsedFlags & 3) != 0) {
            nngx::Command* command3 = setUpFrameTexCoords(setUpFrameTextures(setUpTexEnv(command2, material), material), drawInfo, window, material);
            s32 usesVtxColors = window->mWindowFlags & 1;
            s32 rectFlags = sFilledTextureFlips[0] | sFilledFrameFlips[0];
            if (usesVtxColors == 0) rectFlags |= 0x40000000;
            setRectFlags(rectFlags);
            u8 rectUniformNum = mRectUniformNum;
            f32 positionX = basePosition->x;
            f32 positionY = basePosition->y;
            f32 left = frameSize->mLeft;
            f32 height = window->mSize.y;
            sead::Vector4f* rect = &mRectUniforms[(u8)rectUniformNum];
            mRectIndex = (f32)(u32)(rectUniformNum + 32);
            u8 rectUniformNum2 = mRectUniformNum;
            rect->x = left;
            rect->y = height;
            rect->z = positionX;
            rect->w = positionY;
            mRectUniformNum = rectUniformNum2 + 1;
            addRect();
            nngx::Command* command4 = reserveRects(command3, 1, 0, 1, false);
            s32 rectFlags2 = sFilledTextureFlips[1] | sFilledFrameFlips[1];
            if (usesVtxColors == 0) rectFlags2 |= 0x40000000;
            setRectFlags(rectFlags2);
            u8 rectUniformNum3 = mRectUniformNum;
            f32 right = frameSize->mRight;
            f32 height2 = window->mSize.y;
            f32 positionY2 = basePosition->y;
            f32 positionX2 = basePosition->x + window->mSize.x - right;
            sead::Vector4f* rect2 = &mRectUniforms[(u8)rectUniformNum3];
            mRectIndex = (f32)(u32)(rectUniformNum3 + 32);
            u8 rectUniformNum4 = mRectUniformNum;
            rect2->x = right;
            rect2->y = height2;
            rect2->z = positionX2;
            rect2->w = positionY2;
            mRectUniformNum = rectUniformNum4 + 1;
            addRect();
            command2 = command4;
        }
    }
    return command2;
}

// A window without content: the frame's two parts fill all of it.
nngx::Command* nw::lyt::Drawer::drawFilledFrameTwoTextures(nngx::Command* command, nw::lyt::Window* window, nw::lyt::DrawInfo* drawInfo, sead::Vector2f* basePosition, nw::lyt::WindowFrameSize* frameSize)
{
    f32 x;
    nngx::Command* command2 = command;
    if (window->mFrameNum != 0) {
        nw::lyt::Material* material = window->mFrames->mMaterial;
        if (material) {
            nngx::Command* command3 = setUpFrameTexCoords(setUpFrameTextures(setUpTexEnv(command2, material), material), drawInfo, window, material);
            s32 rectFlags = sFilledFrameFlips[0] | sFilledTextureFlips[window->mFrames->mTextureFlip];
            if ((window->mWindowFlags & 1) == 0) rectFlags |= 0x40000000;
            setRectFlags(rectFlags);
            u8 rectUniformNum = mRectUniformNum;
            s32 positionX = bits(basePosition->x);
            s32 left = bits(frameSize->mLeft);
            f32 positionY = basePosition->y;
            f32 height = window->mSize.y;
            s32 rect = (s32)((u8*)this + (u8)rectUniformNum * 16);
            mRectIndex = (f32)(u32)(rectUniformNum + 32);
            u8 rectUniformNum2 = mRectUniformNum;
            field<s32>(rect, 0x3F8) = left;
            field<f32>(rect, 0x3FC) = height;
            field<s32>(rect, 0x400) = positionX;
            field<f32>(rect, 0x404) = positionY;
            mRectUniformNum = rectUniformNum2 + 1;
            addRect();
            if (window->mFrameNum > 1) {
                nw::lyt::Material* material2 = (nw::lyt::Material*)field<s32>(window->mFrames, 0xC);
                if (material2) {
                    nngx::Command* command4 = setUpFrameTextures(reserveRects(command3, 1, 0, 1, false), material2);
                    s32 rectFlags2 = sFilledFrameFlips[1] | sFilledTextureFlips[field<u8>(window->mFrames, 0x8)];
                    if ((window->mWindowFlags & 1) == 0) rectFlags2 |= 0x40000000;
                    setRectFlags(rectFlags2);
                    u8 rectUniformNum3 = mRectUniformNum;
                    f32 right = frameSize->mRight;
                    f32 positionY2 = basePosition->y;
                    f32 height2 = window->mSize.y;
                    f32 positionX2 = basePosition->x + window->mSize.x - right;
                    sead::Vector4f* rect2 = &mRectUniforms[(u8)rectUniformNum3];
                    mRectIndex = (f32)(u32)(rectUniformNum3 + 32);
                    u8 rectUniformNum4 = mRectUniformNum;
                    rect2->x = right;
                    rect2->y = height2;
                    rect2->z = positionX2;
                    rect2->w = positionY2;
                    mRectUniformNum = rectUniformNum4 + 1;
                    addRect();
                    command2 = command4;
                    return command2;
                }
            }
            return command3;
        }
    }
    return command2;
}

nngx::Command* nw::lyt::Drawer::drawBegin(nngx::Command* command, nw::lyt::DrawInfo* drawInfo, s32 flags)
{
    nngx::Command* command2 = drawBegin(command, flags);
    drawInfo->mLayout = NULL;
    drawInfo->mDrawer = this;
    if ((flags & 1) != 0) return command2;
    return setProjectionMtx(command2, &drawInfo->mProjectionMtx);
}

void nw::lyt::makeTexMtx(nw::lyt::TexMtx* out, nw::lyt::TexSrt* srt)
{
    f32 sinValue;
    s32 cosValue[2];
    f32 x;
    nn::math::SinCosFIdx(&sinValue, (f32*)cosValue, srt->mRotate * 0.7111111f);
    f32 sinValue2 = sinValue;
    f32 cosine = field<f32>(cosValue, 0x0);
    f32 skewX = -(sinValue2 * srt->mScale.y);
    f32 scaleX = srt->mScale.x * cosine;
    out->mRow0[0] = scaleX;
    out->mRow0[1] = skewX;
    out->mRow0[2] = srt->mTranslate.x + 0.5f - scaleX * 0.5f - skewX * 0.5f;
    f32 skewY = srt->mScale.x * sinValue2;
    f32 scaleY = srt->mScale.y * cosine;
    out->mRow1[0] = skewY;
    out->mRow1[1] = scaleY;
    f32 translateY = srt->mTranslate.y + 0.5f - skewY * 0.5f - scaleY * 0.5f;
    out->mRow1[2] = translateY;
    out->mRow1[0] = -skewY;
    out->mRow1[1] = -out->mRow1[1];
    out->mRow1[2] = 1.0f - translateY;
}

void nw::font::StringDrawer::initialize(nw::font::RectDrawer* rectDrawer, s32 a2, s32 a3)
{
    if (!mIsInitialized) {
        mBuffer = rectDrawer->mBuffer;
        memcpy(&mSetupCommands, &rectDrawer->mSetupCommands, 0xD);
        memcpy(&mFinishCommands, &rectDrawer->mFinishCommands, 0xD);
        mIndices = rectDrawer->mIndices;
        mIsInitialized = rectDrawer->mIsInitialized;
        mIsBufferOwned = true;
    }
    field<f32>(this, 0x78) = 0.0f;
    field<f32>(this, 0x80) = 0.0f;
    field<f32>(this, 0x7C) = 0.0f;
    field<f32>(this, 0x84) = 0.0f;
}

void nw::font::StringDrawer::setTextColors(sead::Color4u8* colors)
{
    u8 sharedUniformNum = mSharedUniformNum;
    sead::Vector4f* uniform = &mSharedUniforms[sharedUniformNum];
    mColorIndex = (f32)(u32)sharedUniformNum;
    f32 bottomA = (f32)(u32)field<u8>(colors, 0x7);
    f32 topG = (f32)(u32)colors->g * 0.003921569f;
    f32 topB = (f32)(u32)colors->b * 0.003921569f;
    f32 bottomR = (f32)(u32)field<u8>(colors, 0x4) * 0.003921569f;
    f32 topA = (f32)(u32)colors->a * 0.003921569f;
    f32 bottomG = (f32)(u32)field<u8>(colors, 0x5) * 0.003921569f;
    f32 bottomB = (f32)(u32)field<u8>(colors, 0x6) * 0.003921569f;
    uniform->x = (f32)(u32)colors->r * 0.003921569f;
    uniform->y = topG;
    uniform->z = topB;
    uniform->w = topA;
    field<f32>(uniform, 0x1C) = bottomA * 0.003921569f;
    field<f32>(uniform, 0x10) = bottomR;
    field<f32>(uniform, 0x14) = bottomG;
    field<f32>(uniform, 0x18) = bottomB;
    mSharedUniformNum += 2;
}

nngx::Command* nw::font::StringDrawer::buildStringCommands(nngx::Command* command, nngx::Command* end, nw::font::DispStringBuffer* string)
{
    s32 state[18];
    s32 colorState[13];
    MaterialCommands* texEnv;
    s32 lastTopColor;
    f32 x;
    s32 v16;
    nngx::Command* command2 = command;
    u16 charNum = string->mCharNum;
    if (charNum != 0) {
        field<s32>(colorState, 0x14) = (s32)&mRectUniforms[0].z;
        mMatrixIndex = 0.0f;
        mRectFlags = 0;
        mVtxColorFlags = 0;
        mTexCoordMode = 0;
        unk5FB = 0;
        field<s32>(state, 0x14) = (s32)command2;
        field<s32>(state, 0x10) = (s32)string;
        field<s32>(state, 0x44) = (s32)string->mTextColors;
        __aeabi_vec_ctor_nocookie_nodtor(colorState, (void*)&func_003E6760, 4, 2);
        memcpy(colorState, (void*)field<s32>(state, 0x44), 8);
        s32 drawnBits = field<s32>(field<s32>(state, 0x10), 0x8);
        mRectUniformNum = 0;
        mRectUniformStart = 0;
        mSharedUniformNum = 7;
        mSharedUniformStart = 7;
        s32 roundedCharNum = charNum + 7 & ~7;
        s32 lastByte = (s32)((s32)(roundedCharNum + ((u32)(roundedCharNum >> 0x1F) >> 0x1D)) >> 3) - 1;
        if (lastByte + 1 > 0) {
            s32 bytePtr = lastByte + drawnBits + 1;
            if ((lastByte & 1) == 0) {
                field<u8>(bytePtr, -0x1) = 0;
                bytePtr--;
            }
            s32 pairNum = lastByte + 1 >> 1;
            if (pairNum != 0) {
                do {
                    field<u8>(bytePtr, -0x1) = 0;
                    pairNum--;
                    field<u8>(bytePtr, -0x2) = 0;
                    bytePtr -= 2;
                } while (pairNum != 0);
            }
        }
        s32 stringAddress = field<s32>(state, 0x10);
        field<s32>(state, 0x24) = -1;
        field<s32>(state, 0x28) = stringAddress + 0x44;
        field<s32>(state, 0x1C) = -1;
        s32 textColors = field<s32>(state, 0x44);
        s32 textureAddress = 0;
        field<s32>(colorState, 0x1C) = textureAddress;
        field<s32>(colorState, 0xC) = textureAddress;
        u8 borderFlags = field<u8>(textColors, 0x25);
        s32 border = textureAddress;
        field<s32>(state, 0x4) = textureAddress;
        field<s32>(state, 0x8) = textureAddress;
        field<s32>(colorState, 0x20) = (u32)(borderFlags & 2) >> 1;
        field<s32>(colorState, 0x24) = borderFlags & 1;
        MaterialCommands* texEnvState = (MaterialCommands*)state;
        field<s32>(state, 0x0) = textureAddress;
        field<s32>(state, 0xC) = textureAddress;
        field<s32>(state, 0x2C) = 0;
        if (charNum != 0) {
            do {
                s32 charIndex = field<s32>(colorState, 0xC);
                s32 v15 = charIndex + ((u32)(charIndex >> 0x1F) >> 0x1D);
                if ((lsr(field<u8>(drawnBits, (v15 >> 3)), charIndex - (v15 & ~7)) & 1) != 0) {
                    do {
                        charIndex++;
                        v16 = charIndex + ((u32)(charIndex >> 0x1F) >> 0x1D);
                    } while ((lsr(field<u8>(drawnBits, (v16 >> 3)), charIndex - (v16 & ~7)) & 1) != 0);
                }
                s32 character = field<s32>(state, 0x28) + (charIndex << 5);
                field<s32>(colorState, 0xC) = charIndex + 1;
                s32 glyphTexture = field<s32>(character, 0x18);
                s32 sheetAddress = (field<u16>(character, 0x1E) & ~0x8000) * field<s32>(glyphTexture, 0x10) + field<s32>(glyphTexture, 0x4);
                if (textureAddress != sheetAddress) {
                    textureAddress = sheetAddress;
                    if (field<s32>(state, 0x2C) != 0 && mRectNum != 0) {
                        field<s32>(state, 0x14) = (s32)flushTextRects((nngx::Command*)field<s32>(state, 0x14));
                        memcpy(colorState, (void*)field<s32>(state, 0x44), 8);
                    }
                    u8 format = field<u8>(field<s32>(character, 0x18), 0xE);
                    s32 hasBorder = field<u16>(character, 0x1E) >> 0xF;
                    field<s32>(state, 0x30) = format;
                    if (field<s32>(state, 0x1C) != format || border != hasBorder) {
                        border = hasBorder;
                        s32 v25 = field<s32>(colorState, 0x20);
                        s32 texEnvIndex = (field<s32>(state, 0x30) == 0xB || field<s32>(state, 0x30) == 8 ? 1 : 0) | (hasBorder & 1) << 1;
                        if (v25 == 0) {
                            texEnv = &sStringMaterialCommands[texEnvIndex * 2];
                            u32* texEnvCommands = texEnv->mCommands;
                            if (texEnvState->mCommands != texEnvCommands) {
                                s32 size = texEnv->mSize;
                                void* dest = (void*)field<s32>(state, 0x14);
                                field<s32>(state, 0x38) = size;
                                memcpy(dest, texEnvCommands, size);
                                field<s32>(state, 0x14) = (s32)((u8*)dest + (field<s32>(state, 0x38) & ~3));
                            }
                            void* blendCommands = (void*)field<s32>(texEnv, 0x8);
                            if ((u32)field<s32>(texEnvState, 0x8) != (u32)(s32)blendCommands) {
                                s32 blendSize = field<s32>(texEnv, 0xC);
                                void* blendDest = (void*)field<s32>(state, 0x14);
                                memcpy(blendDest, blendCommands, blendSize);
                                field<s32>(state, 0x14) = (s32)((u8*)blendDest + (blendSize & ~3));
                            }
                        } else {
                            texEnv = field<s32>(colorState, 0x24) != 0 ? &sStringColorMaterialCommands[texEnvIndex] : &sStringMaterialCommands[texEnvIndex * 2];
                            u32* texEnvCommands2 = texEnv->mCommands;
                            if (texEnvState->mCommands != texEnvCommands2) {
                                s32 size2 = texEnv->mSize;
                                void* dest2 = (void*)field<s32>(state, 0x14);
                                field<s32>(state, 0x38) = size2;
                                memcpy(dest2, texEnvCommands2, size2);
                                field<s32>(state, 0x14) = (s32)((u8*)dest2 + (field<s32>(state, 0x38) & ~3));
                            }
                        }
                        texEnvState = texEnv;
                    }
                    if (field<s32>(state, 0x1C) != -1) {
                        s32 resetCommands = field<s32>(state, 0x14);
                        field<s32>(resetCommands, 0x0) = 0;
                        field<s32>(resetCommands, 0x4) = 0x200080;
                        field<s32>(state, 0x14) = resetCommands + 16;
                        field<s32>(resetCommands, 0x8) = 0;
                        field<s32>(resetCommands, 0xC) = 0;
                    }
                    if (field<s32>(state, 0x1C) != field<s32>(state, 0x30)) {
                        s32 formatCommand = field<s32>(state, 0x14);
                        s32 newFormat = field<s32>(state, 0x30);
                        field<s32>(state, 0x1C) = newFormat;
                        field<s32>(formatCommand, 0x0) = newFormat;
                        field<s32>(formatCommand, 0x4) = 0xF008E;
                        field<s32>(state, 0x14) = formatCommand + 8;
                    }
                    s32 textureCommands = field<s32>(state, 0x14);
                    field<s32>(textureCommands, 0x0) = 0x11001;
                    field<s32>(textureCommands, 0x4) = 0x40080;
                    field<s32>(state, 0x14) = textureCommands + 16;
                    field<s32>(textureCommands, 0x8) = textureAddress;
                    field<s32>(textureCommands, 0xC) = 0xF0085;
                    s32 textureSize = field<s32>(field<s32>(character, 0x18), 0x8);
                    if (textureSize != field<s32>(colorState, 0x1C)) {
                        field<s32>(colorState, 0x1C) = textureSize;
                        s32 sizeCommand = field<s32>(state, 0x14);
                        field<s32>(sizeCommand, 0x0) = textureSize;
                        field<s32>(state, 0x14) = sizeCommand + 8;
                        field<s32>(sizeCommand, 0x4) = 0xF0082;
                    }
                    s32 textureParam = field<s32>(field<s32>(character, 0x18), 0x14);
                    if (field<s32>(state, 0x24) != textureParam) {
                        s32 paramCommand = field<s32>(state, 0x14);
                        field<s32>(state, 0x24) = textureParam;
                        field<s32>(paramCommand, 0x0) = textureParam;
                        field<s32>(paramCommand, 0x4) = 0xF0083;
                        field<s32>(state, 0x14) = paramCommand + 8;
                    }
                }
                while ((u32)charIndex < charNum) {
                    s32 v39 = charIndex + ((u32)(charIndex >> 0x1F) >> 0x1D);
                    s32 drawnByte = drawnBits + (v39 >> 3);
                    s32 drawnBit = charIndex - (v39 & ~7);
                    if ((lsr(field<u8>(drawnByte, 0x0), drawnBit) & 1) == 0) {
                        s32 otherCharacter = field<s32>(state, 0x28) + (charIndex << 5);
                        s32 otherTexture = field<s32>(otherCharacter, 0x18);
                        if ((field<u16>(otherCharacter, 0x1E) & ~0x8000) * field<s32>(otherTexture, 0x10) + field<s32>(otherTexture, 0x4) == textureAddress) {
                            s32 character2 = field<s32>(state, 0x10) + (charIndex << 5) + 0x44;
                            s32 currentTopColor = field<s32>(field<s32>(state, 0x44), 0x0);
                            s32 topColor = field<s32>(character2, 0x8);
                            s32 topColorValue = topColor << 0x18 | (u32)(topColor << 16) >> 0x18 << 16 | (u32)(topColor << 8) >> 0x18 << 8 | (u32)topColor >> 0x18;
                            if ((s32)(currentTopColor << 0x18 | (u32)(currentTopColor << 16) >> 0x18 << 16 | (u32)(currentTopColor << 8) >> 0x18 << 8 | (u32)currentTopColor >> 0x18) == topColorValue) {
                                s32 currentBottomColor = field<s32>(field<s32>(state, 0x44), 0x4);
                                s32 bottomColor = field<s32>(character2, 0xC);
                                if ((s32)(currentBottomColor << 0x18 | (u32)(currentBottomColor << 16) >> 0x18 << 16 | (u32)(currentBottomColor << 8) >> 0x18 << 8 | (u32)currentBottomColor >> 0x18) == (s32)(bottomColor << 0x18 | (u32)(bottomColor << 16) >> 0x18 << 16 | (u32)(bottomColor << 8) >> 0x18 << 8 | (u32)bottomColor >> 0x18)) {
                                    field<f32>(field<s32>(colorState, 0x14), 0x208) = 5.0f;
                                    goto L182;
                                }
                            }
                            lastTopColor = field<s32>(colorState, 0x0);
                            if ((s32)(lastTopColor << 0x18 | (u32)(lastTopColor << 16) >> 0x18 << 16 | (u32)(lastTopColor << 8) >> 0x18 << 8 | (u32)lastTopColor >> 0x18) == topColorValue) {
                                s32 lastBottomColor = field<s32>(colorState, 0x4);
                                s32 bottomColor2 = field<s32>(character2, 0xC);
                                if ((s32)(lastBottomColor << 0x18 | (u32)(lastBottomColor << 16) >> 0x18 << 16 | (u32)(lastBottomColor << 8) >> 0x18 << 8 | (u32)lastBottomColor >> 0x18) == (s32)(bottomColor2 << 0x18 | (u32)(bottomColor2 << 16) >> 0x18 << 16 | (u32)(bottomColor2 << 8) >> 0x18 << 8 | (u32)bottomColor2 >> 0x18)) {
                                    field<f32>(field<s32>(colorState, 0x14), 0x208) = (f32)(u32)field<s32>(colorState, 0x18);
                                    goto L182;
                                }
                            }
                            field<s32>(colorState, 0x18) = mSharedUniformNum;
                            memcpy(colorState, (void*)(character2 + 8), 8);
                            setTextColors((sead::Color4u8*)(character2 + 8));
                        L182:;
                            u8 rectUniformNum = mRectUniformNum;
                            s32 rectUniformIndex = (u8)(rectUniformNum + 1);
                            sead::Vector4f* texCoordRect = &mRectUniforms[rectUniformNum];
                            field<f32>(field<s32>(colorState, 0x14), 0x204) = (f32)(u32)(rectUniformNum + 32);
                            f32 texLeft = (f32)field<s16>(character2, 0x10) * 0.000061035156f;
                            f32 x22 = 1.0f - (f32)field<s16>(character2, 0x12) * 0.000061035156f;
                            f32 texBottom = 1.0f - (f32)field<s16>(character2, 0x16) * 0.000061035156f;
                            texCoordRect->z = (f32)field<s16>(character2, 0x14) * 0.000061035156f;
                            texCoordRect->w = texBottom;
                            texCoordRect->x = texLeft;
                            texCoordRect->y = x22;
                            mRectUniformNum = rectUniformIndex;
                            sead::Vector4f* rect = &mRectUniforms[rectUniformIndex];
                            field<f32>(field<s32>(colorState, 0x14), 0x200) = (f32)(u32)(rectUniformIndex + 32);
                            f32 positionY = (f32)field<s16>(character2, 0x6) * 0.25f;
                            f32 height = (f32)-field<s16>(character2, 0x2) * 0.0625f;
                            f32 width = (f32)field<s16>(character2, 0x0) * 0.0625f;
                            rect->z = (f32)field<s16>(character2, 0x4) * 0.25f;
                            rect->w = positionY;
                            rect->x = width;
                            rect->y = height;
                            mRectUniformNum = rectUniformIndex + 1;
                            field<u8>(drawnByte, 0x0) = field<u8>(drawnByte, 0x0) & ~lsl(1, drawnBit) | lsl(1, drawnBit);
                            field<s32>(state, 0x2C)++;
                            f32 rectIndex = mRectIndex;
                            f32 texCoordIndex = mTexCoordIndex;
                            f32 colorIndex = mColorIndex;
                            sead::Vector4f* rectIndices = &mRectIndices[mRectNum];
                            rectIndices->x = mMatrixIndex;
                            rectIndices->y = rectIndex;
                            rectIndices->z = texCoordIndex;
                            rectIndices->w = colorIndex;
                            u8 rectFlags = mRectFlags;
                            if (rectFlags != 0) rectIndices->x = rectIndices->x + (f32)(u32)rectFlags * 0.00390625f;
                            u8 vtxColorFlags = mVtxColorFlags;
                            if (vtxColorFlags != 0) rectIndices->y = rectIndex + (f32)(u32)vtxColorFlags * 0.0625f;
                            u8 texCoordMode = mTexCoordMode;
                            if (texCoordMode != 0) rectIndices->z = texCoordIndex + (f32)(u32)texCoordMode * 0.015625f;
                            if (colorIndex > 1.0f) {
                                u8 v57 = unk5FB;
                                if (v57 != 0) rectIndices->w = colorIndex + (f32)(u32)v57 * 0.25f;
                            }
                            s32 rectNum = (u8)(mRectNum + 1);
                            mRectNum = rectNum;
                            if ((u32)rectNum > 0x16 || mRectUniformNum > 0x1E || mSharedUniformNum > 0x1E) {
                                field<s32>(state, 0x14) = (s32)flushTextRects((nngx::Command*)field<s32>(state, 0x14));
                                memcpy(colorState, (void*)field<s32>(state, 0x44), 8);
                            }
                        }
                    }
                    charIndex++;
                }
            } while ((u32)field<s32>(state, 0x2C) < charNum);
        }
        if (mRectNum != 0) field<s32>(state, 0x14) = (s32)flushTextRects((nngx::Command*)field<s32>(state, 0x14));
        u8 callFlags = field<u8>(field<s32>(state, 0x10), 0x7);
        mSharedUniformNum = 0;
        mSharedUniformStart = 0;
        mRectUniformNum = 0;
        mRectUniformStart = 0;
        if ((callFlags & 2) != 0) {
            u32* commandEnd = (u32*)field<s32>(state, 0x14);
            s32 commandSize = (field<s32>(state, 0x14) - field<s32>(field<s32>(state, 0x10), 0x10) >> 2 << 2) + 8;
            if ((commandSize & 0xF) != 0) {
                s32 paddingNum = 4 - ((u32)(commandSize << 0x1C) >> 0x1E);
                if (paddingNum > 0) {
                    u32* padding = &commandEnd[-1];
                    if ((paddingNum & 1) != 0) {
                        padding[1] = 0;
                        padding = &padding[1];
                    }
                    s32 paddingPairNum = paddingNum >> 1;
                    if (paddingPairNum != 0) {
                        do {
                            padding[1] = 0;
                            paddingPairNum--;
                            padding[2] = 0;
                            padding = &padding[2];
                        } while (paddingPairNum != 0);
                    }
                    commandEnd = &commandEnd[paddingNum];
                }
            }
            field<s32>(state, 0x14) = (s32)writeCommandJump(commandEnd, true);
            void* commands = (void*)field<s32>(field<s32>(state, 0x10), 0x10);
            flushDataCache(commands, field<s32>(state, 0x14) - (s32)commands >> 2 << 2);
        }
        command2 = (nngx::Command*)field<s32>(state, 0x14);
    }
    return command2;
}

void nw::font::StringDrawer::buildTextCommands(nw::font::TextWriterBase* writer, nw::font::ShadowParameter* shadow, u8 flags)
{
    if (!writer) return;
    nw::font::DispStringBuffer* string = writer->mString;
    if (string) {
        string->mCommandWords = 0;
        string->mAreCommandsMade = true;
        string->mBorderFlags = flags;
        if (shadow) {
            string->mShadowFlags |= 1;
            field<s32>(string, 0x24) = field<s32>(shadow, 0x0);
            field<s32>(string, 0x28) = field<s32>(shadow, 0x4);
            string->mShadowOffset = shadow->mOffset;
            string->mShadowScale = shadow->mScale;
            string->mShadowItalicOffset = toInt(shadow->mItalicOffset);
        } else {
            string->mShadowFlags &= ~1;
        }
        void* commandBuffer = string->mCommandBuffer;
        if (commandBuffer) string->mCommandWords = (s32)((u8*)buildStringCommands((nngx::Command*)commandBuffer, (nngx::Command*)((u8*)commandBuffer + string->mCommandWordsMax * 4), string) + -(s32)commandBuffer) >> 2;
    }
}

s32 nw::font::RectDrawer::getBufferSize(void* shader)
{
    s32 program = (s32)((u8*)shader + field<s32>(shader, 0x4) * 4 + 0x8);
    s32 executable = (s32)((u8*)shader + field<s32>(shader, 0x8));
    s32 codeSize = field<s32>(program, 0xC);
    s32 codeWords = ((u32)codeSize >> 7) * 0x84;
    if ((codeSize & 0x7F) != 0) codeWords = codeWords + ((codeSize & 0x7F) + 4 & ~1);
    s32 operandNum = field<s32>(program, 0x14);
    s32 operandWords = ((u32)operandNum >> 7) * 0x84;
    if ((operandNum & 0x7F) != 0) operandWords = operandWords + ((operandNum & 0x7F) + 4 & ~1);
    s32 constantNum = field<s32>(executable, 0x1C);
    return (codeWords + operandWords + constantNum * 6) * 4 + 0xC18;
}

nngx::Command* nw::font::StringDrawer::writeUniforms(nngx::Command* command, sead::Vector4f* values, s32 index, s32 num)
{
    command->mValue = (u8)index | (s32)0x80000000;
    command->mHeader = 0xF02C0;
    s32 firstValue = bits(values->x);
    field<s32>(command, 0xC) = 0xF02C0 | 0xF02C0 >> 0x13 | num * 0x400000 + (s32)(s32)0xFFF00000;
    field<s32>(command, 0x8) = firstValue;
    s32 remainingSize = num * 16 - 4;
    memcpy((u8*)command + 0x10, &values->y, remainingSize);
    s32 end = (s32)((u8*)command + (remainingSize & ~3) + 0x10);
    field<s32>(end, 0x0) = 0;
    return (nngx::Command*)(end + 4);
}

nngx::Command* nw::font::StringDrawer::flushTextRects(nngx::Command* command)
{
    u8 rectNum = mRectNum;
    nngx::Command* command2 = writeUniforms(command, &mRectIndices[0], 9, rectNum);
    mRectNum = 0;
    u8 sharedUniformNum = mSharedUniformNum;
    u8 sharedUniformStart = mSharedUniformStart;
    if (sharedUniformNum > sharedUniformStart) {
        command2 = writeUniforms(command2, &mSharedUniforms[sharedUniformStart], sharedUniformStart + 32, sharedUniformNum - sharedUniformStart);
        mSharedUniformNum = 7;
        mSharedUniformStart = 7;
    }
    u8 rectUniformNum = mRectUniformNum;
    u8 rectUniformStart = mRectUniformStart;
    if (rectUniformNum > rectUniformStart) {
        command2 = writeUniforms(command2, &mRectUniforms[rectUniformStart], rectUniformStart + 64, rectUniformNum - rectUniformStart);
        mRectUniformNum = 0;
        mRectUniformStart = 0;
    }
    void* indices = mIndices;
    s32 indexNum = rectNum * 6;
    s32 offset = (u32)indexNum > 16 ? (indexNum << 1) - 32 : 0;
    command2->mValue = ((u32)((s32)((u8*)indices + offset) & 0xFFF) >= 0xFE0 ? 32 : 0) | (s32)0x80000000;
    command2->mHeader = 0xF0227;
    field<s32>(command2, 0xC) = 0xF0228;
    field<s32>(command2, 0x8) = indexNum;
    memcpy((u8*)command2 + 0x10, (void*)sDrawRectsCommands, 64);
    return (nngx::Command*)((u8*)command2 + 0x50);
}

nngx::Command* nw::font::StringDrawer::writeIndexArray(nngx::Command* command, s32 rectNum)
{
    void* indices = mIndices;
    s32 indexNum = rectNum * 6;
    s32 offset = (u32)indexNum > 16 ? (indexNum << 1) - 32 : 0;
    command->mValue = ((u32)((s32)((u8*)indices + offset) & 0xFFF) >= 0xFE0 ? 32 : 0) | (s32)0x80000000;
    command->mHeader = 0xF0227;
    field<s32>(command, 0xC) = 0xF0228;
    field<s32>(command, 0x8) = indexNum;
    return (nngx::Command*)((u8*)command + 0x10);
}

nngx::Command* nw::font::StringDrawer::flushSharedUniforms(nngx::Command* command, u8 nextStart)
{
    u8 sharedUniformStart = mSharedUniformStart;
    nngx::Command* command2 = writeUniforms(command, &mSharedUniforms[sharedUniformStart], sharedUniformStart + 32, mSharedUniformNum - sharedUniformStart);
    mSharedUniformNum = nextStart;
    mSharedUniformStart = nextStart;
    return command2;
}

void nw::font::StringDrawer::addRect()
{
    f32 colorIndex = mColorIndex;
    f32 matrixIndex = mMatrixIndex;
    f32 rectIndex = mRectIndex;
    f32 texCoordIndex = mTexCoordIndex;
    sead::Vector4f* rectIndices = &mRectIndices[mRectNum];
    rectIndices->w = colorIndex;
    rectIndices->x = matrixIndex;
    rectIndices->y = rectIndex;
    rectIndices->z = texCoordIndex;
    u8 rectFlags = mRectFlags;
    if (rectFlags != 0) rectIndices->x = rectIndices->x + (f32)(u32)rectFlags * 0.00390625f;
    u8 vtxColorFlags = mVtxColorFlags;
    if (vtxColorFlags != 0) rectIndices->y = rectIndex + (f32)(u32)vtxColorFlags * 0.0625f;
    u8 texCoordMode = mTexCoordMode;
    if (texCoordMode != 0) rectIndices->z = texCoordIndex + (f32)(u32)texCoordMode * 0.015625f;
    if (colorIndex > 1.0f) {
        u8 v = unk5FB;
        if (v != 0) rectIndices->w = colorIndex + (f32)(u32)v * 0.25f;
    }
    mRectNum++;
}

nngx::Command* nw::font::StringDrawer::flushRectIndices(nngx::Command* command)
{
    nngx::Command* command2 = writeUniforms(command, &mRectIndices[0], 9, mRectNum);
    mRectNum = 0;
    return command2;
}

nngx::Command* nw::font::StringDrawer::flushRectUniforms(nngx::Command* command, u8 nextStart)
{
    u8 rectUniformStart = mRectUniformStart;
    nngx::Command* command2 = writeUniforms(command, &mRectUniforms[rectUniformStart], rectUniformStart + 64, mRectUniformNum - rectUniformStart);
    mRectUniformNum = nextStart;
    mRectUniformStart = nextStart;
    return command2;
}

nngx::Command* nw::font::StringDrawer::setProjectionMtx(nngx::Command* command, sead::Matrix44f* mtx)
{
    f32 m = mtx->m[0][1];
    f32 m2 = mtx->m[0][2];
    f32 m3 = mtx->m[0][3];
    f32 m4 = mtx->m[1][0];
    f32 m5 = mtx->m[1][1];
    f32 m6 = mtx->m[1][2];
    mProjectionMtx.m[0][0] = mtx->m[0][0];
    f32 m7 = mtx->m[1][3];
    mProjectionMtx.m[0][1] = m;
    f32 m8 = mtx->m[2][0];
    mProjectionMtx.m[0][2] = m2;
    f32 m9 = mtx->m[2][1];
    mProjectionMtx.m[0][3] = m3;
    f32 m10 = mtx->m[2][2];
    mProjectionMtx.m[1][0] = m4;
    f32 m11 = mtx->m[2][3];
    mProjectionMtx.m[1][1] = m5;
    f32 m12 = mtx->m[3][0];
    mProjectionMtx.m[1][2] = m6;
    f32 m13 = mtx->m[3][1];
    mProjectionMtx.m[1][3] = m7;
    f32 m14 = mtx->m[3][2];
    f32 m15 = mtx->m[3][3];
    mProjectionMtx.m[2][0] = m8;
    mProjectionMtx.m[2][1] = m9;
    mProjectionMtx.m[2][2] = m10;
    mProjectionMtx.m[2][3] = m11;
    mProjectionMtx.m[3][0] = m12;
    mProjectionMtx.m[3][1] = m13;
    mProjectionMtx.m[3][2] = m14;
    mProjectionMtx.m[3][3] = m15;
    return writeUniforms(command, (sead::Vector4f*)&mProjectionMtx, 0, 5);
}

nngx::Command* getCurrentCommand()
{
    return sCurrentCommand;
}

void setCurrentCommand(nngx::Command* command)
{
    sCurrentCommand = command;
}

nngx::Command* nw::font::writeTexturesOff(nngx::Command* command)
{
    command->mValue = 0;
    command->mHeader = 0x2006F;
    field<s32>(command, 0x8) = 0;
    field<s32>(command, 0xC) = 0x200080;
    field<s32>(command, 0x10) = 0;
    field<s32>(command, 0x14) = 0;
    field<s32>(command, 0x18) = 0x1000;
    field<s32>(command, 0x1C) = 0xB0080;
    return (nngx::Command*)((u8*)command + 0x20);
}

nngx::Command* nw::font::StringDrawer::callCommands(nngx::Command* command, void* commands, s32 size)
{
    u32* sizeWordValue;
    sizeWordValue = (u32*)size;
    nw::font::CommandCallState* externalCallState = mExternalCallState;
    if (!externalCallState) {
        u32* end = writeCommandCall(padCommands((u32*)command, ((s32)command & 0xF) + 0x18), &sizeWordValue, (u32*)commands, size);
        u32* partSizeWord = mPartSizeWord;
        if (partSizeWord) {
            *partSizeWord = (s32)((u8*)end + -(s32)mCurrentPart) >> 3;
            mPartSizeWord = NULL;
        }
        s32 sizeWord = (s32)sizeWordValue;
        u32* firstPart = mFirstPart;
        mCurrentPart = end;
        mPartSizeWord = (u32*)sizeWord;
        if (!firstPart) mFirstPart = end;
        return (nngx::Command*)end;
    }
    u32* padded = padCommands((u32*)command, ((s32)((u8*)externalCallState->mCommand + -(s32)externalCallState->mBuffer) & ~3) + 0x18);
    mExternalCallState->mCommand = padded;
    nw::font::CommandCallState* externalCallState2 = mExternalCallState;
    if (commands) {
        u32* partEnd = padCommands(padded, ((s32)((u8*)padded + -(s32)externalCallState2->mCurrentPart) & ~3) + 0x18);
        externalCallState2->mCommand = partEnd;
        u32* callEnd = writeCommandCall(partEnd, &sizeWordValue, (u32*)commands, size);
        u32* partSizeWord2 = externalCallState2->mPartSizeWord;
        externalCallState2->mCommand = callEnd;
        if (partSizeWord2) *partSizeWord2 = (u32)(s32)((u8*)callEnd + -(s32)externalCallState2->mCurrentPart) >> 3;
        u32* command2 = externalCallState2->mCommand;
        s32 sizeWord2 = (s32)sizeWordValue;
        s32 firstPartSize = externalCallState2->mFirstPartSize;
        externalCallState2->mCurrentPart = command2;
        externalCallState2->mPartSizeWord = (u32*)sizeWord2;
        if (firstPartSize == 0) externalCallState2->mFirstPartSize = (s32)((u8*)command2 + -(s32)externalCallState2->mBuffer) & ~3;
    }
    return (nngx::Command*)mExternalCallState->mCommand;
}

nngx::Command* nw::font::StringDrawer::drawString(nngx::Command* command, nw::font::StringDrawParam* param, nngx::Command* externalCommands)
{
    sead::Matrix34f modelViewMtx;
    f32 m;
    nngx::Command* command8;
    f32 x;
    nngx::Command* command2 = command;
    nw::font::DispStringBuffer* string = param->mString;
    if (string && string->mCharNum != 0) {
        memcpy(command2, (void*)data_006A803C, 0x28);
        nngx::Command* command3 = (nngx::Command*)((u8*)command2 + 0x30);
        s32 bufferUpdate = (param->mFlags & 1) != 0 ? 0x2200 : 0x1100;
        field<s32>(command2, 0x2C) = 0x200E0;
        field<s32>(command2, 0x28) = bufferUpdate;
        sead::Matrix44f* projectionMtx = param->mProjectionMtx;
        if (projectionMtx) {
            m = projectionMtx->m[0][1];
            f32 m2 = projectionMtx->m[0][2];
            mProjectionMtx.m[0][0] = projectionMtx->m[0][0];
            f32 m3 = projectionMtx->m[0][3];
            mProjectionMtx.m[0][1] = m;
            f32 m4 = projectionMtx->m[1][0];
            mProjectionMtx.m[0][2] = m2;
            f32 m5 = projectionMtx->m[1][1];
            mProjectionMtx.m[0][3] = m3;
            f32 m6 = projectionMtx->m[1][2];
            mProjectionMtx.m[1][0] = m4;
            f32 m7 = projectionMtx->m[1][3];
            mProjectionMtx.m[1][1] = m5;
            f32 m8 = projectionMtx->m[2][0];
            mProjectionMtx.m[1][2] = m6;
            f32 m9 = projectionMtx->m[2][1];
            mProjectionMtx.m[1][3] = m7;
            f32 m10 = projectionMtx->m[2][2];
            mProjectionMtx.m[2][0] = m8;
            f32 m11 = projectionMtx->m[2][3];
            mProjectionMtx.m[2][1] = m9;
            f32 m12 = projectionMtx->m[3][0];
            mProjectionMtx.m[2][2] = m10;
            f32 m13 = projectionMtx->m[3][1];
            mProjectionMtx.m[2][3] = m11;
            f32 m14 = projectionMtx->m[3][3];
            mProjectionMtx.m[3][2] = projectionMtx->m[3][2];
            mProjectionMtx.m[3][3] = m14;
            mProjectionMtx.m[3][0] = m12;
            mProjectionMtx.m[3][1] = m13;
            (s32&)modelViewMtx.m[0][0] = 5;
            command3 = writeUniforms(command3, (sead::Vector4f*)&mProjectionMtx, 0, bits(modelViewMtx.m[0][0]));
        }
        sead::Matrix34f* modelMtx = param->mModelMtx;
        if (!modelMtx) {
            sead::Matrix34f* viewMtx = param->mViewMtx;
            if (!viewMtx) {
                if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard) != 0) {
                    sIdentityMtx34.m[0][0] = 1.0f;
                    sIdentityMtx34.m[0][1] = 0.0f;
                    sIdentityMtx34.m[0][2] = 0.0f;
                    sIdentityMtx34.m[0][3] = 0.0f;
                    sIdentityMtx34.m[1][0] = 0.0f;
                    sIdentityMtx34.m[1][1] = 1.0f;
                    sIdentityMtx34.m[1][2] = 0.0f;
                    sIdentityMtx34.m[1][3] = 0.0f;
                    sIdentityMtx34.m[2][0] = 0.0f;
                    sIdentityMtx34.m[2][1] = 0.0f;
                    sIdentityMtx34.m[2][2] = 1.0f;
                    sIdentityMtx34.m[2][3] = 0.0f;
                }
                f32 m15 = sIdentityMtx34.m[0][1];
                f32 m18 = sIdentityMtx34.m[0][2];
                f32 m19 = sIdentityMtx34.m[0][3];
                f32 m20 = sIdentityMtx34.m[1][0];
                f32 m21 = sIdentityMtx34.m[1][1];
                f32 m22 = sIdentityMtx34.m[1][2];
                f32 m23 = sIdentityMtx34.m[1][3];
                f32 m24 = sIdentityMtx34.m[2][0];
                f32 m25 = sIdentityMtx34.m[2][1];
                f32 m16 = sIdentityMtx34.m[2][2];
                f32 m17 = sIdentityMtx34.m[2][3];
                mSharedUniforms[0].x = sIdentityMtx34.m[0][0];
                mSharedUniforms[0].y = m15;
                mSharedUniforms[0].z = m18;
                mSharedUniforms[0].w = m19;
                mSharedUniforms[1].x = m20;
                mSharedUniforms[1].y = m21;
                mSharedUniforms[1].z = m22;
                mSharedUniforms[1].w = m23;
                mSharedUniforms[2].x = m24;
                mSharedUniforms[2].y = m25;
                mSharedUniforms[2].z = m16;
                mSharedUniforms[2].w = m17;
            } else {
                f32 m26 = viewMtx->m[0][1];
                f32 m27 = viewMtx->m[0][2];
                f32 m28 = viewMtx->m[1][1];
                f32 m29 = viewMtx->m[0][3];
                f32 m30 = viewMtx->m[1][0];
                mSharedUniforms[0].x = viewMtx->m[0][0];
                f32 m31 = viewMtx->m[1][2];
                mSharedUniforms[0].y = m26;
                f32 m32 = viewMtx->m[1][3];
                mSharedUniforms[0].z = m27;
                f32 m33 = viewMtx->m[2][0];
                mSharedUniforms[0].w = m29;
                f32 m34 = viewMtx->m[2][1];
                mSharedUniforms[1].x = m30;
                f32 m35 = viewMtx->m[2][2];
                f32 m36 = viewMtx->m[2][3];
                mSharedUniforms[1].y = m28;
                mSharedUniforms[1].z = m31;
                mSharedUniforms[1].w = m32;
                mSharedUniforms[2].x = m33;
                mSharedUniforms[2].w = m36;
                mSharedUniforms[2].y = m34;
                mSharedUniforms[2].z = m35;
            }
        } else {
            sead::Matrix34f* viewMtx2 = param->mViewMtx;
            if (!viewMtx2) {
                f32 m37 = modelMtx->m[0][1];
                f32 m38 = modelMtx->m[0][2];
                f32 m39 = modelMtx->m[0][3];
                f32 m40 = modelMtx->m[1][0];
                f32 m41 = modelMtx->m[1][1];
                mSharedUniforms[0].x = modelMtx->m[0][0];
                f32 m42 = modelMtx->m[1][2];
                mSharedUniforms[0].y = m37;
                f32 m43 = modelMtx->m[1][3];
                mSharedUniforms[0].z = m38;
                f32 m44 = modelMtx->m[2][0];
                mSharedUniforms[0].w = m39;
                f32 m45 = modelMtx->m[2][1];
                mSharedUniforms[1].x = m40;
                f32 m46 = modelMtx->m[2][2];
                f32 m47 = modelMtx->m[2][3];
                mSharedUniforms[1].y = m41;
                mSharedUniforms[1].z = m42;
                mSharedUniforms[1].w = m43;
                mSharedUniforms[2].x = m44;
                mSharedUniforms[2].y = m45;
                mSharedUniforms[2].z = m46;
                mSharedUniforms[2].w = m47;
            } else {
                nn::math::MTX34Mult(&modelViewMtx, viewMtx2, modelMtx);
                f32 m48 = modelViewMtx.m[0][1];
                f32 m49 = modelViewMtx.m[0][2];
                f32 m50 = modelViewMtx.m[0][3];
                f32 m51 = modelViewMtx.m[1][0];
                f32 m52 = modelViewMtx.m[1][1];
                f32 m53 = modelViewMtx.m[1][2];
                f32 m54 = modelViewMtx.m[1][3];
                mSharedUniforms[0].x = modelViewMtx.m[0][0];
                mSharedUniforms[0].y = m48;
                mSharedUniforms[0].z = m49;
                mSharedUniforms[0].w = m50;
                mSharedUniforms[1].x = m51;
                mSharedUniforms[1].y = m52;
                mSharedUniforms[1].z = m53;
                mSharedUniforms[1].w = m54;
                copy<4>(&mSharedUniforms[2], (void*)modelViewMtx.m[2]);
            }
        }
        (s32&)modelViewMtx.m[0][0] = 3;
        nngx::Command* command4 = writeUniforms(command3, &mSharedUniforms[0], 32, bits(modelViewMtx.m[0][0]));
        if ((string->mShadowFlags & 1) != 0) {
            command4->mValue = 0x7FFF0005;
            command4->mHeader = 0xF02B0;
            mSharedUniformNum = 3;
            mSharedUniformStart = 3;
            f32 shadowScaleY = string->mShadowScale.y;
            f32 shadowOffsetX = string->mShadowOffset.x;
            f32 shadowScaleX = string->mShadowScale.x;
            f32 shadowOffsetY = -string->mShadowOffset.y;
            mSharedUniforms[3].x = (f32)(s16)((u16)string->mItalicOffset + (u16)string->mShadowItalicOffset);
            mSharedUniforms[3].y = 0.0f;
            mSharedUniforms[3].z = 0.0f;
            mSharedUniforms[3].w = 0.0f;
            mSharedUniforms[4].x = shadowScaleX;
            mSharedUniforms[4].y = shadowScaleY;
            mSharedUniforms[4].z = shadowOffsetX;
            mSharedUniforms[4].w = shadowOffsetY;
            mSharedUniformNum = 5;
            setTextColors(&string->mShadowColors[0]);
            u8 sharedUniformStart = mSharedUniformStart;
            modelViewMtx.m[0][0] = flt(mSharedUniformNum - sharedUniformStart);
            nngx::Command* command5 = writeUniforms((nngx::Command*)((u8*)command4 + 0x8), &mSharedUniforms[sharedUniformStart], sharedUniformStart + 32, bits(modelViewMtx.m[0][0]));
            mSharedUniformNum = 0;
            mSharedUniformStart = 0;
            u32 shadowWhite = nw::font::packColor(&param->mShadowWhiteColor);
            u32 shadowBlack = nw::font::packColorWithAlpha(&param->mShadowBlackColor, 0);
            command5->mHeader = 0xF00DB;
            command5->mValue = shadowWhite;
            field<s32>(command5, 0x8) = shadowBlack;
            field<s32>(command5, 0xC) = 0xF00F3;
            u8 callFlags = string->mCallFlags;
            if ((callFlags & 2) == 0) {
                void* commandBuffer = string->mCommandBuffer;
                if (!commandBuffer) {
                    command4 = buildStringCommands((nngx::Command*)((u8*)command5 + 0x10), (nngx::Command*)-1, string);
                } else {
                    s32 size = string->mCommandWords << 2;
                    memcpy((u8*)command5 + 0x10, commandBuffer, size);
                    command4 = (nngx::Command*)((u8*)command5 + (size & ~3) + 0x10);
                }
            } else if ((callFlags & 4) == 0) {
                command4 = callCommands((nngx::Command*)((u8*)command5 + 0x10), string->mCommandBuffer, string->mCommandWords << 2);
            } else {
                command4 = callCommands((nngx::Command*)((u8*)command5 + 0x10), string->mSecondCommandBuffer, string->mCommandWords << 2);
            }
        }
        nngx::Command* command6 = (nngx::Command*)((u8*)command4 + 0x8);
        command4->mValue = 0x7FFF0001;
        command4->mHeader = 0xF02B0;
        mSharedUniformNum = 3;
        mSharedUniformStart = 3;
        mSharedUniforms[3].x = (f32)string->mItalicOffset;
        mSharedUniforms[3].y = 0.0f;
        mSharedUniforms[3].z = 0.0f;
        mSharedUniforms[3].w = 0.0f;
        mSharedUniforms[4].x = 1.0f;
        mSharedUniforms[4].y = 1.0f;
        mSharedUniforms[4].z = 0.0f;
        mSharedUniforms[4].w = -0.0f;
        mSharedUniformNum = 5;
        sead::Color4u8* textColors = param->mTextColors;
        if (!textColors) {
            setTextColors(&string->mTextColors[0]);
        } else {
            setTextColors(textColors);
        }
        u8 sharedUniformStart2 = mSharedUniformStart;
        modelViewMtx.m[0][0] = flt(mSharedUniformNum - sharedUniformStart2);
        nngx::Command* command7 = writeUniforms(command6, &mSharedUniforms[sharedUniformStart2], sharedUniformStart2 + 32, bits(modelViewMtx.m[0][0]));
        mSharedUniformNum = 0;
        mSharedUniformStart = 0;
        u32 white = nw::font::packColor(&param->mWhiteColor);
        u32 black = nw::font::packColorWithAlpha(&param->mBlackColor, 0);
        command7->mHeader = 0xF00DB;
        command7->mValue = white;
        field<s32>(command7, 0x8) = black;
        field<s32>(command7, 0xC) = 0xF00F3;
        u8 callFlags2 = string->mCallFlags;
        if ((callFlags2 & 2) == 0) {
            void* commandBuffer2 = string->mCommandBuffer;
            if (!commandBuffer2) {
                command8 = buildStringCommands((nngx::Command*)((u8*)command7 + 0x10), (nngx::Command*)-1, string);
            } else {
                s32 size2 = string->mCommandWords << 2;
                memcpy((u8*)command7 + 0x10, commandBuffer2, size2);
                command8 = (nngx::Command*)((u8*)command7 + (size2 & ~3) + 0x10);
            }
        } else if ((callFlags2 & 4) == 0) {
            command8 = callCommands((nngx::Command*)((u8*)command7 + 0x10), string->mCommandBuffer, string->mCommandWords << 2);
        } else {
            command8 = callCommands((nngx::Command*)((u8*)command7 + 0x10), string->mSecondCommandBuffer, string->mCommandWords << 2);
        }
        command8->mValue = 0x7FFF0000;
        command8->mHeader = 0xF02B0;
        mSharedUniformNum = 0;
        mSharedUniformStart = 0;
        mRectUniformNum = 0;
        mRectUniformStart = 0;
        command2 = (nngx::Command*)((u8*)command8 + 0x8);
    }
    return command2;
}

nngx::Command* nw::lyt::Drawer::drawEnd(nngx::Command* command, s32 flags)
{
    if (!command) return command;
    if (mRectNum != 0) command = flushRects(command);
    return nw::font::StringDrawer::drawEnd(command, flags);
}

nngx::Command* nw::lyt::Drawer::drawBegin(nngx::Command* command, s32 flags)
{
    field<s32>(this, 0x620) = 0;
    mTexCoordNum = 0;
    field<s32>(this, 0x61C) = 0;
    mTexEnvKind = cTexEnvKind_Unknown;
    mIsDefaultBlend = true;
    return nw::font::StringDrawer::drawBegin(resetTextures(command, false), flags);
}

u32 nw::font::packColor(sead::Color4f* color)
{
    s32 r1;
    f32 clampedA = 0.0f;
    f32 r = color->r;
    f32 clampedR = clampedA;
    if (r > 1.0f) {
        clampedR = 1.0f;
    } else if (!(r < clampedR)) {
        clampedR = r;
    }
    f32 g = color->g;
    f32 clampedG = clampedA;
    s32 red = (u8)toUInt(0.5f + clampedR * 255.0f);
    if (g > 1.0f) {
        clampedG = 1.0f;
    } else if (!(g < clampedG)) {
        clampedG = g;
    }
    f32 b = color->b;
    s32 green = (u8)toUInt(0.5f + clampedG * 255.0f);
    if (b > 1.0f) {
        b = 1.0f;
    } else if (b < clampedA) {
        b = clampedA;
    }
    f32 a = color->a;
    s32 blue = (u8)toUInt(0.5f + b * 255.0f);
    if (a > 1.0f) {
        clampedA = 1.0f;
    } else if (!(a < clampedA)) {
        clampedA = a;
    }
    return ((green << 8 & 0xFF00 | ((u8)red | r1 & ~0xFF) & ~0xFF00) & ~0xFF0000 | blue << 16 & 0xFF0000) & 0xFFFFFF | toUInt(0.5f + clampedA * 255.0f) << 0x18;
}

u32 nw::font::packColorWithAlpha(sead::Color4f* color, u8 alpha)
{
    s32 r2;
    f32 r = color->r;
    f32 clampedB = 0.0f;
    if (r > 1.0f) {
        r = 1.0f;
    } else if (r < clampedB) {
        r = clampedB;
    }
    f32 g = color->g;
    s32 red = (u8)toUInt(0.5f + r * 255.0f);
    if (g > 1.0f) {
        g = 1.0f;
    } else if (g < clampedB) {
        g = clampedB;
    }
    f32 b = color->b;
    s32 green = (u8)toUInt(0.5f + g * 255.0f);
    if (b > 1.0f) {
        clampedB = 1.0f;
    } else if (!(b < clampedB)) {
        clampedB = b;
    }
    return (toUInt(0.5f + clampedB * 255.0f) << 16 & 0xFF0000 | (((u8)red | r2 & ~0xFF) & ~0xFF00 | green << 8 & 0xFF00) & ~0xFF0000) & 0xFFFFFF | alpha << 0x18;
}

nngx::Command* GameDrawer::drawLayout(nngx::Command* command, GameLayout* layout, nw::lyt::DrawInfo* drawInfo)
{
    GameDrawTraversal traversal;
    nngx::Command* command2 = command;
    nngx::Command* command3 = command2;
    if (command3) command = (nngx::Command*)drawInfo->mDrawer;
    if (command3 && command && layout->mRootPane) {
        drawInfo->mLayout = layout;
        nw::lyt::Pane* rootPane = layout->mRootPane;
        traversal.mDrawVisitor.mCommand = command2;
        traversal.mDrawVisitor.mDrawInfo = drawInfo;
        traversal.mDrawVisitor.mDrawer = this;
        traversal.mVisitor = (nw::lyt::PaneVisitor*)&traversal.mDrawVisitor;
        traversal.mDrawVisitor.mVTable = (void*)sGameDrawVisitorFunctions;
        traversal.visitPanes(rootPane);
        command2 = traversal.mDrawVisitor.mCommand;
        drawInfo->mLayout = NULL;
    }
    return command2;
}

void nw::lyt::Drawer::calculateTexCoords(nw::lyt::DrawInfo* drawInfo, nw::lyt::Pane* pane, nw::lyt::Material* material, nw::lyt::TexCoordQuad* texCoords)
{
    f32 cosValue;
    f32 sinValue;
    s32 texCoordNumValue;
    s32 texCoordNumMax;
    f32 cosValue2;
    f32 sinValue2;
    s32 modeBits;
    f32 x;
    sead::Vector4f* uniforms;
    s32 texCoordNumPtr = (s32)&texCoordNumValue;
    s32 usedTexCoordNum = material->mUsedFlags << 0x1A >> 0x1E;
    texCoordNumValue = usedTexCoordNum;
    texCoordNumMax = 3;
    if ((u32)usedTexCoordNum > 3) texCoordNumPtr = (s32)&texCoordNumMax;
    s32 texCoordNum = field<s32>(texCoordNumPtr, 0x0);
    s32 isCalculated = material->mFlags & 4;
    if (isCalculated != 0) isCalculated = 1;
    if ((isCalculated ^ 1) == 0) {
        s32 i = 0;
        s32 index = i;
        if (texCoordNum != 0) {
            do {
                u32 contentFlags = material->mContentFlags;
                s32 texSrtNum = contentFlags << 0x1C >> 0x1E;
                u8 projectionStart = material->mProjectionStarts[index];
                u8 source = material->mMemory[(contentFlags << 0x1E >> 0x19) + texSrtNum * 20 + index * 8 + 1];
                if (source == 3 || source == 4) {
                    if ((s32)(1 & ~(projectionStart >> 7)) != 0) nw::lyt::calculateProjectionMtx(&material->mTexCoordUniforms[projectionStart], drawInfo, material, index, source, i);
                    i++;
                }
                index++;
            } while ((u32)index < (u32)texCoordNum);
        }
    } else {
        if (texCoordNum == 0) {
            material->mTexCoordUniformNum = 0;
            material->mTexCoordMode = 0;
            material->mUsesProjection = false;
        } else {
            s32 mode = 0;
            s32 uniformNum = mode;
            s32 projectionIndex = mode;
            s32 index2 = mode;
            s32 usesProjection = mode;
            if (texCoordNum != 0) {
                do {
                    u32 contentFlags2 = material->mContentFlags;
                    s32 texSrtNum2 = contentFlags2 << 0x1C >> 0x1E;
                    u8 source2 = material->mMemory[(contentFlags2 << 0x1E >> 0x19) + texSrtNum2 * 20 + index2 * 8 + 1];
                    switch (source2) {
                    case 0: case 1: case 2:
                        uniforms = &material->mTexCoordUniforms[uniformNum];
                        material->mProjectionStarts[index2] = 128;
                        if (!texCoords) {
                            u8* texSrt = &material->mMemory[(material->mContentFlags << 0x1E >> 0x19) + index2 * 20];
                            f32 rotate = field<f32>(texSrt, 0x8);
                            f32 scaleX = field<f32>(texSrt, 0xC);
                            f32 scaleY = field<f32>(texSrt, 0x10);
                            f32 translateX = field<f32>(texSrt, 0x0);
                            f32 translateY = field<f32>(texSrt, 0x4);
                            if (rotate == 0.0f) {
                                uniforms->x = scaleX;
                                uniforms->y = scaleY;
                                uniforms->z = translateX - scaleX * 0.5f + 0.5f;
                                uniforms->w = translateY - scaleY * 0.5f + 0.5f;
                                goto L115;
                            }
                            nn::math::SinCosFIdx(&sinValue, &cosValue, rotate * 0.7111111f);
                            f32 cosine = cosValue;
                            f32 sine = sinValue;
                            uniforms->z = 0.0f;
                            uniforms->w = translateX + 0.5f + (sine * scaleY - cosine * scaleX) * 0.5f;
                            uniforms->x = cosine * scaleX;
                            uniforms->y = -(sine * scaleY);
                            field<f32>(uniforms, 0x18) = 0.0f;
                            field<f32>(uniforms, 0x1C) = translateY + 0.5f - (sine * scaleX + cosine * scaleY) * 0.5f;
                            field<f32>(uniforms, 0x10) = sine * scaleX;
                            field<f32>(uniforms, 0x14) = cosine * scaleY;
                        } else {
                            if ((data_00714C74 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00714C74) != 0) {
                                data_00714C78 = 0.5f;
                                data_00714C7C = 0.5f;
                            }
                            u8* memory3 = material->mMemory;
                            u8* texMap = &memory3[index2 * 32];
                            u8* texSrt2 = &memory3[(material->mContentFlags << 0x1E >> 0x19) + index2 * 20];
                            f32 widthRate = (f32)(u32)field<u16>(texMap, 0x4) / (f32)(u32)field<u16>(texMap, 0x10);
                            f32 rotate2 = field<f32>(texSrt2, 0x8);
                            f32 heightRate = (f32)(u32)field<u16>(texMap, 0x6) / (f32)(u32)field<u16>(texMap, 0x12);
                            f32 scaleX2 = field<f32>(texSrt2, 0xC);
                            f32 scaleY2 = field<f32>(texSrt2, 0x10);
                            if (rotate2 == 0.0f && bits(scaleX2) == 0x3F800000 && bits(scaleY2) == 0x3F800000) {
                                f32 translateX2 = field<f32>(texSrt2, 0x0);
                                f32 translateY2 = field<f32>(texSrt2, 0x4);
                                nw::lyt::TexCoordQuad* quad = &texCoords[source2];
                                uniforms->x = (quad->mVtx[0].x + translateX2) * widthRate;
                                uniforms->y = 1.0f - (quad->mVtx[0].y + translateY2) * heightRate;
                                uniforms->z = (quad->mVtx[3].x + translateX2) * widthRate;
                                uniforms->w = 1.0f - (quad->mVtx[3].y + translateY2) * heightRate;
                                field<f32>(uniforms, 0x10) = (quad->mVtx[2].x + translateX2) * widthRate;
                                field<f32>(uniforms, 0x14) = 1.0f - (quad->mVtx[2].y + translateY2) * heightRate;
                                field<f32>(uniforms, 0x18) = (quad->mVtx[1].x + translateX2) * widthRate;
                                field<f32>(uniforms, 0x1C) = 1.0f - (quad->mVtx[1].y + translateY2) * heightRate;
                            } else {
                                nn::math::SinCosFIdx(&sinValue2, &cosValue2, rotate2 * 0.7111111f);
                                f32 cosine2 = cosValue2;
                                f32 sine2 = sinValue2;
                                nw::lyt::TexCoordQuad* quad2 = &texCoords[source2];
                                f32 centerX = data_00714C78;
                                f32 centerY = data_00714C7C;
                                f32 m00 = cosine2 * scaleX2 * widthRate;
                                f32 m10 = sine2 * scaleX2 * heightRate;
                                f32 leftTopX = quad2->mVtx[0].x - centerX;
                                f32 leftTopY = quad2->mVtx[0].y - centerY;
                                f32 m01 = -(sine2 * scaleY2) * widthRate;
                                f32 rightBottomX = quad2->mVtx[3].x - centerX;
                                f32 m11 = cosine2 * scaleY2 * heightRate;
                                f32 rightBottomY = quad2->mVtx[3].y - centerY;
                                f32 offsetX = (centerX + field<f32>(texSrt2, 0x0)) * widthRate;
                                f32 offsetY = (centerY + field<f32>(texSrt2, 0x4)) * heightRate;
                                uniforms->x = m00 * leftTopX + m01 * leftTopY + offsetX;
                                uniforms->y = 1.0f - (m10 * leftTopX + m11 * leftTopY + offsetY);
                                uniforms->z = m00 * rightBottomX + m01 * rightBottomY + offsetX;
                                uniforms->w = 1.0f - (m10 * rightBottomX + m11 * rightBottomY + offsetY);
                                f32 centerX2 = data_00714C78;
                                f32 centerY2 = data_00714C7C;
                                f32 leftBottomX = quad2->mVtx[2].x - centerX2;
                                f32 leftBottomY = quad2->mVtx[2].y - centerY2;
                                f32 rightTopX = quad2->mVtx[1].x - centerX2;
                                f32 rightTopY = quad2->mVtx[1].y - centerY2;
                                field<f32>(uniforms, 0x10) = m00 * leftBottomX + m01 * leftBottomY + offsetX;
                                field<f32>(uniforms, 0x18) = m00 * rightTopX + m01 * rightTopY + offsetX;
                                field<f32>(uniforms, 0x14) = 1.0f - (m10 * leftBottomX + m11 * leftBottomY + offsetY);
                                field<f32>(uniforms, 0x1C) = 1.0f - (m10 * rightTopX + m11 * rightTopY + offsetY);
                            }
                            if (uniforms->x == field<f32>(uniforms, 0x10) && uniforms->z == field<f32>(uniforms, 0x18) && uniforms->y == field<f32>(uniforms, 0x1C) && uniforms->w == field<f32>(uniforms, 0x14)) goto L115;
                        }
                        modeBits = lsr(32, index2 << 1);
                        uniformNum += 2;
                        goto L119;
                    L115:;
                        modeBits = lsr(16, index2 << 1);
                        uniformNum++;
                    L119:;
                        mode |= modeBits;
                        break;
                    case 3: case 4:
                        nw::lyt::calculateProjectionMtx(&material->mTexCoordUniforms[uniformNum], drawInfo, material, index2, source2, projectionIndex);
                        usesProjection = 1;
                        material->mProjectionStarts[index2] = uniformNum;
                        mode = mode | lsr(0x30, index2 << 1);
                        uniformNum += 2;
                        projectionIndex++;
                        break;
                    default:
                        break;
                    }
                    index2++;
                } while ((u32)index2 < (u32)texCoordNum);
            }
            material->mTexCoordUniformNum = uniformNum;
            material->mUsesProjection = usesProjection;
            material->mTexCoordMode = mode;
        }
        material->mFlags = material->mFlags & 0xFB | 4;
    }
}

void nw::lyt::TextBox::calculateTextMtx(sead::Matrix34f* out)
{
    s32 v;
    F2 q1;
    F2 q2;
    nn::math::MTX34Copy(out, &mGlobalMtx);
    q1 = getVtxPos();
    f32 positionX = q1.v[0];
    f32 positionY = q1.v[1];
    q2 = getTextOffset(&mSize, false);
    f32 offsetX = q2.v[0];
    f32 offsetY = q2.v[1];
    f32 m = out->m[0][1];
    f32 m2 = out->m[1][1];
    f32 m3 = out->m[2][1];
    f32 m4 = out->m[0][3];
    f32 m5 = out->m[1][3];
    f32 m6 = out->m[2][3];
    f32 translateX = out->m[0][0] * (positionX + offsetX) + m * (positionY - offsetY);
    f32 translateY = out->m[1][0] * (positionX + offsetX) + m2 * (positionY - offsetY);
    f32 translateZ = out->m[2][0] * (positionX + offsetX) + m3 * (positionY - offsetY);
    out->m[0][1] = -m;
    out->m[1][1] = -m2;
    out->m[2][1] = -m3;
    out->m[0][3] = translateX + m4;
    out->m[1][3] = translateY + m5;
    out->m[2][3] = translateZ + m6;
}

nngx::Command* nw::font::StringDrawer::writeDrawCommands(nngx::Command* command)
{
    memcpy(command, (void*)sDrawRectsCommands, 64);
    return (nngx::Command*)((u8*)command + 0x40);
}

void GameDrawTraversal::visitPanes(nw::lyt::Pane* root)
{
    s32 nextPane;
    s32 listEnd;
    s32 nextNode;
    if ((root->mFlags & 1) != 0 && root->accept(mVisitor) && (s32)root->mChildren.mCount != 0) {
        nw::ut::internal::LinkListNode* next = root->mChildren.mNode.mNext;
        s32 pane = (s32)((u8*)next + -0x4);
        if ((u32)(s32)next != (u32)4) {
            for (;;) {
                if ((field<u8>(pane, 0x44) & 1) != 0 && vcall<s32>(pane, 0x44, (s32)mVisitor) != 0 && field<s32>(pane, 0x10) != 0) {
                    nextPane = field<s32>(pane, 0x14) - 4;
                    if (nextPane != 0) goto L21;
                }
                listEnd = field<s32>(pane, 0xC) + 0x14;
                nextNode = field<s32>(pane == 0 ? listEnd : pane + 4, 0x0);
                if (nextNode != listEnd) {
                    nextPane = nextNode - 4;
                    if (nextPane != 0) goto L21;
                }
                for (;;) {
                    pane = field<s32>(pane, 0xC);
                    if ((u32)pane == (u32)(s32)root) return;
                    s32 listEnd2 = field<s32>(pane, 0xC) + 0x14;
                    s32 nextNode2 = field<s32>(pane == 0 ? listEnd2 : pane + 4, 0x0);
                    if (nextNode2 != listEnd2) {
                        nextPane = nextNode2 - 4;
                        if (nextPane != 0) break;
                    }
                }
            L21:;
                pane = nextPane;
            }
        }
    }
}
