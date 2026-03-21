/*
 * MC33996.h
 *
 *  Created on: Mar 21, 2026
 *      Author: Jetky
 */

#ifndef MC33996_INC_MC33996_H_
#define MC33996_INC_MC33996_H_

/*
 * LSS.h
 *
 *  Created on: 19 Jan 2023
 *      Author: Jetky
 */

#ifndef INC_HW_DRIVER_MC33996_H_
#define INC_HW_DRIVER_MC33996_H_


#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/* Definition ----------------------------------------------------------------*/

typedef enum
{
	MC33996_OK = 0,
	MC33996_ERROR,
	MC33996_COMM_ERROR
}MC33996_Status_t;

typedef enum
{
	MC33996_0 	= 0,	// J3:9
	MC33996_1 	= 1,	// J3:1
	MC33996_2	= 2,	// J3:10
	MC33996_3 	= 3,	// J3:2		Active DCDC
	MC33996_4	= 4,	// J3:11	Buzzer
	MC33996_5 	= 5,	// J3:3		Active Traction Drive enable
	MC33996_6 	= 6,	// J3:12	Active Traction Drive emergency
	MC33996_7 	= 7,	// J3:4		Active auxiliary
	MC33996_8 	= 8,	// J3:13
	MC33996_9	= 9,	// J3:5		Green lamp
	MC33996_10	= 10,	// J3:14	Red lamp
	MC33996_11 	= 11,	// J3:6
	MC33996_12 	= 12,	// J3:15
	MC33996_13 	= 13,	// J3:7		Allow charge
	MC33996_14 	= 14,	// J3:16
	MC33996_15 	= 15,	// J3:8
}MC33996_channal_name_t;

typedef enum
{
	MC33996_NO_FAULT = 0,
	MC33996_FAULT = 1,
}MC33996_SO_respond_e;

typedef struct
{
	MC33996_SO_respond_e Out0;
	MC33996_SO_respond_e Out1;
	MC33996_SO_respond_e Out2;
	MC33996_SO_respond_e Out3;
	MC33996_SO_respond_e Out4;
	MC33996_SO_respond_e Out5;
	MC33996_SO_respond_e Out6;
	MC33996_SO_respond_e Out7;
	MC33996_SO_respond_e Out8;
	MC33996_SO_respond_e Out9;
	MC33996_SO_respond_e Out10;
	MC33996_SO_respond_e Out11;
	MC33996_SO_respond_e Out12;
	MC33996_SO_respond_e Out13;
	MC33996_SO_respond_e Out14;
	MC33996_SO_respond_e Out15;
	MC33996_SO_respond_e Over_Voltage;
	MC33996_SO_respond_e Any_Fault;
}MC33996_SO_respond_t;


typedef enum{
	MC33996_AND = 0,
	MC33996_OR = 1,
}MC33996_and_or_control_e;

typedef struct {
	MC33996_and_or_control_e Out0;
	MC33996_and_or_control_e Out1;
	MC33996_and_or_control_e Out2;
	MC33996_and_or_control_e Out3;
	MC33996_and_or_control_e Out4;
	MC33996_and_or_control_e Out5;
	MC33996_and_or_control_e Out6;
	MC33996_and_or_control_e Out7;
	MC33996_and_or_control_e Out8;
	MC33996_and_or_control_e Out9;
	MC33996_and_or_control_e Out10;
	MC33996_and_or_control_e Out11;
	MC33996_and_or_control_e Out12;
	MC33996_and_or_control_e Out13;
	MC33996_and_or_control_e Out14;
	MC33996_and_or_control_e Out15;
}MC33996_and_or_control_t;

typedef enum{
	MC33996_SPI_ONLY = 0,
	MC33996_PWM_ONLY = 1,
}MC33996_pwm_enable_e;

typedef struct {
	MC33996_pwm_enable_e Out0;
	MC33996_pwm_enable_e Out1;
	MC33996_pwm_enable_e Out2;
	MC33996_pwm_enable_e Out3;
	MC33996_pwm_enable_e Out4;
	MC33996_pwm_enable_e Out5;
	MC33996_pwm_enable_e Out6;
	MC33996_pwm_enable_e Out7;
	MC33996_pwm_enable_e Out8;
	MC33996_pwm_enable_e Out9;
	MC33996_pwm_enable_e Out10;
	MC33996_pwm_enable_e Out11;
	MC33996_pwm_enable_e Out12;
	MC33996_pwm_enable_e Out13;
	MC33996_pwm_enable_e Out14;
	MC33996_pwm_enable_e Out15;
}MC33996_pwm_enable_t;

