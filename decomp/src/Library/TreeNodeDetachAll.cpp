#include "Library/TreeNodeDetachAll.hpp"

#include "Types.hpp"

void sead::TreeNode::clearChildLinksRecursively()
{
    sead::TreeNode* child = mChild;
    while (child) {
        sead::TreeNode* treeNode = child;
        child = child->mNext;
        treeNode->clearChildLinksRecursively();
        treeNode->mPrev = NULL;
        treeNode->mNext = NULL;
        treeNode->mChild = NULL;
        treeNode->mParent = NULL;
    }
}

void sead::TreeNode::detachAll()
{
    detachSubTree();
    sead::TreeNode* child = mChild;
    while (child) {
        sead::TreeNode* treeNode = child;
        child = child->mNext;
        treeNode->clearChildLinksRecursively();
        treeNode->mPrev = NULL;
        treeNode->mNext = NULL;
        treeNode->mChild = NULL;
        treeNode->mParent = NULL;
    }
    mPrev = NULL;
    mNext = NULL;
    mChild = NULL;
    mParent = NULL;
}
