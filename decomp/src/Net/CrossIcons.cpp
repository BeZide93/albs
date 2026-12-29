#include "Net/CrossIcons.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/GameDrawVisitor.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "Resource/GameResourceMgrFind.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

CrossIcons::CrossIcons()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    GameLoadArg gameLoadArg;
    field<s32>(&gameLoadArg, 0x0) = (s32)data_006F5988;
    gameLoadArg.mInstanceHeap = NULL;
    gameLoadArg.mLoadDataHeap = NULL;
    gameLoadArg.mInstanceAlignment = 32;
    gameLoadArg.mFactory = NULL;
    gameLoadArg.mLoadDataAlignment = 0;
    gameLoadArg.mLoadDataBuffer = NULL;
    gameLoadArg.mLevel = 7;
    gameLoadArg.mLoadDataBufferSize = 0;
    gameLoadArg.mDevice = NULL;
    field<s32>(&gameLoadArg, 0x2C) = (s32)data_006F5988;
    gameLoadArg.mDivSize = 0;
    gameLoadArg.mCopiesData = false;
    gameLoadArg.mFolder.mStringTop = sCrossIconFolder.mStringTop;
    const char* stringTop = sCrossBoxIconFileName.mStringTop;
    gameLoadArg.mArchive = 0;
    gameLoadArg.mPath.mStringTop = stringTop;
    gameLoadArg.mIsUnlisted = true;
    gameLoadArg.unk36 = 0xF;
    GameResource* gameResource = sGameResourceMgr->load(&gameLoadArg);
    mBoxIcon = gameResource->mRawData;
    field<s32>(&gameLoadArg, 0x0) = (s32)data_006F5988;
    gameLoadArg.mInstanceHeap = NULL;
    gameLoadArg.mLoadDataHeap = NULL;
    gameLoadArg.mInstanceAlignment = 32;
    gameLoadArg.mFactory = NULL;
    gameLoadArg.mLoadDataAlignment = 0;
    gameLoadArg.mLoadDataBuffer = NULL;
    gameLoadArg.mLevel = 7;
    gameLoadArg.mLoadDataBufferSize = 0;
    gameLoadArg.mDevice = NULL;
    field<s32>(&gameLoadArg, 0x2C) = (s32)data_006F5988;
    gameLoadArg.mDivSize = 0;
    gameLoadArg.mCopiesData = false;
    gameLoadArg.mFolder.mStringTop = sCrossIconFolder.mStringTop;
    const char* stringTop2 = sCrossMessageIconFileName.mStringTop;
    gameLoadArg.mArchive = 0;
    gameLoadArg.mIsUnlisted = true;
    gameLoadArg.mPath.mStringTop = stringTop2;
    gameLoadArg.unk36 = 0xF;
    GameResource* gameResource2 = sGameResourceMgr->load(&gameLoadArg);
    mMessageIcon = gameResource2->mRawData;
}

CrossIcons::~CrossIcons()
{

}
