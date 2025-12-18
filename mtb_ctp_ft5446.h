/*******************************************************************************
* \file mtb_ctp_ft5446.h
*
* \brief
* Provides constants, parameter values, and API prototypes for the FT5446
* touch driver library.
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

/**
 * \addtogroup group_board_libs FT5446 Touch Controller
 * \{
 * Basic set of APIs for interacting with the FT5446 touch controller.
 *
 ********************************************************************************
 * \section group_code_snippets Code snippets
 ********************************************************************************
 * * \ref subsection_board_libs_snippet_1
 * * \ref subsection_board_libs_snippet_2
 *
 ********************************************************************************
 * \subsection subsection_board_libs_snippet_1 Snippet 1: Initializing the FT5446
 ********************************************************************************
 * The following snippet demonstrates how to initialize the FT5446 touch controller
 * with I2C and GPIO configurations.
 * \snippet main.c snippet_ft5446_init
 *
 ********************************************************************************
 * \subsection subsection_board_libs_snippet_2 Snippet 2: Reading touch coordinates
 ********************************************************************************
 * The following snippet shows how to read single touch coordinates from the FT5446.
 * \snippet main.c snippet_ft5446_read_touch
 */

#if defined(__cplusplus)
extern "C" {
#endif

/*******************************************************************************
* Included headers
*******************************************************************************/
#include "cy_pdl.h"
#include "cy_result.h"
#include <stdbool.h>

/*******************************************************************************
* Macros
*******************************************************************************/
/**
 * \addtogroup group_macros Macros
 * \{
 */

/**
 * \defgroup group_macros_register_addresses Register addresses
 * Register addresses for the FT5446 touch controller.
 * \{
 */
/** FT5446 Device Mode Register. */
#define MTB_FT5446_REG_DEVICE_MODE          (0x0)

/** FT5446 Gesture ID Register. */
#define MTB_FT5446_REG_GEST_ID              (0x1)

/** FT5446 Status Register. */
#define MTB_FT5446_REG_TD_STATUS            (0x2)

/** FT5446 Touch1 X-coordinate MSB Register. */
#define MTB_FT5446_REG_TOUCH1_XH            (0x3)

/** FT5446 Touch1 X-coordinate LSB Register. */
#define MTB_FT5446_REG_TOUCH1_XL            (0x4)

/** FT5446 Touch1 Y-coordinate MSB Register. */
#define MTB_FT5446_REG_TOUCH1_YH            (0x5)

/** FT5446 Touch1 Y-coordinate LSB Register. */
#define MTB_FT5446_REG_TOUCH1_YL            (0x6)

/** FT5446 Touch2 X-coordinate MSB Register. */
#define MTB_FT5446_REG_TOUCH2_XH            (0x9)

/** FT5446 Touch2 X-coordinate LSB Register. */
#define MTB_FT5446_REG_TOUCH2_XL            (0xA)

/** FT5446 Touch2 Y-coordinate MSB Register. */
#define MTB_FT5446_REG_TOUCH2_YH            (0xB)

/** FT5446 Touch2 Y-coordinate LSB Register. */
#define MTB_FT5446_REG_TOUCH2_YL            (0xC)

/** FT5446 Touch3 X-coordinate MSB Register. */
#define MTB_FT5446_REG_TOUCH3_XH            (0xF)

/** FT5446 Touch3 X-coordinate LSB Register. */
#define MTB_FT5446_REG_TOUCH3_XL            (0x10)

/** FT5446 Touch3 Y-coordinate MSB Register. */
#define MTB_FT5446_REG_TOUCH3_YH            (0x11)

/** FT5446 Touch3 Y-coordinate LSB Register. */
#define MTB_FT5446_REG_TOUCH3_YL            (0x12)

/** FT5446 Touch4 X-coordinate MSB Register. */
#define MTB_FT5446_REG_TOUCH4_XH            (0x15)

/** FT5446 Touch4 X-coordinate LSB Register. */
#define MTB_FT5446_REG_TOUCH4_XL            (0x16)

/** FT5446 Touch4 Y-coordinate MSB Register. */
#define MTB_FT5446_REG_TOUCH4_YH            (0x17)

/** FT5446 Touch4 Y-coordinate LSB Register. */
#define MTB_FT5446_REG_TOUCH4_YL            (0x18)

/** FT5446 Touch5 X-coordinate MSB Register. */
#define MTB_FT5446_REG_TOUCH5_XH            (0x1B)

/** FT5446 Touch5 X-coordinate LSB Register. */
#define MTB_FT5446_REG_TOUCH5_XL            (0x1C)

/** FT5446 Touch5 Y-coordinate MSB Register. */
#define MTB_FT5446_REG_TOUCH5_YH            (0x1D)

/** FT5446 Touch5 Y-coordinate LSB Register. */
#define MTB_FT5446_REG_TOUCH5_YL            (0x1E)

/** FT5446 Touch Detection Threshold Register. */
#define MTB_FT5446_REG_TOUCH_DET_TH         (0x80)

/** FT5446 Touch Peak Detection Threshold Register. */
#define MTB_FT5446_REG_TOUCH_PEAK_DET_TH    (0x81)

/** FT5446 Touch Threshold Calibration Register. */
#define MTB_FT5446_REG_TOUCH_TH_CAL         (0x82)

/** FT5446 Touch Threshold Water Register. */
#define MTB_FT5446_REG_TOUCH_TH_WATER       (0x83)

/** FT5446 Touch Threshold Temperature Compensation Register. */
#define MTB_FT5446_REG_TOUCH_TH_TEMP_COMP   (0x84)

/** FT5446 Power Control Register. */
#define MTB_FT5446_REG_POWER_CTRL_MODE      (0x86)

/** FT5446 Timer Status Monitor Register. */
#define MTB_FT5446_REG_MONITOR_STATUS_TMR   (0x87)

/** FT5446 Actual Period Monitor Register. */
#define MTB_FT5446_REG_MONITOR_ACT_PERIOD   (0x88)

/** FT5446 Enter Idle Timer Register. */
#define MTB_FT5446_REG_ENTER_IDLE_TIMER     (0x89)

/** FT5446 Auto Calibration Register. */
#define MTB_FT5446_REG_AUTO_CALIB_MODE      (0xA0)

/** FT5446 Version MSB Register. */
#define MTB_FT5446_REG_LIB_VERSION_H        (0xA1)

/** FT5446 Version LSB Register. */
#define MTB_FT5446_REG_LIB_VERSION_L        (0xA2)

/** FT5446 Chip Vendor ID Register. */
#define MTB_FT5446_REG_LIB_CHIP_VENDOR_ID   (0xA3)

/** FT5446 IVT to Host Status Register. */
#define MTB_FT5446_REG_IVT_TO_HOST_STATUS   (0xA4)

/** FT5446 Power Consume Register. */
#define MTB_FT5446_REG_POWER_CONSUME_MODE   (0xA5)

/** FT5446 Firmware ID Register. */
#define MTB_FT5446_REG_FW_ID                (0xA6)

/** FT5446 Running State Register. */
#define MTB_FT5446_REG_RUNNING_STATE        (0xA7)

/** FT5446 CTPM Vendor ID Register. */
#define MTB_FT5446_REG_CTPM_VENDOR_ID       (0xA8)

/** FT5446 Error ID Register. */
#define MTB_FT5446_REG_ERROR_ID             (0xA9)

/** FT5446 Calibration Mode Configuration Register. */
#define MTB_FT5446_REG_CONFIGURE_CAL_MODE   (0xAA)

/** FT5446 Big Area Threshold Register. */
#define MTB_FT5446_REG_BIG_AREA_TH          (0xAE)
/** \} group_macros_register_addresses */

/**
 * \defgroup group_macros_interrupt_modes Interrupt modes
 * Interrupt mode settings for the FT5446 touch controller.
 * \{
 */
/** FT5446 Interrupt Polling Mode Setting (value: 0). */
#define MTB_FT5446_INT_MODE_POLLING         (0)

/** FT5446 Interrupt Trigger Mode Setting (value: 1). */
#define MTB_FT5446_INT_MODE_TRIGGER         (1)
/** \} group_macros_interrupt_modes */

/**
 * \defgroup group_macros_device_config Device configuration
 * Configuration settings for the FT5446 touch controller.
 * \{
 */
/** FT5446 I2C Slave Address (value: 0x38). */
#define MTB_FT5446_I2C_ADDR                 (0x38)

/** Minimum number of bytes for I2C data transfer. */
#define MTB_FT5446_N_DATA_TRANSFER_MIN      (1)

/** Maximum number of bytes for I2C data transfer. */
#define MTB_FT5446_N_DATA_TRANSFER_MAX      (256)

/** Maximum number of gesture items supported. */
#define MTB_FT5446_GESTURE_ITEMS_MAX        (7)
/** \} group_macros_device_config */

/**
 * \defgroup group_macros_event Touch event and coordinate masks
 * Masks and offsets for processing touch events and coordinates.
 * \{
 */
/** FT5446 Touch Pressure Event (value: 0x80). */
#define MTB_FT5446_EVENT_PRESS_DET          (0x80)

/** Mask for extracting touch coordinates (12-bit). */
#define MTB_FT5446_MASK_PRESS_COORD         (0xFFF)

/** Mask for extracting touch event type. */
#define MTB_FT5446_MASK_PRESS_EVENT         (0xC0)

/** Mask for touch detection. */
#define MTB_FT5446_MASK_PRESS_DET           (0xC0)

/** Mask for extracting number of touch points. */
#define MTB_FT5446_MASK_TP_NUM              (0xF)

/** Bit offset for touch event. */
#define MTB_FT5446_OFFSET_PRESS_EVENT       (6)

/** Bit offset for touch ID. */
#define MTB_FT5446_OFFSET_PRESS_ID          (4)

/** Bit offset for device mode. */
#define MTB_FT5446_OFFSET_DEV_MODE          (4)

/** Bit offset for touch reading. */
#define MTB_FT5446_OFFSET_TOUCH_READING     (6)
/** \} group_macros_event */

/**
 * \defgroup group_macros_vendor Vendor and resolution settings
 * Vendor ID and touch resolution settings for the FT5446.
 * \{
 */
/** FT5446 Vendor ID (value: 0x54). */
#define MTB_FT5446_VENDOR_ID                (0x54)

/** X-axis touch resolution (480 pixels). */
#define MTB_CTP_TOUCH_RESOLUTION_X          (480U)

/** Y-axis touch resolution (480 pixels). */
#define MTB_CTP_TOUCH_RESOLUTION_Y          (480U)

/** Maximum X-coordinate value. */
#define MTB_TP_MAX_VAL_X                    (480U)

/** Maximum Y-coordinate value. */
#define MTB_TP_MAX_VAL_Y                    (800U)
/** \} group_macros_vendor */

/**
 * \defgroup group_macros_int_priority Interrupt priority
 * Interrupt priority setting for the FT5446 touch controller.
 * \{
 */
/** FT5446 Interrupt Priority (value: 3). */
#define MTB_CTP_FT5446_IRQ_PRIORITY         (3U)
/** \} group_macros_int_priority */

/**
 * \defgroup group_macros_error_codes Error codes
 * Error codes specific to the FT5446 touch controller driver.
 * \{
 */
/** Base error code for FT5446 driver. */
#define CY_RSLT_FT5446_ERR_BASE             (0x0253)

/** Error code indicating no touch detected. */
#define CY_RSLT_FT5446_NO_TOUCH             \
                CY_RSLT_CREATE(CY_RSLT_TYPE_ERROR, CY_RSLT_FT5446_ERR_BASE, 1)

/** Error code indicating a device error. */
#define CY_RSLT_FT5446_DEV_ERR              \
                CY_RSLT_CREATE(CY_RSLT_TYPE_ERROR, CY_RSLT_FT5446_ERR_BASE, 2)
/** \} group_macros_error_codes */

/** \} group_macros */

/*******************************************************************************
* Data structures
*******************************************************************************/
/**
 * \addtogroup group_data_structures Data structures
 * \{
 */
/**
 * Structure for FT5446 touch controller configuration.
 *
 * This structure holds the configuration parameters for the FT5446 touch controller,
 * including I2C peripheral, reset and interrupt GPIO pins, and touch event status.
 */
typedef struct
{
    CySCB_Type* scb_instance;                   /**< Pointer to the SCB for I2C communication. */
    cy_stc_scb_i2c_context_t* i2c_context;      /**< Pointer to the I2C context structure. */
    GPIO_PRT_Type* rst_port;                    /**< Pointer to the reset pin. */
    uint32_t rst_pin;                           /**< Reset pin number. */
    GPIO_PRT_Type* irq_port;                    /**< Pointer to the interrupt pin. */
    uint32_t irq_pin;                           /**< Interrupt pin for the touch controller. */
    IRQn_Type irq_num;                          /**< Interrupt number for the touch controller. */
    volatile bool touch_event;                  /**< Flag indicating a touch event has occurred. */
} mtb_ctp_ft5446_config_t;
/** \} group_data_structures */

/**
 * \addtogroup group_functions Function prototypes
 * \{
 */
/*******************************************************************************
* Function prototypes
*******************************************************************************/
/**
 * Initializes the FT5446 touch controller.
 *
 * This function initializes the FT5446 touch controller using the provided
 * configuration, setting up I2C communication, reset and interrupt pins, and
 * enabling the touch controller for operation.
 *
 * @param[in] ctp_ft5446_config Pointer to the FT5446 configuration structure
 * @return CY_RSLT_SUCCESS if initialization is successful, else an error code
 *         indicating what went wrong (e.g. CY_RSLT_FT5446_DEV_ERR).
 */
cy_rslt_t mtb_ctp_ft5446_init(mtb_ctp_ft5446_config_t* ctp_ft5446_config);

/**
 * Reads single touch coordinates from the FT5446 touch controller.
 *
 * This function retrieves the X and Y coordinates of a single touch event from
 * the FT5446 touch controller. It returns CY_RSLT_FT5446_NO_TOUCH, if no touch
 * is detected.
 *
 * @param[out] touch_x Pointer to store the X-coordinate of the touch.
 * @param[out] touch_y Pointer to store the Y-coordinate of the touch.
 * @return CY_RSLT_SUCCESS if coordinates are read successfully, else an error code
 *         (e.g. CY_RSLT_FT5446_DEV_ERR).
 */
cy_rslt_t mtb_ctp_ft5446_get_single_touch(int* touch_x, int* touch_y);

/**
 * De-initializes the FT5446 touch controller.
 *
 * This function frees resources allocated during initialization and disables
 * the FT5446 touch controller, including I2C and interrupt configurations.
 */
void mtb_ctp_ft5446_deinit(void);

#if defined(__cplusplus)
}
#endif /* __cplusplus */

/** \} group_functions */

/** \} group_board_libs */

/* [] END OF FILE */
