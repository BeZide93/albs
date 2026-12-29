#include "Net/ShadowLinkListSaveData.hpp"

#include "Net/ShadowLinkList.hpp"
#include "Net/ShadowLinkMgr.hpp"
#include "Types.hpp"

void ShadowLinkMgr::load(ShadowLinkListSaveData* data)
{
    ShadowLinkList::load(data);
    s32 receivedNum = data->mReceivedNum;
    mReceivedNum = receivedNum;
    s32 madeUpNum = data->mMadeUpNum;
    if (receivedNum <= 0) receivedNum = 0;
    mMadeUpNum = madeUpNum;
    s32 newNum = data->mNewNum;
    if (madeUpNum <= 0) madeUpNum = 0;
    mNewNum = newNum;
    if (newNum <= 0) newNum = 0;
    mReceivedNum = receivedNum;
    mMadeUpNum = madeUpNum;
    mNewNum = newNum;
    if (newNum > 0x14) newNum = 0x14;
    mNewNum = newNum;
}

void ShadowLinkMgr::finalize()
{

}
