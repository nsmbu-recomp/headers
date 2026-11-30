#pragma once

#include <types.h>

// Guest singleton object. Only fields used by sub_021E0288 are named.
class CourseSelectMap
{
public:
    // Walks the CourseSelectMgr path for MainGame map location fields and spawns
    // a map camera actor at the next matching path point when possible.
    // Address: 0x021E0288
    void sub_021E0288(void* param, s32 path_index);

protected:
    u32 _00[(0x144 - 0x00) / sizeof(u32)];
    s32 mPathPointIndex;
    s32 mPathCompareIndex;
    s32 mPathSearchState;
    u8  _150[0x15D - 0x150];
    u8  mPathSpawnFlag;
};