/*
 * MC33996.c
 *
 *  Created on: Mar 21, 2026
 *      Author: Jetky
 */

/*
 * LSS.c
 *
 * Use with MC33996
 *
 *  Created on: 19 Jan 2023
 *      Author: Jetky
 */

/* Includes ------------------------------------------------------------*/
#include "MC33996.h"

/* Defines ----------------------------------------------------------------*/
#define MC33996_ON_OFF_CONTROL_REGISTER 			(0x0<<(2))&0xFC
#define MC33996_OPEN_LOAD_CURRENT_REGISTER 			(0x1<<(2))&0xFC
#define MC33996_GLOBAL_SUTDOWN_RETRY_REGISTER 		(0x2<<(2))&0xFC
#define MC33996_SFPD_CONTROL_REGISTER 				(0x3<<(2))&0xFC
#define MC33996_PWM_ENABLE_REGISTER					(0x4<<(2))&0xFC
#define MC33996_AND_OR_CONTROL_REGISTER				(0x5<<(2))&0xFC
#define MC33996_RESET_REGISTER						(0x6<<(2))&0xFC

#define MC33996_SPI_BIT_7_0    2
#define MC33996_SPI_BIT_15_8   1
#define MC33996_SPI_BIT_24_16  0


/* Definition ----------------------------------------------------------------*/



typedef struct{

	uint8_t address;
	uint8_t data;
}MC33996_tx_data_t;

typedef union{
	uint8_t byte[3];
	struct{
		unsigned B0 :1;
		unsigned B1 :1;
		unsigned B2 :1;
		unsigned B3 :1;
		unsigned B4 :1;
		unsigned B5 :1;
		unsigned B6 :1;
		unsigned B7 :1;
		unsigned B8 :1;
		unsigned B9 :1;
		unsigned B10 :1;
		unsigned B11 :1;
		unsigned B12 :1;
		unsigned B13 :1;
		unsigned B14 :1;
		unsigned B15 :1;
		unsigned B16 :1;
		unsigned B17 :1;
		unsigned B18 :1;
		unsigned B19 :1;
		unsigned B20 :1;
		unsigned B21 :1;
		unsigned B22 :1;
		unsigned B23 :1;
	}bits;
}MC33996_data_t;

/* Private Variable -------------------------------------------------------*/
MC33996_t LSS;

/* Private function prototype ---------------------------------------------*/
static MC33996_Status_t MC33996_WriteRegister(MC33996_data_t* txData,MC33996_data_t* rxData);
static void MC33996_respond_data(MC33996_SO_respond_t* respond,MC33996_data_t* rxData);

/* APIs -------------------------------------------------------------------*/


/**
  * @brief  .
  * @retval @ref MC33996_Status_t
  */
