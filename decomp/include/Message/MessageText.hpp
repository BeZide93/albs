#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

class GameTextBox;
class MessageWriter;
namespace nw { namespace lyt { class Pane; } }

// The text of a message window and what writes it.
// 0x10 bytes, as far as is known
class MessageText
{
public:
    MessageText(); // 00428AC0
    void setLetterInterval(u16 interval); // 00428968
    void setPlaysSound(bool playsSound); // 00428AB4
    MessageWriter* getChoice(s32 index); // 005702A0
    void finishPage(); // 00178B54
    void setTextBox(GameTextBox* textBox); // 00428874
    void update(); // 00428974
    void setMessage(const sead::SafeString& file, const sead::SafeString& label); // 004289DC
    void setLineNum(u16 lineNum); // 004288A4

    MessageWriter* mWriter; // 0
    nw::lyt::Pane* mPane; // 4
    f32 mLineSpace; // 8
    f32 unkC; // C
};
