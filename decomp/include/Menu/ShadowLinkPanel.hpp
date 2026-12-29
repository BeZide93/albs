#pragma once

#include "Layout/ItemIconKind.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class AnimLayout;
class GameTextBox;
class ItemIcon;
class LayoutAnim;
class LayoutWindow;
class LifeGauge;
class MessageInfo;
class MessageWriter;
class NumberWidget;
class ShadowLinkItemButton;
namespace nw { namespace lyt { class Pane; } }

// Shows the data of a Shadow Link in the panes of a window: names, medals, hearts, items, power-ups and the reward.
// 0xf8 bytes
class ShadowLinkPanel
{
public:
    virtual void vf00();
    ShadowLinkPanel(const sead::SafeString& messageFile); // 0036959C
    void setTextBoxes(AnimLayout* layout, const sead::SafeString& playerName, const sead::SafeString& medalNum); // 003693A0
    void setUserNameTextBox(AnimLayout* layout, const sead::SafeString& name); // 00368300
    void setRoomTextBox(AnimLayout* layout, const sead::SafeString& name); // 00367E18
    void showRoom(MessageInfo* message); // 00367D48
    void clearRoom(); // 003687AC
    void createHearts(AnimLayout* layout, LayoutAnim* oneLineAnim, LayoutAnim* twoLinesAnim, sead::FixedSafeString<32>* paneNames, s32 isGauge, LayoutWindow* window); // 00367C18
    void createRewardCounter(AnimLayout* layout, const sead::SafeString& name, LayoutWindow* window); // 00369560
    void createItemIcons(AnimLayout* layout, s32 num, sead::SafeString* names, LayoutWindow* window); // 003681A4
    void createItemButtons(AnimLayout* layout, s32 num, sead::SafeString* names, LayoutWindow* window, s32 firstPriority); // 00368544
    void createShoulderButtons(AnimLayout* layout, s32 num, sead::SafeString* names, LayoutWindow* window, s32 firstPriority); // 00367AD4
    void setCancelButton(s32 index); // 003687C4
    void setRankAnims(LayoutAnim* anim0, LayoutAnim* anim1, LayoutAnim* anim2, LayoutAnim* anim3); // 00368828
    void setPowerUpPanes(AnimLayout* layout, sead::PtrArrayImpl* paneNames, sead::PtrArrayImpl* placeNames); // 00368978
    void showPowerUps(s32 hasBadgeBee, s32 hasBoots, s32 hasGanbariPowerUp); // 00368838
    void showPlayerName(const sead::WSafeString& name); // 00368398
    void showMedalNum(s16 num); // 00367FB4
    void showUserName(const char16* name); // 00368074
    void showHearts(s32 num); // 00367EE8
    void showItem(s32 index, ItemIconKind iconKind, s32 level); // 00367F80
    void showReward(s32 reward, s32 counts); // 003694B4
    void startRewardCount(s32 reward); // 003686A8
    void updateRewardCount(); // 00368CEC
    bool changesRewardRank(s32 reward); // 005575E4
    void setButtonItem(s32 button, ItemIconKind iconKind); // 003684B8
    ItemIconKind getButtonItem(s32 button); // 00557698
    void refreshButtonItems(); // 00368ACC
    void setButtonItemVisible(s32 button, s32 isVisible); // 00368B50
    void selectItemButton(s32 button, s32 isSelected); // 00368B80
    void selectShoulderButton(s32 button, s32 isSelected); // 00368B1C
    bool getDecidedItem(u8* outItem); // 00368BB4
    void setItemButtonsEnabled(u8 isEnabled); // 00368C3C
    void updateOtherItems(); // 00368C70
    void updateButtons(); // 00367DB4
    bool isAnyButtonChanged(); // 00557568
    bool areButtonsReady(); // 00557608
    bool isAnyButtonDecided(); // 005576F0
    s32 getDecidedButton(); // 0055FA60

    sead::SafeString mMessageFile; // 4
    s32 mReward; // C
    f32 mShownReward; // 10
    f32 mDigits[3]; // 14
    s32 mCountFrames; // 20
    u8 mDigitModes[3]; // 24
    u8 unk27[0x1];
    MessageWriter* mMessageWriter; // 28
    GameTextBox* mPlayerNameText; // 2C
    GameTextBox* mMedalNumText; // 30
    GameTextBox* mUserNameText; // 34
    GameTextBox* mRoomText; // 38
    NumberWidget* mRewardCounter; // 3C
    LifeGauge* mLifeGauge; // 40
    LayoutAnim* mHeartLineAnims[2]; // 44
    nw::lyt::Pane* mHeartPanes[20]; // 4C
    s32 mItemIconNum; // 9C
    ItemIcon* mItemIcons; // A0
    s32 mItemButtonNum; // A4
    ShadowLinkItemButton* mItemButtons; // A8
    s32 mShoulderButtonNum; // AC
    ShadowLinkItemButton* mShoulderButtons; // B0
    LayoutAnim* mRankAnims[4]; // B4
    sead::PtrArray<nw::lyt::Pane> mPowerUpPlaces; // C4
    void* mPowerUpPlaceBuffer[3]; // D0
    sead::PtrArray<nw::lyt::Pane> mPowerUpPanes; // DC
    void* mPowerUpPaneBuffer[3]; // E8
    u8 mRewardRank; // F4
    u8 mCreatedParts; // F5
    u8 unkF6[0x2];
};
