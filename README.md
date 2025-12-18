# FT5446 4-inch capacitive touch panel driver

### Overview

This library provides basic set of functions to support Capacitive Touch Panel (CTP) of Rocktech 4-inch display driven by [FT5446](https://www.displayfuture.com/Display/datasheet/controller/FT5x46.pdf) CTP controller. This 480 x 480 matrix touch panel is used with PSOC&trade; Edge HMI Kit.


### Quick start

Follow these steps to add the driver in an application for PSOC&trade; Edge E84 MCU HMI Kit.

1. Create a [PSOC&trade; Edge MCU: Empty application](https://github.com/Infineon/mtb-example-psoc-edge-empty-app) or by following the steps from "Create a new application" section from the [AN235935 – Getting started with PSOC&trade; Edge E84 MCU on ModusToolbox&trade;](https://www.infineon.com/AN235935) application note
2. Add the *touch-ctp-ft5446* library to this application using Library Manager
3. Use the driver as shown in the following code snippet:

    ```cpp
    #include "cybsp.h"
    #include "mtb_ctp_ft5446.h"

    cy_stc_scb_i2c_context_t i2c_controller_context;

    /* SCB - I2C IRQ configuration. */
    cy_stc_sysint_t i2c_scb_irq_cfg =
    {
        .intrSrc        = CYBSP_I2C_DISPLAY_CONTROLLER_IRQ,
        .intrPriority   = 2U
    };

    /* FT5446 touch controller configuration. */
    mtb_ctp_ft5446_config_t ctp_ft5446_config =
    {
        .scb_instance     = CYBSP_I2C_DISPLAY_CONTROLLER_HW,
        .i2c_context      = &i2c_controller_context,
        .rst_port         = CYBSP_DISP_TP_RST_PORT,
        .rst_pin          = CYBSP_DISP_TP_RST_PIN,
        .irq_port         = CYBSP_DISP_TP_INT_PORT,
        .irq_pin          = CYBSP_DISP_TP_INT_PIN,
        .irq_num          = CYBSP_DISP_TP_INT_IRQ,
        .touch_event      = false
    };


    void i2c_interrupt_callback(void)
    {
        Cy_SCB_I2C_Interrupt(CYBSP_I2C_DISPLAY_CONTROLLER_HW, &i2c_controller_context);
    }


    int main(void)
    {
        cy_rslt_t result;
        cy_en_scb_i2c_status_t i2c_status;
        static int touch_x = 0;
        static int touch_y = 0;

        /* Initializes the device and board peripherals. */
        result = cybsp_init();
        if (CY_RSLT_SUCCESS != result)
        {
            CY_ASSERT(0);
        }

        /* Enables global interrupts. */
        __enable_irq();

        /* Initialize I2C controller. */
        i2c_status = Cy_SCB_I2C_Init(CYBSP_I2C_DISPLAY_CONTROLLER_HW,
                                     &CYBSP_I2C_DISPLAY_CONTROLLER_config, &i2c_controller_context);
        if (CY_SCB_I2C_SUCCESS != i2c_status)
        {
            CY_ASSERT(0);
        }

        /* Initialize I2C interrupts. */
        Cy_SysInt_Init(&i2c_scb_irq_cfg, &i2c_interrupt_callback);
        NVIC_EnableIRQ(i2c_scb_irq_cfg.intrSrc);

        /* Enables I2C. */
        Cy_SCB_I2C_Enable(CYBSP_I2C_DISPLAY_CONTROLLER_HW);

        /* Initializes FT5446 touch driver. */
        result = mtb_ctp_ft5446_init(&ctp_ft5446_config);
        if (CY_RSLT_SUCCESS != result)
        {
            CY_ASSERT(0);
        }

        for (;;)
        {
            /* Checks if touch event is detected. */
            if (ctp_ft5446_config.touch_event)
            {
                /* Reads touch coordinates. */
                result = mtb_ctp_ft5446_get_single_touch(&touch_x, &touch_y);
                if ((CY_RSLT_SUCCESS != result) && (CY_RSLT_FT5446_NO_TOUCH != result))
                {
                    CY_ASSERT(0);
                }
            }
        }
    }
    ```
4. Build the application and program the kit.

> **Note:** To enable graphics support with the 4-inch display, follow steps outlined in the "Quick start" section of the *[display-tft-st7701s](https://github.com/Infineon/display-tft-st7701s/blob/master/README.md)* *README* file.


### More information

For more information, see the following documents:

* [API reference guide](https://infineon.github.io/touch-ctp-ft5446/html/index.html)
* [ModusToolbox&trade; software environment, quick start guide, documentation, and videos](https://www.infineon.com/modustoolbox)
* [AN239191](https://www.infineon.com/AN239191) – Getting started with graphics on PSOC&trade; Edge MCU
* [Infineon Technologies AG](https://www.infineon.com)

---
© 2025, Infineon Technologies AG
