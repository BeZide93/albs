#include "Menu/StringIterator.hpp"

#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Camera/CameraWorldToCamera.hpp"
#include "Gfx/GraphicsContext.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/OrthoCamera.hpp"
#include "Gfx/OrthoProjection.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/PrimitiveRendererDestructor.hpp"
#include "Gfx/Projection.hpp"
#include "Gfx/RenderViewport.hpp"
#include "Gfx/TextWriter.hpp"
#include "Gfx/Viewport.hpp"
#include "Library/Color4fConstructor.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Menu/BoundBox2f.hpp"
#include "Menu/TextMenuDrawer.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersTaskStaffroll.hpp"
#include "Types.hpp"

extern u16 sSjisToUtf16Table[9400];

// From Shift-JIS; characters above the table's end are taken to the private area.
void convertSjisToUtf16(const char16* out, s32 outSize, const char* text, s32 length)
{
    const char16* r4;
    s32 r5;
    s32 character;
    s32 privateCharacter;
    u8 trail;
    s32 column;
    s32 row;
    const char16* place;
L0_0:;
    const char16* dst = out;
    if (outSize == 0) goto LA;
L4:;
    if (length >= -1) goto L5_1;
    goto L8;
L5_1:;
    out = NULL;
    if (length > -1) goto L6_1;
    goto L7_1;
L6_1:;
    r5 = 0;
L7_1:;
    r4 = out;
L8:;
    if (length == -1) goto L8_1;
    goto L9;
L8_1:;
    r5 = 1;
L9:;
    if (length >= -1) goto LE;
    goto LA;
LE:;
    if (length == -1) goto L11;
LF:;
    if ((s32)r4 >= length) goto L55;
L11:;
L14:;
    character = field<u8>(text, (s32)r4);
    if (character == 0) goto L55;
L17:;
    r4 = (const char16*)((u8*)r4 + 0x1);
    if ((u32)(outSize - 1) > (u32)(s32)out) goto L1C;
    goto L1A;
L1C:;
    if ((u32)character <= 128) goto L4F;
L1E:;
    if (character == 0xA0) goto L1F_1;
    goto L21;
L1F_1:;
    character = 0xF8F0;
    goto L4F;
L21:;
    if ((u32)(character - 0xA1) <= 0x3E) goto L23_1;
    goto L26;
L23_1:;
    character = (u16)(character - 0x140);
    goto L4F;
L26:;
    if ((u32)character >= 0xFD) goto L27_1;
    goto L2A;
L27_1:;
    privateCharacter = character + 0xF7F4;
    goto L40;
L2A:;
    if (r5 == 0 && (s32)r4 >= length) goto L55;
L2E:;
    trail = field<u8>(text, (s32)r4);
    r4 = (const char16*)((u8*)r4 + 0x1);
    if (trail < 64 || trail == 0x7F || trail > 0xFC) goto L55;
L36:;
    column = trail < 128 ? trail - 64 : trail - 0x41;
    if ((u32)(character - 0xF0) > 9) goto L42;
    goto L3C;
L42:;
    row = (u32)character <= 0x9F ? character - 0x81 : ((u32)character <= 0xE0 ? character - 0xC1 : character - 0xCB);
    character = sSjisToUtf16Table[column + row * 188];
    if (character == 0) goto L55;
    goto L4F;
L3C:;
    privateCharacter = column + (character * 0xF + (character << 5)) * 4 + 0x2FC0;
L40:;
    character = (u16)privateCharacter;
L4F:;
    place = &dst[(s32)out];
    out = (const char16*)((u8*)out + 0x1);
    *((char16*)place) = character;
    if (r5 != 0) goto L14;
    goto LF;
L1A:;
    out = (const char16*)(outSize - 1);
L55:;
    ((char16*)dst)[(s32)out] = 0;
    return;
LA:;
}

void parseSign(s32* outSign, sead::StringIterator* it)
{
    *outSign = 1;
    sead::SafeString* string = it->mString;
    s32 index = it->mIndex;
    s32 stringLength = string->calcLength();
    s32 character = (s8)*(index >= 0 && stringLength >= index ? &string->mStringTop[index] : (const char*)data_006C57E0);
    if (character != 0x2B) {
        if (character != 0x2D) return;
        *outSign = -1;
    }
    it->mIndex++;
}

