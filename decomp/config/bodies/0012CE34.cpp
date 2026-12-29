void FileSelectButtonBase::onHidden()
{
    mTouchArea->reset();
    mTouchArea->mFlags &= ~0x40;
    mIsKeyDecided = false;
    ButtonWidget::onHidden();
}
