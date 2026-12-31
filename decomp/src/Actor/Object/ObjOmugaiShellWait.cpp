#include "Actor/Object/ObjOmugaiShell.hpp"
#include "Types.hpp"

void ObjOmugaiShell::exitWait(s32 next)
{

}

void ObjOmugaiShell::enterWait()
{
    registerInteractCollider();
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mPosition.y += 0.01f;
}
