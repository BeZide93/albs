nw::font::DispStringBuffer::DispStringBuffer(s32 charNum, void* commandBuffer, s32 commandBufferSize)
    : mCharNumMax(charNum), mCharNum(0), mAreCommandsMade(false), mCallFlags(0), mCommandWords(0), mSecondCommandBuffer(NULL)
{
    // The characters lie behind the object, and the bits behind them.
    mDrawnBits = (u8*)&mCharacters[mCharNumMax];
    mCommandWordsMax = (u32)commandBufferSize / sizeof(u32);
    mCommandBuffer = commandBuffer;
}
