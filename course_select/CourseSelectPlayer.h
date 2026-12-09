#pragma once

#include <course_select/CourseSelectDemoActor.h>

// ProfileInfo::cProfileID_CourseSelectPlayer (854). vtbl Address: 0x10049B10
class CourseSelectPlayer : public CourseSelectDemoActor
{
    // TODO: RTTI, layout, and other methods (see drop.txt: CourseSelectPlayer.cpp)

protected:
    // Address: 0x0220E8F0
    ~CourseSelectPlayer() override;

public:
    // Initializes path-node pose from CourseSelectMgr when MainGame::isNewGame(), otherwise from
    // the saved world-map location in MainGame; copies into +0x50 and related fields.
    // Address: 0x0220EA20
    void setupCheckPointPosition();

    // TODO: ...
};