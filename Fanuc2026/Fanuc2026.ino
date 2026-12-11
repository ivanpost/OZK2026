// Учебная тестовая версия: Pro Micro / ATmega32U4, Bluetooth -> Serial1, 9600.
// Одна команда за раз. EEPROM, камера и автоматическая программа пока отсутствуют.
// Основная логика здесь; математика и строгий разбор строки вынесены в два .cpp.
#include <Arduino.h>
#include <Servo.h>
#include <Encoder.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "Config.h"
#include "Command.h"
#include "Kinematics.h"

Servo shoulderServo, driveServo, gripServo;
Encoder baseEncoder(Config::EncoderPinA, Config::EncoderPinB);

enum class Action : uint8_t { Idle, CheckArm, MoveArm, SettleArm, TurnBase, Wait };
Action action = Action::Idle;
Command activeCommand = {'N', 0};
bool armReady = false, zeroKnown = false, parkKnown = false;
Pose armPose = {0, 0}, armFrom = {0, 0}, armTo = {0, 0}, parkPose = {0, 0};
ServoTargets lastTargets = {};
int gripValue = Config::GripNeutral;
float armSpeed = Config::DefaultArmSpeedMmPerSec;
float baseSpeed = Config::DefaultBaseSpeedDegPerSec;
uint32_t actionAt = 0, durationMs = 0, lastServoAt = 0;
uint8_t pathSample = 0;
float pathMaxServoSlope = 0;
ServoTargets previousSample = {};

struct BaseState {
    int32_t zeroTicks = 0, previousTicks = 0, progressTicks = 0;
    float startAngle = 0, goal = 0, requestedSpeed = 0, integral = 0;
    int pwm = 0;
    uint32_t lastAt = 0, startedAt = 0, progressAt = 0, stableAt = 0, timeoutMs = 0;
    bool stable = false;
} base;

// Маленькая очередь ответа: печать не задерживает управление мотором.
char txBuffer[Config::TxBufferSize];
uint8_t txHead = 0, txTail = 0;
bool txOverflow = false;
char rxLine[Config::RxLineSize];
uint8_t rxLength = 0;
bool rxDiscard = false;

void queueLine(const char* text) {
    const uint8_t freeSpace = (txTail + Config::TxBufferSize - txHead - 1) % Config::TxBufferSize;
    if (strlen(text) + 2 > freeSpace) { txOverflow = true; return; }
    while (*text) { txBuffer[txHead] = *text++; txHead = (txHead + 1) % Config::TxBufferSize; }
    txBuffer[txHead] = '\r'; txHead = (txHead + 1) % Config::TxBufferSize;
    txBuffer[txHead] = '\n'; txHead = (txHead + 1) % Config::TxBufferSize;
}

void say(const __FlashStringHelper* text) {
    char line[80];
    strncpy_P(line, reinterpret_cast<PGM_P>(text), sizeof(line) - 1);
    line[sizeof(line) - 1] = 0;
    queueLine(line);
}

void serviceOutput() {
    while (txTail != txHead && Serial1.availableForWrite() > 0) {
        Serial1.write(static_cast<uint8_t>(txBuffer[txTail]));
        txTail = (txTail + 1) % Config::TxBufferSize;
    }
    if (txOverflow && txTail == txHead) { txOverflow = false; say(F("ERR TX_OVERFLOW")); }
}

void replyCommand(const char* prefix, const Command& command) {
    char number[14], line[32];
    if (command.code == 'U' || command.code == 'D') {
        const long value = command.value;
        const long magnitude = value < 0 ? -value : value;
        snprintf(number, sizeof(number), "%s%ld.%ld", value < 0 ? "-" : "", magnitude / 10, magnitude % 10);
    } else snprintf(number, sizeof(number), "%d", command.value);
    snprintf(line, sizeof(line), "%s %c%s", prefix, command.code, number);
    queueLine(line);
}

float limited(float value, float low, float high) {
    return value < low ? low : (value > high ? high : value);
}

