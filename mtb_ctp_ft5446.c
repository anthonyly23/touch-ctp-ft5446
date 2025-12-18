/*******************************************************************************
* \file mtb_ctp_ft5446.c
* \version 1.0.0
*
* \brief
* Provides implementation of the FT5446 CTP driver library.
*
********************************************************************************
* \copyright
* Copyright (c) 2025 Infineon Technologies AG
* SPDX-License-Identifier: Apache-2.0
*
* Licensed under the Apache License, Version 2.0 (the "License");
* you may not use this file except in compliance with the License.
* You may obtain a copy of the License at
*
*     http://www.apache.org/licenses/LICENSE-2.0
*
* Unless required by applicable law or agreed to in writing, software
* distributed under the License is distributed on an "AS IS" BASIS,
* WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
* See the License for the specific language governing permissions and
* limitations under the License.
*******************************************************************************/

/*******************************************************************************
* Header Files
*******************************************************************************/
#include "mtb_ctp_ft5446.h"


/*******************************************************************************
* Macros
*******************************************************************************/
#define GPIO_LOW                           (0U)
#define GPIO_HIGH                          (1U)

#define BYTE_SHIFT                         (8U)
#define BIT_MASK                           (0x3FFF)
#define I2C_TIMEOUT_COUNT                  (5U)
#define RETRY_COUNT                        (5U)
#define I2C_DELAY_MS                       (1U)
#define RESET_VAL                          (0U)
#define SET_VAL                            (1U)

#define RST_PIN_LOW_HOLD_TIME_MS           (50U)
#define INITIALIZATION_TIME_MS             (100U)
#define READ_DELAY_MS                      (2U)

/* Combine I2C controller error statuses in single mask  */
#define I2C_CONTROLLER_ERROR_MASK          (CY_SCB_I2C_MASTER_DATA_NAK | \
                                            CY_SCB_I2C_MASTER_ADDR_NAK | \
                                            CY_SCB_I2C_MASTER_ARB_LOST | \
                                            CY_SCB_I2C_MASTER_ABORT_START | \
                                            CY_SCB_I2C_MASTER_BUS_ERR)


/*******************************************************************************
* Global Variables
*******************************************************************************/
static mtb_ctp_ft5446_config_t* ctp_config = NULL;


/*******************************************************************************
* Function Prototypes
*******************************************************************************/
static cy_en_scb_i2c_status_t _mtb_ctp_ft5446_i2c_controller_write(uint8_t* write_buffer,
                                                                   uint32_t buff_size);
static cy_en_scb_i2c_status_t _mtb_ctp_ft5446_i2c_controller_read(uint8_t* read_buffer,
                                                                  uint32_t buff_size);
static cy_en_scb_i2c_status_t _mtb_ctp_ft5446_is_alive(void);
static cy_en_scb_i2c_status_t _mtb_ctp_ft5446_read_raw_touch_data(uint32_t* touch_data);
void _mtb_ctp_ft5446_irq_handler(void);


