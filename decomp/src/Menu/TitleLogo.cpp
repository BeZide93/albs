#include "Menu/TitleLogo.hpp"

#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/TitleLogoPhase.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void TitleLogo::updateWait()
{
    TitleLogoPhase phase = mPhase;
    if (phase == cTitleLogoPhase_In) {
        if (((LayoutAnim*)&mInMode)->isDone()) mPhase = cTitleLogoPhase_Flash;
        return;
    }
    if (phase == cTitleLogoPhase_Skip) {
        ((LayoutAnim*)&mInMode)->showLastFrame();
        mPhase = cTitleLogoPhase_Flash;
        return;
    }
    if (phase == cTitleLogoPhase_Flash) {
        mTriForceAnim.play(1.0f);
        sSoundMgr->playSE(sead::SafeString("SE_S_TITLE_LOGO_FLASH"), NULL);
        mPhase = cTitleLogoPhase_End;
    }
}

void TitleLogo::startIn()
{
    InOutWidget::startIn();
    mPhase = cTitleLogoPhase_In;
}

void TitleLogo::onHidden()
{
    InOutWidget::onHidden();
    unk84 = 0;
    mPhase = cTitleLogoPhase_In;
}

TitleLogo::TitleLogo()
    : LayoutWindow(0)
{
    s32 layoutName[3];
    mTriForceAnim.mMode = 0;
    mTriForceAnim.mIndex = -1;
    mTriForceAnim.mFrame = 0.0f;
    mTriForceAnim.mLayout = NULL;
    new (((sead::SafeString*)layoutName)) sead::SafeString("Mn_TitleLogoT");
    init((*(sead::SafeString*)layoutName), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(3);
    layout->addTrack(0, "InTitle", NULL);
    layout->addTrack(1, "InTriForce", NULL);
    layout->addTrack(2, "Out", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mTriForceAnim.mLayout = layout;
    mTriForceAnim.mIndex = 1;
    mTriForceAnim.mMode = 0;
    mOutLayout = layout;
    mOutAnim = 2;
    mOutMode = 0;
    mPhase = cTitleLogoPhase_In;
    unk84 = 0;
    nw::lyt::Pane* pane = layout->findPane("N_JP_00");
    if (pane) {
        u8 flags = pane->mFlags;
        if ((flags & 1) != 0) pane->mFlags = flags & 0xFE;
    }
}
