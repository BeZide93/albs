#include "Message/MessageTag.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Puts names and numbers in place of the commands that stand for them.
void MessageWriter::expandCommands()
{
    const char16* command;
    const char16* next;
    const char16* end;
    const char16* text = mText;
    for (;;) {
        char16 letter = *text;
        if (letter == 0) break;
        const char16* buffer = mBuffer;
        s32 v = -((text >= buffer) ^ 1);
        u16 v2 = mBufferSize;
        if (v - (((u32)(s32)((u8*)text + -(s32)buffer) >= v2) ^ 1) >= 0) break;
        const char16* begin = text;
        if (letter == 0xE) {
            command = begin;
            text = (const char16*)((u8*)text + text[3] + 0x8);
        } else {
            if (letter != 0xF) goto L61;
            command = begin;
            text = &begin[3];
        }
        if (command) {
            char16 group = command[1];
            if (group == 1) {
                char16 kind = command[2];
                switch (kind - 5) {
                case 0: case 1: case 3: case 7: case 8: case 9: case 12:
                    break;
                case 2: case 4: case 5: case 6: case 10: case 11: default:
                    end = text;
                    if (mIsChoice != 1) {
                        const char16* p4 = command;
                        if (begin != end) {
                            u16 textSize = mTextSize;
                            s32 commandSize = (s32)((u8*)end + -(s32)p4);
                            s32 v4 = textSize;
                            s32 v5 = (s32)((u8*)p4 + -(s32)buffer);
                            if (v4 != v5) {
                                v4 = textSize;
                                v5 = commandSize;
                            }
                            s32 restSize = (s32)((s32)(textSize - (s32)((u8*)p4 + -(s32)buffer)) - commandSize);
                            if (v4 != v5) {
                                if (restSize != 0) {
                                    memmove((void*)begin, (void*)end, restSize);
                                    __aeabi_memclr((u8*)begin + restSize, commandSize);
                                    end = begin;
                                    mTextSize -= commandSize;
                                }
                            } else {
                                end = begin;
                                mTextSize = 0;
                            }
                        }
                    }
                    text = end;
                    break;
                }
                next = insertVariable(begin, text, kind, (MessageTag*)command);
            } else {
                if (group != 2) continue;
                next = insertName(begin, text, (MessageTag*)begin);
            }
            text = next;
            continue;
        }
    L61:;
        text = &text[1];
    }
}
