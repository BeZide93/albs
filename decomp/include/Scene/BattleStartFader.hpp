#pragma once

#include "Gfx/GraphicsContext.hpp"
#include "Scene/CapFaderUraOmote.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class Animator;
class FaderDrawInfo;
namespace sead { class Heap; }
namespace sead { class TaskConstructArg; }

// The way into a Shadow Link battle: the old picture breaks up, then the names and the rules of the battle are shown while the stage loads.
// 0x320 bytes
class BattleStartFader : public CapFaderUraOmote
{
public:
    enum State {
        cState_MatAnim = 0,
        cState_Wait = 1,
        cState_TopIn = 2,
        cState_InfoIn = 3,
        cState_Out = 4,
        cState_WipeOpen = 5,
    };

    BattleStartFader(sead::TaskConstructArg* arg); // 003AA5D0
    ~BattleStartFader(); // 003AA984
    virtual void startFade(); // 003AA148 v68
    virtual void drawFade(FaderDrawInfo* info); // 003AA330 v6C
    virtual void loadResources(sead::Heap* heap); // 003A9E64 v74
    virtual void updateCapture(); // 003AA040 v7C
    virtual void onCaptureFadeChange(s32* change); // 003AA170 v80
    void executeMatAnim(); // 003AA098
    void executeWait(); // 003AA594
    void enterTopIn(); // 003AA104
    void executeTopIn(); // 003A9FB0
    void enterInfoIn(); // 003AA130
    void executeInfoIn(); // 003A9FF8
    void enterOut(); // 003AA080
    void executeOut(); // 003AA540
    void enterWipeOpen(); // 003AA2D4
    void executeWipeOpen(); // 003AA100

    StateMachine<BattleStartFader> mStateMachine; // 210
    sead::GraphicsContext mGraphicsContext; // 234
    Animator* mMaterialAnimator; // 31C
};
