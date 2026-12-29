#include "Actor/Player/PlayerObject.hpp"
#include "Event/EventMgrDisposerTypes.hpp"
#include "Event/LMS_Color.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

EventMgrDisposer::~EventMgrDisposer()
{
    if (this == sEventMgrDisposer) {
        sEventMgrDisposer = NULL;
        s32* p = &sEventMgr->unk34;
        *p = (s32)data_006F54CC;
        s32 p2 = p[2];
        while ((u32)p2 != (u32)(s32)&p[1]) {
            s32 v = field<s32>(p2, 0x8);
            p2 = field<s32>(p2, 0x4);
            if (field<u8>(v, 0x38) != 0) {
                s32 v2 = field<s32>(v, 0x1C);
                if (v2 != 0) {
                    field<s32>(v, 0x1C) = 0;
                    ((sead::ListNode*)(v + 16))->erase();
                    field<s32>(v2, 0x8)--;
                }
                field<u8>(v, 0x38) = 0;
            }
        }
        sEventMgr = NULL;
    }
}