int32_t encoderTicks() { return static_cast<int32_t>(baseEncoder.read()) * Config::EncoderSign; }
float baseAngle() { return (encoderTicks() - base.zeroTicks) / Config::EncoderTicksPerDegree; }

void setGrip(int value) {
    gripValue = value;
    const int corrected = static_cast<int>(limited(value + Config::GripTrimDeg, 0, 180));
    gripServo.write(corrected);
}

void motorPwm(float value) {
    const int pwm = static_cast<int>(lroundf(limited(value, -Config::BaseMaxPwm, Config::BaseMaxPwm)));
    if ((base.pwm > 0 && pwm < 0) || (base.pwm < 0 && pwm > 0)) analogWrite(Config::BasePwmPin, 0);
    if (pwm != 0) digitalWrite(Config::BaseDirectionPin,
        pwm > 0 ? Config::DirectionHighIsPositive : !Config::DirectionHighIsPositive);
    analogWrite(Config::BasePwmPin, pwm < 0 ? -pwm : pwm);
    base.pwm = pwm;
}

void stopAll() {
    motorPwm(0);
    base.requestedSpeed = 0; base.integral = 0;
    action = Action::Idle;
    setGrip(Config::GripNeutral);
    // Позиционные сервы остаются на последних выданных импульсах.
}

void failAction(const __FlashStringHelper* message) {
    stopAll();
    say(message);
}

void completeAction() {
    action = Action::Idle;
    replyCommand("DONE", activeCommand);
}

bool solvePose(const Pose& pose, ServoTargets& targets) {
    JointAngles angles;
    return inverseKinematics(pose, angles) && servoTargets(angles, targets);
}

Pose pathPoint(float u) {
    const Pose result = {armFrom.r + (armTo.r - armFrom.r) * u,
        armFrom.z + (armTo.z - armFrom.z) * u};
    return result;
}

void writeArm(const ServoTargets& targets) {
    shoulderServo.writeMicroseconds(targets.shoulderUs);
    driveServo.writeMicroseconds(targets.driveUs);
    lastTargets = targets;
}

void beginArmMove(const Command& command, const Pose& target) {
    activeCommand = command;
    armFrom = armPose; armTo = target;
    pathSample = 0; pathMaxServoSlope = 0;
    action = Action::CheckArm;
    replyCommand("OK", command);
}

// По одной точке проверки за проход loop, чтобы UART и остановка обслуживались.
// До окончания всей проверки ни одна серва не получает нового задания.
void checkArmPath(uint32_t now) {
    ServoTargets targets;
    const float u = static_cast<float>(pathSample) / Config::PathSamples;
    if (!solvePose(pathPoint(u), targets)) { failAction(F("ERR IK_OR_SERVO_LIMIT")); return; }
    if (pathSample != 0) {
        const float delta = fmaxf(fabsf(targets.shoulderDeg - previousSample.shoulderDeg),
            fabsf(targets.driveDeg - previousSample.driveDeg));
        pathMaxServoSlope = fmaxf(pathMaxServoSlope, delta * Config::PathSamples);
    }
    previousSample = targets;
    if (++pathSample <= Config::PathSamples) return;
    const float dr = armTo.r - armFrom.r, dz = armTo.z - armFrom.z;
    const float distance = sqrtf(dr * dr + dz * dz);
    if (distance < 0.001f) { completeAction(); return; }
    // Максимальная производная плавного t*t*(3-2*t) равна 1,5.
    float seconds = 1.5f * distance / armSpeed;
    seconds = fmaxf(seconds, 1.5f * pathMaxServoSlope / Config::ServoMaxRateDegPerSec);
    durationMs = static_cast<uint32_t>(ceilf(fmaxf(seconds * 1000.0f, 100.0f)));
    actionAt = now; lastServoAt = now;
    action = Action::MoveArm;
}

