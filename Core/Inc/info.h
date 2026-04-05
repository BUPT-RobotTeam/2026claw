//
// Created by zzj60 on 2026/3/29.
//

#ifndef TEST_INFO_H
#define TEST_INFO_H

//电机采用单路ttl串口通讯,波特率已设置为115200,数据位8,停止位1,校验位NONE

typedef  enum        //舵机中对应的寄存器地址编号
{
    Model_number = 0,     //电机型号
    ID = 7,               //设备ID
    Operating_mode = 11,  //工作模式,控制夹爪时只能采用电流模式
    Protocol_type = 13,   //通讯协议
    Current_limit = 38,   //电流输出上限
    Torque_enable = 64,   //力矩输出激活
    LED = 65,             //led指示灯打开
    Velocity_I = 76,      //角度环积分增益
    Velocity_P = 78,      //角度环倍率增益
    Position_D = 80,      //位置环微分增益
    Position_I = 82,      //位置环积分增益
    Position_P = 84,      //位置环倍率增益
    Goal_PWM = 100,       //PWM模式下PWM的输出大小
    Goal_current = 102    //电流模式下,输出的电流大小

} Control_table;

typedef  enum       //舵机中对应寄存器中要填入的数据,各个控制项的参数
{
    //ID_decimal = 0x02,              //设备ID为2
    Operating_mode_decimal = 0x00,  //将工作模式设置为电流模式
    Protocol_type_decimal = 0x02,   //将通讯协议设置为protocol2.0
    // Current_limit_decimal,          //在后续程序中可设置电流大小参数的上限
    // Torque_enable_decimal,          //激活力矩输出时,设置为0x01,否则设置为0x00
    // led_decimal,                    //LED点亮时设置为0x01,否则设置为0x00
    // V_I,V_P,P_D,P_I,P_P,            //设置速度环和位置环的PID参数
    // Goal_current_decimal            //设置为负时夹爪张开，设置为正时夹爪合拢
} Control_decimal;

#endif //TEST_INFO_H