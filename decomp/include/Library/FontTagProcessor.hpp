#pragma once

#include "Library/TagOperation.hpp"
#include "Types.hpp"

namespace nw { namespace font { class PrintContext; } }
namespace nw { namespace font { class TagProcessorBase; } }
namespace nw { namespace ut { class Rect; } }

// What the control characters in a text do; this one knows tabs and line breaks. The result says how the writer goes on.
// 0x4 bytes, as far as is known
class nw::font::TagProcessorBase
{
public:
    TagProcessorBase(); // 00680960
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual ~TagProcessorBase(); // 00680970 v04
    virtual TagOperation process(s32 code, nw::font::PrintContext* context); // 00680708 v0C
    virtual TagOperation calcRect(nw::ut::Rect* rect, s32 code, nw::font::PrintContext* context); // 006807B0 v10
    virtual void beginPrint(nw::font::PrintContext* context); // 00680704 v14
    virtual void endPrint(nw::font::PrintContext* context); // 0068095C v18

};
