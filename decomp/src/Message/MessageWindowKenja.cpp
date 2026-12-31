#include "Message/MessageWindowKenja.hpp"

#include "Message/KenjaKind.hpp"
#include "Message/TalkWindowTypes.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern const char* sKenjaNameLabels[8];

void MessageWindowKenja::setKenja(KenjaKind kenja)
{
    s32 label[3];
    if ((u32)kenja >= 8) return;
    mColorAnim.setFrame((f32)(u32)kenja);
    new (((sead::SafeString*)label)) sead::SafeString(sKenjaNameLabels[kenja]);
    setNameByLabel((*(sead::SafeString*)label));
}

MessageWindowKenja::MessageWindowKenja()
    : TalkWindow(4)
{
    mColorAnim.mMode = 0;
    mColorAnim.mIndex = -1;
    mColorAnim.mFrame = 0.0f;
    mColorAnim.mLayout = NULL;
    mColorAnim.mLayout = mLayout;
    mColorAnim.mIndex = 7;
    mColorAnim.mMode = 5;
}