void moveArm(uint32_t now) {
    if (static_cast<uint32_t>(now - lastServoAt) < Config::ServoPeriodMs) return;
    lastServoAt = now;
    const float t = fminf(1.0f, static_cast<float>(static_cast<uint32_t>(now - actionAt)) / durationMs);
    const float u = t * t * (3.0f - 2.0f * t);
    const Pose point = pathPoint(u);
    ServoTargets targets;
    if (!solvePose(point, targets)) { failAction(F("ERR IK_DURING_MOVE")); return; }
    writeArm(targets);
    armPose = point; // Оценка по заданию, не измерение реального положения.
    if (t >= 1.0f) { action = Action::SettleArm; actionAt = now; }
}

void beginBaseTurn(const Command& command, float goal, uint32_t now) {
    activeCommand = command;
    base.startAngle = baseAngle();
    base.goal = goal; base.startedAt = base.lastAt = base.progressAt = now;
    base.previousTicks = base.progressTicks = encoderTicks();
    base.requestedSpeed = base.integral = 0;
    base.stable = false;
    base.timeoutMs = static_cast<uint32_t>(fabsf(goal - baseAngle()) / baseSpeed * 3000.0f + 10000.0f);
    action = Action::TurnBase;
    replyCommand("OK", command);
}

void turnBase(uint32_t now) {
    const uint32_t elapsed = now - base.lastAt;
    if (elapsed < Config::BasePeriodMs) return;
    const float dt = elapsed * 0.001f;
    base.lastAt = now;
    const int32_t ticks = encoderTicks();
    const float measuredSpeed = (ticks - base.previousTicks) / Config::EncoderTicksPerDegree / dt;
    base.previousTicks = ticks;
    if (ticks != base.progressTicks) { base.progressTicks = ticks; base.progressAt = now; }
    if (static_cast<uint32_t>(now - base.startedAt) > base.timeoutMs) {
        zeroKnown = false; failAction(F("ERR BASE_TIMEOUT")); return;
    }
    const float current = (ticks - base.zeroTicks) / Config::EncoderTicksPerDegree;
    // При неверном знаке энкодера регулятор иначе усиливал бы ошибочное вращение.
    if (current < fminf(base.startAngle, base.goal) - Config::BasePathMarginDeg ||
        current > fmaxf(base.startAngle, base.goal) + Config::BasePathMarginDeg) {
        zeroKnown = false; failAction(F("ERR BASE_PATH_DEVIATION")); return;
    }
    const float error = base.goal - current;
    if (fabsf(error) <= Config::BaseToleranceDeg) {
        motorPwm(0); base.requestedSpeed = base.integral = 0;
        if (fabsf(measuredSpeed) <= Config::BaseStopSpeedDegPerSec) {
            if (!base.stable) { base.stable = true; base.stableAt = now; }
            if (static_cast<uint32_t>(now - base.stableAt) >= Config::BaseSettleMs) completeAction();
        } else base.stable = false;
        return;
    }
    base.stable = false;
    if (static_cast<uint32_t>(now - base.progressAt) >= Config::BaseStallMs &&
        abs(base.pwm) >= Config::StallCheckPwm) {
        zeroKnown = false; failAction(F("ERR ENCODER_STALLED")); return;
    }

    // Плавно набираем скорость и снижаем её по мере приближения к цели.
    float desired = fminf(baseSpeed, sqrtf(2.0f * Config::BaseAccelDegPerSec2 * fabsf(error)));
    if (error < 0) desired = -desired;
    const float step = Config::BaseAccelDegPerSec2 * dt;
    base.requestedSpeed += limited(desired - base.requestedSpeed, -step, step);
    const float speedError = base.requestedSpeed - measuredSpeed;
    const float candidateIntegral = limited(base.integral + Config::BaseSpeedKi * speedError * dt,
        -Config::BaseIntegralLimit, Config::BaseIntegralLimit);
    const float candidatePwm = Config::BaseFeedForward * base.requestedSpeed +
        Config::BaseSpeedKp * speedError + candidateIntegral;
    if (fabsf(candidatePwm) < Config::BaseMaxPwm || candidatePwm * speedError < 0)
        base.integral = candidateIntegral;
    motorPwm(Config::BaseFeedForward * base.requestedSpeed + Config::BaseSpeedKp * speedError + base.integral);
}