/*****************************************************************************
* _mtb_ctp_ft5446_i2c_controller_write
*****************************************************************************/
static cy_en_scb_i2c_status_t _mtb_ctp_ft5446_i2c_controller_write(uint8_t* write_buffer,
                                                                   uint32_t buff_size)
{
    cy_stc_scb_i2c_master_xfer_config_t transfer_config;
    cy_en_scb_i2c_status_t i2c_status = CY_SCB_I2C_SUCCESS;
    uint8_t retry_count = RETRY_COUNT;
    uint32_t timeout_count;

    CY_ASSERT(NULL != write_buffer);

    /* I2C controller transfer configuration */
    transfer_config.slaveAddress = MTB_FT5446_I2C_ADDR;
    transfer_config.buffer = write_buffer;
    transfer_config.bufferSize = buff_size;
    transfer_config.xferPending = false;

    do
    {
        /* Initiate write transaction */
        /* The Start condition is generated to begin this transaction */
        i2c_status = Cy_SCB_I2C_MasterWrite(ctp_config->scb_instance, &transfer_config,
                                            ctp_config->i2c_context);

        if (CY_SCB_I2C_SUCCESS == i2c_status)
        {
            /* Timeout for I2C transaction */
            timeout_count = I2C_TIMEOUT_COUNT;
            /* Wait until controller completes write transfer or time out has occurred */
            do
            {
                i2c_status = (cy_en_scb_i2c_status_t)Cy_SCB_I2C_MasterGetStatus(
                    ctp_config->scb_instance,
                    ctp_config->i2c_context);
                Cy_SysLib_Delay(I2C_DELAY_MS);
                timeout_count--;
            } while ((CY_SCB_I2C_MASTER_BUSY & i2c_status) && timeout_count);

            if ((!(I2C_CONTROLLER_ERROR_MASK & i2c_status))
                && (transfer_config.bufferSize
                    == Cy_SCB_I2C_MasterGetTransferCount(ctp_config->scb_instance,
                                                         ctp_config->i2c_context)))
            {
                i2c_status = CY_SCB_I2C_SUCCESS;
                retry_count = RESET_VAL;
            }
            else
            {
                /* Timeout/error recovery */
                Cy_SCB_I2C_Disable(ctp_config->scb_instance, ctp_config->i2c_context);
                Cy_SCB_I2C_Enable(ctp_config->scb_instance);
                retry_count--;
            }
        }
        else
        {
            retry_count--;
        }
    } while (retry_count);

    return i2c_status;
}


/*****************************************************************************
* _mtb_ctp_ft5446_i2c_controller_read
*****************************************************************************/
static cy_en_scb_i2c_status_t _mtb_ctp_ft5446_i2c_controller_read(uint8_t* read_buffer,
                                                                  uint32_t buff_size)
{
    cy_stc_scb_i2c_master_xfer_config_t transfer_config;
    cy_en_scb_i2c_status_t i2c_status = CY_SCB_I2C_SUCCESS;
    uint8_t retry_count = RETRY_COUNT;
    uint32_t timeout_count;

    CY_ASSERT(NULL != read_buffer);

    /* I2C controller transfer configuration */
    transfer_config.slaveAddress = MTB_FT5446_I2C_ADDR;
    transfer_config.buffer = read_buffer;
    transfer_config.bufferSize = buff_size;
    transfer_config.xferPending = false;

    do
    {
        /* Initiate read transaction. */
        i2c_status = Cy_SCB_I2C_MasterRead(ctp_config->scb_instance, &transfer_config,
                                           ctp_config->i2c_context);

        if (CY_SCB_I2C_SUCCESS == i2c_status)
        {
            /* Timeout for I2C transaction */
            timeout_count = I2C_TIMEOUT_COUNT;
            /* Wait until controller complete read transfer or time out has occurred */
            do
            {
                i2c_status = (cy_en_scb_i2c_status_t)Cy_SCB_I2C_MasterGetStatus(
                    ctp_config->scb_instance,
                    ctp_config->i2c_context);
                Cy_SysLib_Delay(I2C_DELAY_MS);
                timeout_count--;
            } while ((CY_SCB_I2C_MASTER_BUSY & i2c_status) && timeout_count);

            if (!(I2C_CONTROLLER_ERROR_MASK & i2c_status))
            {
                i2c_status = CY_SCB_I2C_SUCCESS;
                retry_count = RESET_VAL;
            }
            else
            {
                /* Timeout/error recovery */
                Cy_SCB_I2C_Disable(ctp_config->scb_instance, ctp_config->i2c_context);
                Cy_SCB_I2C_Enable(ctp_config->scb_instance);
                retry_count--;
            }
        }
        else
        {
            retry_count--;
        }
    } while (retry_count);

    return i2c_status;
}


