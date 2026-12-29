#include "Gfx/DrawableListNode.hpp"

#include "Types.hpp"

DrawableListNode::DrawableListNode()
{
    mNode.mPrev = NULL;
    mNode.mNext = NULL;
    mDrawable = NULL;
    mList = NULL;
}
