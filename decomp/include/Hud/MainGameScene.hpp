#pragma once

#include "Hud/HeartEffect.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class DoButton;
class HangonGauge;
class KeyIcon;
class PlayerLifeGauge;
namespace nw { namespace lyt { class Pane; } }

// The main screen of the game: hearts, energy gauge, keys and the A button.
// 0x180 bytes
class MainGameScene : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(MainGameScene, LayoutWindow);
    MainGameScene(); // 00440404
    virtual void startIn(); // 0043F768 v14
    virtual void updateWait(); // 0043F5C4 v28
    virtual void onHidden(); // 00440388 v34
    void reset(); // 0043F904
    void updateKeys(); // 0043FC74
    void updateGaugePowerUp(); // 004401C8
    void enterStage(); // 0043FC58
    void showGauge(); // 0044036C
    void fillGauge(); // 00440124
    bool isGaugeFilled(); // 00573A38
    void startGaugeGuide(); // 004400A4
    void endGaugeGuide(); // 0044015C
    void updateVisibility(); // 0043FB44
    void startGaugeFailure(); // 0043FBE8
    void resetLifeGauge(); // 00440358

    PlayerLifeGauge* mLifeGauge; // 74
    HeartEffect mHeartEffects[3]; // 78
    KeyIcon* mKeys[5]; // FC
    LayoutAnim mGaugeAnim; // 110
    u8 unk11C[0xc];
    LayoutAnim mUpDownAnim; // 128
    LayoutAnim mMaskAnim; // 134
    LayoutAnim mArrowAnim; // 140
    LayoutAnim mArrowLoopAnim; // 14C
    sead::PtrArrayImpl mGauges; // 158
    u8 unk164[0x8];
    HangonGauge* mGauge; // 16C
    DoButton* mDoButton; // 170
    u8 unk174[0x1];
    u8 mSmallKeyNum; // 175
    u8 mBossKeyNum; // 176
    u8 mGaugeFlags; // 177
    nw::lyt::Pane* mPositionPane; // 178
    s8 mGaugeStep; // 17C
    u8 unk17D[0x3];
};