MC33996_Status_t MC33996_Config(MC33996_config_t* config,MC33996_SO_respond_t* respond){

	MC33996_data_t txData;
	MC33996_data_t rxData;

	/* Open load current. */
	txData.bits.B0 = config->open_load_current.Out0;
	txData.bits.B1 = config->open_load_current.Out1;
	txData.bits.B2 = config->open_load_current.Out2;
	txData.bits.B3 = config->open_load_current.Out3;
	txData.bits.B4 = config->open_load_current.Out4;
	txData.bits.B5 = config->open_load_current.Out5;
	txData.bits.B6 = config->open_load_current.Out6;
	txData.bits.B7 = config->open_load_current.Out7;
	txData.bits.B8 = config->open_load_current.Out8;
	txData.bits.B9 = config->open_load_current.Out9;
	txData.bits.B10 = config->open_load_current.Out10;
	txData.bits.B11 = config->open_load_current.Out11;
	txData.bits.B12 = config->open_load_current.Out12;
	txData.bits.B13 = config->open_load_current.Out13;
	txData.bits.B14 = config->open_load_current.Out14;
	txData.bits.B15 = config->open_load_current.Out15;
	txData.byte[2] = MC33996_OPEN_LOAD_CURRENT_REGISTER;
	if(MC33996_WriteRegister(&txData, &rxData) != MC33996_OK){return MC33996_ERROR;}

	/* Global shutdown/retry. */
	txData.byte[0] = 0;
	txData.byte[1] = 0;
	txData.bits.B16 = config->global_shutdown.Over_Voltage;
	txData.bits.B17 = config->global_shutdown.Thermal;
	txData.byte[2] = MC33996_GLOBAL_SUTDOWN_RETRY_REGISTER;
	if(MC33996_WriteRegister(&txData, &rxData) != MC33996_OK){return MC33996_ERROR;}

	/* SFPD. */
	txData.bits.B0 = config->SFPD.Out0;
	txData.bits.B1 = config->SFPD.Out1;
	txData.bits.B2 = config->SFPD.Out2;
	txData.bits.B3 = config->SFPD.Out3;
	txData.bits.B4 = config->SFPD.Out4;
	txData.bits.B5 = config->SFPD.Out5;
	txData.bits.B6 = config->SFPD.Out6;
	txData.bits.B7 = config->SFPD.Out7;
	txData.bits.B8 = config->SFPD.Out8;
	txData.bits.B9 = config->SFPD.Out9;
	txData.bits.B10 = config->SFPD.Out10;
	txData.bits.B11 = config->SFPD.Out11;
	txData.bits.B12 = config->SFPD.Out12;
	txData.bits.B13 = config->SFPD.Out13;
	txData.bits.B14 = config->SFPD.Out14;
	txData.bits.B15 = config->SFPD.Out15;
	txData.byte[2] = MC33996_SFPD_CONTROL_REGISTER;
	if(MC33996_WriteRegister(&txData, &rxData) != MC33996_OK){return MC33996_ERROR;}

	/* PWM. */
	txData.bits.B0 = config->PWM_Enable.Out0;
	txData.bits.B1 = config->PWM_Enable.Out1;
	txData.bits.B2 = config->PWM_Enable.Out2;
	txData.bits.B3 = config->PWM_Enable.Out3;
	txData.bits.B4 = config->PWM_Enable.Out4;
	txData.bits.B5 = config->PWM_Enable.Out5;
	txData.bits.B6 = config->PWM_Enable.Out6;
	txData.bits.B7 = config->PWM_Enable.Out7;
	txData.bits.B8 = config->PWM_Enable.Out8;
	txData.bits.B9 = config->PWM_Enable.Out9;
	txData.bits.B10 = config->PWM_Enable.Out10;
	txData.bits.B11 = config->PWM_Enable.Out11;
	txData.bits.B12 = config->PWM_Enable.Out12;
	txData.bits.B13 = config->PWM_Enable.Out13;
	txData.bits.B14 = config->PWM_Enable.Out14;
	txData.bits.B15 = config->PWM_Enable.Out15;
	txData.byte[2] = MC33996_PWM_ENABLE_REGISTER;
	if(MC33996_WriteRegister(&txData, &rxData) != MC33996_OK){return MC33996_ERROR;}

	/* AND OR. */
	txData.bits.B0 = config->AND_OR_Control.Out0;
	txData.bits.B1 = config->AND_OR_Control.Out1;
	txData.bits.B2 = config->AND_OR_Control.Out2;
	txData.bits.B3 = config->AND_OR_Control.Out3;
	txData.bits.B4 = config->AND_OR_Control.Out4;
	txData.bits.B5 = config->AND_OR_Control.Out5;
	txData.bits.B6 = config->AND_OR_Control.Out6;
	txData.bits.B7 = config->AND_OR_Control.Out7;
	txData.bits.B8 = config->AND_OR_Control.Out8;
	txData.bits.B9 = config->AND_OR_Control.Out9;
	txData.bits.B10 = config->AND_OR_Control.Out10;
	txData.bits.B11 = config->AND_OR_Control.Out11;
	txData.bits.B12 = config->AND_OR_Control.Out12;
	txData.bits.B13 = config->AND_OR_Control.Out13;
	txData.bits.B14 = config->AND_OR_Control.Out14;
	txData.bits.B15 = config->AND_OR_Control.Out15;
	txData.byte[2] = MC33996_AND_OR_CONTROL_REGISTER;
	if(MC33996_WriteRegister(&txData, &rxData) != MC33996_OK){return MC33996_ERROR;}

	/* respond data */
	MC33996_respond_data(respond,&rxData);

	return MC33996_OK;
}


/**
  * @brief  .
  * @retval @ref MC33996_Status_t
  */
