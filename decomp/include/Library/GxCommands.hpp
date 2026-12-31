#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void fillWord(u32* out, u8 value); // 0058FBE8
s32 classifyFloat(s32 bits); // 0058FBFC
sead::SafeString* func_0058FC28(); // 0058FC28
void __aeabi_atexit(); // 005902C0
namespace nngx { void fillRegisters(s32 firstRegister, s32 count, s32 value); } // 005902C4
namespace nngx { void writeRegisters(s32 firstRegister, s32 count, void* values); } // 0059038C

extern sead::SafeString sHeadLineTextPaneName;
extern sead::SafeString sHeadLineCopyFullLabel;
extern sead::SafeString sHeadLineCopyChoiceLabel;
extern sead::SafeString sHeadLineCopyWaitLabel;
extern sead::SafeString sHeadLineCopyingLabel;
extern sead::SafeString sHeadLineCopyFinishLabel;
extern sead::SafeString sHeadLineDeleteLabel;
extern sead::SafeString sHeadLineDeletingLabel;
extern sead::SafeString sHeadLineDeleteFinishLabel;
extern sead::SafeString sHeadLineNewFileLabel;
extern sead::SafeString sCopyFileTwoPaneName;
extern sead::SafeString sSageIconPaneName;
extern sead::SafeString sEmblemIconPaneName;
