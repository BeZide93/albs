#include "Layout/GameDrawer.hpp"
#include "Layout/GameLayout.hpp"
#include "Library/Gfx/NngxCommand.hpp"
#include "Library/LayoutDrawTraversal.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/PaneVisitor.hpp"
#include "Menu/MapMgr.hpp"
#include "Types.hpp"

nngx::Command* nw::lyt::Drawer::drawLayout(nngx::Command* command, GameLayout* layout, nw::lyt::DrawInfo* drawInfo)
{
    nw::lyt::DrawTraversal traversal;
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
        traversal.mDrawVisitor.mVTable = (void*)data_006A85F4;
        traversal.visitPanes(rootPane);
        command2 = traversal.mDrawVisitor.mCommand;
        drawInfo->mLayout = NULL;
    }
    return command2;
}

nw::lyt::Drawer::Drawer()
{

}
