#include "Gfx/Viewport.hpp"
#include "Math/Vector.hpp"
#include "Menu/TextMenu.hpp"
#include "Menu/TextMenuDrawer.hpp"
#include "Menu/TextMenuItem.hpp"
#include "Menu/TextMenuPage.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void TextMenuPage::draw()
{
    sead::Vector2f size;
    sead::Vector3f position;
    sead::Vector3f barPosition;
    sead::Vector2f barSize;
    s32 r8;
    s32 itemNum_ = getItemNum();
    if (itemNum_ != 0 && mDrawer) {
        s32 currentItemNum = getItemNum();
        if (currentItemNum <= mSelected) {
            mSelected = currentItemNum - 1;
            s32 lastFirstLine = currentItemNum - getLineNum();
            if (lastFirstLine < 0) lastFirstLine = 0;
            mFirstLine = lastFirstLine;
        }
        s32 firstLine = mFirstLine;
        s32 selected = mSelected;
        s32 lineNum_ = getLineNum();
        if (firstLine + lineNum_ <= itemNum_) r8 = firstLine + lineNum_;
        TextMenuDrawer* drawer = mDrawer;
        if (firstLine + lineNum_ > itemNum_) r8 = itemNum_;
        f32 charWidth3 = drawer->getCharWidth();
        TextMenuDrawer* drawer2 = mDrawer;
        f32 charWidth_ = charWidth3;
        f32 lineHeight_ = drawer2->getLineHeight();
        sead::Viewport* viewport = mMenu->mViewport;
        TextMenuDrawer* drawer3 = mDrawer;
        f32 top = (viewport->mMax.y - viewport->mMin.y) * 0.5f;
        f32 left = -((viewport->mMax.x - viewport->mMin.x) * 0.5f);
        drawer3->beginBack(viewport);
        position.x = left;
        position.y = top;
        position.z = 0.0f;
        sead::Viewport* viewport2 = mMenu->mViewport;
        f32 height = viewport2->mMax.y - viewport2->mMin.y;
        size.x = viewport2->mMax.x - viewport2->mMin.x;
        size.y = height;
        TextMenuDrawer* drawer4 = mDrawer;
        drawer4->drawPageBack(&position, &size);
        position.x += 2.0f;
        position.y -= 2.0f;
        sead::Vector2f* vector2f = &mMenu->mViewport->mMin;
        size.x = field<f32>(vector2f, 0x8) - vector2f->x - 4.0f;
        size.y = lineHeight_;
        TextMenuDrawer* drawer5 = mDrawer;
        drawer5->drawTitleBack(&position, &size);
        TextMenuItem* backItem = getItem(firstLine);
        s32 backLine = firstLine;
        if (firstLine < r8) {
            do {
                position.x = left + charWidth_ * (f32)(backItem->mIndent + 1);
                position.y -= lineHeight_;
                sead::Vector2f* vector2f2 = &mMenu->mViewport->mMin;
                size.x = field<f32>(vector2f2, 0x8) - vector2f2->x - charWidth_ * (f32)(backItem->mIndent + 1) - 2.0f;
                backItem->drawBack(mDrawer, &position, &size);
                backLine++;
                backItem = getNextItem(backItem);
            } while (backLine < r8);
        }
        if (firstLine > 0 || itemNum_ > lineNum_) {
            TextMenuDrawer* drawer6 = mDrawer;
            barSize.x = 2.0f;
            if ((f32)(firstLine + lineNum_) / (f32)itemNum_ > 1.0f) {
            }
            if ((f32)firstLine / (f32)itemNum_ < 0.0f) {
            }
            barSize.y = (f32)lineNum_ * lineHeight_;
            sead::Vector2f* vector2f3 = &mMenu->mViewport->mMin;
            f32 x22 = field<f32>(vector2f3, 0x8);
            f32 x23 = vector2f3->x;
            barPosition.z = 0.0f;
            barPosition.x = (x22 - x23) * 0.5f - 2.0f;
            barPosition.y = top - lineHeight_ - 2.0f;
            drawer6->drawScrollBar(&barPosition, &barSize, 0.0f, 0.0f);
        }
        TextMenuDrawer* drawer7 = mDrawer;
        drawer7->endBack();
        TextMenuDrawer* drawer8 = mDrawer;
        drawer8->beginText(mMenu->mViewport);
        position.x = left + 4.0f;
        position.y = top;
        TextMenuDrawer* drawer9 = mDrawer;
        drawer9->drawTitle(&position, &mTitle);
        position.y = position.y - (lineHeight_ + 2.0f);
        s32 textLine = firstLine;
        TextMenuItem* textItem = getItem(firstLine);
        if (r8 > textLine) {
            do {
                if ((textLine == firstLine && firstLine != 0) || (firstLine + lineNum_ - 1 == textLine && firstLine + lineNum_ < itemNum_)) {
                    position.x = left;
                    TextMenuDrawer* drawer10 = mDrawer;
                    drawer10->drawMoreMark(&position);
                }
                if (selected == textLine) {
                    position.x = left;
                    TextMenuDrawer* drawer11 = mDrawer;
                    drawer11->drawCursor(&position);
                }
                position.x = left + charWidth_ * (f32)(textItem->mIndent + 1);
                textItem->drawText(mDrawer, &position);
                position.y -= lineHeight_;
                textLine++;
                textItem = getNextItem(textItem);
            } while (textLine < r8);
        }
        TextMenuDrawer* drawer12 = mDrawer;
        drawer12->endText();
    }
}

TextMenuPage::TextMenuPage(s32 id, const sead::SafeString& title)
{
    mPageNode.mPrev = NULL;
    mPageNode.mNext = NULL;
    mHistoryNode.mPrev = NULL;
    mHistoryNode.mNext = NULL;
    mMenu = NULL;
    mId = id;
    mSelected = 0;
    mFirstLine = 0;
    unk30 = 0;
    mDrawer = NULL;
    mTitle.mStringTop = &mTitle.mBuffer[0];
    mTitle.mBufferSize = 64;
    ((char*)mTitle.mStringTop)[63] = 0;
    mTitle.copy(title);
}

TextMenuPage::~TextMenuPage()
{
    TextMenu* menu = mMenu;
    if (menu) {
        if (menu->mCurrentPage == this) {
            if (menu->mHistory.mCount <= 0) {
                menu->mCurrentPage = NULL;
            } else {
                sead::ListNode* listNode = menu->mHistory.popBack();
                if (listNode) listNode = (sead::ListNode*)((u8*)listNode + -menu->mHistoryNodeOffset);
                menu->mCurrentPage = (TextMenuPage*)listNode;
            }
        }
        mMenu = NULL;
        ((sead::ListNode*)((u8*)this + menu->mPageNodeOffset))->erase();
        menu->mPages.mCount--;
        sead::ListNode* listNode2 = (sead::ListNode*)((u8*)this + menu->mHistoryNodeOffset);
        if (listNode2->mNext || listNode2->mPrev) {
            listNode2->erase();
            menu->mHistory.mCount--;
        }
    }
}

s32 TextMenuPage::getLineNum()
{
    TextMenuDrawer* drawer = mDrawer;
    f32 lineHeight3 = drawer->getLineHeight();
    sead::Vector2f* vector2f = &mMenu->mViewport->mMin;
    return toInt(field<f32>(vector2f, 0xC) - vector2f->y) / toInt(lineHeight3) - 1;
}
