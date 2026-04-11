//
// Created by zzj60 on 2026/3/29.
//

#ifndef TEST_MOTION_H
#define TEST_MOTION_H

void motion_init(uint8_t init_type,uint8_t ID);     //初始化函数,根据输入的初始化类型选择对应的初始化方式,目前提供PWM和电流两种初始化方式
void motion_PWM_stop(void);                         //PWM模式下停止运动函数,将目标PWM设置为0使舵机停止转动
void motion_PWM_control(int speed);                 //PWM模式下控制运动函数,根据输入的速度参数控制舵机转动,不得超过设定的最大速度参数885，且必须在main.c的主循环中不断执行此函数以保持舵机的运动状态
void motion_PWM_OPEN_time(uint8_t time);            //PWM模式下定时张开函数,根据输入的时间参数控制舵机张开,时间单位为1s,例如输入5则为5s
void motion_PWM_FOLD_time(uint8_t time);            //PWM模式下定时收紧函数,根据输入的时间参数控制舵机收紧,时间单位为1s,例如输入5则为5s

#endif //TEST_MOTION_H