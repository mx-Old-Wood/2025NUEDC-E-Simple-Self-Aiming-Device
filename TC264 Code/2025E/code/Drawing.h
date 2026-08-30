/*
 * Drawing.h
 *
 *  Created on: 2025Äê7ÔÂ28ÈÕ
 *      Author: old-wood
 */

#ifndef CODE_DRAWING_H_
#define CODE_DRAWING_H_

#include "zf_common_headfile.h"

#define Sample 400

#define Screen_X 224//94
#define Screen_Y 224

#define jiguang P20_6


void Get_Angle(float x,float y);
void Motor_Draw(void);
void Circle(float X, float Y, float R);
void Sinusoid(float X, float Y, float A, float D);
void XY_PID_Init(void);
void XY_Output(float X, float Y);
float get_angle();
float get_motor_offset(float dis);
float get_dis(int px_w,int px_l );
void jiguang_init(void);
void jiguang_on(void);





extern int start;
extern float Angle_Up, Angle_Down, Angle_Up_Now, Angle_Down_Now;
extern int w,l;
extern int start_mark;


#endif /* CODE_DRAWING_H_ */
