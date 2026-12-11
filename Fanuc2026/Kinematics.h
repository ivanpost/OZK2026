#pragma once
#include <stdint.h>

struct Pose {
    float r, z; // Центр детали: радиус от оси основания и высота над столом, мм.
};

struct JointAngles {
    float shoulder, drive; // Геометрические углы OA и PD, градусы.
};

struct ServoTargets {
    float shoulderDeg, driveDeg; // Команды позиционных серв, до пересчёта в мкс.
    int shoulderUs, driveUs;
};

// У этих функций нет работы с выводами, UART, временем или двигателями.
// Они пригодны для отдельной проверки геометрии.
bool inverseKinematics(const Pose& pose, JointAngles& angles);
bool forwardKinematics(const JointAngles& angles, Pose& pose);
bool servoTargets(const JointAngles& angles, ServoTargets& targets);
bool withinWorkspace(const Pose& pose);
float wrapDegrees(float angle); // Представление угла в диапазоне [-180, 180].