/*****************************************************************************
* _mtb_ctp_ft5446_is_alive
*****************************************************************************/
static cy_en_scb_i2c_status_t _mtb_ctp_ft5446_is_alive(void)
{
    cy_en_scb_i2c_status_t status = CY_SCB_I2C_SUCCESS;
    uint8_t cmd = (uint8_t)MTB_FT5446_REG_LIB_CHIP_VENDOR_ID;
    uint8_t chipID[1] = { (uint8_t)RESET_VAL };

    /* Send I2C packet with command to the target */
    status = _mtb_ctp_ft5446_i2c_controller_write(&cmd, sizeof(cmd));

    if (CY_SCB_I2C_SUCCESS == status)
    {
        status = _mtb_ctp_ft5446_i2c_controller_read(chipID, 1);
        if (CY_SCB_I2C_SUCCESS == status)
        {
            if (*chipID != MTB_FT5446_VENDOR_ID)
            {
                status = CY_SCB_I2C_BAD_PARAM;
            }
        }
    }

    return status;
}


/*****************************************************************************
* _mtb_ctp_ft5446_read_raw_touch_data
*****************************************************************************/
static cy_en_scb_i2c_status_t _mtb_ctp_ft5446_read_raw_touch_data(uint32_t* touch_data)
{
    cy_en_scb_i2c_status_t i2c_status = CY_SCB_I2C_SUCCESS;
    uint8_t get_touch_cmd = (uint8_t)MTB_FT5446_REG_TOUCH1_XH;
    uint8_t i2cRx[4] = { (uint8_t)RESET_VAL };

    CY_ASSERT(NULL != touch_data);

    i2c_status = _mtb_ctp_ft5446_i2c_controller_write(&get_touch_cmd, sizeof(get_touch_cmd));
    if (CY_SCB_I2C_SUCCESS == i2c_status)
    {
        i2c_status = _mtb_ctp_ft5446_i2c_controller_read(i2cRx, 4);
        *touch_data = (i2cRx[0] << 24) | (i2cRx[1] << 16) | (i2cRx[2] << 8) | i2cRx[3];
    }

    ctp_config->touch_event = false;

    return i2c_status;
}


/*****************************************************************************
* _mtb_ctp_ft5446_irq_handler
*****************************************************************************/
void _mtb_ctp_ft5446_irq_handler(void)
{
    if ((NULL != ctp_config) && Cy_GPIO_GetInterruptStatus(ctp_config->irq_port,
                                                           ctp_config->irq_pin))
    {
        ctp_config->touch_event = true;
        Cy_GPIO_ClearInterrupt(ctp_config->irq_port, ctp_config->irq_pin);
    }
}


/*****************************************************************************
* mtb_ctp_ft5446_init
*****************************************************************************/
cy_rslt_t mtb_ctp_ft5446_init(mtb_ctp_ft5446_config_t* ctp_ft5446_config)
{
    cy_rslt_t status = CY_RSLT_SUCCESS;
    uint8_t retry_count = RETRY_COUNT;

    CY_ASSERT(NULL != ctp_ft5446_config);

    ctp_config = ctp_ft5446_config;
    ctp_config->touch_event = false;

    cy_stc_sysint_t ctp_irq_cfg =
        { .intrSrc = ctp_config->irq_num, .intrPriority = MTB_CTP_FT5446_IRQ_PRIORITY };


    /* Initialize the RESET GPIO pin with initial value as HIGH */
    Cy_GPIO_Pin_FastInit(
        ctp_config->rst_port,
        ctp_config->rst_pin,
        CY_GPIO_DM_STRONG_IN_OFF,
        GPIO_HIGH,
        HSIOM_SEL_GPIO);

    /* Perform reset sequence to enable FT5446 touch controller */
    Cy_GPIO_Write(ctp_config->rst_port, ctp_config->rst_pin, GPIO_LOW);
    Cy_SysLib_Delay(RST_PIN_LOW_HOLD_TIME_MS);
    Cy_GPIO_Write(ctp_config->rst_port, ctp_config->rst_pin, GPIO_HIGH);
    Cy_SysLib_Delay(INITIALIZATION_TIME_MS);

    do
    {
        /* Check whether FT5446 touch controller is alive or not */
        status = (cy_rslt_t)_mtb_ctp_ft5446_is_alive();
        if (CY_RSLT_SUCCESS != status)
        {
            retry_count--;
        }
        else
        {
            retry_count = RESET_VAL;
        }
    } while (retry_count);

    if (CY_RSLT_SUCCESS == status)
    {
        /* Initialize IRQ pin and configure touch interrupt */
        Cy_GPIO_Pin_FastInit(ctp_config->irq_port, ctp_config->irq_pin, CY_GPIO_DM_PULLUP,
                             GPIO_HIGH, HSIOM_SEL_GPIO);
        Cy_GPIO_SetInterruptEdge(ctp_config->irq_port, ctp_config->irq_pin, CY_GPIO_INTR_FALLING);
        Cy_GPIO_SetInterruptMask(ctp_config->irq_port, ctp_config->irq_pin, SET_VAL);
        Cy_SysInt_Init(&ctp_irq_cfg, &_mtb_ctp_ft5446_irq_handler);
        NVIC_EnableIRQ(ctp_irq_cfg.intrSrc);
    }
    else
    {
        status = CY_RSLT_FT5446_DEV_ERR;
    }

    return status;
}


