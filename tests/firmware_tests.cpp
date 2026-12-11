// Реальные .ino, парсер и ОЗК; вместо платы только время, UART и выводы.
// Этот тест не моделирует электрическую часть, прерывания Servo или механику.
#include "Arduino.h"
#include "../Fanuc2026/Fanuc2026.ino"

uint32_t fakeNow = 0;
uint8_t fakePins[32] = {};
int fakePwm[32] = {};
int32_t fakeTicks = 0;
FakeSerial Serial1;
extern "C" {
volatile uint16_t test_checks = 0, test_failures = 0, test_first_failure = 0;
__attribute__((noinline, used)) void tests_done() { asm volatile("nop"); }
}
#define CHECK(expr) do { ++test_checks; if (!(expr)) { ++test_failures; if (!test_first_failure) test_first_failure = __LINE__; } } while (0)
bool near(float a, float b, float tolerance = 0.02f) { return fabsf(a - b) < tolerance; }
bool outputHas(const char* text) { return strstr(Serial1.output, text) != nullptr; }
void tick(uint32_t ms = 1) { fakeNow += ms; loop(); }
void send(const char* line) {
    Serial1.clearOutput();
    Serial1.feed(line); Serial1.feed('\n');
    for (uint8_t n = 0; n < 8; ++n) tick();
}
void finishArm() {
    for (uint16_t n = 0; n < 400 && action != Action::Idle; ++n) tick(100);
    CHECK(action == Action::Idle);
}

void parserTests() {
    Command c;
    CHECK(parseCommand(" u350.1 \t", c) && c.code == 'U' && c.value == 3501);
    CHECK(parseCommand("D-360", c) && c.value == -3600);
    CHECK(parseCommand("D+0.1", c) && c.value == 1);
    CHECK(parseCommand("R350", c) && c.value == 350);
    CHECK(parseCommand("T32767", c) && c.value == 32767);
    CHECK(parseCommand("Z-32768", c) && c.value == -32768);
    CHECK(parseCommand("?", c) && c.code == '?');
    CHECK(parseCommand(" ?s ", c) && c.code == '?');
    const char* invalid[] = {"", " ", "R", "R 350", "R350.0", "U1.23", "U1.",
        "U.1", "U3276.8", "T32768", "Z-32769", "T9999999999999999999", "R350 Z13",
        "?1", "?status", "U1x", "D--1", "$1:R350", "P90\r", "A0 garbage"};
    for (const char* text : invalid) CHECK(!parseCommand(text, c));
}

void kinematicsTests() {
    Pose p;
    const JointAngles mount = {90, 180};
    CHECK(forwardKinematics(mount, p));
    CHECK(near(p.r, 251.3596f)); CHECK(near(p.z, 311.1517f));
    JointAngles angles;
    CHECK(inverseKinematics({350, 12.5f}, angles));
    CHECK(near(angles.shoulder, 20.8888f)); CHECK(near(angles.drive, 111.9926f));
    for (int z = 13; z <= 220; ++z) {
        const Pose target = {350, static_cast<float>(z)};
        ServoTargets pulses;
        CHECK(inverseKinematics(target, angles));
        CHECK(forwardKinematics(angles, p));
        CHECK(near(p.r, target.r) && near(p.z, target.z));
        CHECK(servoTargets(angles, pulses));
        CHECK(pulses.shoulderUs >= 500 && pulses.driveUs >= 500 &&
            pulses.shoulderUs <= 2500 && pulses.driveUs <= 2500);
    }
    CHECK(!inverseKinematics({440, 400}, angles));
    CHECK(!inverseKinematics({350, -1}, angles));
    CHECK(!inverseKinematics({NAN, 13}, angles));
    ServoTargets pulses;
    CHECK(!servoTargets({0, 180}, pulses));
    CHECK(!servoTargets({90, 0}, pulses));
    CHECK(near(wrapDegrees(355), -5)); CHECK(near(wrapDegrees(-355), 5));
}

