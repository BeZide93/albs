#include "Actor/EventPlayerHost.hpp"
#include "Event/CameraEvent.hpp"
#include "Event/GetDemoEvent.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/ExpHeap.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void GetDemoEvent::end()
{
    CameraEvent::end();
    sEffectSystem->setGroupVisible(true, 8);
}

void GetDemoEvent::start()
{
    CameraEvent::start();
    mIsEndRequested = false;
    mIsCameraReleasePending = false;
    mIsCameraMovePending = false;
    mStartCallback = NULL;
    sEffectSystem->setGroupVisible(false, 8);
}

GetDemoEvent::GetDemoEvent()
    : CameraEvent(sEmptyString, 0, 7, true)
{
    mModelHeap = sead::ExpHeap::tryCreate(0x4000, sead::SafeString("GetMdlHeap"), NULL, 1, false);
    mCanInterrupt = true;
}

GetDemoEvent::~GetDemoEvent()
{

}
