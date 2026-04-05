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

#define Servo_Torque_enable 0x01
#define Servo_Torque_disable 0x00

#define LED_ON 0x01
#define LED_OFF 0x00

#define Ins_Ping 0x01
#define Ins_Read 0x02
#define Ins_Write 0x03

#define open 0x02
#define fold 0x01
#define stop 0x00

#define Servo_ID 0x01

#define Init_def_Current 0x00
#define Init_def_PWM 0x01

#define PWM_MAX 885
#define Current_MAX 1193

#endif //TEST_HEADER_H