typedef enum{
	MC33996_VDS = 0,
	MC33996_THERM_ONLY = 1,
}MC33996_SFPD_control_e;

typedef struct {
	MC33996_SFPD_control_e Out0;
	MC33996_SFPD_control_e Out1;
	MC33996_SFPD_control_e Out2;
	MC33996_SFPD_control_e Out3;
	MC33996_SFPD_control_e Out4;
	MC33996_SFPD_control_e Out5;
	MC33996_SFPD_control_e Out6;
	MC33996_SFPD_control_e Out7;
	MC33996_SFPD_control_e Out8;
	MC33996_SFPD_control_e Out9;
	MC33996_SFPD_control_e Out10;
	MC33996_SFPD_control_e Out11;
	MC33996_SFPD_control_e Out12;
	MC33996_SFPD_control_e Out13;
	MC33996_SFPD_control_e Out14;
	MC33996_SFPD_control_e Out15;
}MC33996_SFPD_control_t;

typedef enum{
	MC33996_SHUTDOWN 	= 0,
	MC33996_RETRY 	= 1,
}MC33996_global_shutdown_retry_e;

typedef struct {
	MC33996_global_shutdown_retry_e Over_Voltage;
	MC33996_global_shutdown_retry_e Thermal;
} MC33996_global_shutdown_retry_t;

typedef enum{
	MC33996_OLC_DISABLE 	= 0,
	MC33996_OLC_ENABLE 	= 1,
}MC33996_open_load_current_e;

typedef struct {
	MC33996_open_load_current_e Out0;
	MC33996_open_load_current_e Out1;
	MC33996_open_load_current_e Out2;
	MC33996_open_load_current_e Out3;
	MC33996_open_load_current_e Out4;
	MC33996_open_load_current_e Out5;
	MC33996_open_load_current_e Out6;
	MC33996_open_load_current_e Out7;
	MC33996_open_load_current_e Out8;
	MC33996_open_load_current_e Out9;
	MC33996_open_load_current_e Out10;
	MC33996_open_load_current_e Out11;
	MC33996_open_load_current_e Out12;
	MC33996_open_load_current_e Out13;
	MC33996_open_load_current_e Out14;
	MC33996_open_load_current_e Out15;
} MC33996_open_load_current_t;

typedef struct
{
	bool Out0;
	bool Out1;
	bool Out2;
	bool Out3;
	bool Out4;
	bool Out5;
	bool Out6;
	bool Out7;
	bool Out8;
	bool Out9;
	bool Out10;
	bool Out11;
	bool Out12;
	bool Out13;
	bool Out14;
	bool Out15;
}MC33996_t;

typedef struct
{
	MC33996_open_load_current_t open_load_current;
	MC33996_global_shutdown_retry_t global_shutdown;
	MC33996_SFPD_control_t SFPD;
	MC33996_pwm_enable_t PWM_Enable;
	MC33996_and_or_control_t AND_OR_Control;
}MC33996_config_t;

/* Export functions ---------------------------------------------*/
extern MC33996_Status_t MC33996_SPI_Transfer_Data(uint8_t* txFrame, uint8_t* rxFrame);

/* APIs ---------------------------------------------------------*/
MC33996_Status_t MC33996_Config(MC33996_config_t* config,MC33996_SO_respond_t* respond);
MC33996_Status_t MC33996_Control(MC33996_channal_name_t Channal, bool State);
MC33996_Status_t MC33996_Reset(MC33996_SO_respond_t* respond);
MC33996_Status_t MC33996_Toggle(MC33996_channal_name_t Channal);
MC33996_Status_t MC33996_COMMAND_OFF(MC33996_channal_name_t Channal, MC33996_SO_respond_t* respond);
MC33996_Status_t MC33996_COMMAND_ON(MC33996_channal_name_t Channal, MC33996_SO_respond_t* respond);



#endif /* INC_HW_DRIVER_MC33996_H_ */


#endif /* MC33996_INC_MC33996_H_ */
