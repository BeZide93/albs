#include "Effect/ErrorMgrClear.hpp"

#include "Actor/EventPlayerFunctions.hpp"
#include "Effect/UserResourceELink.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void xlink::ErrorMgr::clear(xlink::UserResourceNodeELink* user)
{
    if (mCallback == 0) {
        s32 i = 0;
        s32 v = i;
        do {
            s32 v2 = (s32)((u8*)this + i * 160);
            if (field<u8>(v2, 0x0) != 0 && func_0010FBAC(((sead::SafeString*)(v2 + 4))->cstr(), user->mUserName) == 0) field<u8>(v2, 0x0) = v;
            i++;
        } while (i < 6);
    }
}
