ModelLoadArg::ModelLoadArg(const sead::SafeString& name)
{
    mPath.mStringTop = (const char*)data_006C57E0;
    mInstanceHeap = NULL;
    mLoadDataHeap = NULL;
    mInstanceAlignment = 32;
    mLoadDataAlignment = 0;
    mLoadDataBuffer = NULL;
    mLoadDataBufferSize = 0;
    mFactory = NULL;
    mDevice = NULL;
    mDivSize = 0;
    new (&mFolder) sead::SafeString("World");
    mLevel = 7;
    mArchive = 4;
    unk36 = 0;
    mCopiesData = false;
    mIsUnlisted = false;
    mName.mStringTop = name.mStringTop;
    mHeap = NULL;
    mModelDevice = NULL;
    mLoadsToVram = true;
}