// The prefix 0b means 2, 0x means 16 and a leading 0 means 8.
bool parseBase(s32* outBase, sead::StringIterator* it, const sead::SafeString& text)
{
    s32 isNumber;
    s32 base;
    sead::SafeString* string = it->mString;
    s32 index = it->mIndex;
    s32 stringLength = string->calcLength();
    s32 v2 = index;
    s32 v3 = 0;
    if (v2 >= v3) {
        v2 = stringLength;
        v3 = index;
    }
    const char* nextChar = (const char*)data_006C57E0;
    s32 character = (s8)*(v2 >= v3 ? &string->mStringTop[index] : nextChar);
    if ((u32)(character - 0x30) >= 0xA) {
        isNumber = 0;
    } else {
        if (character != 0x30) {
            base = 0xA;
        } else {
            s32 next = it->mIndex + 1;
            if (next >= 0 && text.calcLength() >= next) nextChar = &text.mStringTop[next];
            s32 prefix = (s8)*nextChar;
            if (prefix == 0x62) {
                *outBase = 2;
                it->mIndex += 2;
                goto L4F;
            }
            if (prefix == 0x78) {
                *outBase = 16;
                it->mIndex += 2;
                goto L4F;
            }
            base = 8;
        }
        *outBase = base;
    L4F:;
        isNumber = 1;
    }
    return isNumber;
}

void sead::TextWriter::print(const char* text, s32 length, bool isDrawing, sead::BoundBox2f* outBox)
{
    s32 buffer[258];
    s32 formatBufferSize;
    const char16* formatBuffer = mFormatBuffer;
    if (formatBuffer) {
        formatBufferSize = mFormatBufferSize;
    } else {
        formatBuffer = (const char16*)buffer;
        formatBufferSize = 0x200;
    }
    if (length >= 0 && formatBufferSize >= length + 1) formatBufferSize = length + 1;
    convertSjisToUtf16(formatBuffer, formatBufferSize, text, formatBufferSize - 1);
    printUtf16(formatBuffer, -1, isDrawing, outBox);
}

void sead::TextWriter::printUtf16(const char16* text, s32 length, bool isDrawing, sead::BoundBox2f* outBox)
{
    sead::Projection* projection = mProjection;
    if ((projection && mCamera) || !isDrawing) {
        printLines(text, length, isDrawing, outBox, projection, mCamera);
        return;
    }
    sead::OrthoProjection defaultProjection((RenderViewport*)mViewport, 1.0f, 2000.0f);
    sead::OrthoCamera defaultCamera(&defaultProjection);
    defaultCamera.doUpdateMatrix(&defaultCamera.mMatrix);
    printLines(text, length, isDrawing, outBox, &defaultProjection, &defaultCamera);
}