void reportStatus() {
    char line[80];
    snprintf(line, sizeof(line), "STATE %u ARM%d REF%d P%d V%d W%d PARK%d",
        static_cast<unsigned>(action), armReady, zeroKnown, gripValue,
        static_cast<int>(armSpeed), static_cast<int>(baseSpeed), parkKnown);
    queueLine(line);
    float angle = fmodf(baseAngle(), 360.0f);
    if (angle < 0) angle += 360.0f;
    const unsigned tenths = static_cast<unsigned>(lroundf(angle * 10.0f)) % 3600;
    if (armReady) snprintf(line, sizeof(line), "POS U%u.%u R%ld Z%ld PWM%d",
        tenths / 10, tenths % 10, lroundf(armPose.r), lroundf(armPose.z), base.pwm);
    else snprintf(line, sizeof(line), "POS U%u.%u R? Z? PWM%d", tenths / 10, tenths % 10, base.pwm);
    queueLine(line);
}

void executeCommand(const Command& command) {
    const char code = command.code;
    const int value = command.value;
    const uint32_t now = millis();
    if (code == '?') { reportStatus(); return; }
    if (code == 'A' && value == 0) {
        if (action != Action::Idle) say(F("STOPPED"));
        stopAll(); replyCommand("OK", command); replyCommand("DONE", command); return;
    }
    if (code == 'P' && value == 90) {
        setGrip(90); replyCommand("OK", command); replyCommand("DONE", command); return;
    }
    if (action != Action::Idle) { say(F("ERR BUSY")); return; }
    if (code == 'C' || (code == 'H' && value == 1)) { say(F("ERR CAMERA_NOT_IN_THIS_VERSION")); return; }
    if (code == 'A' || code == 'B' || code == 'G' || code == 'J') {
        say(F("ERR EEPROM_NOT_IN_THIS_VERSION")); return;
    }
    if (gripValue != 90 && code != 'P' && code != 'T') { say(F("ERR GRIP_RUNNING")); return; }

    switch (code) {
    case 'I': { // Монтажная поза; обычное движение выполняется R/Z, не I0.
        if (value != 0) { say(F("ERR ARG")); return; }
        const JointAngles mount = {Config::MountShoulderJointDeg, Config::MountDriveJointDeg};
        ServoTargets targets;
        Pose pose;
        if (!servoTargets(mount, targets) || !forwardKinematics(mount, pose)) { say(F("ERR MOUNT_CONFIG")); return; }
        replyCommand("OK", command);
        if (!armReady) {
            shoulderServo.attach(Config::ShoulderPin, Config::ServoMinUs, Config::ServoMaxUs);
            driveServo.attach(Config::DrivePin, Config::ServoMinUs, Config::ServoMaxUs);
        }
        writeArm(targets); armPose = pose; armReady = true;
        activeCommand = command; actionAt = now; durationMs = 600; action = Action::Wait;
        return;
    }
    case 'R': case 'Z': {
        if (!armReady) { say(F("ERR NEED_I0")); return; }
        Pose target = armPose;
        if (code == 'R') target.r = value; else target.z = value;
        if (!withinWorkspace(target)) { say(F("ERR WORKSPACE")); return; }
        beginArmMove(command, target); return;
    }
    case 'K':
        if (!armReady) { say(F("ERR NEED_I0")); return; }
        if (value == 1) {
            parkPose = armPose; parkKnown = true;
            replyCommand("OK", command); replyCommand("DONE", command); return;
        }
        if (value != 0) { say(F("ERR ARG")); return; }
        if (!parkKnown) { say(F("ERR PARK_NOT_SET")); return; }
        beginArmMove(command, parkPose); return;
    case 'U': case 'D': {
        if ((code == 'U' && (value < 0 || value > 3600)) ||
            (code == 'D' && (value < -3600 || value > 3600))) { say(F("ERR ARG")); return; }
        if (code == 'U' && !zeroKnown) { say(F("ERR NO_ZERO")); return; }
        const float current = baseAngle();
        float delta = value * 0.1f;
        if (code == 'U') {
            delta = wrapDegrees(delta - current);
            if (delta <= -180.0f) delta = 180.0f;
        }
        beginBaseTurn(command, current + delta, now); return;
    }
    case 'H':
        if (value != 0) { say(F("ERR ARG")); return; }
        base.zeroTicks = encoderTicks(); zeroKnown = true;
        replyCommand("OK", command); replyCommand("DONE", command); return;
    case 'P':
        if (value < 0 || value > 180) { say(F("ERR ARG")); return; }
        setGrip(value); replyCommand("OK", command); replyCommand("DONE", command); return;
    case 'T':
        if (value < 0) { say(F("ERR ARG")); return; }
        activeCommand = command; actionAt = now; durationMs = value; action = Action::Wait;
        replyCommand("OK", command); return;
    case 'V':
        if (value < 1 || value > Config::MaxArmSpeedMmPerSec) { say(F("ERR ARG")); return; }
        armSpeed = value; replyCommand("OK", command); replyCommand("DONE", command); return;
    case 'W':
        if (value < 1 || value > Config::MaxBaseSpeedDegPerSec) { say(F("ERR ARG")); return; }
        baseSpeed = value; replyCommand("OK", command); replyCommand("DONE", command); return;
    case 'N':
        if (value != 0) { say(F("ERR ARG")); return; }
        replyCommand("OK", command); replyCommand("DONE", command); return;
    default: say(F("ERR UNKNOWN_COMMAND")); return;
    }
}

