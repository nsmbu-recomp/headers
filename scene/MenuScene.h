#pragma once

#include <framework/seadCalculateTask.h>
#include <framework/seadTaskMgr.h>

class MenuScene : public sead::CalculateTask   // vtbl Address: 0x10176040
{
public:
    // Confirms the selected save file when the confirm gate is set; story mode applies
    // the file and requests CourseTask, challenge mode clears subject data and requests
    // ChallengeSelectScene, then switches to the file-select idle state.
    // Address: 0x0297EC3C
    void confirmFile();
};

// Address: 0x0202B61C
extern template
sead::TaskBase* sead::TTaskFactory<MenuScene>(const sead::TaskConstructArg& arg);