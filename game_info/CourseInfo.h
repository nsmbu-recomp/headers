#pragma once

#include <heap/seadDisposer.h>

// Returns true when course_no is below 0x1F or in the range 0x2E–0x35.
// Address: 0x024D384C
bool sub_024D384C(u32 course_no);

// Returns true when course_no equals 0x39.
// Address: 0x024D3890
bool sub_024D3890(u32 course_no);

// Returns true when course_no equals 0x28.
// Address: 0x024D3918
bool sub_024D3918(u32 course_no);

// Returns true when course_no equals 0x26.
// Address: 0x024D3930
bool sub_024D3930(u32 course_no);

class CourseInfo
{
    // createInstance()                             Address: 0x024D2884
    // deleteInstance()                             Address: Deleted
    // sInstance                                    Address: 0x101D18EC
    // SingletonDisposer_::~SingletonDisposer_()    Address: 0x024D3F08
    // SingletonDisposer_::sStaticDisposer          Address: 0x101D18F0
    // SingletonDisposer_::vtbl                     Address: 0x100B9AA8
    SEAD_SINGLETON_DISPOSER(CourseInfo)

public:
    // Address: 0x024D281C
    CourseInfo();

    u8 getWorldNo() const { return mCourseNow.world_no; }
    u8 getCourseNo() const { return mCourseNow.course_no; }
    u8 getFileNo() const { return mCourseNow.file_no; }
    u8 getNextGotoNo() const { return mCourseNow.next_goto_no; }
    u32 getAreaNo() const { return mCourseNow.area_no; }
    u32 getSceneEnterType() const { return mCourseNow.scene_enter_type; }

    // Address: 0x024D293C
    void setNextWorldNo(u8);
    // Address: 0x024D2954
    void setNextCourseNo(u8);
    // Address: 0x024D296C
    void setNextFileNo(u8);
    // Address: 0x024D2984
    void setNextNextGotoNo(u8);
    // Address: 0x024D299C
    void setNextSceneEnterType(u32);

    // Clears now and next course fields to constructor defaults.
    // Address: 0x024D2904
    void reset();

    // Copies next world and course into now before the course resource pack is chosen.
    // Address: 0x024D29A4
    void copyNextWorldNoAndCourseNo();

    // Resolves CourseData for the next save file, picks next goto when still 0xFF, and copies next file/goto into now.
    // Address: 0x024D29B8
    void applyNextFileGotoFromCourseData();

    // Loads the course byte at guest +0x11 and applies the band check at 0x024D384C.
    // Address: 0x024D3888
    bool sub_024D3888() const;

    // Loads the course byte at guest +0x11 and applies the equality check at 0x024D3890.
    // Address: 0x024D38B4
    bool sub_024D38B4() const;

    // Address: 0x024D3910
    bool isShortPlay() const;

    // Loads the course byte at guest +0x11 and applies the equality check at 0x024D3918.
    // Address: 0x024D3928
    bool isStaffCredit() const;

    // Loads the course byte at guest +0x11 and applies the equality check at 0x024D3930.
    // Address: 0x024D3940
    bool isTitle() const;

private:
    struct
    {
        u8  world_no;
        u8  course_no;
        u8  file_no;
        u8  next_goto_no;
        u32 area_no;
        u32 scene_enter_type;
    }   mCourseNow;
    struct
    {
        u8  world_no;
        u8  course_no;
        u8  file_no;
        u8  next_goto_no;
        u32 scene_enter_type;
    }   mCourseNext;
};
static_assert(sizeof(CourseInfo) == 0x24);
