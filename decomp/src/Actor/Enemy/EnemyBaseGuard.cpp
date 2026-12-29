#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/ObjWinder.hpp"

bool EnemyBase::onGuardContactThunk(ContactInfo* contact)
{
    return onGuardContact(contact);
}
