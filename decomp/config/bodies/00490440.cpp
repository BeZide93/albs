sead::MainFileDevice::~MainFileDevice()
{
    if (mFileDevice != NULL) {
        delete mFileDevice;
        mFileDevice = NULL;
    }
}
