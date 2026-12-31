#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class MessageWriter;
namespace nw { namespace lyt { class TextBox; } }

// One text of the staff credits: a job, a name or the rights at the end. It goes up the screen, except for the rights, which stay in the middle.
// 0x54 bytes, as far as is known
class StaffCreditText : public InOutWidget
{
public:
    SEAD_RTTI_OVERRIDE(StaffCreditText, InOutWidget);
    StaffCreditText(); // 004217C0
    virtual void update(); // 00421750 v0C
    virtual void startIn(); // 00421510 v14
    virtual bool isInDone(); // 00421494 v18
    virtual void updateWait(); // 00421454 v28
    virtual bool isOutDone(); // 004215C8 v30
    void showRights(MessageWriter* writer); // 00421638

    nw::lyt::TextBox* mJobTextBox; // 38
    nw::lyt::TextBox* mNameTextBox; // 3C
    nw::lyt::TextBox* mRightsTextBox; // 40
    nw::lyt::TextBox* mShownTextBox; // 44
    f32 mHalfTextHeight; // 48
    f32 mAlphaRate; // 4C
    u8 mAlpha; // 50
    u8 unk51; // 51
    u8 unk52[0x2];
};
