#include "Kinematics.h"
#include "Config.h"
#include <math.h>

namespace {
constexpr float Rad = 0.017453292519943295f;
struct Point { float x, z; };

bool finiteNumber(float x) { return isfinite(x); }

// Пересечение окружностей. Знак определяет ветвь собранного механизма.
bool circleIntersection(Point a, float ra, Point b, float rb, int sign, Point& out) {
    const float dx = b.x - a.x, dz = b.z - a.z;
    const float d = sqrtf(dx * dx + dz * dz);
    if (!finiteNumber(d) || d < 0.001f || d < fabsf(ra - rb) || d > ra + rb) return false;
    const float along = (ra * ra - rb * rb + d * d) / (2.0f * d);
    float h2 = ra * ra - along * along;
    if (h2 < -0.02f) return false;
    if (h2 < 0.0f) h2 = 0.0f; // Только небольшая вычислительная погрешность.
    const float h = sqrtf(h2);
    out.x = a.x + along * dx / d - sign * h * dz / d;
    out.z = a.z + along * dz / d + sign * h * dx / d;
    return finiteNumber(out.x) && finiteNumber(out.z);
}

int pulseFor(float commandDeg) {
    return static_cast<int>(lroundf(Config::ServoMinUs + commandDeg *
        (Config::ServoMaxUs - Config::ServoMinUs) / Config::ServoTravelDeg));
}
}

float wrapDegrees(float angle) {
    angle = fmodf(angle, 360.0f);
    if (angle > 180.0f) angle -= 360.0f;
    if (angle < -180.0f) angle += 360.0f;
    return angle;
}

bool withinWorkspace(const Pose& pose) {
    return finiteNumber(pose.r) && finiteNumber(pose.z) &&
        pose.r >= Config::MinRadius && pose.r <= Config::MaxRadius &&
        pose.z >= Config::MinHeight && pose.z <= Config::MaxHeight;
}

bool forwardKinematics(const JointAngles& angles, Pose& pose) {
    if (!finiteNumber(angles.shoulder) || !finiteNumber(angles.drive)) return false;
    const float theta = angles.shoulder * Rad, gamma = angles.drive * Rad;
    const Point a = {Config::ShoulderLength * cosf(theta), Config::ShoulderLength * sinf(theta)};
    const Point d = {-Config::MotorSpacing + Config::DriveLeverLength * cosf(gamma),
        Config::DriveLeverLength * sinf(gamma)};
    Point e;
    if (!circleIntersection(a, Config::RearLeverLength, d, Config::DriveRodLength, -1, e)) return false;
    const float beta = atan2f(e.z - a.z, e.x - a.x) - Config::ForearmBendDeg * Rad;
    pose.r = Config::ShoulderRadius + a.x + Config::ForearmLength * cosf(beta) + Config::ToolForward;
    pose.z = Config::ShoulderHeight + a.z + Config::ForearmLength * sinf(beta) - Config::ToolDown;
    return finiteNumber(pose.r) && finiteNumber(pose.z);
}

bool inverseKinematics(const Pose& pose, JointAngles& angles) {
    if (!withinWorkspace(pose)) return false;
    const float x = pose.r - Config::ToolForward - Config::ShoulderRadius;
    const float z = pose.z + Config::ToolDown - Config::ShoulderHeight;
    const float l1 = Config::ShoulderLength, l2 = Config::ForearmLength;
    float cosine = (x * x + z * z - l1 * l1 - l2 * l2) / (2.0f * l1 * l2);
    if (!finiteNumber(cosine) || cosine < -1.00001f || cosine > 1.00001f) return false;
    if (cosine < -1.0f) cosine = -1.0f;
    if (cosine > 1.0f) cosine = 1.0f;
    const float elbow = -acosf(cosine); // Ветвь с A выше отрезка OG.
    const float theta = atan2f(z, x) - atan2f(l2 * sinf(elbow), l1 + l2 * cosf(elbow));
    const float beta = theta + elbow;
    const Point a = {l1 * cosf(theta), l1 * sinf(theta)};
    const Point e = {a.x + Config::RearLeverLength * cosf(beta + Config::ForearmBendDeg * Rad),
        a.z + Config::RearLeverLength * sinf(beta + Config::ForearmBendDeg * Rad)};
    const Point p = {-Config::MotorSpacing, 0.0f};
    Point d;
    if (!circleIntersection(p, Config::DriveLeverLength, e, Config::DriveRodLength, 1, d)) return false;
    angles.shoulder = theta / Rad;
    angles.drive = Config::MountDriveJointDeg +
        wrapDegrees(atan2f(d.z, d.x + Config::MotorSpacing) / Rad - Config::MountDriveJointDeg);

    // Проверяем, что найденное решение принадлежит той же сборочной ветви.
    Pose restored;
    if (!forwardKinematics(angles, restored)) return false;
    return fabsf(restored.r - pose.r) < 0.2f && fabsf(restored.z - pose.z) < 0.2f;
}

bool servoTargets(const JointAngles& angles, ServoTargets& targets) {
    targets.shoulderDeg = Config::MountServoDeg + Config::ShoulderSign *
        (angles.shoulder - Config::MountShoulderJointDeg) + Config::ShoulderTrimDeg;
    targets.driveDeg = Config::MountServoDeg + Config::DriveSign *
        wrapDegrees(angles.drive - Config::MountDriveJointDeg) + Config::DriveTrimDeg;
    if (!finiteNumber(targets.shoulderDeg) || !finiteNumber(targets.driveDeg) ||
        targets.shoulderDeg < Config::ServoCommandMinDeg || targets.shoulderDeg > Config::ServoCommandMaxDeg ||
        targets.driveDeg < Config::ServoCommandMinDeg || targets.driveDeg > Config::ServoCommandMaxDeg) return false;
    targets.shoulderUs = pulseFor(targets.shoulderDeg);
    targets.driveUs = pulseFor(targets.driveDeg);
    return true;
}
