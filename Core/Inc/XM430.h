//
// Created by zzj60 on 2026/3/29.
//

#ifndef TEST_XM430_H
#define TEST_XM430_H

void XM430_SetTorque_on(uint8_t ID);
void XM430_SetTorque_off(uint8_t ID);
void XM430_SetLED_on(uint8_t ID);
void XM430_SetLED_off(uint8_t ID);
void XM430_SetOperationMode(uint8_t ID,uint8_t Operate_mode);
void XM430_SetCurrent_max(uint8_t ID,uint16_t Current_max);
void XM430_SetPWM(uint8_t ID,int PWM);
void XM430_SetCurrent(uint8_t ID,int Current);
void XM430_Init_Current(uint8_t ID);
void XM430_Init_PWM(uint8_t ID);
void XM430_Set_Current_LED(uint8_t ID,int Current,uint8_t LED_Status);

#endif //TEST_XM430_H