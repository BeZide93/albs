extern u8 data_006B4948[];

static void closeKernelHandle(s32& handle)
{
    if (handle == 0) return;
    s32 unused;
    svc<0x23, 0x1>(unused, handle);
    handle = 0;
}

nn::os::AutoStackManager::~AutoStackManager()
{
    unk0 = (S_001023E8_0*)data_006B4948;  // the class's table
    if (mIsInitialized) {
        closeKernelHandle(mHandle);
        mIsInitialized = false;
    }
    closeKernelHandle(mHandle);
}
