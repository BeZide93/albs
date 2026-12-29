sead::FileHandle::~FileHandle()
{
    if (mOriginalDevice != NULL) mOriginalDevice->tryClose(this);
}
