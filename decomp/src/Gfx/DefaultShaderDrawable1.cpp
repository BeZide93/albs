#include "Gfx/DefaultShaderDrawable1.hpp"

#include "Gfx/DefaultShaderDrawList.hpp"
#include "Gfx/H3dCurveEvaluate.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Menu/CtpkFile.hpp"
#include "Raw.hpp"
#include "System/StaticInitializersTaskFileSelect.hpp"
#include "Types.hpp"

bool DefaultShaderDrawable1::draw(s32 pass, CommandWriter* writer)
{
    u32* programCallAddress;
    u32* programCallAddress2;
    u32* stateCallAddress;
    if ((u32)pass >= 6) return false;
    if ((sHiddenDefaultShaderDrawables & 2) == 0) {
        DefaultShaderMgr* sDefaultShaderMgr2 = sDefaultShaderMgr;
        u32* stateCommands = sDefaultShaderMgr2->mStateCommands;
        s32 stateSize = sDefaultShaderMgr2->mStateCommandNum << 2;
        if (stateCommands) {
            u32* current = writer->mCurrent;
            u32* p = padCommands(current, ((s32)((u8*)current + -(s32)writer->mBlockStart) & ~3) + 0x18);
            writer->mCurrent = p;
            u32* p2 = writeCommandCall(p, &stateCallAddress, stateCommands, stateSize);
            u32* blockSizeAddress = writer->mBlockSizeAddress;
            writer->mCurrent = p2;
            if (blockSizeAddress) *blockSizeAddress = (u32)(s32)((u8*)p2 + -(s32)writer->mBlockStart) >> 3;
            u32* current2 = writer->mCurrent;
            s32 stateCallAddress2 = (s32)stateCallAddress;
            s32 v4 = writer->mFirstBlockSize;
            writer->mBlockStart = current2;
            writer->mBlockSizeAddress = (u32*)stateCallAddress2;
            if (v4 == 0) writer->mFirstBlockSize = (s32)((u8*)current2 + -(s32)writer->mStart) & ~3;
        }
        s32 i = 0;
        u8* passFlag = &sDefaultShaderMgr2->mIsUsedInPass[0];
        u8* passFlags = passFlag;
        for (;;) {
            if ((u32)i < 3) passFlag = &passFlag[i * 6];
            if ((u32)pass < 6) passFlag = &passFlag[pass];
            if (*passFlag != 0) {
                if (pass == 0) {
                    DefaultShaderDrawList* list = &sDefaultShaderMgr2->mDrawLists[i];
                    s32 isFirst = 1;
                    s32 j = 0;
                    if (list->mPtrNum > 0) {
                        CommandBlock* commandBlock = &sDefaultShaderMgr2->mProgramCommands[i];
                        do {
                            if ((u32)list->mPtrNum > (u32)j) {
                                void* drawable = list->mPtrs[j];
                                if (drawable && (field<u8>(drawable, 0x12) & 4) != 0) {
                                    if (isFirst != 0) {
                                        u32* commands = commandBlock->mCommands;
                                        s32 programSize = commandBlock->mCommandNum << 2;
                                        if (commands) {
                                            u32* current3 = writer->mCurrent;
                                            u32* p5 = padCommands(current3, ((s32)((u8*)current3 + -(s32)writer->mBlockStart) & ~3) + 0x18);
                                            writer->mCurrent = p5;
                                            u32* p6 = writeCommandCall(p5, &programCallAddress, commands, programSize);
                                            u32* blockSizeAddress2 = writer->mBlockSizeAddress;
                                            writer->mCurrent = p6;
                                            if (blockSizeAddress2) *blockSizeAddress2 = (u32)(s32)((u8*)p6 + -(s32)writer->mBlockStart) >> 3;
                                            u32* current4 = writer->mCurrent;
                                            s32 programCallAddress3 = (s32)programCallAddress;
                                            s32 v9 = writer->mFirstBlockSize;
                                            writer->mBlockStart = current4;
                                            writer->mBlockSizeAddress = (u32*)programCallAddress3;
                                            if (v9 == 0) writer->mFirstBlockSize = (s32)((u8*)current4 + -(s32)writer->mStart) & ~3;
                                        }
                                        isFirst = 0;
                                    }
                                    vcall<void>(drawable, 0x8, (s32)writer);
                                }
                            }
                            j++;
                        } while (list->mPtrNum > j);
                    }
                } else if (pass == 5) {
                    DefaultShaderDrawList* list2 = &sDefaultShaderMgr2->mDrawLists[i];
                    s32 isFirst2 = 1;
                    s32 k = 0;
                    if (list2->mPtrNum > 0) {
                        CommandBlock* commandBlock2 = &sDefaultShaderMgr2->mProgramCommands[i];
                        do {
                            if ((u32)list2->mPtrNum > (u32)k) {
                                void* drawable2 = list2->mPtrs[k];
                                if (drawable2 && (field<u8>(drawable2, 0x12) & 8) != 0) {
                                    if (isFirst2 != 0) {
                                        u32* commands2 = commandBlock2->mCommands;
                                        s32 programSize2 = commandBlock2->mCommandNum << 2;
                                        if (commands2) {
                                            u32* current5 = writer->mCurrent;
                                            u32* p7 = padCommands(current5, ((s32)((u8*)current5 + -(s32)writer->mBlockStart) & ~3) + 0x18);
                                            writer->mCurrent = p7;
                                            u32* p8 = writeCommandCall(p7, &programCallAddress2, commands2, programSize2);
                                            u32* blockSizeAddress3 = writer->mBlockSizeAddress;
                                            writer->mCurrent = p8;
                                            if (blockSizeAddress3) *blockSizeAddress3 = (u32)(s32)((u8*)p8 + -(s32)writer->mBlockStart) >> 3;
                                            u32* current6 = writer->mCurrent;
                                            s32 programCallAddress22 = (s32)programCallAddress2;
                                            s32 v16 = writer->mFirstBlockSize;
                                            writer->mBlockStart = current6;
                                            writer->mBlockSizeAddress = (u32*)programCallAddress22;
                                            if (v16 == 0) writer->mFirstBlockSize = (s32)((u8*)current6 + -(s32)writer->mStart) & ~3;
                                        }
                                        isFirst2 = 0;
                                    }
                                    vcall<void>(drawable2, 0x10, (s32)writer);
                                }
                            }
                            k++;
                        } while (list2->mPtrNum > k);
                    }
                }
            }
            i++;
            if (i >= 3) break;
            passFlag = passFlags;
        }
    }
    return true;
}
