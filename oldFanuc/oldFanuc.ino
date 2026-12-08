#include <Servo.h>
#include <Encoder.h>
#include "ServoSmooth.h"
int _AvlDFU1 = 0;
int MyX_162689299_1;
int MyY_162689299_1;
int ResX_162689299_1;
int ResY_162689299_1;
int Xpos;
int Ypos;
int Zpos;
int Qpos;
int L3;
int a0;
int a1;
int a2;
int a3;
int dAngSrv1_183282344_3;
int dAngSrv2_183282344_3;
int dAngSrv3_183282344_3;
int Servo1spd_183282344_3;
int Servo2spd_183282344_3;
int Servo3spd_183282344_3;
int dAngSrv1_183282344_2;
int dAngSrv2_183282344_2;
int dAngSrv3_183282344_2;
int Servo1spd_183282344_2;
int Servo2spd_183282344_2;
int Servo3spd_183282344_2;
int dAngSrv1_183282344_1;
int dAngSrv2_183282344_1;
int dAngSrv3_183282344_1;
int Servo1spd_183282344_1;
int Servo2spd_183282344_1;
int Servo3spd_183282344_1;
bool En_124616490_1;
int NewAng_124616490_1;
ServoSmooth servo_124616490_1; // создали объект
long servoTimer_124616490_1;
boolean ServoState_124616490_1;
byte servoNumPin_208590488_1;
bool ServoRun_208590488_1;
int ServoGals_208590488_1;
Servo ServoXX_208590488_1; // Инициализация серво
bool LastSDtch_208590488_1; // Передний фронт переменной выключить
bool LastSAtch_208590488_1; // Передний фронт переменной включить
bool En_136219977_2;
int NewAng_136219977_2;
int ServoSpeed_136219977_2;
bool ServoState_136219977_2;
int MyTime_136219977_2;
ServoSmooth servo_136219977_2(270); // создали объект
long servoTimer_136219977_2;
//boolean ServoState;
bool En_136219977_3;
int NewAng_136219977_3;
int ServoSpeed_136219977_3;
bool ServoState_136219977_3;
int MyTime_136219977_3;
ServoSmooth servo_136219977_3(270); // создали объект
long servoTimer_136219977_3;
//boolean ServoState;
bool En_136219977_4;
int NewAng_136219977_4;
int ServoSpeed_136219977_4;
bool ServoState_136219977_4;
int MyTime_136219977_4;
ServoSmooth servo_136219977_4(270); // создали объект
long servoTimer_136219977_4;
//boolean ServoState;
bool En_102238583_1;
bool Rst_102238583_1;
long Data_102238583_1;
Encoder myEnc_102238583_1(2, 3);
String UartRec = "X120 Y100 Z400 Q170"; //UartRec**
bool EndRec = 0; //EndRec**
int ikp_A = 10; //ikp_A**
int ikp_B = 857; //ikp_B**
int ikp_C = 679; //ikp_C**
int ikp_D = 496; //ikp_D**
int ikp_E = 90; //ikp_E**
int ikp_F = 90; //ikp_F**
bool XnullOK = 0; //XnullOK**
int tp_X = 150; //tp_X**
int tp_Y = 50; //tp_Y**
int tp_Z = 410; //tp_Z**
int tp_Q = 170; //tp_Q**
int B_Curr = 1542; //B_Curr**
int C_Curr = 1512; //C_Curr**
int D_Curr = 602; //D_Curr**
bool OZK_go = 0; //OZK_go**
bool Spd_tic = 0; //Spd_tic**
long EncMem2 = 0; //EncMem2**
long EncMem1 = 0; //EncMem1**
int PosANow = 0; //PosANow**
int EncSpdNow = 0; //EncSpdNow**
int SpeedTarg = 0; //SpeedTarg**
int A_dist = 0; //A_dist**
bool Ago = 0; //Ago**
bool Acceltic = 0; //Acceltic**
int Aaccel = 10; //Aaccel**
int SpdErr = 0; //SpdErr**
int Speed = 0; //Speed**
int SpdErrOld = 0; //SpdErrOld**
bool Park = 0; //Park**
int B_old; //B_old**
int C_old; //C_old**
int D_old; //D_old**
int _gtv10; //A_old*
bool B_max; //B_max**
bool C_max; //C_max**
bool D_max; //D_max**
int B_spd = 20; //B_spd**
int C_spd = 20; //C_spd**
int D_spd = 20; //D_spd**
bool B_stat = 0; //B_stat**
bool C_stat = 0; //C_stat**
bool D_stat = 0; //D_stat**
int B_time = 0; //B_time**
int C_time = 0; //C_time**
int D_time = 0; //D_time**
int mem_T = 4; //mem_T**
int mem_G = 90; //mem_G**
bool PosOK = 0; //PosOK**
int _convertStringToNamberOutput_13 = 0;
float _strFunabs5 = 0.00;
int _FSFS2IO = 0;
bool _FSFS2CO = 0;
float _strFunabs12 = 0.00;
String _GSFS4 = "0";
int _convertStringToNamberOutput_1 = 0;
bool RtrigRun = 0;
bool _trgrt1I = 0;
bool _tim6I = 0;
bool _tim6O = 0;
unsigned long _tim6P = 0UL;
bool _tim3I = 0;
bool _tim3O = 0;
unsigned long _tim3P = 0UL;
bool FTrig_2_Out = 0;
bool FTrig_2_OldStat = 0;
bool _FSFS1CO = 0;
bool _tim8I = 0;
bool _tim8O = 0;
unsigned long _tim8P = 0UL;
int _FSFS7IO = 0;
bool _FSFS7CO = 0;
bool _tim2I = 0;
bool _tim2O = 0;
unsigned long _tim2P = 0UL;
int _swi1;
float _strFunabs13 = 0.00;
String _GSFS9 = "0";
float _strFunabs10 = 0.00;
int _convertStringToNamberOutput_3 = 0;
int _FSFS8IO = 0;
bool _FSFS8CO = 0;
bool _tim4I = 0;
bool _tim4O = 0;
unsigned long _tim4P = 0UL;
int _Terminal_120850122;
String _GSFS3 = "0";
bool _tim1I = 0;
bool _tim1O = 0;
unsigned long _tim1P = 0UL;
bool _tim9I = 0;
bool _tim9O = 0;
unsigned long _tim9P = 0UL;
int _FSFS6IO = 0;
bool _FSFS6CO = 0;
bool _tim7I = 0;
bool _tim7O = 0;
unsigned long _tim7P = 0UL;
bool _stou2 = 0;
bool _changeNumber2_Out = 0;
int _changeNumber2_OLV;
int _convertStringToNamberOutput_7 = 0;
float _strFunabs9 = 0.00;
String _GSFS6 = "0";
float _strFunabs3 = 0.00;
int _convertStringToNamberOutput_4 = 0;
int _FSFS4IO = 0;
bool _FSFS4CO = 0;
int _Terminal_119185597;
float _strFunabs4 = 0.00;
int _convertStringToNamberOutput_2 = 0;
String _GSFS1 = "0";
float _strFunabs2 = 0.00;
String _GSFS7 = "0";
int _convertStringToNamberOutput_5 = 0;
int _Terminal_117521072;
int _FSFS3IO = 0;
bool _FSFS3CO = 0;
bool _gen2I = 0;
bool _gen2O = 0;
unsigned long _gen2P = 0UL;
int _swi2;
String _GSFS5 = "0";
bool _trgr2 = 0;
float _strFunabs8 = 0.00;
int _FSFS10IO = 0;
bool _FSFS10CO = 0;
float _strFunabs11 = 0.00;
float _strFunabs1 = 0.00;
String _GSFS2 = "0";
float _strFunabs6 = 0.00;
float _strFunsq2 = 0.00;
int _convertStringToNamberOutput_6 = 0;
int _FSFS5IO = 0;
bool _FSFS5CO = 0;
String _RVFU2Data;
bool _RVFU2Reset = 1;
bool _tim5I = 0;
bool _tim5O = 0;
unsigned long _tim5P = 0UL;
bool _trgrt2 = 0;
bool _trgrt2I = 0;
bool _stou3 = 0;
String _tempVariable_String;
int _tempVariable_int;
void setup()
{
    pinMode(20, INPUT);
    pinMode(15, OUTPUT);
    digitalWrite(15, 0);
    pinMode(16, OUTPUT);
    digitalWrite(16, 0);
    pinMode(10, OUTPUT);
    digitalWrite(10, 0);
    _startUart1();
    servo_124616490_1.attach(7, 60); // пин и  стартовый угол градусов
    servo_124616490_1.smoothStart(); // "плавно" движемся к нему
    servo_124616490_1.setSpeed(140);
    servo_124616490_1.setAccel(0.5);
    servo_136219977_2.attach(9, 215); // пин и  стартовый угол градусов
    servo_136219977_2.smoothStart(); // "плавно" движемся к нему
    servo_136219977_2.setSpeed(ServoSpeed_136219977_2);
    servo_136219977_2.setAccel(0.3);
    servo_136219977_3.attach(14, 160); // пин и  стартовый угол градусов
    servo_136219977_3.smoothStart(); // "плавно" движемся к нему
    servo_136219977_3.setSpeed(ServoSpeed_136219977_3);
    servo_136219977_3.setAccel(0.3);
    servo_136219977_4.attach(6, 30); // пин и  стартовый угол градусов
    servo_136219977_4.smoothStart(); // "плавно" движемся к нему
    servo_136219977_4.setSpeed(ServoSpeed_136219977_4);
    servo_136219977_4.setAccel(0.3);
}
void loop()
{
    if (_AvlDFU1)
    {
        _AvlDFU1=0;
    }
     else
    {
        if (Serial1.available()) 
        {
            _AvlDFU1=1;
            _readByteFromUART((Serial1.read()),1);
        }
    }
    //Плата:1
    if (EndRec)
    {
        if(!_RVFU2Reset)
        {
            _RVFU2Data = String("");
            _RVFU2Reset =1;
        }
    }
     else 
    {
        _RVFU2Reset =0;
    }
    if(_AvlDFU1) 
    {
        _tim9O = 1;
        _tim9I = 1;
    }
     else 
    {
         if(_tim9I) 
        {
            _tim9I = 0;
            _tim9P = millis();
        }
         else 
        {
             if (_tim9O) 
            {
                if (_isTimer(_tim9P, 20)) _tim9O = 0;
            }
        }
    }
    FTrig_2_Out = 0;
    if ((!(_tim9O))&&(FTrig_2_OldStat))
    {
        FTrig_2_Out = 1;
    }
    FTrig_2_OldStat = _tim9O;
    EndRec = FTrig_2_Out;
    UartRec = _RVFU2Data;
    if (((!(EndRec)) && (PosOK)))
    {
         if (_tim7I) 
        {
             if (_isTimer(_tim7P, 8000)) 
            {
                _tim7O = 1;
            }
        }
         else 
        {
            _tim7I =1;
            _tim7P = millis();
        }
    }
     else 
    {
        _tim7O = 0;
        _tim7I = 0;
    }
    if (_tim7O) 
    {
         if (_trgrt2I) 
        {
             _trgrt2 = 0;
        }
         else 
        {
            _trgrt2 = 1;
            _trgrt2I = 1;
        }
    }
     else 
    {
        _trgrt2 = 0;
        _trgrt2I = 0;
    }
    ;
    Park = _trgrt2;
    //Плата:2
//Наименование:Считывание команд
    if (EndRec == 1) 
    {
        _FSFS10IO = ((UartRec).indexOf(String("X")));
        _FSFS10CO = _FSFS10IO >-1 ;
        _GSFS9 = (UartRec).substring(((_FSFS10IO)+(1)));
        _tempVariable_String = _GSFS9;
        _convertStringToNamberOutput_13 = strtol(_tempVariable_String.c_str(),NULL,10);
        if (_FSFS10CO) 
        {
            tp_X = _convertStringToNamberOutput_13;
        }
        _FSFS2IO = ((UartRec).indexOf(String("Y")));
        _FSFS2CO = _FSFS2IO >-1 ;
        _GSFS6 = (UartRec).substring(((_FSFS2IO)+(1)));
        _tempVariable_String = _GSFS6;
        _convertStringToNamberOutput_3 = strtol(_tempVariable_String.c_str(),NULL,10);
        if (_FSFS2CO) 
        {
            tp_Y = _convertStringToNamberOutput_3;
        }
        _FSFS8IO = ((UartRec).indexOf(String("Z")));
        _FSFS8CO = _FSFS8IO >-1 ;
        _GSFS7 = (UartRec).substring(((_FSFS8IO)+(1)));
        _tempVariable_String = _GSFS7;
        _convertStringToNamberOutput_4 = strtol(_tempVariable_String.c_str(),NULL,10);
        if (_FSFS8CO) 
        {
            tp_Z = _convertStringToNamberOutput_4;
        }
        _FSFS4IO = ((UartRec).indexOf(String("Q")));
        _FSFS4CO = _FSFS4IO >-1 ;
        _GSFS2 = (UartRec).substring(((_FSFS4IO)+(1)));
        _tempVariable_String = _GSFS2;
        _convertStringToNamberOutput_5 = strtol(_tempVariable_String.c_str(),NULL,10);
        if (_FSFS4CO) 
        {
            tp_Q = _convertStringToNamberOutput_5;
        }
        _FSFS3IO = ((UartRec).indexOf(String("E")));
        _FSFS3CO = _FSFS3IO >-1 ;
        _GSFS4 = (UartRec).substring(((_FSFS3IO)+(1)));
        _tempVariable_String = _GSFS4;
        _convertStringToNamberOutput_6 = strtol(_tempVariable_String.c_str(),NULL,10);
        if (_FSFS3CO) 
        {
            ikp_E = _convertStringToNamberOutput_6;
        }
        _FSFS5IO = ((UartRec).indexOf(String("F")));
        _FSFS5CO = _FSFS5IO >-1 ;
        _GSFS3 = (UartRec).substring(((_FSFS5IO)+(1)));
        _tempVariable_String = _GSFS3;
        _convertStringToNamberOutput_1 = strtol(_tempVariable_String.c_str(),NULL,10);
        if (_FSFS5CO) 
        {
            ikp_F = _convertStringToNamberOutput_1;
        }
        _FSFS1CO = ((UartRec).indexOf(String("P")))>-1;
        Park = _FSFS1CO;
        _FSFS6IO = ((UartRec).indexOf(String("T")));
        _FSFS6CO = _FSFS6IO >-1 ;
        _GSFS5 = (UartRec).substring(((_FSFS6IO)+(1)));
        _tempVariable_String = _GSFS5;
        _convertStringToNamberOutput_2 = strtol(_tempVariable_String.c_str(),NULL,10);
        if (_FSFS6CO) 
        {
            mem_T = _convertStringToNamberOutput_2;
        }
        _FSFS7IO = ((UartRec).indexOf(String("G")));
        _FSFS7CO = _FSFS7IO >-1 ;
        _GSFS1 = (UartRec).substring(((_FSFS7IO)+(1)));
        _tempVariable_String = _GSFS1;
        _convertStringToNamberOutput_7 = strtol(_tempVariable_String.c_str(),NULL,10);
        if (_FSFS7CO) 
        {
            mem_G = _convertStringToNamberOutput_7;
        }
    }
    //Плата:3
//Наименование:Парковка в безобасное свёрнутое состояние
    if (Park == 1) 
    {
        MyX_162689299_1 = tp_X;
        MyY_162689299_1 = tp_Y;
        long Prod = sqrt(sq((long)MyX_162689299_1)+sq((long)MyY_162689299_1));
        ResY_162689299_1 = MyY_162689299_1 * ((float)155 /Prod);
        ResX_162689299_1 = MyX_162689299_1 * ((float)155 /Prod);
        tp_Y = ResY_162689299_1;
        tp_X = ResX_162689299_1;
        tp_Z = 410;
        tp_Q = 170;
        ikp_E = 90;
        ikp_F = 90;
        mem_G = 90;
        Park = 0;
        EndRec = 1;
    }
    //Плата:4
    if (XnullOK)
    {
         if (_tim1I) 
        {
             if (_isTimer(_tim1P, 3000)) 
            {
                _tim1O = 1;
            }
        }
         else 
        {
            _tim1I =1;
            _tim1P = millis();
        }
    }
     else 
    {
        _tim1O = 0;
        _tim1I = 0;
    }
    OZK_go = ((_tim1O) && (EndRec));
    //Плата:5
//Наименование:Решение обратной задачи кинематики
    if (OZK_go == 1) 
    {
        _gtv10 = ikp_A;
        B_old = ikp_B;
        C_old = ikp_C;
        D_old = ikp_D;
        Xpos = tp_X;
        Ypos = tp_Y;
        Zpos = tp_Z;
        Qpos = tp_Q;
        L3 = 120;
        int Xp = constrain(Xpos, -(520), 520);
        int Yp = constrain(Ypos, -(520), 520);
        int Zp = Zpos - 290; // скорректированная координата Z  mm
        int Qp = constrain(Qpos, -45,220);
        //a0 = round(atan2(Yp, Xp)*57.3); // Угол поворота 0-й оси относительно выбранного вами 0 ° начала координат в плоскости XY
        a0 = constrain(round(atan2(Yp, Xp)*57.3), 2, 340); // Угол поворота 0-й оси с ограничениями!
        // В резульате этого поворота попадаем в основную рабочую плоскость
// Основная плоскость - в которой происходит движение звеньев 189, 242, L3.
        int Xt = constrain(round(sqrt(square(Xp) + square(Yp))), 160, 520); // Координата X целевой  точки в основной плоскости движения звеньев 189, 242 и L3
        int dX = round(L3*sin(Qp/57.3)); // Корректировка X на ориентацию 3-го звена (L3)
        int dY = round(L3*cos(Qp/57.3)); // Корректировка Y на ориентацию 3-го звена (L3)
        int Xn = Xt - dX; // Позиция X в основной плоскости, куда должен попасть шарнир 3-го звена
        int Yn = Zp + dY; // Позиция Y в основной плоскости, куда должен попасть шарнир 3-го звена
        //int d = round(sqrt(square(Xn) + square(Yn))); // Длина отрезка между 1-м и 3-м  шарнирами
        int d = constrain(round(sqrt(square(Xn) + square(Yn))), 140, 410); // Длина отрезка с ограничениями!
//TL = d;
        float q1 = atan2(Yn, Xn)*57.3; // Вспомогательный угол 1
//TF = q1;
        float sq2 = (float)(square(d) + square(189) - square(242)) / ((long) 189 * d * 2);
        float q2 = acos(sq2)*57.3;
        float sq3 = (float)(square(189) + square(242) - square(d)) / ((long) 189 * 242 * 2);
        float q3 = acos(sq3)*57.3;
        float a1t = constrain((180 - (q1 + q2)), 70, 179); // Угол поворота  1-й оси относительно горизонтали с ограничениями.
        float a2t = (float)180 - q3; // Угол поворота сервомотора 2-й оси относительно 1-й в градусах
        a3 = round((90 +(q2 + q3 + q1) - Qp)*10); //Угол поворота L3, относительно 242 в десятых градуса!!!
        int Lac = round(sqrt(square(189) + square(91) -(long) 2 * 189 * 91 * cos(a2t/57.3)));
        float cAb = acos((square(189) + square(Lac) - square(91)) / ((long) 2 * 189 * Lac))*57.3;
        float eAc = a1t - cAb;
        float Lce = sqrt(square(20) + square(Lac) - (long)2 * 20 * Lac * cos(eAc/57.3));
        float cEa = acos((square(Lce) + square(20) - square(Lac)) / ((long) 2 * Lce * 20)) * 57.3;
        float dEc = acos((square(Lce) + square(76) - square(189)) / ((long) 2 * Lce * 76)) * 57.3;
        a1 = round(a1t * 10); //Угол поворота  1-й оси в десятых градуса
        a2 = round(constrain(((float)180 - dEc - cEa), -60, 110)*10); //Угол поворота нижнего рычага 242 в 10-х градуса ограничениями!
        ikp_D = a3;
        ikp_C = a2;
        ikp_B = a1;
        ikp_A = a0;
    }
    //Плата:6
    if (OZK_go == 1) 
    {
        _strFunabs13 = abs(ikp_B);
        _strFunabs8 = abs(B_old);
        _strFunabs9 = abs((_strFunabs13)-(_strFunabs8));
        _strFunabs10 = abs(ikp_C);
        _strFunabs11 = abs(C_old);
        _strFunabs2 = abs((_strFunabs10)-(_strFunabs11));
        _strFunabs3 = abs(ikp_D);
        _strFunabs12 = abs(D_old);
        _strFunabs1 = abs((_strFunabs3)-(_strFunabs12));
        D_max = ((!(((_strFunabs9)+(5)) >= ((_strFunabs1)+(3)))) && (!(((_strFunabs2)+(4)) >= ((_strFunabs1)+(3)))));
        B_max = ((((_strFunabs9)+(5)) >= ((_strFunabs2)+(4))) && (((_strFunabs9)+(5)) >= ((_strFunabs1)+(3))));
        _Terminal_120850122 = (_strFunabs1)+(3);
        C_max = ((!(((_strFunabs9)+(5)) >= ((_strFunabs2)+(4)))) && (((_strFunabs2)+(4)) >= ((_strFunabs1)+(3))));
        _Terminal_119185597 = (_strFunabs2)+(4);
        _Terminal_117521072 = (_strFunabs9)+(5);
    }
    //Плата:7
    if (B_max == 1) 
    {
        dAngSrv1_183282344_3 = _Terminal_117521072;
        dAngSrv2_183282344_3 = _Terminal_119185597;
        dAngSrv3_183282344_3 = _Terminal_120850122;
        Servo2spd_183282344_3 = (constrain(((40)*((float)(dAngSrv2_183282344_3)/(dAngSrv1_183282344_3))), (10), (40)));
        Servo3spd_183282344_3 = (constrain(((40)*((float)(dAngSrv3_183282344_3)/(dAngSrv1_183282344_3))), (10), (40)));
        Servo1spd_183282344_3 = 40;
        D_spd = Servo3spd_183282344_3;
        C_spd = Servo2spd_183282344_3;
        B_spd = Servo1spd_183282344_3;
        B_max = 0;
    }
    //Плата:8
    if (C_max == 1) 
    {
        dAngSrv1_183282344_2 = _Terminal_119185597;
        dAngSrv2_183282344_2 = _Terminal_117521072;
        dAngSrv3_183282344_2 = _Terminal_120850122;
        Servo2spd_183282344_2 = (constrain(((40)*((float)(dAngSrv2_183282344_2)/(dAngSrv1_183282344_2))), (10), (40)));
        Servo3spd_183282344_2 = (constrain(((40)*((float)(dAngSrv3_183282344_2)/(dAngSrv1_183282344_2))), (10), (40)));
        Servo1spd_183282344_2 = 40;
        D_spd = Servo3spd_183282344_2;
        B_spd = Servo2spd_183282344_2;
        C_spd = Servo1spd_183282344_2;
        C_max = 0;
    }
    //Плата:9
    if (D_max == 1) 
    {
        dAngSrv1_183282344_1 = _Terminal_120850122;
        dAngSrv2_183282344_1 = _Terminal_117521072;
        dAngSrv3_183282344_1 = _Terminal_119185597;
        Servo2spd_183282344_1 = (constrain(((60)*((float)(dAngSrv2_183282344_1)/(dAngSrv1_183282344_1))), (10), (60)));
        Servo3spd_183282344_1 = (constrain(((60)*((float)(dAngSrv3_183282344_1)/(dAngSrv1_183282344_1))), (10), (60)));
        Servo1spd_183282344_1 = 60;
        C_spd = (constrain((Servo3spd_183282344_1), (10), (40)));
        B_spd = (constrain((Servo2spd_183282344_1), (10), (40)));
        D_spd = Servo1spd_183282344_1;
        D_max = 0;
    }
    //Плата:10
    if (EndRec == 1) 
    {
        B_Curr = (2380)-(((7)*((ikp_B)-(340)))/(10));
        C_Curr = (2380)-(((7)*((ikp_C)+(560)))/(10));
        D_Curr = (500)+(((7)*((ikp_D)-(350)))/(10));
    }
    //Плата:11
    if (XnullOK == 1) 
    {
        if(EndRec) 
        {
            _tim3O = 1;
            _tim3I = 1;
        }
         else 
        {
             if(_tim3I) 
            {
                _tim3I = 0;
                _tim3P = millis();
            }
             else 
            {
                 if (_tim3O) 
                {
                    if (_isTimer(_tim3P, 7000)) _tim3O = 0;
                }
            }
        }
        En_136219977_4 = _tim3O;
        NewAng_136219977_4 = D_Curr;
        ServoSpeed_136219977_4 = D_spd;
        ServoState_136219977_4 = servo_136219977_4.tick(); // здесь происходит движение серво по встроенному таймеру!
        if(En_136219977_4)
        {
            if (millis() - servoTimer_136219977_4 >= 20) 
            {
                servo_136219977_4.setSpeed(ServoSpeed_136219977_4);
                servoTimer_136219977_4 = millis();
                servo_136219977_4.start();
                servo_136219977_4.setTarget(NewAng_136219977_4);
                int CurrPos = servo_136219977_4.getCurrent();
                MyTime_136219977_4 = abs(NewAng_136219977_4 - CurrPos)/(ServoSpeed_136219977_4);
            }
        }
        else
        {
            servo_136219977_4.stop();
        }
        D_time = MyTime_136219977_4;
        D_stat = ServoState_136219977_4;
        En_136219977_3 = _tim3O;
        NewAng_136219977_3 = C_Curr;
        ServoSpeed_136219977_3 = C_spd;
        ServoState_136219977_3 = servo_136219977_3.tick(); // здесь происходит движение серво по встроенному таймеру!
        if(En_136219977_3)
        {
            if (millis() - servoTimer_136219977_3 >= 20) 
            {
                servo_136219977_3.setSpeed(ServoSpeed_136219977_3);
                servoTimer_136219977_3 = millis();
                servo_136219977_3.start();
                servo_136219977_3.setTarget(NewAng_136219977_3);
                int CurrPos = servo_136219977_3.getCurrent();
                MyTime_136219977_3 = abs(NewAng_136219977_3 - CurrPos)/(ServoSpeed_136219977_3);
            }
        }
        else
        {
            servo_136219977_3.stop();
        }
        C_time = MyTime_136219977_3;
        C_stat = ServoState_136219977_3;
        En_136219977_2 = _tim3O;
        NewAng_136219977_2 = B_Curr;
        ServoSpeed_136219977_2 = B_spd;
        ServoState_136219977_2 = servo_136219977_2.tick(); // здесь происходит движение серво по встроенному таймеру!
        if(En_136219977_2)
        {
            if (millis() - servoTimer_136219977_2 >= 20) 
            {
                servo_136219977_2.setSpeed(ServoSpeed_136219977_2);
                servoTimer_136219977_2 = millis();
                servo_136219977_2.start();
                servo_136219977_2.setTarget(NewAng_136219977_2);
                int CurrPos = servo_136219977_2.getCurrent();
                MyTime_136219977_2 = abs(NewAng_136219977_2 - CurrPos)/(ServoSpeed_136219977_2);
            }
        }
        else
        {
            servo_136219977_2.stop();
        }
        B_time = MyTime_136219977_2;
        B_stat = ServoState_136219977_2;
        if (_changeNumber2_Out) 
        {
            _changeNumber2_Out = 0;
        }
         else 
        {
            _tempVariable_int = ikp_E;
            if (_tempVariable_int != _changeNumber2_OLV) 
            {
                _changeNumber2_OLV = _tempVariable_int;
                _changeNumber2_Out = 1;
            }
        }
        if(_changeNumber2_Out) 
        {
            _tim8O = 1;
            _tim8I = 1;
        }
         else 
        {
             if(_tim8I) 
            {
                _tim8I = 0;
                _tim8P = millis();
            }
             else 
            {
                 if (_tim8O) 
                {
                    if (_isTimer(_tim8P, 2000)) _tim8O = 0;
                }
            }
        }
        En_124616490_1 = _tim8O;
        NewAng_124616490_1 = ikp_E;
        ServoState_124616490_1 = servo_124616490_1.tick(); // здесь происходит движение серво по встроенному таймеру!
        if(En_124616490_1)
        {
            if (millis() - servoTimer_124616490_1 >= 20) 
            {
                servoTimer_124616490_1 = millis();
                servo_124616490_1.start();
                servo_124616490_1.setTargetDeg(NewAng_124616490_1);
            }
        }
        else
        {
            servo_124616490_1.stop();
        }
        if(EndRec) 
        {
            _tim5O = 1;
            _tim5I = 1;
        }
         else 
        {
             if(_tim5I) 
            {
                _tim5I = 0;
                _tim5P = millis();
            }
             else 
            {
                 if (_tim5O) 
                {
                    if (_isTimer(_tim5P, 400)) _tim5O = 0;
                }
            }
        }
        servoNumPin_208590488_1 = 8;
        ServoRun_208590488_1 = ((_tim5O) && ((ikp_F) != (90)));
        ServoGals_208590488_1 = ikp_F;
        if(ServoRun_208590488_1 && !LastSAtch_208590488_1)
        	
        {
            	ServoXX_208590488_1.attach(servoNumPin_208590488_1);
            	
        }
        LastSAtch_208590488_1 = ServoRun_208590488_1;
        if (ServoRun_208590488_1) 
        {
            ServoXX_208590488_1.write (ServoGals_208590488_1);
            delay (2);
        }
        if(!ServoRun_208590488_1 && !LastSDtch_208590488_1)
        	
        {
            	ServoXX_208590488_1.detach();
            	
        }
        LastSDtch_208590488_1 = ServoRun_208590488_1;
    }
    //Плата:12
    if (!(Spd_tic))
    {
         if (_tim4I) 
        {
             if (_isTimer(_tim4P, 20)) 
            {
                _tim4O = 1;
            }
        }
         else 
        {
            _tim4I =1;
            _tim4P = millis();
        }
    }
     else 
    {
        _tim4O = 0;
        _tim4I = 0;
    }
    if (_tim4O) 
    {
        EncMem2 = EncMem1;
    }
    Spd_tic = _tim4O;
    //Плата:13
    if ((digitalRead (20))) 
    {
         if (_trgrt1I) 
        {
             RtrigRun = 0;
        }
         else 
        {
            RtrigRun = 1;
            _trgrt1I = 1;
        }
    }
     else 
    {
        RtrigRun = 0;
        _trgrt1I = 0;
    }
    ;
    En_102238583_1 = 1;
    Rst_102238583_1 = RtrigRun;
    if(En_102238583_1) 
    {
        Data_102238583_1 = myEnc_102238583_1.read();
        if (Rst_102238583_1) 
        {
            myEnc_102238583_1.write(0);
        }
    }
    if (Spd_tic) 
    {
        EncMem1 = Data_102238583_1;
    }
    PosANow = (Data_102238583_1)/(17.9);
    _strFunabs4 = abs((EncMem2)-(EncMem1));
    if (Spd_tic) 
    {
        EncSpdNow = _strFunabs4;
    }
    //Плата:14
    if (XnullOK == 0) 
    {
        if(0) _trgr2 = 0;
        if((digitalRead (20))) _trgr2 = 1;
        if (_trgr2) 
        {
            ikp_A = 5;
        }
        XnullOK = _trgr2;
        digitalWrite(15, !(XnullOK));
        if(!(XnullOK))
        {
            _swi1=7;
        }
        else
        {
            _swi1=0;
        }
        SpeedTarg = _swi1;
    }
    //Плата:15
    if (XnullOK == 1) 
    {
        _strFunabs5 = abs((ikp_A)-(PosANow));
        if (!((_strFunabs5) > (0))) 
        {
            SpeedTarg = 0;
        }
        Ago = (_strFunabs5) > (0);
        A_dist = _strFunabs5;
    }
    //Плата:16
    if (Ago == 1) 
    {
        if (!(Acceltic))
        {
             if (_tim6I) 
            {
                 if (_isTimer(_tim6P, (1000)/(Aaccel))) 
                {
                    _tim6O = 1;
                }
            }
             else 
            {
                _tim6I =1;
                _tim6P = millis();
            }
        }
         else 
        {
            _tim6O = 0;
            _tim6I = 0;
        }
        Acceltic = _tim6O;
        _strFunsq2 = sq(SpeedTarg);
        if(((_strFunsq2)/((Aaccel)*(2))) < (A_dist))
        {
            _swi2=1;
        }
        else
        {
            _swi2=-2;
        }
        if (Acceltic) 
        {
            SpeedTarg = (constrain(((SpeedTarg)+(_swi2)), (3), (35)));
        }
    }
    //Плата:17
    if (Spd_tic) 
    {
        SpdErrOld = SpdErr;
    }
    SpdErr = (SpeedTarg)-(EncSpdNow);
    analogWrite(5, (constrain(((((SpeedTarg)*(6))+((SpdErr)*(4)))+(SpdErrOld)), (0), (255))));
    Speed = (constrain(((((SpeedTarg)*(6))+((SpdErr)*(4)))+(SpdErrOld)), (0), (255)));
    if (XnullOK) 
    {
        digitalWrite(15, (ikp_A) < (PosANow));
    }
    //Плата:18
    digitalWrite(16, ((mem_G)-(90)) >= (0));
    _strFunabs6 = abs((mem_G)-(90));
    if ((0) != (_strFunabs6)) 
    {
        if (! _gen2I) 
        {
            _gen2I = 1;
            _gen2O = 1;
            _gen2P =  millis();
        }
    }
     else 
    {
        _gen2I = 0 ;
        _gen2O= 0;
    }
     if (_gen2I) 
    {
         if (_gen2O) 
        {
             if (_isTimer(_gen2P , _strFunabs6)) 
            {
                 _gen2P = millis();
                _gen2O = 0;
            }
        }
         else  
        {
             if (_isTimer(_gen2P , 20)) 
            {
                  _gen2P = millis();
                _gen2O = 1;
            }
        }
    }
    digitalWrite(10, _gen2O);
    //Плата:19
    PosOK = (((B_time) <= (mem_T)) && ((C_time) <= (mem_T)) && ((D_time) <= (mem_T)) && ((A_dist) <= (mem_T)) && (!(EndRec)));
    //Плата:20
    if (EndRec)
    {
        if (!_stou3)
        {
            Serial1.println(UartRec);
            _stou3=1;
        }
    }
     else 
    {
        _stou3=0;
    }
    if (!(EndRec))
    {
         if (_tim2I) 
        {
             if (_isTimer(_tim2P, 6000)) 
            {
                _tim2O = 1;
            }
        }
         else 
        {
            _tim2I =1;
            _tim2P = millis();
        }
    }
     else 
    {
        _tim2O = 0;
        _tim2I = 0;
    }
    if (((_tim2O) || (PosOK)))
    {
        if (!_stou2)
        {
            Serial1.println(((String("# A: ")) + ((String(ikp_A, DEC))) + (String("  B: ")) + ((String(ikp_B, DEC))) + (String("  C: ")) + ((String(ikp_C, DEC))) + (String("  G: ")) + ((String(ikp_D, DEC)))));
            _stou2=1;
        }
    }
     else 
    {
        _stou2=0;
    }
}
bool _isTimer(unsigned long startTime, unsigned long period)
{
    unsigned long currentTime;
    currentTime = millis();
    if (currentTime>= startTime) 
    {
        return (currentTime>=(startTime + period));
    }
     else 
    {
        return (currentTime >=(4294967295-startTime+period));
    }
}
void _readByteFromUART(byte data,int port)
{
    if (port==1)
    {
        _RVFU2Data += char(data);
    }
}
void _startUart1()
{
    int code= 6;
    Serial1.begin(9600, (_serialModeFromInt(code)));
}
int  _serialModeFromInt(int code)
{
    switch (code) 
    {
        case 0x00: return SERIAL_5N1;
        break;
        case 0x02: return SERIAL_6N1;
        break;
        case 0x04: return SERIAL_7N1;
        break;
        case 0x06: return SERIAL_8N1;
        break;
        case 0x08: return SERIAL_5N2;
        break;
        case 0x0A: return SERIAL_6N2;
        break;
        case 0x0C: return SERIAL_7N2 ;
        break;
        case 0x0E: return SERIAL_8N2;
        break;
        case 0x20: return SERIAL_5E1;
        break;
        case 0x22: return SERIAL_6E1;
        break;
        case 0x24: return SERIAL_7E1 ;
        break;
        case 0x26: return SERIAL_8E1;
        break;
        case 0x28: return SERIAL_5E2 ;
        break;
        case 0x2A: return SERIAL_6E2;
        break;
        case 0x2C: return SERIAL_7E2;
        break;
        case 0x2E: return SERIAL_8E2;
        break;
        case 0x30: return SERIAL_5O1;
        break;
        case 0x32: return SERIAL_6O1;
        break;
        case 0x34: return SERIAL_7O1;
        break;
        case 0x36: return SERIAL_8O1;
        break;
        case 0x38: return SERIAL_5O2;
        break;
        case 0x3A: return SERIAL_6O2 ;
        break;
        case 0x3C: return SERIAL_7O2;
        break;
        case 0x3E: return SERIAL_8O2;
        break;
    }
    return SERIAL_8N1;
}
