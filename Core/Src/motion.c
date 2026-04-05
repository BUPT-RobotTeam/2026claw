//
// Created by zzj60 on 2026/3/29.
//

#include "header.h"
#include "tim.h"
uint8_t servo_status = stop;
uint16_t motion_time = 0;
extern uint16_t timer3,counter3;

extern uint8_t open_time;
extern uint8_t fold_time;
extern uint8_t stop_time;


void motion_set_time(uint8_t ot,uint8_t ft,uint8_t st)
{
    open_time = ot;
    fold_time = ft;
    stop_time = st;
}

void motion_init(uint8_t init_type,uint8_t ID)
{
    if (init_type == Init_def_Current)
        XM430_Init_Current(ID);
    else if (init_type == Init_def_PWM)
        XM430_Init_PWM(ID);
}

// void motion_Current_example(void)
// {
//     if (servo_status == open)
//     {
//         //XM430_SetTorque_on(Servo_ID);
//         XM430_SetCurrent(Servo_ID,-50);
//     }
//     else
//     {
//         //XM430_SetTorque_on(Servo_ID);
//         XM430_SetCurrent(Servo_ID,50);
//     }
// }

void motion_Current_stop(void)
{
    XM430_SetCurrent(Servo_ID,0);
}

// void motion_PWM_example(void)
// {
//      if (servo_status == Right)
//          XM430_SetPWM(Servo_ID,-100);
//      else
//          XM430_SetPWM(Servo_ID,100);
// }

void motion_PWM_stop(void)
{
    XM430_SetPWM(Servo_ID,0);
}

void motion_Current_control(void)
{
    if (servo_status == open)
    {
        XM430_SetCurrent(Servo_ID,-20);
        // XM430_SetLED_on(Servo_ID);
        //XM430_Set_Current_LED(Servo_ID,-20,LED_ON);
    }
    else if (servo_status == fold)
    {
        XM430_SetCurrent(Servo_ID,20);
        // XM430_SetLED_on(Servo_ID);
        //XM430_Set_Current_LED(Servo_ID,20,LED_ON);
    }
    else
    {
        XM430_SetCurrent(Servo_ID,0);
        // XM430_SetLED_off(Servo_ID);
        //XM430_Set_Current_LED(Servo_ID,0,LED_OFF);
    }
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
        // XM430_SetLED_on(Servo_ID);
        //XM430_Set_Current_LED(Servo_ID,-20,LED_ON);
    }
    else if (servo_status == fold)
    {
        XM430_SetPWM(Servo_ID,speed);
        // XM430_SetLED_on(Servo_ID);
        //XM430_Set_Current_LED(Servo_ID,20,LED_ON);
    }
    else
    {
        XM430_SetPWM(Servo_ID,0);
        // XM430_SetLED_off(Servo_ID);
        //XM430_Set_Current_LED(Servo_ID,0,LED_OFF);
    }
}

void motion_PWM_OPEN_time(uint8_t time)
{
    motion_time = time;
    servo_status = open;
    counter3 = 0;
    HAL_TIM_Base_Start_IT(&htim3);
}

void motion_PWM_FOLD_time(uint8_t time)
{
    motion_time = time;
    servo_status = fold;
    counter3 = 0;
    HAL_TIM_Base_Start_IT(&htim3);
}

