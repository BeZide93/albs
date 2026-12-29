#pragma once

#include "Layout/LayoutWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;
class MessageWriter;
class Widget;
namespace nw { namespace lyt { class Pane; } }

// One of the 50 records of the Shadow Link battles: closed with its number on it, or open with its text.
// 0x88 bytes, as far as is known
class SRCRecordPanel : public LayoutWidget
{
public:
    SEAD_RTTI_OVERRIDE(SRCRecordPanel, Widget);
    SRCRecordPanel(); // 004A47CC
    virtual void startWait(); // 004A42B4 v24
    virtual void updateWait(); // 004A423C v28
    virtual void onHidden(); // 004A4764 v34
    void open(); // 004A4744
    bool isFinished(); // 0058124C
    void initialize(AnimLayout* parent, const sead::SafeString& name); // 004A3CC8
    void setOpened(bool isOpened); // 004A42B8
    void setLoopFrame(s32 frame); // 004A4574
    void setMedal(s32 medal, MessageWriter* writer); // 004A45C8
    void setVisible(bool isVisible); // 00545258
    void executeWait(); // 004A47C8
    void enterOpen(); // 004A4378
    void executeOpen(); // 004A4790
    void executeFinish(); // 004A432C

    StateMachine<SRCRecordPanel> mStateMachine; // 20
    LayoutAnim mOpenAnim; // 44
    LayoutAnim mLoopAnim; // 50
    LayoutAnim mOnesAnim; // 5C
    LayoutAnim mTensAnim; // 68
    LayoutAnim mDigitNumAnim; // 74
    nw::lyt::Pane* mText; // 80
    bool mIsOpened; // 84
    u8 unk85[0x3];
};