/*****************************************************************************
* mtb_ctp_ft5446_get_single_touch
*****************************************************************************/
cy_rslt_t mtb_ctp_ft5446_get_single_touch(int* touch_x, int* touch_y)
{
    cy_rslt_t result = CY_RSLT_SUCCESS;
    static uint16_t last_touch_x = RESET_VAL;
    static uint16_t last_touch_y = RESET_VAL;
    uint16_t current_touch_x = RESET_VAL;
    uint16_t current_touch_y = RESET_VAL;
    uint32_t touch_data = { (uint8_t)RESET_VAL };

    CY_ASSERT(NULL != touch_x);
    CY_ASSERT(NULL != touch_y);

    result = (cy_rslt_t)_mtb_ctp_ft5446_read_raw_touch_data(&touch_data);
    if (CY_RSLT_SUCCESS == result)
    {
        current_touch_x = (touch_data & 0x0FFF0000) >> 16;
        current_touch_y = touch_data & 0x00000FFF;

        /* To check the last touch position is equal to the current touch position */
        if ((last_touch_x != current_touch_x) || (last_touch_y != current_touch_y))
        {
            *touch_x = (int)((current_touch_x * MTB_CTP_TOUCH_RESOLUTION_X) / MTB_TP_MAX_VAL_X);
            *touch_y = (int)((current_touch_y * MTB_CTP_TOUCH_RESOLUTION_Y) / MTB_TP_MAX_VAL_Y);
            last_touch_x = current_touch_x;
            last_touch_y = current_touch_y;
        }
        else
        {
            result = (cy_rslt_t)CY_RSLT_FT5446_NO_TOUCH;
        }
    }

    return result;
}


/*****************************************************************************
* mtb_ctp_ft5446_deinit
*****************************************************************************/
void mtb_ctp_ft5446_deinit(void)
{
    CY_ASSERT(NULL != ctp_config);

    /* Disable CTP IRQ*/
    NVIC_DisableIRQ(ctp_config->irq_num);

    /* Drive CTP RESET pin to LOW and Hi-Z*/
    Cy_GPIO_Write(ctp_config->rst_port, ctp_config->rst_pin, GPIO_LOW);
    Cy_GPIO_SetDrivemode(ctp_config->rst_port, ctp_config->rst_pin, CY_GPIO_DM_ANALOG);

    /* Drive CTP IRQ pin to LOW and Hi-Z*/
    Cy_GPIO_Write(ctp_config->irq_port, ctp_config->irq_pin, GPIO_LOW);
    Cy_GPIO_SetDrivemode(ctp_config->irq_port, ctp_config->irq_pin, CY_GPIO_DM_ANALOG);
}


/* [] END OF FILE */
