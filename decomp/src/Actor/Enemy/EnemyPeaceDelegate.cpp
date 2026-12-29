#include "Actor/Enemy/EnemyPeaceDelegate.hpp"

#include "Actor/Enemy/EnemyPeaceBase.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool EnemyPeaceDelegate::invoke(ContactInfo* contact)
{
    EnemyPeaceBase* owner = mOwner;
    if (owner) {
        if (mFunction[0] == 0) {
            s32 function = mFunction[1];
            if ((function & 1) == 0 || function == 0) return false;
        }
        return pcall<bool>(owner, (void*)mFunction, (s32)contact);
    }
    return false;
}
