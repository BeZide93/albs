#pragma once

#include "Library/FontTagProcessor.hpp"
#include "Library/TagOperation.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class GameTextBox;
class MessageTag;
class MessageWriter;
namespace nw { namespace font { class PrintContext; } }
namespace nw { namespace ut { class Rect; } }

// Carries out the commands in a text while it is drawn or measured: colors, sizes, pauses, places.
// 0x30 bytes, as far as is known
class GameTagProcessor : public nw::font::TagProcessorBase, public sead::IDisposer
{
public:
    GameTagProcessor(GameTextBox* textBox, MessageWriter* writer); // 002CB6D8
    virtual TagOperation process(s32 code, nw::font::PrintContext* context); // 002CB3B0 v0C
    virtual TagOperation calcRect(nw::ut::Rect* rect, s32 code, nw::font::PrintContext* context); // 002CB4D8 v10
    s32 processTag(nw::font::PrintContext* context, MessageTag* tag, s32 a3); // 002CB1A4

    MessageWriter* mWriter; // 14
    s32 mSavedColor; // 18
    bool mIsColorSaved; // 1C
    bool mIsScaleSaved; // 1D
    bool mUsesColors; // 1E
    bool mUsesSizes; // 1F
    bool mUsesSecondColor; // 20
    u8 unk21[0x3];
    f32 mSavedScaleX; // 24
    f32 mSavedScaleY; // 28
    GameTextBox* mTextBox; // 2C
};