MC33996_Status_t MC33996_COMMAND_ON(MC33996_channal_name_t Channal, MC33996_SO_respond_t* respond){
	MC33996_data_t txData;
	MC33996_data_t rxData;

	/* modify selected channal */
	if(Channal == 0){LSS.Out0 = true;}
	if(Channal == 1){LSS.Out1 = true;}
	if(Channal == 2){LSS.Out2 = true;}
	if(Channal == 3){LSS.Out3 = true;}
	if(Channal == 4){LSS.Out4 = true;}
	if(Channal == 5){LSS.Out5 = true;}
	if(Channal == 6){LSS.Out6 = true;}
	if(Channal == 7){LSS.Out7 = true;}
	if(Channal == 8){LSS.Out8 = true;}
	if(Channal == 9){LSS.Out9 = true;}
	if(Channal == 10){LSS.Out10 = true;}
	if(Channal == 11){LSS.Out11 = true;}
	if(Channal == 12){LSS.Out12 = true;}
	if(Channal == 13){LSS.Out13 = true;}
	if(Channal == 14){LSS.Out14 = true;}
	if(Channal == 15){LSS.Out15 = true;}

	/* transfer to tx Data */
	txData.bits.B0 = LSS.Out0;
	txData.bits.B1 = LSS.Out1;
	txData.bits.B2 = LSS.Out2;
	txData.bits.B3 = LSS.Out3;
	txData.bits.B4 = LSS.Out4;
	txData.bits.B5 = LSS.Out5;
	txData.bits.B6 = LSS.Out6;
	txData.bits.B7 = LSS.Out7;
	txData.bits.B8 = LSS.Out8;
	txData.bits.B9 = LSS.Out9;
	txData.bits.B10 = LSS.Out10;
	txData.bits.B11 = LSS.Out11;
	txData.bits.B12 = LSS.Out12;
	txData.bits.B13 = LSS.Out13;
	txData.bits.B14 = LSS.Out14;
	txData.bits.B15 = LSS.Out15;
	txData.byte[2] = MC33996_ON_OFF_CONTROL_REGISTER;
	if(MC33996_WriteRegister(&txData, &rxData) != MC33996_OK){return MC33996_ERROR;}

	/* respond data */
	MC33996_respond_data(respond,&rxData);

	return MC33996_OK;
}

/**
  * @brief  .
  * @retval @ref MC33996_Status_t
  */
MC33996_Status_t MC33996_COMMAND_OFF(MC33996_channal_name_t Channal, MC33996_SO_respond_t* respond){
	MC33996_data_t txData;
	MC33996_data_t rxData;

	/* modify selected channal */
	if(Channal == 0){LSS.Out0 = false;}
	if(Channal == 1){LSS.Out1 = false;}
	if(Channal == 2){LSS.Out2 = false;}
	if(Channal == 3){LSS.Out3 = false;}
	if(Channal == 4){LSS.Out4 = false;}
	if(Channal == 5){LSS.Out5 = false;}
	if(Channal == 6){LSS.Out6 = false;}
	if(Channal == 7){LSS.Out7 = false;}
	if(Channal == 8){LSS.Out8 = false;}
	if(Channal == 9){LSS.Out9 = false;}
	if(Channal == 10){LSS.Out10 = false;}
	if(Channal == 11){LSS.Out11 = false;}
	if(Channal == 12){LSS.Out12 = false;}
	if(Channal == 13){LSS.Out13 = false;}
	if(Channal == 14){LSS.Out14 = false;}
	if(Channal == 15){LSS.Out15 = false;}

	/* transfer to tx Data */
	txData.bits.B0 = LSS.Out0;
	txData.bits.B1 = LSS.Out1;
	txData.bits.B2 = LSS.Out2;
	txData.bits.B3 = LSS.Out3;
	txData.bits.B4 = LSS.Out4;
	txData.bits.B5 = LSS.Out5;
	txData.bits.B6 = LSS.Out6;
	txData.bits.B7 = LSS.Out7;
	txData.bits.B8 = LSS.Out8;
	txData.bits.B9 = LSS.Out9;
	txData.bits.B10 = LSS.Out10;
	txData.bits.B11 = LSS.Out11;
	txData.bits.B12 = LSS.Out12;
	txData.bits.B13 = LSS.Out13;
	txData.bits.B14 = LSS.Out14;
	txData.bits.B15 = LSS.Out15;
	txData.byte[2] = MC33996_ON_OFF_CONTROL_REGISTER;
	if(MC33996_WriteRegister(&txData, &rxData) != MC33996_OK){return MC33996_ERROR;}

	/* respond data */
	MC33996_respond_data(respond,&rxData);

	return MC33996_OK;
}