void receiveCommands() {
    for (uint8_t budget = 0; budget < 16 && Serial1.available(); ++budget) {
        const char ch = static_cast<char>(Serial1.read());
        if (ch == '\r' || ch == '\n') {
            if (!rxDiscard && rxLength != 0) {
                rxLine[rxLength] = 0;
                Command command;
                if (rxLine[0] == '$') say(F("ERR EEPROM_NOT_IN_THIS_VERSION"));
                else if (parseCommand(rxLine, command)) executeCommand(command);
                else say(F("ERR BAD_COMMAND"));
            }
            rxLength = 0; rxDiscard = false;
        } else if (!rxDiscard) {
            if (ch == 0 || rxLength >= Config::RxLineSize - 1) {
                rxLength = 0; rxDiscard = true; say(F("ERR LINE_TOO_LONG_OR_NUL"));
            } else rxLine[rxLength++] = ch;
        }
    }
}

void setup() {
    pinMode(Config::BasePwmPin, OUTPUT);
    pinMode(Config::BaseDirectionPin, OUTPUT);
    analogWrite(Config::BasePwmPin, 0);
    digitalWrite(Config::BaseDirectionPin, Config::DirectionHighIsPositive);
    gripServo.attach(Config::GripPin);
    setGrip(90);
    base.zeroTicks = encoderTicks();
    Serial1.begin(Config::BluetoothBaud);
    // Плечо при включении не получает случайного перехода из неизвестной позы.
    // Его позиционные сервы подключаются к импульсам только командой I0.
    say(F("FANUC BT TEST 0.1; ?=status I0=mount A0=stop"));
}

void loop() {
    serviceOutput();
    receiveCommands();
    const uint32_t now = millis();
    switch (action) {
    case Action::CheckArm: checkArmPath(now); break;
    case Action::MoveArm: moveArm(now); break;
    case Action::SettleArm:
        if (static_cast<uint32_t>(now - actionAt) >= Config::ServoSettleMs) completeAction();
        break;
    case Action::TurnBase: turnBase(now); break;
    case Action::Wait:
        if (static_cast<uint32_t>(now - actionAt) >= durationMs) completeAction();
        break;
    case Action::Idle: break;
    }
    serviceOutput();
}
