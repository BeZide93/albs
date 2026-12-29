sead::CtrDevice::CtrDevice(sead::ControllerMgr* mgr)
    : mId(2), mMgr(mgr), mPadReader(NULL), mTouchPanelReader(NULL), mAccelerometerReader(NULL), mGyroscopeReader(NULL), mReadFlags(0)
{
    nn::hid::initialize();
    mPadReader = new (mPadReaderBuffer) nn::hid::PadReader(nn::hid::getPad());
    mTouchPanelReader = new (mTouchPanelReaderBuffer) nn::hid::TouchPanelReader(nn::hid::getTouchPanel());
    mAccelerometerReader = new (mAccelerometerReaderBuffer) nn::hid::AccelerometerReader(nn::hid::getAccelerometer());
}
