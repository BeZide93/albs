#pragma once


namespace sead { class TaskBase; }
namespace sead { class TreeNode; }

// 0x14 bytes, as far as is known
class sead::TreeNode
{
public:
    void clearLinks(); // 0010BA60
    void detachAll(); // 0049FCE8
    void detachSubTree(); // 0049FB60
    void pushBackChild(sead::TreeNode* node); // 0049FBC4
    void pushFrontChild(sead::TreeNode* node); // 0049FC24
    void pushBackSibling(sead::TreeNode* node); // 0049FC64
    void clearChildLinksRecursively(); // 0049FCA8

    sead::TreeNode* mParent; // 0
    sead::TreeNode* mChild; // 4
    sead::TreeNode* mNext; // 8
    sead::TreeNode* mPrev; // C
    sead::TaskBase* mObject; // 10
};
