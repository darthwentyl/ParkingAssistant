#ifndef __TASKS_TASKNAMEDEF_H__
#define __TASKS_TASKNAMEDEF_H__

static constexpr char SCREEN_TEXT_TASK_NAME[] = "ScreenTextTask";
static constexpr char CAMERA_TASK_NAME[] = "CameraTask";

enum class ETaskId : std::size_t {
    SCREEN_TEXT,
    CAMERA,
    TASK_ID_COUNT // Keep last; number of task IDs
};

#endif // __TASKS_TASKNAMEDEF_H__