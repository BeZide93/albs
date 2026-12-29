#include "Net/CrossMgrRequest.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraStackView.hpp"
#include "Event/LMS_Color.hpp"
#include "Heap/Heap.hpp"
#include "Net/BoxName.hpp"
#include "Net/CrossBoxResult.hpp"
#include "Net/CrossMgr.hpp"
#include "Net/CrossOwnState.hpp"
#include "Net/CrossThread.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

CameraView::CameraView()
{
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mPosition.z = 1.0f;
    mAt.x = 0.0f;
    mAt.y = 0.0f;
    mAt.z = 0.0f;
    mFovy = 25.0f;
}

CameraView* constructCameraView(CameraView* view)
{
    new (view) CameraView();
    return view;
}

void FileSelectShadowLinkList::deletePacket(s32 fileId)
{
    mCrossMgr->deletePacket(fileId);
}

// Takes the Shadow Link of a save file back out of what StreetPass sends.
void CrossMgr::deletePacket(s32 fileId)
{
    mBox.initialize((nn::fnd::IAllocator*)&mAllocator);
    CrossBoxResult v3 = mBox.open(0xEC3, 0x1B95A30C, false);
    mBoxResult = v3;
    if (v3 == cCrossBoxResult_Ok) mBox.deleteMessage(fileId);
    mBox.close();
    mBox.finalize();
}

void CrossMgr::requestReceive(s32 maxNum)
{
    CrossThread* thread = mThread;
    if (thread) {
        s32 state = thread->mState;
        if (state != 3 && state != 4 && state != 0) return;
    }
    mReceivedNum = 0;
    mFirstReceived = 0;
    if (maxNum > 0 && mOwnPacket.mState == cCrossOwnState_Registered) {
        EventMgr* sEventMgr2 = sEventMgr;
        if (sEventMgr2 && sEventMgr2->isFlagOn(0x386)) {
            CrossThread* thread2 = mThread;
            mReceiveNumMax = maxNum;
            if (thread2) {
                sead::Heap* heap = mHeap;
                heap->freeAll();
            }
            CrossThread* p = new (mHeap, 4) CrossThread(mHeap, this);
            mThread = p;
            field<u8>(p, 0x90) = 1;
            CrossThread* thread3 = mThread;
            thread3->start();
        }
    }
}
