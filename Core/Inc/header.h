//
// Created by zzj60 on 2026/3/29.
//

#ifndef TEST_HEADER_H
#define TEST_HEADER_H

#include "stm32f4xx.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#include "gpio.h"
#include "usart.h"

#include "XM430.h"
#include "info.h"
#include "crc_calc.h"
#include "motion.h"
//------------------------------宏定义(不要修改)---------------------------------

#define Servo_Torque_disable 0x00      //力矩关闭时舵机不受控制,可以用手动调整位置,但会有较大的阻力,适合于调整舵机位置和更换舵机
#define Servo_Torque_enable 0x01       //力矩开启时舵机受控制,无法用手动调整位置,适合于正常使用

#define LED_ON 0x01                    //LED点亮时发送的数据为0x01
#define LED_OFF 0x00                   //LED熄灭时发送的数据为0x00

#define Ins_Ping 0x01                  //Ping指令,用于检测舵机是否在线,发送后如果舵机在线则会返回一个状态包
#define Ins_Read 0x02                  //Read指令,用于读取舵机寄存器中的数据,发送后如果舵机在线则会返回一个状态包,状态包中包含了读取的数据
#define Ins_Write 0x03                 //Write指令,用于向舵机寄存器中写入数据,发送后如果舵机在线则会返回一个状态包,状态包中包含了写入的数据

#define open 0x02                      //舵机张开状态,当servo_status为open时,舵机会以设定的速度向张开方向转动
#define fold 0x01                      //舵机收紧状态,当servo_status为fold时,舵机会以设定的速度向收紧方向转动
#define stop 0x00                      //舵机停止状态,当servo_status为stop时,舵机会停止转动

#define Init_def_Current 0x00          //电流模式初始化,发送后舵机会进入电流控制模式,在该模式下可以通过设置目标电流来控制舵机的运动
#define Init_def_PWM 0x01              //PWM模式初始化,发送后舵机会进入PWM控制模式,在该模式下可以通过设置目标PWM来控制舵机的运动

#define PWM_MAX 885                    //PWM模式下的最大速度参数,当输入的速度参数未超过该值时,舵机会以该值作为目标PWM进行转动
#define Current_MAX 1193               //电流模式下的最大电流参数,当输入的电流参数未超过该值时,舵机会以该值作为目标电流进行转动

#define Busy 0x00                      //运动中状态,当motion_mode为Busy时,表示舵机正在进行张开或收紧的运动,此时无法进行其他的运动控制,直到当前的运动完成
#define Idle 0x01                      //空闲状态,当motion_mode为Idle时,表示舵机没有进行张开或收紧的运动,此时可以进行其他的运动控制

//------------------------------变量定义(用户可修改)---------------------------------

#define Servo_ID 0x01                 //使用的舵机ID

#endif //TEST_HEADER_H