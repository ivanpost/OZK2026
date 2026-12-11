#pragma once
#include <stdint.h>

// Все настройки, которые обычно меняют при сборке, находятся здесь.
// Первая версия: только Bluetooth/Serial1. Камера и EEPROM не используются.
namespace Config {
constexpr uint32_t BluetoothBaud = 9600;
constexpr uint8_t ShoulderPin = 9;   // Серво с осью O.
constexpr uint8_t DrivePin = 14;     // Серво с осью P; 14 = MISO, не A0.
constexpr uint8_t GripPin = 8;       // SG90R постоянного вращения.
constexpr uint8_t BasePwmPin = 5;
constexpr uint8_t BaseDirectionPin = 15;
constexpr uint8_t EncoderPinA = 2, EncoderPinB = 3;

// Геометрия, мм. O находится на 10 мм впереди оси вращения основания.
constexpr float ShoulderLength = 189.0f, ForearmLength = 204.0f;
constexpr float RearLeverLength = 91.0f, DriveLeverLength = 89.0f;
constexpr float DriveRodLength = 189.0f, MotorSpacing = 20.0f;
constexpr float ForearmBendDeg = 176.0f;
constexpr float ShoulderRadius = 10.0f, ShoulderHeight = 173.0f;
constexpr float ToolForward = 38.0f; // Уточнить прямым размером G -> ось захвата.
constexpr float ToolDown = 67.0f;

// Установка рычагов командой I0: обе сервы получают среднее положение.
// При этом OA ставят вертикально вверх, PD — горизонтально назад.
constexpr float MountShoulderJointDeg = 90.0f;
constexpr float MountDriveJointDeg = 180.0f;
constexpr float MountServoDeg = 90.0f;
constexpr float ShoulderSign = 1.0f, DriveSign = 1.0f; // При необходимости -1.
constexpr float ShoulderTrimDeg = 0.0f, DriveTrimDeg = 0.0f;
constexpr float ServoTravelDeg = 180.0f;
constexpr int ServoMinUs = 500, ServoMaxUs = 2500;
// Программный запас до краёв хода. Это не измеренные пределы механики.
constexpr float ServoCommandMinDeg = 10.0f, ServoCommandMaxDeg = 170.0f;
constexpr float ServoMaxRateDegPerSec = 40.0f;
constexpr uint16_t ServoPeriodMs = 20, ServoSettleMs = 250;
constexpr uint8_t PathSamples = 32;
constexpr float DefaultArmSpeedMmPerSec = 20.0f;
constexpr float MaxArmSpeedMmPerSec = 80.0f;
constexpr float MinRadius = 80.0f, MaxRadius = 440.0f;
constexpr float MinHeight = 0.0f, MaxHeight = 400.0f;

// Основание: исходный коэффициент из oldFanuc, проверить на реальном обороте.
constexpr float EncoderTicksPerDegree = 17.9f;
constexpr int8_t EncoderSign = 1;
constexpr bool DirectionHighIsPositive = false; // Так было в старом скетче.
constexpr uint16_t BasePeriodMs = 20, BaseSettleMs = 200;
constexpr float DefaultBaseSpeedDegPerSec = 20.0f, MaxBaseSpeedDegPerSec = 60.0f;
constexpr float BaseAccelDegPerSec2 = 30.0f;
constexpr float BaseToleranceDeg = 0.15f, BaseStopSpeedDegPerSec = 0.8f;
constexpr float BasePathMarginDeg = 5.0f; // Выход за сектор начала/цели: ошибка направления или перебег.
// Простой регулятор скорости: упреждение + P + небольшой интегратор.
// Это начальные коэффициенты для стенда, не проверенная настройка мотора.
constexpr float BaseFeedForward = 2.15f, BaseSpeedKp = 1.43f, BaseSpeedKi = 8.0f;
constexpr float BaseIntegralLimit = 80.0f;
constexpr uint8_t BaseMaxPwm = 140, StallCheckPwm = 40;
constexpr uint16_t BaseStallMs = 3000;

// Сохраняем ту же шкалу Servo.write(), что использовалась для захвата раньше.
constexpr int GripNeutral = 90, GripTrimDeg = 0;
constexpr uint8_t RxLineSize = 32, TxBufferSize = 192;
}
