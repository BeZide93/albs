#pragma once


namespace sead { class TaskBase; class TaskConstructArg; }

sead::TaskBase* createTaskCourse(sead::TaskConstructArg* arg); // 006881E4
sead::TaskBase* createTaskRender(sead::TaskConstructArg* arg); // 0068821C
sead::TaskBase* createTaskMainGame(sead::TaskConstructArg* arg); // 00688254
sead::TaskBase* createTaskFaderNone(sead::TaskConstructArg* arg); // 0068828C
sead::TaskBase* createTaskStaffroll(sead::TaskConstructArg* arg); // 00688308
sead::TaskBase* createTaskFileSelect(sead::TaskConstructArg* arg); // 00688340
sead::TaskBase* createTaskPlayRecord(sead::TaskConstructArg* arg); // 00688378
sead::TaskBase* createTaskLoadingFader(sead::TaskConstructArg* arg); // 006883B0
sead::TaskBase* createTaskBootLoadFader(sead::TaskConstructArg* arg); // 006883E8
sead::TaskBase* createTaskCircleWipe(sead::TaskConstructArg* arg); // 00688420
sead::TaskBase* createTaskFileFormatCheck(sead::TaskConstructArg* arg); // 00688458
sead::TaskBase* createTaskLoadingFaderWhite(sead::TaskConstructArg* arg); // 00688490
sead::TaskBase* createTaskBattleStartFader(sead::TaskConstructArg* arg); // 006884C8
sead::TaskBase* createTaskMosaicFader(sead::TaskConstructArg* arg); // 00688500
sead::TaskBase* createTaskCapFaderUraOmote(sead::TaskConstructArg* arg); // 00688538
sead::TaskBase* createTaskLoadingFaderBattleOut(sead::TaskConstructArg* arg); // 006885A0
sead::TaskBase* createTaskWipeFader(sead::TaskConstructArg* arg); // 006885D8
sead::TaskBase* createTaskStageMosaicFader(sead::TaskConstructArg* arg); // 00688610
sead::TaskBase* createTaskSimpleBlackFader(sead::TaskConstructArg* arg); // 00688648
sead::TaskBase* createTaskSimpleWhiteFader(sead::TaskConstructArg* arg); // 00688690
sead::TaskBase* createTaskMosaicOutWhiteFader(sead::TaskConstructArg* arg); // 00688700
sead::TaskBase* createTaskStageMosaicOutWhiteFader(sead::TaskConstructArg* arg); // 00688738
sead::TaskBase* createTaskStage(sead::TaskConstructArg* arg); // 00688770
sead::TaskBase* createTaskControllerMgr(sead::TaskConstructArg* arg); // 006887A8
sead::TaskBase* createTaskAudio(sead::TaskConstructArg* arg); // 006887E0
