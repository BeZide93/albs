#include "Actor/TagHolocaustOnEventChecker.hpp"

#include "Actor/ActorBase.hpp"
#include "Types.hpp"

void TagHolocaustOnEventChecker::postCalc(s32 result)
{
    checkEnemies();
    ActorBase::postCalc(result);
}

TagHolocaustOnEventChecker::~TagHolocaustOnEventChecker()
{

}
