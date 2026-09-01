/**
 * @file i2c.c
 * @author Joe Krachey (jkrachey@wisc.edu)
 * @brief 
 * @version 0.1
 * @date 2026-05-13
 * 
 * @copyright Copyright (c) 2026
 * 
 */
 #include "i2c.h"
 #include "bsp.h"
 #include "platform_hal.h"

/* Global Variables */

/* There is a single I2C bus used by the dev platform. 
 * Multiple different devices will make use of this bus 
 * so they all share the same I2C object.  Any device
 * MUST use the functions defined in this file to access the I2C bus 
 */
static cyhal_i2c_t I2C_Obj;

// Define the I2C master configuration structure
static cyhal_i2c_cfg_t I2C_Monarch_Config =
{
	CYHAL_I2C_MODE_MASTER,
	0, // address is not used for master mode
	BSP_I2C_FREQUENCY
};

/****** I2C Functions ******/

/******************************************************************************/
/* I2C Initialization                                                         */
/******************************************************************************/
bool i2c_init(void)
{
    cy_rslt_t rslt;

	// Initialize I2C master, set the SDA and SCL pins and assign a new clock
	rslt = cyhal_i2c_init(&I2C_Obj, BSP_PIN_I2C_SDA, BSP_PIN_I2C_SCL, NULL);

	if (rslt != CY_RSLT_SUCCESS)
	{
		return false;
	}

	// Configure the I2C resource to be master
	rslt = cyhal_i2c_configure(&I2C_Obj, &I2C_Monarch_Config);
	if (rslt != CY_RSLT_SUCCESS)
	{
		return false;
	}

	return true;
}

/******************************************************************************/
/* I2C Write Byte                                                             */
/******************************************************************************/
bool i2c_write_u8(uint8_t device_addr, uint8_t reg_addr, uint8_t data)
{
    return true;
}

/******************************************************************************/
/* I2C Write Two Bytes                                                        */
/******************************************************************************/
bool i2c_write_u16(uint8_t device_addr, uint8_t reg_addr, uint16_t data)
{
    return true;
}


/******************************************************************************/
/* I2C Read One Byte                                                          */
/******************************************************************************/
bool i2c_read_u8(uint8_t device_addr, uint8_t reg_addr, uint8_t *data)
{
    return true;
}

/******************************************************************************/
/* I2C Read Two Bytes                                                         */
/******************************************************************************/
bool i2c_read_u16(uint8_t device_addr, uint8_t reg_addr, uint16_t *data)
{
    return true;
}




