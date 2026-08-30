#ifndef my_encorder_h
#define my_encorder_h

#define CM_1 17.0
void encorder_get_right();
void encorder_get_left();
void encorder_exti_handler_right (uint32 state, void *ptr);
void encorder_exti_handler_left (uint32 state, void *ptr);
void encorder_time_handler (uint32 state, void *ptr);


extern volatile int encorder_r,encorder_l ;
extern int  A_l;
extern int  B_l;
extern int  A_2;
extern int  B_2;
extern int  I;
extern int my_encoder_r,my_encoder_l;
extern float  avg_encoder;
extern float  avg_encoder1;
extern float integral_aencoder ;
extern float lloo;
#endif