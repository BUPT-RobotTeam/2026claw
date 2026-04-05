//
// Created by zzj60 on 2026/3/29.
//

#ifndef TEST_MOTION_H
#define TEST_MOTION_H

void motion_set_time(uint8_t ot,uint8_t ft,uint8_t st);
void motion_init(uint8_t init_type,uint8_t ID);
void motion_Current_stop(void);
void motion_PWM_stop(void);
void motion_Current_control(void);
void motion_PWM_control(int speed);
void motion_PWM_OPEN_time(uint8_t time);
void motion_PWM_FOLD_time(uint8_t time);

#endif //TEST_MOTION_H