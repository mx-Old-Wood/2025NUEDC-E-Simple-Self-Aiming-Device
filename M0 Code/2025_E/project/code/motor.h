#ifndef motor_h
#define motor_h

# define R_Pwm PWM_TIM_G0_CH1_B11
# define L_Pwm PWM_TIM_A1_CH0_B4
# define R_Dir B8
# define L_Dir A27
extern int16 base_speed;
void motor_init();
void motor_set();
void motor_pwm();
void Speed_Contorl();
#endif