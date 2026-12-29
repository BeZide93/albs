#include "Gfx/MaterialHookArg.hpp"

#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/MaterialAnim.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/TextureHook.hpp"
#include "Types.hpp"

void TextureHook::apply(MaterialHookArg* arg, s32 a2, s32* a3)
{
    u32* nextBlock;
    u32* current2;
    CommandWriter* writer;
    H3dTexture* texture = mTexture;
    if (!texture) return;
    nextBlock = (u32*)a3;
    s32 textureUnit = mTextureUnit;
    if (textureUnit == 0) {
        u32* unit0Commands = texture->mUnit0Commands;
        writer = arg->mWriter;
        s32 commandSize = texture->mUnit0CommandNum << 2;
        if (!unit0Commands) return;
        u32* current = writer->mCurrent;
        u32* padded = padCommands(current, ((s32)((u8*)current + -(s32)writer->mBlockStart) & ~3) + 0x18);
        writer->mCurrent = padded;
        u32* afterCall = writeCommandCall(padded, &nextBlock, unit0Commands, commandSize);
        u32* blockSizeAddress = writer->mBlockSizeAddress;
        writer->mCurrent = afterCall;
        if (blockSizeAddress) *blockSizeAddress = (u32)(s32)((u8*)afterCall + -(s32)writer->mBlockStart) >> 3;
        current2 = writer->mCurrent;
        s32 nextSizeAddress = (s32)nextBlock;
        s32 firstBlockSize = writer->mFirstBlockSize;
        writer->mBlockStart = current2;
        writer->mBlockSizeAddress = (u32*)nextSizeAddress;
        if (firstBlockSize != 0) return;
    } else if (textureUnit == 1) {
        u32* unit1Commands = texture->mUnit1Commands;
        writer = arg->mWriter;
        s32 commandSize2 = texture->mUnit1CommandNum << 2;
        if (!unit1Commands) return;
        u32* current3 = writer->mCurrent;
        u32* padded2 = padCommands(current3, ((s32)((u8*)current3 + -(s32)writer->mBlockStart) & ~3) + 0x18);
        writer->mCurrent = padded2;
        u32* afterCall2 = writeCommandCall(padded2, &nextBlock, unit1Commands, commandSize2);
        u32* blockSizeAddress2 = writer->mBlockSizeAddress;
        writer->mCurrent = afterCall2;
        if (blockSizeAddress2) *blockSizeAddress2 = (u32)(s32)((u8*)afterCall2 + -(s32)writer->mBlockStart) >> 3;
        current2 = writer->mCurrent;
        s32 nextSizeAddress2 = (s32)nextBlock;
        s32 firstBlockSize2 = writer->mFirstBlockSize;
        writer->mBlockStart = current2;
        writer->mBlockSizeAddress = (u32*)nextSizeAddress2;
        if (firstBlockSize2 != 0) return;
    } else {
        if (textureUnit != 2) return;
        u32* unit2Commands = texture->mUnit2Commands;
        writer = arg->mWriter;
        s32 commandSize3 = texture->mUnit2CommandNum << 2;
        if (!unit2Commands) return;
        u32* current4 = writer->mCurrent;
        u32* padded3 = padCommands(current4, ((s32)((u8*)current4 + -(s32)writer->mBlockStart) & ~3) + 0x18);
        writer->mCurrent = padded3;
        u32* afterCall3 = writeCommandCall(padded3, &nextBlock, unit2Commands, commandSize3);
        u32* blockSizeAddress3 = writer->mBlockSizeAddress;
        writer->mCurrent = afterCall3;
        if (blockSizeAddress3) *blockSizeAddress3 = (u32)(s32)((u8*)afterCall3 + -(s32)writer->mBlockStart) >> 3;
        current2 = writer->mCurrent;
        s32 nextSizeAddress3 = (s32)nextBlock;
        s32 firstBlockSize3 = writer->mFirstBlockSize;
        writer->mBlockStart = current2;
        writer->mBlockSizeAddress = (u32*)nextSizeAddress3;
        if (firstBlockSize3 != 0) return;
    }
    writer->mFirstBlockSize = (s32)((u8*)current2 + -(s32)writer->mStart) & ~3;
}
