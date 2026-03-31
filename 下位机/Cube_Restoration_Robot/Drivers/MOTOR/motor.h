#ifndef MOTOR_H
#define MOTOR_H

#include <stdbool.h>
#include "stm32f1xx_hal.h"
#include "usart.h"
#include <stdio.h>
#include <string.h>

void Emm_V5_Pos_Control(uint8_t addr, uint8_t dir, uint16_t vel, uint8_t acc, uint32_t clk, bool raF, bool snF); // λ��ģʽ����

#define Velocity 200
#define Deg_90 800
#define Deg_180 1600
#define Deg_270 800
#define Dir_CW 0
#define Dir_CCW 1

#define F_90() Emm_V5_Pos_Control(1, Dir_CW, Velocity, 0, Deg_90, 0, 0);
#define F_180() Emm_V5_Pos_Control(1, Dir_CW, Velocity, 0, Deg_180, 0, 0);
#define F_270() Emm_V5_Pos_Control(1, Dir_CCW, Velocity, 0, Deg_270, 0, 0);

#define B_90() Emm_V5_Pos_Control(2, Dir_CW, Velocity, 0, Deg_90, 0, 0);
#define B_180() Emm_V5_Pos_Control(2, Dir_CW, Velocity, 0, Deg_180, 0, 0);
#define B_270() Emm_V5_Pos_Control(2, Dir_CCW, Velocity, 0, Deg_270, 0, 0);

#define U_90() Emm_V5_Pos_Control(3, Dir_CW, Velocity, 0, Deg_90, 0, 0);
#define U_180() Emm_V5_Pos_Control(3, Dir_CW, Velocity, 0, Deg_180, 0, 0);
#define U_270() Emm_V5_Pos_Control(3, Dir_CCW, Velocity, 0, Deg_270, 0, 0);

#define D_90() Emm_V5_Pos_Control(4, Dir_CW, Velocity, 0, Deg_90, 0, 0);
#define D_180() Emm_V5_Pos_Control(4, Dir_CW, Velocity, 0, Deg_180, 0, 0);
#define D_270() Emm_V5_Pos_Control(4, Dir_CCW, Velocity, 0, Deg_270, 0, 0);

#define L_90() Emm_V5_Pos_Control(5, Dir_CW, Velocity, 0, Deg_90, 0, 0);
#define L_180() Emm_V5_Pos_Control(5, Dir_CW, Velocity, 0, Deg_180, 0, 0);
#define L_270() Emm_V5_Pos_Control(5, Dir_CCW, Velocity, 0, Deg_270, 0, 0);

#define R_90() Emm_V5_Pos_Control(6, Dir_CW, Velocity, 0, Deg_90, 0, 0);
#define R_180() Emm_V5_Pos_Control(6, Dir_CW, Velocity, 0, Deg_180, 0, 0);
#define R_270() Emm_V5_Pos_Control(6, Dir_CCW, Velocity, 0, Deg_270, 0, 0);

#endif
