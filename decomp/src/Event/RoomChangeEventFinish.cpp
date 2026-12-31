#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Event/RoomChangeEventParts.hpp"
#include "Event/RoomChangeKind.hpp"
#include "Field/MapRooms.hpp"
#include "Menu/MapMgr.hpp"
#include "Types.hpp"

bool RoomChangeEvent::finish(bool isForced)
{
    MainCamera* camera2;
    s32 releaseFrames;
    EventMgr* sEventMgr2 = sEventMgr;
    if (sEventMgr2 && !mIsEnding) {
        Event* current = sEventMgr2->mCurrent;
        if (!current || current != this) {
            if (!isForced || !sEventMgr2->cancel(this)) return false;
        } else {
            MapMgr* sMapMgr2 = sMapMgr;
            switch (mKind) {
            case cRoomChangeKind_Next: case cRoomChangeKind_NextStage:
                if (true) {
                    MainCamera* camera = sCameraMgr->mCamera;
                    if (!isForced && camera->mBlendFrames >= 1) return false;
                }
                if (mKind == cRoomChangeKind_Next) {
                    MapMgr* sMapMgr3 = sMapMgr;
                    if (sMapMgr3) sMapMgr3->mRooms->hideOldRooms(false);
                }
                if (false) goto L62;
                if (isForced) goto L4E;
                break;
            case cRoomChangeKind_Floor:
                camera2 = sCameraMgr->mCamera;
                if (!isForced && camera2->mBlendFrames >= 1) return false;
                if (sMapMgr2) sMapMgr2->mRooms->hideOldRooms(true);
                if (isForced) goto L4E;
                break;
            case cRoomChangeKind_FloorScaled:
                if (!sMapMgr2) goto L62;
                sMapMgr2->mRooms->hideOldRooms(true);
                goto L62;
            case cRoomChangeKind_None: default:
                goto L62;
            }
            releaseFrames = *sRoomChangeReleaseFrames;
            goto L3E;
        L4E:;
            releaseFrames = 0xF;
        L3E:;
            mCameraRequest.mFrames = releaseFrames;
        }
    L62:;
        mIsEnding = true;
        mReleasesCamera = true;
        return true;
    }
    return false;
}
