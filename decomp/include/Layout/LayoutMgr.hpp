#pragma once

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Layout/GameDrawer.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

class AnimLayout;
class CaptureWindow;
class CommandList;
class HomeButtonIcon;
class LayoutWidget;
class LayoutWindow;
class LoadIcon;
namespace nw { namespace eft { class System; } }
namespace sead { class Heap; }

// Updates and draws all windows. The draw layers of a window: 1 between the things of the world, 2 top screen, 4 bottom screen, 8 top screen above fades, 16 bottom screen above fades.
// 0x1850 bytes
class LayoutMgr : public sead::IDisposer
{
public:
    LayoutMgr(); // 0012EEE8
    ~LayoutMgr(); // 0012F030
    void addWindow(LayoutWindow* window); // 0012ED04
    void removeWindow(LayoutWindow* window); // 0012ED38
    void showHomeButtonIcon(); // 0012E448
    bool isHomeButtonIconShown(); // 0051E4EC
    void startFrame(); // 0026E024
    void initialize(); // 0012D18C
    void setupCameras(); // 0012D58C
    void updateStereoMatrices(); // 0012D8DC
    void drawBottomOverlay(); // 0012D9A8
    void drawTopWindow(LayoutWidget* window); // 0012DB6C
    void drawTopOverlay(); // 0012DCF4
    static void createInstance(sead::Heap* heap); // 0012DF9C
    void drawHomeButtonIcon(); // 0012E00C
    void recordTop(); // 0012E048
    void drawBottomWindow(LayoutWidget* window); // 0012E484
    void skipCaptureOut(bool isAtOnce); // 0012E60C
    void drawLoadIcon(); // 0012E6EC
    u32* writeEffectCamera(u32* commands, nw::eft::System* effectSystem, bool isTop, bool isLeftEye); // 0012E7EC
    void updateWindows(); // 0012E878
    void drawBottom(); // 0012EA48
    void drawTop(bool isRightEye); // 0012EC04
    void updateOverlayWindows(); // 0012ED94
    void removeLoadIcon(); // 0012E7BC
    void closeLoadIcon(); // 0012E85C
    bool isLoadIconHidden(); // 0051E548
    bool isLoadIconShown(); // 0051E57C
    void showCapture(bool a1); // 0012E708
    void hideCapture(); // 0012E794
    void removeDirtyLayout(AnimLayout* layout, s32 isOverlay); // 0012DEC8
    void sortWindows(); // 0012EA38
    bool isCaptureHidden(); // 0051E520

    u8 unk10[0x10];
    nw::lyt::Drawer mDrawer; // 20
    nw::lyt::DrawInfo mDrawInfo; // 6B4
    nw::lyt::Drawer unk77C; // 77C
    sead::PtrArray<LayoutWindow> mWindows; // E10
    LayoutWindow* mWindowBuffer[64]; // E1C
    sead::PtrArrayImpl mDirtyLayouts; // F1C
    AnimLayout* mDirtyLayoutBuffer[160]; // F28
    sead::PtrArrayImpl mDirtyOverlayLayouts; // 11A8
    AnimLayout* mDirtyOverlayLayoutBuffer[160]; // 11B4
    CaptureWindow* mCaptureWindow; // 1434
    u8 mViewIndex; // 1438
    u8 unk1439[0x3];
    sead::Matrix34f mViewMatrices[2]; // 143C
    sead::Matrix44f mProjections[2]; // 149C
    sead::Matrix44f mBottomProjection; // 151C
    nn::ulcd::StereoCamera mStereoCamera; // 155C
    sead::Matrix34f mEyeViewMatrices[2]; // 15BC
    sead::Matrix44f mEyeProjections[2]; // 161C
    sead::Matrix44f mWorldViewProjections[2]; // 169C
    sead::Matrix44f mViewProjections[2]; // 171C
    sead::Matrix44f mBottomViewProjections[2]; // 179C
    f32 mCameraDistances[2]; // 181C
    CommandList* mWorldCommandList; // 1824
    CommandList* mTopCommandList; // 1828
    u32* mWorldStateCommands; // 182C
    s32 mWorldStateCommandNum; // 1830
    u32* mTopStateCommands; // 1834
    s32 mTopStateCommandNum; // 1838
    u32* mBottomStateCommands; // 183C
    s32 mBottomStateCommandNum; // 1840
    HomeButtonIcon* mHomeButtonIcon; // 1844
    LoadIcon* mLoadIcon; // 1848
    u32* mCommandStart; // 184C
};
