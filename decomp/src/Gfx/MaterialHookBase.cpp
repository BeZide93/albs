#include "Gfx/MaterialHookBase.hpp"

#include "System/Container.hpp"
#include "Types.hpp"

MaterialHookBase::~MaterialHookBase()
{
    if (mIsRegistered) {
        sead::ListImpl* list = mList;
        if (list) {
            mList = NULL;
            mListNode.erase();
            list->mCount--;
        }
        mIsRegistered = false;
    }
}