/**
  * @brief  .
  * @retval @ref MC33996_Status_t
  */
MC33996_Status_t MC33996_Control(MC33996_channal_name_t Channal, bool Pin_State)
{
	MC33996_data_t txData;
	MC33996_data_t rxData;

	/* modify selected channal */
	if(Channal == 0){LSS.Out0 = Pin_State;}
	if(Channal == 1){LSS.Out1 = Pin_State;}
	if(Channal == 2){LSS.Out2 = Pin_State;}
	if(Channal == 3){LSS.Out3 = Pin_State;}
	if(Channal == 4){LSS.Out4 = Pin_State;}
	if(Channal == 5){LSS.Out5 = Pin_State;}
	if(Channal == 6){LSS.Out6 = Pin_State;}
	if(Channal == 7){LSS.Out7 = Pin_State;}
	if(Channal == 8){LSS.Out8 = Pin_State;}
	if(Channal == 9){LSS.Out9 = Pin_State;}
	if(Channal == 10){LSS.Out10 = Pin_State;}
	if(Channal == 11){LSS.Out11 = Pin_State;}
	if(Channal == 12){LSS.Out12 = Pin_State;}
	if(Channal == 13){LSS.Out13 = Pin_State;}
	if(Channal == 14){LSS.Out14 = Pin_State;}
	if(Channal == 15){LSS.Out15 = Pin_State;}

	/* transfer to tx Data */
	txData.bits.B0 = LSS.Out0;
	txData.bits.B1 = LSS.Out1;
	txData.bits.B2 = LSS.Out2;
	txData.bits.B3 = LSS.Out3;
	txData.bits.B4 = LSS.Out4;
	txData.bits.B5 = LSS.Out5;
	txData.bits.B6 = LSS.Out6;
	txData.bits.B7 = LSS.Out7;
	txData.bits.B8 = LSS.Out8;
	txData.bits.B9 = LSS.Out9;
	txData.bits.B10 = LSS.Out10;
	txData.bits.B11 = LSS.Out11;
	txData.bits.B12 = LSS.Out12;
	txData.bits.B13 = LSS.Out13;
	txData.bits.B14 = LSS.Out14;
	txData.bits.B15 = LSS.Out15;
	txData.byte[2] = MC33996_ON_OFF_CONTROL_REGISTER;
	if(MC33996_WriteRegister(&txData, &rxData) != MC33996_OK){return MC33996_ERROR;}

	return MC33996_OK;
}

/**
  * @brief  .
  * @retval @ref MC33996_Status_t
  */
