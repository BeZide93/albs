#include "Actor/ActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "Types.hpp"

void ActorModel::setVisible(bool isVisible)
{
    s32 isRemoved;
    if (mIsVisible == isVisible) return;
    sead::CriticalSection* criticalSection = &sWorldRenderer->mModelLock;
    criticalSection->lock();
    VisibleModel* visibleModel = mVisibleModel;
    if (!isVisible) {
        if (!visibleModel || (s32)(0x3E & ~mFlags) != 0) goto L13;
        isRemoved = 1;
    } else {
        if (!visibleModel) {
            mVisibleModel = sWorldRenderer->addVisibleModel(this);
            goto L13;
        }
        isRemoved = 0;
    }
    visibleModel->mIsRemoved = isRemoved;
L13:;
    mIsVisible = isVisible;
    criticalSection->unlock();
}
