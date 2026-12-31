#pragma once

#include "Raw.hpp"
#include "Types.hpp"

namespace nn { namespace fnd { class ExpHeapHead; } }
namespace nn { namespace fnd { class List; } }

namespace nn { namespace svc { s64 arbitrateAddress(s32 arbiter, s32 address, s32 type, s32 value, s32 timeoutLow, s32 timeoutHigh); } } // 0010BE9C
namespace nn { namespace os { void lockSimpleLock(s32* lock); } } // 0010BFD4
namespace nn { namespace os { void waitForSimpleLock(s32* lock); } } // 0010BFFC
void nndbgPanic(); // 0010C1B8
namespace nn { namespace dbg { void breakProcess(s32 reason); } } // 0010C1C0
namespace nn { namespace dsp { s32 cmdUnloadComponent(s32* session); } } // 0010C210
namespace nn { namespace fnd { s32 allocFromExpHeap(nn::fnd::ExpHeapHead* heap, s32 size, s32 alignment); } } // 0010C238
namespace nn { namespace fnd { s32 getNextListObject(nn::fnd::List* list, s32 object); } } // 0010C380
namespace nn { namespace fnd { s32 setExpHeapGroupId(nn::fnd::ExpHeapHead* heap, u16 groupId); } } // 0010C398
namespace nn { namespace fnd { s32 setExpHeapAllocMode(nn::fnd::ExpHeapHead* heap, s32 mode); } } // 0010C3A8
namespace nn { namespace fnd { bool useMarginOfAlignment(nn::fnd::ExpHeapHead* heap, bool isUsed); } } // 0010C3C8
