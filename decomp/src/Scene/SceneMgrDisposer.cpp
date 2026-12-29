#include "Scene/SceneMgrDisposer.hpp"

#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

SceneMgrDisposer::~SceneMgrDisposer()
{
    if (this == sSceneMgrDisposer) {
        sSceneMgrDisposer = NULL;
        sSceneMgr->~SceneMgr();
        sSceneMgr = NULL;
    }
}
