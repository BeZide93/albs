#include "Layout/LayoutMgrParts.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/Matrix44f.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Layout/CaptureWindow.hpp"
#include "Layout/GameDrawer.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Library/Applet.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/ThreadSync.hpp"
#include "Math/CopyMatrix44.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void func_00678708();
void func_00688BA4();
void func_0068C550();
extern u8 data_006EE410[];
extern u8 data_006F021C[];
extern u8 data_00714A68;
extern f32 data_0079D14C;

LayoutMgr::LayoutMgr()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    field<s32>(this, 0x20) = (s32)data_006EE410;
    field<s32>(this, 0x77C) = (s32)data_006EE410;
    mWindows.mPtrNum = 0;
    mWindows.mPtrNumMax = 0;
    mWindows.ptrs() = NULL;
    ((sead::PtrArrayImpl*)&mWindows)->setBuffer(64, (void*)mWindowBuffer);
    __aeabi_vec_ctor_nocookie_nodtor(&mDirtyLayouts, (void*)&func_00688BA4, 0x28C, 2);
    mCaptureWindow = new CaptureWindow();
    mViewIndex = 0;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mWorldViewProjections, (void*)&func_0068C550, 128, 3);
    __aeabi_vec_ctor_nocookie_nodtor(&mWorldStateCommands, (void*)&func_00678708, 8, 3);
    mHomeButtonIcon = NULL;
    mLoadIcon = NULL;
    mCommandStart = NULL;
    mStereoCamera.initialize();
}

LayoutMgr::~LayoutMgr()
{

}

void nn::ulcd::StereoCamera::initialize()
{
    f32 x;
    if (data_00714A68 == 0) {
        nn::cfg::initialize();
        s32 v3 = nn::cfg::getConfig((void*)&data_0079D13C, 32, 0x50005);
        s32 v5 = (u32)v3 >> 0x1F;
        if (v5 != 0) v5 = ((s32 (*)())&nndbgPanic)();
        nn::cfg::finalize(v5);
        data_00714A68 = 1;
    }
    mLimitParallax = data_0079D14C;
    mLevelWidth = 0.0f;
    mLevelDistance = 0.0f;
    mNearDistance = 0.0f;
    mFarDistance = 0.0f;
    mEyeOffset = 0.0f;
    mLeft = 0.0f;
    mRight = 0.0f;
    mBottom = 0.0f;
    mTop = 0.0f;
    mNear = 0.0f;
    mFar = 0.0f;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 0.0f;
    mRightDirection.x = 0.0f;
    mRightDirection.y = 0.0f;
    mRightDirection.z = 0.0f;
    mUpDirection.x = 0.0f;
    mUpDirection.y = 0.0f;
    mUpDirection.z = 0.0f;
    mTargetDirection.x = 0.0f;
    mTargetDirection.y = 0.0f;
    mTargetDirection.z = 0.0f;
}

nw::lyt::DrawInfo::DrawInfo()
{
    f32 x;
    unk0 = (s32)data_006F021C;
    mLocationAdjustScale.x = 1.0f;
    mLocationAdjustScale.y = 1.0f;
    field<s32>(this, 0xAC) = 0;
    mLayout = NULL;
    field<u8>(this, 0xB7) = 0;
    field<u8>(this, 0xB8) = 0;
    field<u8>(this, 0xB9) = 0;
    mIsModelViewMtxLoaded = false;
    field<u8>(this, 0xBB) = 0;
    field<s32>(this, 0xBC) = 0;
    mCalculateFlags = 0;
    if ((data_007270F8 & 1) == 0 && __cxa_guard_acquire((s32*)&data_007270F8) != 0) {
        sIdentityMtx44.m[0][0] = 1.0f;
        sIdentityMtx44.m[0][1] = 0.0f;
        sIdentityMtx44.m[0][2] = 0.0f;
        sIdentityMtx44.m[0][3] = 0.0f;
        sIdentityMtx44.m[1][0] = 0.0f;
        sIdentityMtx44.m[1][1] = 1.0f;
        sIdentityMtx44.m[1][2] = 0.0f;
        sIdentityMtx44.m[1][3] = 0.0f;
        sIdentityMtx44.m[2][0] = 0.0f;
        sIdentityMtx44.m[2][1] = 0.0f;
        sIdentityMtx44.m[2][2] = 1.0f;
        sIdentityMtx44.m[2][3] = 0.0f;
        sIdentityMtx44.m[3][0] = 0.0f;
        sIdentityMtx44.m[3][1] = 0.0f;
        sIdentityMtx44.m[3][2] = 0.0f;
        sIdentityMtx44.m[3][3] = 1.0f;
    }
    nn::math::MTX44Copy(&mProjectionMtx, &sIdentityMtx44);
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard) != 0) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    nn::math::MTX34Copy(&mViewMtx, &sIdentityMtx34);
    if ((sIdentityMtx34Guard & 1) == 0 && __cxa_guard_acquire(&sIdentityMtx34Guard) != 0) {
        sIdentityMtx34.m[0][0] = 1.0f;
        sIdentityMtx34.m[0][1] = 0.0f;
        sIdentityMtx34.m[0][2] = 0.0f;
        sIdentityMtx34.m[0][3] = 0.0f;
        sIdentityMtx34.m[1][0] = 0.0f;
        sIdentityMtx34.m[1][1] = 1.0f;
        sIdentityMtx34.m[1][2] = 0.0f;
        sIdentityMtx34.m[1][3] = 0.0f;
        sIdentityMtx34.m[2][0] = 0.0f;
        sIdentityMtx34.m[2][1] = 0.0f;
        sIdentityMtx34.m[2][2] = 1.0f;
        sIdentityMtx34.m[2][3] = 0.0f;
    }
    nn::math::MTX34Copy(&mModelViewMtx, &sIdentityMtx34);
}