void armTests() {
    setup(); tick();
    CHECK(Serial1.baud == 9600);
    CHECK(!shoulderServo.attached() && !driveServo.attached());
    CHECK(gripServo.attached() && gripServo.value == 90);
    CHECK(fakePwm[5] == 0);
    send("R350"); CHECK(outputHas("ERR NEED_I0"));
    send("I0"); CHECK(outputHas("OK I0"));
    CHECK(shoulderServo.pin == 9 && driveServo.pin == 14 && gripServo.pin == 8);
    CHECK(shoulderServo.value == 1500 && driveServo.value == 1500);
    tick(600); CHECK(outputHas("DONE I0"));
    CHECK(near(armPose.r, 251.3596f) && near(armPose.z, 311.1517f));
    send("K0"); CHECK(outputHas("ERR PARK_NOT_SET"));

    int before = shoulderServo.writes;
    send("Z220"); CHECK(action == Action::CheckArm);
    CHECK(shoulderServo.writes == before); // Вся проверка до первого движения.
    send("U20"); CHECK(outputHas("ERR BUSY"));
    send("?"); CHECK(outputHas("STATE"));
    CHECK(shoulderServo.writes == before);
    finishArm(); CHECK(near(armPose.z, 220));
    CHECK(fakePwm[5] == 0);
    send("R350"); finishArm(); CHECK(near(armPose.r, 350));
    const float zBefore = armPose.z;
    send("Z13");
    while (action == Action::CheckArm) tick();
    const int shoulderBefore = shoulderServo.writes, driveBefore = driveServo.writes;
    tick(1000);
    CHECK(armPose.z < zBefore && armPose.z > 13);
    CHECK(shoulderServo.writes == shoulderBefore + 1 && driveServo.writes == driveBefore + 1);
    CHECK(fakePwm[5] == 0);
    send("A0"); CHECK(action == Action::Idle && outputHas("STOPPED"));
    const Pose stopped = armPose;
    before = shoulderServo.writes;
    tick(10000); CHECK(shoulderServo.writes == before && near(armPose.z, stopped.z));
    send("Z13"); finishArm(); CHECK(near(armPose.z, 13));
    send("Z400"); before = shoulderServo.writes;
    finishArm(); CHECK(outputHas("ERR IK_OR_SERVO_LIMIT"));
    CHECK(shoulderServo.writes == before && near(armPose.z, 13));
    send("Z-1"); CHECK(outputHas("ERR WORKSPACE"));
    send("Z220"); send("A0");
    before = shoulderServo.writes; tick(10000);
    CHECK(action == Action::Idle && shoulderServo.writes == before && near(armPose.z, 13));

    send("K1"); CHECK(parkKnown && near(parkPose.z, 13));
    send("Z220"); finishArm();
    send("R300"); finishArm();
    send("K0"); finishArm();
    CHECK(near(armPose.r, 350) && near(armPose.z, 13));
    CHECK(fakePwm[5] == 0);
}