MC33996_Status_t MC33996_Toggle(MC33996_channal_name_t Channal){
	MC33996_data_t txData;
	MC33996_data_t rxData;
	/* modify selected channal */
	switch(Channal){
		case 0:
			if(LSS.Out0 == 0){LSS.Out0 = 1;}
			else{LSS.Out0 = 0;}
			break;
		case 1:
				if(LSS.Out1 == 0){LSS.Out1 = 1;}
				else{LSS.Out1 = 0;}
				break;
		case 2:
				if(LSS.Out2 == 0){LSS.Out2 = 1;}
				else{LSS.Out2 = 0;}
				break;
		case 3:
				if(LSS.Out3 == 0){LSS.Out3 = 1;}
				else{LSS.Out3 = 0;}
				break;
		case 4:
				if(LSS.Out4 == 0){LSS.Out4 = 1;}
				else{LSS.Out4 = 0;}
				break;
		case 5:
				if(LSS.Out5 == 0){LSS.Out5 = 1;}
				else{LSS.Out5 = 0;}
				break;
		case 6:
				if(LSS.Out6 == 0){LSS.Out6 = 1;}
				else{LSS.Out6 = 0;}
				break;
		case 7:
				if(LSS.Out7 == 0){LSS.Out7 = 1;}
				else{LSS.Out7 = 0;}
				break;
		case 8:
				if(LSS.Out8 == 0){LSS.Out8 = 1;}
				else{LSS.Out8 = 0;}
				break;
		case 9:
				if(LSS.Out9 == 0){LSS.Out9 = 1;}
				else{LSS.Out9 = 0;}
				break;
		case 10:
				if(LSS.Out10 == 0){LSS.Out10 = 1;}
				else{LSS.Out10 = 0;}
				break;
		case 11:
				if(LSS.Out11 == 0){LSS.Out11 = 1;}
				else{LSS.Out11 = 0;}
				break;
		case 12:
				if(LSS.Out12 == 0){LSS.Out12 = 1;}
				else{LSS.Out12 = 0;}
				break;
		case 13:
				if(LSS.Out13 == 0){LSS.Out13 = 1;}
				else{LSS.Out13 = 0;}
				break;
		case 14:
				if(LSS.Out14 == 0){LSS.Out14 = 1;}
				else{LSS.Out14 = 0;}
				break;
		case 15:
				if(LSS.Out15 == 0){LSS.Out15 = 1;}
				else{LSS.Out15 = 0;}
				break;

	}


	/* transfer to tx Data */
	txData.bits.B0 = LSS.Out0;
	txData.bits.B1 = LSS.Out1;
	txData.bits.B2 = LSS.Out2;
	txData.bits.B3 = LSS.Out3;
	txData.bits.B4 = LSS.Out4;
	txData.bits.B5 = LSS.Out5;
	txData.bits.B6 = LSS.Out6;
	txData.bits.B7 = LSS.Out7;
	txData.bits.B8 = LSS.Out8;
	txData.bits.B9 = LSS.Out9;
	txData.bits.B10 = LSS.Out10;
	txData.bits.B11 = LSS.Out11;
	txData.bits.B12 = LSS.Out12;
	txData.bits.B13 = LSS.Out13;
	txData.bits.B14 = LSS.Out14;
	txData.bits.B15 = LSS.Out15;
	txData.byte[2] = MC33996_ON_OFF_CONTROL_REGISTER;
	if(MC33996_WriteRegister(&txData, &rxData) != MC33996_OK){return MC33996_ERROR;}


	return MC33996_OK;
}

/**
  * @brief  .
  * @retval @ref MC33996_Status_t
  */
MC33996_Status_t MC33996_Reset(MC33996_SO_respond_t* respond){
	MC33996_data_t txData;
	MC33996_data_t rxData;

	txData.byte[0] = 0;
	txData.byte[1] = 0;
	txData.byte[2] = MC33996_RESET_REGISTER;
	if(MC33996_WriteRegister(&txData, &rxData) != MC33996_OK){return MC33996_ERROR;}

	/* respond data */
	MC33996_respond_data(respond,&rxData);

	return MC33996_OK;
}

/* Private fuctions -----------------------------------------------------*/
static MC33996_Status_t MC33996_WriteRegister(MC33996_data_t* txData,MC33996_data_t* rxData){
	MC33996_Status_t status = MC33996_ERROR;
	uint8_t txFrame[3] = {0,0,0};
	uint8_t rxFrame[3] = {0,0,0};

	txFrame[MC33996_SPI_BIT_7_0] = txData->byte[0];
	txFrame[MC33996_SPI_BIT_15_8] = txData->byte[1];
	txFrame[MC33996_SPI_BIT_24_16] = txData->byte[2];

	status = MC33996_SPI_Transfer_Data(txFrame,rxFrame);


	rxData->byte[0] = rxFrame[MC33996_SPI_BIT_7_0];
	rxData->byte[1] = rxFrame[MC33996_SPI_BIT_15_8];
	rxData->byte[2] = rxFrame[MC33996_SPI_BIT_24_16];

	return(status);

}


static void MC33996_respond_data(MC33996_SO_respond_t* respond,MC33996_data_t* rxData){
	respond->Out0 = rxData->bits.B0;
	respond->Out1 = rxData->bits.B1;
	respond->Out2 = rxData->bits.B2;
	respond->Out3 = rxData->bits.B3;
	respond->Out4 = rxData->bits.B4;
	respond->Out5 = rxData->bits.B5;
	respond->Out6 = rxData->bits.B6;
	respond->Out7 = rxData->bits.B7;
	respond->Out8 = rxData->bits.B8;
	respond->Out9 = rxData->bits.B9;
	respond->Out10 = rxData->bits.B10;
	respond->Out11 = rxData->bits.B11;
	respond->Out12 = rxData->bits.B12;
	respond->Out13 = rxData->bits.B13;
	respond->Out14 = rxData->bits.B14;
	respond->Out15 = rxData->bits.B15;
	respond->Over_Voltage = rxData->bits.B22;
	respond->Any_Fault = rxData->bits.B23;
}