void sead::TextWriter::printLines(const char16* text, s32 length, bool isDrawing, sead::BoundBox2f* outBox, sead::Projection* projection, sead::Camera* camera)
{
    sead::Matrix34f worldMatrix;
    s32 charMatrix[15];
    f32 x;
    s32 index;
    f32 lineWidth;
    s32 lineStart = 0;
    s32 y = bits(mScale.y);
    field<s32>(charMatrix, 0x0) = bits(mScale.x);
    field<f32>(charMatrix, 0x4) = 0.0f;
    field<f32>(charMatrix, 0x8) = 0.0f;
    field<f32>(charMatrix, 0x10) = 0.0f;
    field<s32>(charMatrix, 0x14) = y;
    field<f32>(charMatrix, 0x18) = 0.0f;
    field<f32>(charMatrix, 0x20) = 0.0f;
    field<f32>(charMatrix, 0x24) = 0.0f;
    field<f32>(charMatrix, 0x28) = 1.0f;
    field<f32>(charMatrix, 0xC) = 0.0f;
    field<f32>(charMatrix, 0x1C) = 0.0f;
    field<f32>(charMatrix, 0x2C) = 0.0f;
    x = mCursor.x;
    f32 y2 = mCursor.y;
    sead::FontBase* font = mFont;
    f32 fontHeight = font->getHeight();
    f32 lineHeight = fontHeight * mScale.y;
    f32 rightEdge = mWidthLimit + x;
    if (outBox) {
        f32 top = y2 - lineHeight;
        outBox->mMin.x = x;
        outBox->mMax.x = x;
        f32 x5 = y2;
        if (top < y2) {
            outBox->mMin.y = top;
            outBox->mMax.y = x5;
        } else {
            outBox->mMin.y = x5;
            outBox->mMax.y = top;
        }
    }
    if (mBeginsByItself && isDrawing) {
        sead::FontBase* font2 = mFont;
        font2->begin();
    }
    field<s32>(charMatrix, 0x38) = (s32)&mColor;
    for (;;) {
        lineWidth = 0.0f;
        s32 i = 0;
        s32 lineEnd = i;
        for (;;) {
            index = lineStart + i;
            char16 character = text[index];
            if (character == 0 || (length >= 0 && index >= length)) break;
            if (character == 0xA) {
                lineEnd = 1;
                break;
            }
            sead::FontBase* font3 = mFont;
            f32 charWidth_ = font3->getCharWidth(character);
            f32 scaledWidth = charWidth_ * mScale.x;
            if (flt(0x7F800000) != mWidthLimit && x + lineWidth + scaledWidth > rightEdge) {
                lineEnd = 2;
                break;
            }
            lineWidth += scaledWidth;
            i++;
        }
        if (isDrawing && i > 0) {
            if (!mMatrix) {
                field<f32>(charMatrix, 0xC) = x;
                field<f32>(charMatrix, 0x1C) = y2 - lineHeight;
                field<f32>(charMatrix, 0x2C) = 0.0f;
                sead::FontBase* font4 = mFont;
                vcall<void>(font4, 0x20, (s32)projection, (s32)camera, (s32)charMatrix, field<s32>(charMatrix, 0x38), (s32)&text[lineStart], i);
            } else {
                field<f32>(charMatrix, 0xC) = x;
                field<f32>(charMatrix, 0x1C) = y2 - lineHeight;
                field<f32>(charMatrix, 0x2C) = 0.0f;
                multiplyMatrix(&worldMatrix, mMatrix, (sead::Matrix34f*)charMatrix);
                sead::FontBase* font5 = mFont;
                vcall<void>(font5, 0x20, (s32)projection, (s32)camera, (s32)&worldMatrix, field<s32>(charMatrix, 0x38), (s32)&text[lineStart], i);
            }
        }
        if (outBox && i > 0) {
            f32 lineBottom = y2 - lineHeight;
            f32 maxX = outBox->mMax.x;
            f32 lineRight = x + lineWidth;
            if (!(maxX > lineRight)) maxX = lineRight;
            f32 y3 = outBox->mMax.y;
            if (x < maxX) {
                outBox->mMin.x = x;
                outBox->mMax.x = maxX;
            } else {
                outBox->mMin.x = maxX;
                outBox->mMax.x = x;
            }
            if (lineBottom < y3) {
                outBox->mMin.y = lineBottom;
            } else {
                outBox->mMin.y = y3;
                outBox->mMax.y = lineBottom;
            }
        }
        if (lineEnd == 0) break;
        lineStart = lineEnd == 1 ? lineStart + i + 1 : lineStart + i;
        y2 = y2 - (mLineSpace + lineHeight);
    }
    f32 endX = x + lineWidth;
    if (isDrawing) {
        index = mBeginsByItself;
        if (index != 0) {
            sead::FontBase* font6 = mFont;
            font6->end();
        }
        mCursor.x = endX;
        mCursor.y = y2;
    }
}

void sead::TextWriter::setupGraphics()
{
    sTextWriterGraphicsContext.apply();
}

void TextMenuDrawer::endText()
{
    mTextWriter.endDraw();
}

void sead::TextWriter::endDraw()
{
    mBeginsByItself = true;
    sead::FontBase* font = mFont;
    font->end();
}

