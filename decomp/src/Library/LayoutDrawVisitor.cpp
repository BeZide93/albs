#include "Library/LayoutDrawVisitor.hpp"

#include "Layout/Bounding.hpp"
#include "Layout/TextBox.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/LayoutParts.hpp"
#include "Library/LayoutPicture.hpp"
#include "Library/LayoutWindow.hpp"
#include "Types.hpp"

bool nw::lyt::DrawVisitor::visitParts(nw::lyt::Parts* parts)
{
    s32 alpha;
    if ((parts->mFlags & 2) != 0) {
        alpha = parts->mAlpha;
        if (alpha == 0) return alpha;
    }
    alpha = 1;
    return alpha;
}

bool nw::lyt::DrawVisitor::visitWindow(nw::lyt::Window* window)
{
    s32 alpha;
    if (window->mGlobalAlpha != 0) {
        nw::lyt::Drawer* drawer = mDrawer;
        mCommand = drawer->drawWindow(mCommand, window, mDrawInfo);
    }
    if ((window->mFlags & 2) != 0) {
        alpha = window->mAlpha;
        if (alpha == 0) return alpha;
    }
    alpha = 1;
    return alpha;
}

bool nw::lyt::DrawVisitor::visitPicture(nw::lyt::Picture* picture)
{
    s32 alpha;
    if (picture->mGlobalAlpha != 0) {
        nw::lyt::Drawer* drawer = mDrawer;
        mCommand = drawer->drawPicture(mCommand, picture, mDrawInfo);
    }
    if ((picture->mFlags & 2) != 0) {
        alpha = picture->mAlpha;
        if (alpha == 0) return alpha;
    }
    alpha = 1;
    return alpha;
}

bool nw::lyt::DrawVisitor::visitTextBox(nw::lyt::TextBox* textBox)
{
    s32 alpha;
    if (textBox->mGlobalAlpha != 0) {
        nw::lyt::Drawer* drawer = mDrawer;
        mCommand = drawer->drawTextBox(mCommand, textBox, mDrawInfo);
    }
    if ((textBox->mFlags & 2) != 0) {
        alpha = textBox->mAlpha;
        if (alpha == 0) return alpha;
    }
    alpha = 1;
    return alpha;
}

bool nw::lyt::DrawVisitor::visitBounding(nw::lyt::Bounding* bounding)
{
    s32 alpha;
    if ((bounding->mFlags & 2) != 0) {
        alpha = bounding->mAlpha;
        if (alpha == 0) return alpha;
    }
    alpha = 1;
    return alpha;
}

bool nw::lyt::DrawVisitor::visitPane(nw::lyt::Pane* pane)
{
    s32 alpha;
    if ((pane->mFlags & 2) != 0) {
        alpha = pane->mAlpha;
        if (alpha == 0) return alpha;
    }
    alpha = 1;
    return alpha;
}
