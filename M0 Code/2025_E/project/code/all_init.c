#include "zf_common_headfile.h"
int16 key = 0;
uint16 stop_flag=1;//停车位标志位       默认停
void all_initt()
{
	ips200_set_dir(IPS200_PORTAIT_180);
	ips200_init(IPS200_TYPE_SPI);
	//imu660ra_init();  
    //IMU_offset_init(); 	
	Uart_Init();
	key_init1();
    motor_init();
	PID_init();
	huidu();//灰度初始化
	ReadFlashData();
	Servo_Ele_Init();//偏差环
    exti_init(B20, EXTI_TRIGGER_RISING,encorder_exti_handler_right,NULL);     
    exti_init(B15, EXTI_TRIGGER_RISING,encorder_exti_handler_left,NULL);   
    pit_ms_init(PIT_TIM_G12 ,50,encorder_time_handler ,NULL);	
	//pit_ms_init(PIT_TIM_A0 ,10,imu_time_handler ,NULL);
	
}

void display()
{
	ips200_show_int(0, 20, my_encoder_l, 4);  
	ips200_show_int(0, 40, my_encoder_r, 4);  
	ips200_show_int(0, 60, Left_Pid.Out, 4);
	ips200_show_int(0, 80, Right_Pid.Out, 4);
	ips200_show_int(0, 100, Right_Pid.Err, 4);
	
	ips200_show_float(0,120 , dif, 3, 3);
	ips200_show_int(80,120 , point_counter, 3);
	ips200_show_float(0,140 , ele_servo.OUT, 3, 3);
	
	ips200_show_float(0,160 ,Yaw, 3, 3);
	ips200_show_int(0, 180, integral_aencoder, 4);
	ips200_show_float(40,180 ,lloo, 3, 3);
	
	ips200_show_int(80,180 , base_speed, 3);
	ips200_show_int(120,180 , loose_flag, 3);
	ips200_show_int(160,180 , my_distance, 4);
}

void huidu()
{
	gpio_init(A0, GPI, 0, GPI_PULL_UP);
	gpio_init(A1, GPI, 0, GPI_PULL_UP);
    gpio_init(A26, GPI, 0, GPI_PULL_UP); 
    gpio_init(A25, GPI, 0, GPI_PULL_UP); 
    gpio_init(B6, GPI, 0, GPI_PULL_UP); 
    gpio_init(B7, GPI, 0, GPI_PULL_UP); 
    gpio_init(A2, GPI, 0, GPI_PULL_UP); 
    gpio_init(A16, GPI, 0, GPI_PULL_UP); 	
	gpio_init(A29, GPI, 0, GPI_PULL_UP); 
	gpio_init(A28, GPI, 0, GPI_PULL_UP); 
	//gpio_init(A7, GPI, 1, GPO_PUSH_PULL); 
}

void key_init1()
{
    gpio_init(B0, GPI , 1 , GPI_PULL_UP);    
    gpio_init(B1 , GPI , 1 , GPI_PULL_UP);       
    gpio_init(A31 , GPI , 1 , GPI_PULL_UP); 
    gpio_init(A30 , GPI , 1 , GPI_PULL_UP); 
    gpio_init(A22 , GPI , 1 , GPI_PULL_UP);
}

int key_scan()
{
    if(key_1)
    {
        system_delay_ms(10);
        if(key_1)
            while(key_1);
                return 1;
    }
    else if(key_2)
    {
        system_delay_ms(10);
        if(key_2)
            while(key_2);
                return 2;
    }

    else if(key_3)
    {
        system_delay_ms(10);
        if(key_3)
            while(key_3);
                return 3;
    }
    else if(key_4)
    {
        system_delay_ms(10);
        if(key_4)
            while(key_4);
                return 4;
    }
    else if(key_5)
    {
      system_delay_ms(10);
      if(key_5)
          while(key_5);
              return 5;
    }
return 0;
}