void gripAndProtocolTests() {
    send("P120"); CHECK(gripValue == 120 && outputHas("DONE P120"));
    send("R350"); CHECK(outputHas("ERR GRIP_RUNNING"));
    send("D1"); CHECK(outputHas("ERR GRIP_RUNNING"));
    send("T700"); CHECK(action == Action::Wait);
    send("P90"); CHECK(gripValue == 90 && action == Action::Wait);
    tick(700); CHECK(action == Action::Idle && outputHas("DONE T700"));
    send("P60"); send("A0"); CHECK(gripValue == 90 && fakePwm[5] == 0);
    send("P181"); CHECK(outputHas("ERR ARG"));
    send("V1"); CHECK(armSpeed == 1);
    send("V81"); CHECK(outputHas("ERR ARG"));
    send("V20"); send("W10"); CHECK(baseSpeed == 10);
    send("W0"); CHECK(outputHas("ERR ARG"));
    send("C0"); CHECK(outputHas("ERR CAMERA_NOT_IN_THIS_VERSION"));
    send("H1"); CHECK(outputHas("ERR CAMERA_NOT_IN_THIS_VERSION"));
    send("A1"); CHECK(outputHas("ERR EEPROM_NOT_IN_THIS_VERSION"));
    send("$1:U60 T300"); CHECK(outputHas("ERR EEPROM_NOT_IN_THIS_VERSION"));
    send("Z1.5"); CHECK(outputHas("ERR BAD_COMMAND"));
    send("R350 Z13"); CHECK(outputHas("ERR BAD_COMMAND"));
    send("X0"); CHECK(outputHas("ERR UNKNOWN_COMMAND"));
    send("N0\r"); CHECK(outputHas("DONE N0") && !outputHas("ERR"));
    send("R123456789012345678901234567890123456789");
    CHECK(outputHas("ERR LINE_TOO_LONG_OR_NUL"));
    send("N0"); CHECK(outputHas("DONE N0"));
    Serial1.clearOutput(); Serial1.feed("R350"); Serial1.feed('\0'); Serial1.feed("\nN0\n");
    for (uint8_t n = 0; n < 8; ++n) tick();
    CHECK(outputHas("ERR LINE_TOO_LONG_OR_NUL") && outputHas("DONE N0"));
    // Забитый исходящий UART не задерживает A0 и не переполняет кольцо.
    Serial1.writable = false;
    for (uint8_t n = 0; n < 20; ++n) send("?");
    send("A0"); CHECK(action == Action::Idle && fakePwm[5] == 0);
    Serial1.writable = true; Serial1.clearOutput(); tick(); tick();
    CHECK(outputHas("ERR TX_OVERFLOW"));
}

void baseTests() {
    send("U10"); CHECK(outputHas("ERR NO_ZERO"));
    send("H0"); CHECK(zeroKnown && base.zeroTicks == 0);
    const int writes = shoulderServo.writes;
    send("U350"); CHECK(near(base.goal, -10));
    tick(100); CHECK(base.pwm < 0 && fakePins[15] == 1);
    send("Z220"); CHECK(outputHas("ERR BUSY"));
    CHECK(shoulderServo.writes == writes);
    fakeTicks = -179; tick(100); tick(100); tick(200);
    CHECK(action == Action::Idle && fakePwm[5] == 0);
    send("D360"); CHECK(near(base.goal, 350));
    send("A0"); CHECK(action == Action::Idle && fakePwm[5] == 0);
    send("H0"); CHECK(base.zeroTicks == -179 && near(baseAngle(), 0));
    send("U180"); CHECK(near(base.goal, 180));
    send("A0");
    send("D-5.5"); CHECK(near(base.goal, -5.5f));
    send("A0");
    send("U360.1"); CHECK(outputHas("ERR ARG"));
    send("D-360.1"); CHECK(outputHas("ERR ARG"));
    send("D30");
    for (uint8_t n = 0; n < 50 && action != Action::Idle; ++n) tick(100);
    CHECK(outputHas("ERR ENCODER_STALLED"));
    CHECK(action == Action::Idle && fakePwm[5] == 0 && !zeroKnown);
    send("D1"); tick(base.timeoutMs + 1);
    CHECK(outputHas("ERR BASE_TIMEOUT") && action == Action::Idle);
    send("H0"); send("D2");
    fakeTicks -= static_cast<int32_t>(Config::EncoderTicksPerDegree * 6); tick(100);
    CHECK(outputHas("ERR BASE_PATH_DEVIATION"));
    CHECK(action == Action::Idle && fakePwm[5] == 0 && !zeroKnown);
    // Корректное сравнение времени через переполнение millis().
    fakeNow = 0xfffffff0UL;
    send("T100"); tick(80); CHECK(action == Action::Wait);
    tick(20); CHECK(action == Action::Idle);
}

int main() {
    parserTests(); kinematicsTests(); armTests(); gripAndProtocolTests(); baseTests();
    tests_done();
    for (;;) {}
}
