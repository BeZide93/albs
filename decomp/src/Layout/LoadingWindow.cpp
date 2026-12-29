#include "Layout/LoadingWindowParts.hpp"

#include "Field/Course.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/LoadingPicture.hpp"
#include "Layout/LoadingWindow.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Scene/LoadingFader.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "Types.hpp"

extern s32 data_006F1664;

void LoadingWindow::startIn()
{
    InOutWidget::startIn();
    mLoopAnim.play(1.0f);
}

// Chooses which of the three pictures the wipe shows: for places of the light world, of the dark world, or neither.
void LoadingFader::setCourse(Course course)
{
    LayoutWindow* window = mWindow;
    if (course != cCourse_DungeonWind) {
        if (course > cCourse_DungeonWind) {
            if (course == cCourse_DungeonHera || course == cCourse_DungeonCastle || course == cCourse_DungeonSand || course == cCourse_AttractionLight) goto L2E;
        } else if (course == cCourse_FieldLight || course == cCourse_IndoorLight || course == cCourse_CaveLight || course == cCourse_DungeonEast) {
            goto L2E;
        }
        switch (course) {
        case cCourse_FieldDark: case cCourse_IndoorDark: case cCourse_CaveDark: case cCourse_DungeonDark: case cCourse_DungeonWater: case cCourse_DungeonDokuro: case cCourse_DungeonHagure: case cCourse_DungeonIce: case cCourse_DungeonKame: case cCourse_DungeonGanon: case cCourse_DungeonBoss: case cCourse_AttractionDark: case cCourse_EnemyAttackS: case cCourse_EnemyAttackM: case cCourse_EnemyAttackL:
            ((LoadingWindow*)window)->setPicture(cLoadingPicture_Dark);
            return;
        case cCourse_FieldLight: case cCourse_IndoorLight: case cCourse_CaveLight: case cCourse_Dummy7: case cCourse_CrossBattle: case cCourse_Demo: case cCourse_DungeonEast: case cCourse_DungeonWind: case cCourse_DungeonHera: case cCourse_DungeonCastle: case cCourse_DungeonSand: case cCourse_AttractionLight: default:
            ((LoadingWindow*)window)->setPicture(cLoadingPicture_Both);
            return;
        }
    }
L2E:;
    ((LoadingWindow*)window)->setPicture(cLoadingPicture_Light);
}

void LoadingWindow::setPicture(LoadingPicture picture)
{
    AnimLayout* lastLayout;
    s32 isVisible;
    nw::lyt::Pane* bothPane;
    AnimLayout* layout = mLayout;
    nw::lyt::Pane* lightPane = mLightPane;
    if (picture == cLoadingPicture_Light) {
        layout->setPaneVisible(lightPane, 1);
        mLayout->setPaneVisible(mDarkPane, 0);
        mLayout->setPaneVisible(mBothPane, 0);
        return;
    }
    if (picture == cLoadingPicture_Dark) {
        layout->setPaneVisible(lightPane, 0);
        mLayout->setPaneVisible(mDarkPane, 1);
        lastLayout = mLayout;
        isVisible = 0;
        bothPane = mBothPane;
    } else {
        layout->setPaneVisible(lightPane, 0);
        mLayout->setPaneVisible(mDarkPane, 0);
        lastLayout = mLayout;
        isVisible = 1;
        bothPane = mBothPane;
    }
    lastLayout->setPaneVisible(bothPane, isVisible);
}

void LoadingWindow::onHidden()
{
    InOutWidget::onHidden();
    mLoopAnim.stop();
    mLayout->setPaneVisible(mLightPane, 0);
    mLayout->setPaneVisible(mDarkPane, 0);
    mLayout->setPaneVisible(mBothPane, 1);
}

LoadingWindow::LoadingWindow()
    : LayoutWindow(3)
{
    mLoopAnim.mMode = 0;
    mLoopAnim.mIndex = -1;
    mLoopAnim.mFrame = 0.0f;
    mLoopAnim.mLayout = NULL;
    mLightPane = NULL;
    mDarkPane = NULL;
    mBothPane = NULL;
    ((void (*)(s32, s32, s32))data_006F1664)((s32)this, (s32)&sLoadingWindowLayoutName, 0);
    AnimLayout* layout = mLayout;
    layout->createTracks(3);
    layout->addTrack(0, "Loop", NULL);
    layout->addTrack(1, "In", NULL);
    layout->addTrack(2, "Out", NULL);
    mLoopAnim.mLayout = layout;
    mLoopAnim.mIndex = 0;
    mLoopAnim.mMode = 0;
    mInLayout = layout;
    mInAnim = 1;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 2;
    mOutMode = 0;
    mLightPane = layout->findPane("N_Omote_00");
    mDarkPane = layout->findPane("N_Ura_00");
    mBothPane = layout->findPane("N_OmoteUra_00");
    mLayout->setPaneVisible(mLightPane, 0);
    mLayout->setPaneVisible(mDarkPane, 0);
    mLayout->setPaneVisible(mBothPane, 1);
    mPriority = 0;
}
