#include "Actor/Enemy/EnemyMgrDisposer.hpp"

#include "Actor/Enemy/EnemyMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

EnemyMgrDisposer::~EnemyMgrDisposer()
{
    if (this == sEnemyMgrDisposer) {
        sEnemyMgrDisposer = NULL;
        EnemyMgr* sEnemyMgr2 = sEnemyMgr;
        (((sead::IDisposer*)sEnemyMgr2))->~IDisposer();
        sEnemyMgr = NULL;
    }
}
