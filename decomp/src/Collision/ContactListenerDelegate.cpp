#include "Collision/ContactListenerDelegate.hpp"

#include "Actor/Object/ObjWinder.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool ContactListenerDelegate::invoke(ContactInfo* contact)
{
    void* listener = mListener;
    if (listener) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return false;
        }
        return pcall<bool>(listener, (void*)mFunction, (s32)contact);
    }
    return false;
}

// The only function of another delegate, whose table comes right after this one's and which nothing uses.
bool ContactListenerDelegate::invokeUnused(void* arg)
{
    void* listener = mListener;
    if (listener) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return false;
        }
        return pcall<bool>(listener, (void*)mFunction, arg);
    }
    return false;
}
