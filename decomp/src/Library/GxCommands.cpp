#include "Library/GxCommands.hpp"

#include "Library/Gfx/NngxCommand.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/FileSelectBtnSelected.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticArrays16.hpp"
#include "Types.hpp"

extern s32 data_00713958;
extern s32 data_0071395C;
extern s32 data_00713960;
extern s32 data_00713964;
extern u8 data_00713A10[];
extern u8 data_00713A18[];
extern u8 data_0079C3EC[];
extern u8 data_0079C3F4[];
extern u8 data_0079C404[];
extern u8 data_0079C40C[];
extern u8 data_0079C41C[];
extern u8 data_0079C424[];
extern u8 data_0079C42C[];
extern u8 data_0079C434[];
extern u8 data_0079C43C[];

void fillWord(u32* out, u8 value)
{
    s32 v = (u8)value | (u8)value << 8;
    *out = v | v << 16;
}

// 0 for zero, 3 for infinity, 4 for a denormal number, 5 for a normal one, 7 for not a number.
s32 classifyFloat(s32 bits)
{
    s32 kind = bits * 0x200;
    if (kind != 0) kind = 4;
    s32 v2 = (u32)(bits << 1) >> 0x17 & 1;
    s32 exponent = (u32)(bits << 1) >> 0x18;
    if (exponent != 0) kind |= 1;
    if (((s32)0xFF000000 & ~(bits << 1)) == 0) kind |= 2;
    if (kind == 1) kind = 5;
    return kind;
}

sead::SafeString* func_0058FC28()
{
    data_00713958 = -1;
    data_0071395C = -1;
    data_00713960 = 0;
    data_00713964 = 0;
    new ((void*)&sFileSelectBName) sead::SafeString("Mn_FileSelectB");
    new ((void*)&sFileSelectBtnName) sead::SafeString("Mn_FileSelectBtn");
    new ((void*)&sUserNamePaneName) sead::SafeString("T_UserName_00");
    new ((void*)&sNewFileLabel) sead::SafeString("NewFile_00");
    new ((void*)&sHeadLineTextPaneName) sead::SafeString("T_HeadLineText_00");
    new ((void*)&sHeadLineWaitLabel) sead::SafeString("HeadLineText_00");
    new ((void*)&sHeadLineSelectedLabel) sead::SafeString("HeadLineText_01");
    new ((void*)&sHeadLineCopyFullLabel) sead::SafeString("HeadLineText_02");
    new ((void*)&sHeadLineCopyChoiceLabel) sead::SafeString("HeadLineText_03");
    new ((void*)&sHeadLineCopyWaitLabel) sead::SafeString("HeadLineText_04");
    new ((void*)&sHeadLineCopyingLabel) sead::SafeString("HeadLineText_05");
    new ((void*)&sHeadLineCopyFinishLabel) sead::SafeString("HeadLineText_06");
    new ((void*)&sHeadLineDeleteLabel) sead::SafeString("HeadLineText_07");
    new ((void*)&sHeadLineDeletingLabel) sead::SafeString("HeadLineText_08");
    new ((void*)&sHeadLineDeleteFinishLabel) sead::SafeString("HeadLineText_09");
    new ((void*)&sHeadLineNewFileLabel) sead::SafeString("HeadLineText_10");
    new ((void*)&sFileFullPaneName) sead::SafeString("T_FileFull_00");
    new ((void*)&sDeletePaneName) sead::SafeString("T_Delete_00");
    new ((void*)sFileSelectBPaneNames) sead::SafeString("N_FileOne_00");
    new ((void*)data_0079C3EC) sead::SafeString("N_FileTwo_00");
    new ((void*)data_0079C3F4) sead::SafeString("N_FileThree_00");
    new ((void*)&sCopyFileOnePaneName) sead::SafeString("N_CopyFileOne_00");
    new ((void*)&sCopyFileTwoPaneName) sead::SafeString("N_CopyFileTwo_00");
    new ((void*)sFileSelectBBoundPaneNames) sead::SafeString("B_FileOne_00");
    new ((void*)data_0079C404) sead::SafeString("B_FileTwo_00");
    new ((void*)data_0079C40C) sead::SafeString("B_FileThree_00");
    new ((void*)sFileSelectBPartsNames) sead::SafeString("L_OK_00");
    new ((void*)data_0079C41C) sead::SafeString("L_Copy_00");
    new ((void*)data_0079C424) sead::SafeString("L_Delete_00");
    new ((void*)data_0079C42C) sead::SafeString("L_NormalMode_00");
    new ((void*)data_0079C434) sead::SafeString("L_HardMode_00");
    new ((void*)data_0079C43C) sead::SafeString("L_SetName_00");
    new ((void*)&sFileSelectFramePaneName) sead::SafeString("N_SelectFrame_00");
    new ((void*)data_00713A10) sead::SafeString("N_SelectFrame_00");
    new ((void*)data_00713A18) sead::SafeString("N_SelectFrame_00");
    new ((void*)&sFileSelectButtonFramePaneName) sead::SafeString("N_SelectFrame_00");
    new ((void*)&sSageIconPaneName) sead::SafeString("N_SageIcon_00");
    new ((void*)&sEmblemIconPaneName) sead::SafeString("N_EmblemIcon_00");
    __aeabi_atexit();
    return &sEmblemIconPaneName;
}