void TextMenuDrawer::beginText(sead::Viewport* viewport)
{
    mTextWriter.mViewport = viewport;
    sead::TextWriter::setupGraphics();
    mTextWriter.beginDraw();
}

void sead::OrthoCamera::setByOrthoProjection(sead::OrthoProjection* projection)
{
    f32 height = projection->mTop + projection->mBottom;
    f32 width = projection->mLeft + projection->mRight;
    mPosition.z = projection->mNear;
    mPosition.x = width * 0.5f;
    mPosition.y = height * 0.5f;
    f32 centerX = (projection->mLeft + projection->mRight) * 0.5f;
    f32 centerY = (projection->mTop + projection->mBottom) * 0.5f;
    mAt.z = projection->mNear - 1.0f;
    mAt.x = centerX;
    mAt.y = centerY;
    mUp.x = 0.0f;
    mUp.y = 1.0f;
    mUp.z = 0.0f;
    mUp.normalize();
}

void sead::OrthoProjection::setByViewport(sead::Viewport* viewport)
{
    f32 halfHeight = (viewport->mMax.y - viewport->mMin.y) * 0.5f;
    f32 halfWidth = (viewport->mMax.x - viewport->mMin.x) * 0.5f;
    mRight = halfWidth;
    mTop = halfHeight;
    mBottom = -halfHeight;
    mLeft = -halfWidth;
    mIsDirty = true;
}

void sead::PrimitiveRenderer::end()
{
    sead::PrimitiveRendererCtr* renderer = mRenderer;
    renderer->endImpl();
}

void sead::PrimitiveRenderer::begin()
{
    sead::PrimitiveRendererCtr* renderer = mRenderer;
    renderer->beginImpl();
}

void sead::QuadArg::setColorHorizontal(sead::Color4f* left, sead::Color4f* right)
{
    mIsHorizontal = true;
    f32 g = left->g;
    f32 b = left->b;
    f32 a = left->a;
    mColor0.r = left->r;
    mColor0.g = g;
    mColor0.b = b;
    mColor0.a = a;
    f32 g2 = right->g;
    f32 b2 = right->b;
    f32 a3 = right->a;
    mColor1.r = right->r;
    mColor1.g = g2;
    mColor1.b = b2;
    mColor1.a = a3;
}

void sead::QuadArg::setColorVertical(sead::Color4f* top, sead::Color4f* bottom)
{
    mIsHorizontal = false;
    f32 g = top->g;
    f32 b = top->b;
    f32 a = top->a;
    mColor0.r = top->r;
    mColor0.g = g;
    mColor0.b = b;
    mColor0.a = a;
    f32 g2 = bottom->g;
    f32 b2 = bottom->b;
    f32 a3 = bottom->a;
    mColor1.r = bottom->r;
    mColor1.g = g2;
    mColor1.b = b2;
    mColor1.a = a3;
}

void TextMenuDrawer::drawItemText(sead::Vector3f* position, sead::SafeString* text)
{
    drawText(position, text, &sWhite);
}

void TextMenuDrawer::endBack()
{
    sPrimitiveRenderer->end();
}

f32 TextMenuDrawer::getCharWidth()
{
    sead::FontBase* font = mTextWriter.mFont;
    f32 charWidth3 = font->getCharWidth(0x6D);
    return charWidth3 * mTextWriter.mScale.x;
}

// The bar covers the part from start to end, both from 0 to 1.
void TextMenuDrawer::drawScrollBar(sead::Vector3f* position, sead::Vector2f* size, f32 start, f32 end)
{
    sead::Vector3f barPosition;
    sead::Vector2f barSize;
    f32 x;
    drawRect(position, size, &sTextMenuScrollBarColor, &sTextMenuScrollBarColor, 0);
    f32 barHeight = size->y * (end - start);
    barSize.x = size->x;
    barSize.y = barHeight;
    f32 barTop = position->y - size->y * start;
    barPosition.x = position->x;
    barPosition.y = barTop;
    barPosition.z = 0.0f;
    drawRect(&barPosition, &barSize, &sWhite, &sWhite, 0);
}

void TextMenuDrawer::drawTitle(sead::Vector3f* position, sead::SafeString* title)
{
    drawText(position, title, &sWhite);
}

