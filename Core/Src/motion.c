//
// Created by zzj60 on 2026/3/29.
//

#include "header.h"
#include "tim.h"
uint8_t servo_status = stop;            //表示舵机目前的运动模式,stop为停止运动,open为正在张开,fold为正在收紧
uint16_t motion_time = 0;               //表示舵机进行张开或收紧运动的目标时间,单位为1s,例如输入5则为5s
extern uint16_t timer3,counter3;        // timer3为定时器3的计时变量,每当定时器3的中断发生时timer3加1,当timer3达到10时表示已经过了1s,此时counter3加1并将timer3重置为0,counter3用于记录已经过了多少秒,当counter3达到motion_time时表示已经完成了设定的运动时间,此时将舵机状态设置为stop并停止定时器3的中断

extern uint8_t motion_mode;            //表示舵机目前的运动状态,Idle为空闲状态,Busy为运动中状态,当舵机正在进行张开或收紧的运动时motion_mode为Busy,此时无法进行其他的运动控制,直到当前的运动完成
extern uint8_t claw_status;            //表示夹爪目前的状态,open为张开状态,fold为收紧状态,当舵机完成了设定的运动时间后根据servo_status的目标运动值将claw_status设置为对应的状态


void motion_init(uint8_t init_type,uint8_t ID)
{
    if (init_type == Init_def_Current)
        XM430_Init_Current(ID);
    else if (init_type == Init_def_PWM)
        XM430_Init_PWM(ID);
}

void motion_PWM_stop(void)
{
    XM430_SetPWM(Servo_ID,0);
}

void motion_PWM_control(int speed)
{
    if (speed >= 800)
    {
        speed = 800;
    }
    else if (speed < 0)
    {
        speed = 0;
    }

    if (servo_status == open)
    {
        XM430_SetPWM(Servo_ID,(0-speed));
    }
    else if (servo_status == fold)
    {
        XM430_SetPWM(Servo_ID,speed);
    }
    else
    {
        XM430_SetPWM(Servo_ID,0);
    }
}

void motion_PWM_OPEN_time(uint8_t time)
{
    if (motion_mode == Idle & claw_status != open)
    {
        motion_time = time;
        servo_status = open;
        counter3 = 0;
        HAL_TIM_Base_Start_IT(&htim3);
    }
}

void motion_PWM_FOLD_time(uint8_t time)
{
    if (motion_mode == Idle & claw_status != fold)
    {
        motion_time = time;
        servo_status = fold;
        counter3 = 0;
        HAL_TIM_Base_Start_IT(&htim3);
    }
}

