#include "Field/IsInField.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"

bool isInField()
{
    Course course = sStageMgr->mLocation.mCourse;
    return course != cCourse_FieldLight && course != cCourse_FieldDark && course != cCourse_E3Field ? 0 : 1;
}
