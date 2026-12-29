#pragma once

#include "Types.hpp"

namespace nngx { class Cmdlist; }

void nngxAddMemoryFillCommand(s32 address0, s32 size0, s32 value0, s32 bits0, s32 address1, s32 size1, s32 value1, s32 bits1); // 005FF2C8
void nngxAddVramDmaCommand(void* source, void* target, s32 size); // 005FF314
namespace nngx { void addVramDmaRequest(nngx::Cmdlist* cmdlist, void* source, void* destination, s32 size); } // 005FF398
void nngxBindCmdlist(s32 id); // 005FF418
