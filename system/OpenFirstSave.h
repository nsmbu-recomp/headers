#pragma once

#include <framework/seadTaskMgr.h>

// After applySaveFile, continues from header.last_file: an existing main record
// requests CourseSelectTask and clears mIsNewGame; an empty record requests the
// MenuScene empty-file wrapper and sets mIsNewGame.
// Address: 0x029872BC
void sub_029872BC(sead::TaskBase* src_task);