f32 TextMenuDrawer::getLineHeight()
{
    sead::FontBase* font = mTextWriter.mFont;
    f32 height3 = font->getHeight();
    return height3 * mTextWriter.mScale.y;
}

void TextMenuDrawer::beginBack(sead::Viewport* viewport)
{
    sead::PrimitiveRenderer* sPrimitiveRenderer2 = sPrimitiveRenderer;
    mProjection.setByViewport(viewport);
    mCamera.setByOrthoProjection(&mProjection);
    mCamera.doUpdateMatrix(&mCamera.mMatrix);
    sPrimitiveRenderer2->setCamera(mCamera);
    sPrimitiveRenderer2->setProjection(mProjection);
    sPrimitiveRenderer2->setModelMatrix(&sIdentityMatrix);
    sead::TextWriter::setupGraphics();
    sPrimitiveRenderer2->begin();
}

void TextMenuDrawer::drawPageBack(sead::Vector3f* position, sead::Vector2f* size)
{
    drawRect(position, size, &sTextMenuBackTopColor, &sTextMenuPageBottomColor, 0);
}

void TextMenuDrawer::drawCursor(sead::Vector3f* position)
{
    drawText(position, &sTextMenuCursor, &sWhite);
}

void TextMenuDrawer::drawItemBack(sead::Vector3f* position, sead::Vector2f* size)
{
    drawRect(position, size, &sTextMenuBackTopColor, &sTextMenuItemBottomColor, 0);
}

void TextMenuDrawer::drawMoreMark(sead::Vector3f* position)
{

}

void TextMenuDrawer::drawTitleBack(sead::Vector3f* position, sead::Vector2f* size)
{
    drawRect(position, size, &sTextMenuTitleTopColor, &sTextMenuTitleBottomColor, 0);
}

void TextMenuDrawer::drawRect(sead::Vector3f* position, sead::Vector2f* size, sead::Color4f* topColor, sead::Color4f* bottomColor, s32 a5)
{
    sead::QuadArg quad;
    f32 x;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    quad.mCenter.x = sead::Vector3f::zero.x;
    quad.mCenter.y = y;
    quad.mCenter.z = z;
    x = flt((s32)data_007A9258);
    quad.mSize.x = sead::Vector3f::ones.x;
    quad.mSize.y = x;
    f32 x2 = flt((s32)data_0079DFD0);
    f32 x3 = data_0079DFD4;
    f32 x4 = data_0079DFD8;
    quad.mColor0.r = sWhite.r;
    quad.mColor0.g = x2;
    quad.mColor0.b = x3;
    quad.mColor0.a = x4;
    f32 x5 = flt((s32)data_0079DFD0);
    f32 x6 = data_0079DFD4;
    f32 x7 = data_0079DFD8;
    quad.mColor1.r = sWhite.r;
    quad.mColor1.g = x5;
    quad.mColor1.b = x6;
    quad.mColor1.a = x7;
    quad.mIsHorizontal = false;
    f32 centerY = position->y - size->y * 0.5f;
    f32 z2 = position->z;
    quad.mCenter.x = position->x + size->x * 0.5f;
    quad.mCenter.y = centerY;
    quad.mCenter.z = z2;
    quad.mSize.x = size->x;
    quad.mSize.y = size->y;
    if (a5 == 0) {
        quad.setColorVertical(topColor, bottomColor);
    } else {
        quad.setColorHorizontal(topColor, bottomColor);
    }
    sPrimitiveRenderer->drawQuad(&quad);
}

void TextMenuDrawer::drawText(sead::Vector3f* position, sead::SafeString* text, sead::Color4f* color)
{
    f32 x;
    mTextWriter.mCursor.x = position->x;
    mTextWriter.mCursor.y = position->y;
    f32 g = color->g;
    f32 b = color->b;
    f32 a = color->a;
    mTextWriter.mColor.r = color->r;
    mTextWriter.mColor.g = g;
    mTextWriter.mColor.b = b;
    mTextWriter.mColor.a = a;
    mTextWriter.print(text->cstr(), -1, true, NULL);
}

TextMenuDrawer::~TextMenuDrawer()
{

}