// Gets a static object, its destructor and the program, to remember the destructor for the end; the game never ends, so it does nothing and the tools leave out what it is given.
void __aeabi_atexit()
{

}

void nngx::fillRegisters(s32 firstRegister, s32 count, s32 value)
{
    nngx::Command* command = sCurrentCommand;
    nngx::Command* commandEnd = sCommandBufferEnd;
    if ((u32)(s32)commandEnd <= (u32)(s32)((u8*)command + (count & ~1) * 4 + ((u32)count >> 7) * 8 + 0x8)) {
        sCurrentCommand = commandEnd;
    } else {
        s32 written = 0;
        if (count != 0) {
            s32 v2 = written + (s32)(s32)0xFFF00000;
            do {
                s32 num = count - written;
                if ((u32)num > 128) num = 128;
                s32 pairNum = (u32)num >> 1;
                command->mValue = value;
                command->mHeader = v2 + (num << 0x14) | firstRegister + written | (s32)0x800F0000;
                command = (nngx::Command*)((u8*)command + 0x8);
                if ((u32)pairNum <= 0x7FFFFFFF) {
                    s32 v5 = pairNum << 1;
                    if (v5 > 0) {
                        s32 v6 = (s32)((u8*)command + -0x4);
                        s32 v7 = v5 >> 1;
                        do {
                            field<s32>(v6, 0x4) = value;
                            v7--;
                            field<s32>(v6, 0x8) = value;
                            v6 += 8;
                        } while (v7 != 0);
                        command = &command[pairNum];
                    }
                } else {
                    do {
                        command->mValue = value;
                        pairNum--;
                        command->mHeader = value;
                        command = (nngx::Command*)((u8*)command + 0x8);
                    } while (pairNum != 0);
                }
                written += 128;
            } while ((u32)written < (u32)count);
        }
        sCurrentCommand = command;
    }
}

void nngx::writeRegisters(s32 firstRegister, s32 count, void* values)
{
    nngx::Command* command = sCurrentCommand;
    nngx::Command* commandEnd = sCommandBufferEnd;
    if ((u32)(s32)commandEnd <= (u32)(s32)((u8*)command + (count & ~1) * 4 + ((u32)count >> 7) * 8 + 0x8)) {
        sCurrentCommand = commandEnd;
    } else {
        for (s32 written = 0; (u32)written < (u32)count; written += 128) {
            s32 v2 = (s32)((u8*)values + written * 4);
            s32 num = count - written;
            s32 v4 = field<s32>(v2, 0x0);
            void* source = (void*)(v2 + 4);
            if ((u32)num > 128) num = 128;
            command->mValue = v4;
            s32 restNum = num & ~1;
            command->mHeader = (num << 0x14) + (s32)(s32)0xFFF00000 | firstRegister | 0xF0000;
            command = (nngx::Command*)((u8*)command + 0x8);
            while ((restNum & 0xE) != 0) {
                restNum -= 2;
                command->mValue = field<s32>(source, 0x0);
                s32 v6 = field<s32>(source, 0x4);
                source = (u8*)source + 0x8;
                command->mHeader = v6;
                command = (nngx::Command*)((u8*)command + 0x8);
            }
            if ((u32)restNum > 0x7FFFFFFF) {
                do {
                    s32 v7 = (s32)((u8*)command + -(s32)source);
                    restNum -= 16;
                    if (v7 >> 2 > 0 && 16 > v7 >> 2) {
                        s32 v8 = 0;
                        do {
                            v8 += 2;
                            command->mValue = field<s32>(source, 0x0);
                            s32 v9 = field<s32>(source, 0x4);
                            source = (u8*)source + 0x8;
                            command->mHeader = v9;
                            command = (nngx::Command*)((u8*)command + 0x8);
                        } while (v8 < 16);
                    } else {
                        memcpy(command, source, 64);
                        source = (u8*)source + 0x40;
                        command = (nngx::Command*)((u8*)command + 0x40);
                    }
                } while (restNum != 0);
            } else {
                s32 v12 = 0;
                s32 v13 = v12;
                s32 v14 = (s32)(-0xF - restNum + ((u32)(-0xF - restNum >> 0x1F) >> 0x1C)) >> 4;
                while (-v14 > v13) {
                    s32 v15 = (s32)((u8*)source + v12 * 4 - 0x4);
                    s32 i = 8;
                    s32 v16 = (s32)((u8*)command + v12 * 4 - 0x4);
                    do {
                        i--;
                        field<s32>(v16, 0x4) = field<s32>(v15, 0x4);
                        s32 v17 = field<s32>(v15, 0x8);
                        v15 += 8;
                        field<s32>(v16, 0x8) = v17;
                        v16 += 8;
                    } while (i != 0);
                    v12 += 16;
                    v13++;
                }
                command = &command[v14 * -8];
            }
        }
        sCurrentCommand = command;
    }
}
