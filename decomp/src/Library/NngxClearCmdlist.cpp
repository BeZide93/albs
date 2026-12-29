#include "Library/NngxClearCmdlist.hpp"

#include "Library/NngxRequests.hpp"
#include "Raw.hpp"

void nngx::clearCmdlist(nngx::Cmdlist* cmdlist)
{
    if (cmdlist && (cmdlist->mBuffer != 0 || cmdlist->mRequests)) {
        __aeabi_memclr(cmdlist->mRequests, cmdlist->mNumRequests * 7 << 2);
        cmdlist->mUsedSize = 0;
        cmdlist->mSavedOffset = 0;
        cmdlist->mNumRequests = 0;
        cmdlist->mNumFinishedRequests = 0;
        cmdlist->mSplitOffset = 0;
        cmdlist->mNumStartedRequests = 0;
        cmdlist->mLastJump = 0;
        cmdlist->mSizeBeforeJump = 0;
    }
}
