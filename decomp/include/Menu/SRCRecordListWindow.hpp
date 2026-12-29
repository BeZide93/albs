#pragma once

#include "Layout/LayoutWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ArrowButton;
class SRCRecordList;

// 0x124 bytes
class SRCRecordListWindow : public LayoutWindow
{
public:
    enum State {
        cState_Wait = 0,
        cState_Anim = 1,
    };

    SEAD_RTTI_OVERRIDE(SRCRecordListWindow, LayoutWindow);
    SRCRecordListWindow(); // 0047F438
    virtual void startIn(); // 0047F14C v14
    virtual void startWait(); // 0047F11C v24
    virtual void updateWait(); // 0047F04C v28
    virtual void startOut(); // 0047F1CC v2C
    void enterWait(); // 0047F248
    void executeWait(); // 0047F340
    void enterAnim(); // 00376708
    void executeAnim(); // 0047F24C
    void setMedals(u32* medals); // 0047F234

    StateMachine<SRCRecordListWindow> mStateMachine; // 74
    LayoutWindow mIndexWindow; // 98
    SRCRecordList* mList; // 10C
    ArrowButton* mArrowT; // 110
    ArrowButton* mArrowB; // 114
    ArrowButton* mPressedArrow; // 118
    s32 mScrollFunction[2]; // 11C
};
