#include "Field/IsInCave.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"

bool isInCave()
{
    Course course = sStageMgr->mLocation.mCourse;
    return course == cCourse_CaveLight || course == cCourse_CaveDark ? 1 : 0;
}
