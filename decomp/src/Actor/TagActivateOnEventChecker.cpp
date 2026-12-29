#include "Actor/TagActivateOnEventChecker.hpp"

#include "Actor/ActorBase.hpp"
#include "Types.hpp"

TagActivateOnEventChecker::~TagActivateOnEventChecker()
{

}

void TagActivateOnEventChecker::postCalc(s32 result)
{
    update();
    ActorBase::postCalc(result);
}
