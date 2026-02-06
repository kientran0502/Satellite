/****************************************************************************************************/

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Private Include~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
#include "stdbool.h"
#include "i2c_io.h"

//#include "bsp_board.h"

#include "peripheral/pio/plib_pio.h"
#include "packs/ATSAMV71Q21B_DFP/component/twihs.h"


//#include "delay.h"

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Private Defines ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
#define I2C_MAX_BUS_NUMBER 3

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Private Prototype ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Private Enum ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */

//static i2c_context_t i2c_ctx[I2C_MAX_BUS_NUMBER];

static twihs_registers_t* const i2c_periph[I2C_MAX_BUS_NUMBER] =
{
    TWIHS0_REGS,
    TWIHS1_REGS,
    TWIHS2_REGS
};

/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Public Variables ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
/* ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ Public Function ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ */
static int i2c_timeout_tick(uint32_t timeout)
{
    if (timeout == 0U)
    {
        return 0;
    }

//    I2C_DELAY_1MS();  // define á»? board.h
    timeout--;

    return 1;
}

static uint32_t bsp_core_init_io_expander_i2c(struct i2c_io_t *me)
{
    if (!me)
    {
        return 0;
    }

    const uint32_t port = me->ui32I2cPort;

    if (port > I2C_MAX_BUS_NUMBER)
    {
        return 0;
    }

    twihs_registers_t* base = i2c_periph[port];

        // Reset the i2c Module
    base->TWIHS_CR = TWIHS_CR_SWRST_Msk;

    // Disable the I2C Master/Slave Mode
    base->TWIHS_CR = TWIHS_CR_MSDIS_Msk | TWIHS_CR_SVDIS_Msk;

    // Set Baud rate
    base->TWIHS_CWGR = (TWIHS_CWGR_HOLD_Msk & base->TWIHS_CWGR) | TWIHS_CWGR_CLDIV(192) | TWIHS_CWGR_CHDIV(177) | TWIHS_CWGR_CKDIV(0);

    // Starts the transfer by clearing the transmit hold register
    base->TWIHS_CR = TWIHS_CR_THRCLR_Msk;

    // Disable TXRDY, TXCOMP and RXRDY interrupts
    base->TWIHS_IDR = TWIHS_IDR_TXCOMP_Msk | TWIHS_IDR_TXRDY_Msk | TWIHS_IDR_RXRDY_Msk;

    // Enables interrupt on nack and arbitration lost
    base->TWIHS_IER = TWIHS_IER_NACK_Msk | TWIHS_IER_ARBLST_Msk;

    // Enable Master Mode
    base->TWIHS_CR = TWIHS_CR_MSEN_Msk;
    
    return 1;
}

// static void bsp_core_init_io_expander_i2c(void)
// {
    // lpi2c_master_config_t i2c_masterConfig;

    // /* clang-format off */
    // const clock_root_config_t lpi2cClkCfg =
    // {
    //     .clockOff = false,
	//     .mux = 0, // 24MHz oscillator source
	//     .div = 1
    // };
    // /* clang-format on */

    // CLOCK_SetRootClock(IO_EXPAN_CLOCK_ROOT, &lpi2cClkCfg);
    // CLOCK_EnableClock(IO_EXPAN_CLOCK_GATE);

    // /*
    //  * i2c_masterConfig.debugEnable = false;
    //  * i2c_masterConfig.ignoreAck = false;
    //  * i2c_masterConfig.pinConfig = kLPI2C_2PinOpenDrain;
    //  * i2c_masterConfig.baudRate_Hz = 100000U;
    //  * i2c_masterConfig.busIdleTimeout_ns = 0;
    //  * i2c_masterConfig.pinLowTimeout_ns = 0;
    //  * i2c_masterConfig.sdaGlitchFilterWidth_ns = 0;
    //  * i2c_masterConfig.sclGlitchFilterWidth_ns = 0;
    //  */
    // LPI2C_MasterGetDefaultConfig(&i2c_masterConfig);

    // /* Change the default baudrate configuration */
    // i2c_masterConfig.baudRate_Hz = IO_EXPAN_BAUDRATE_HZ;

    // /* Initialize the LPI2C master peripheral */
    // LPI2C_MasterInit(IO_EXPAN_BASE, &i2c_masterConfig, IO_EXPAN_CLK_FREQ);

    // // i2c_io_init(&io_expander_i2c);
    // // i2c_io_init(&heater_i2c);
// }

static void bsp_core_init_sensor_i2c(void)
{
    // lpi2c_master_config_t i2c_masterConfig;

    // /* clang-format off */
    // const clock_root_config_t lpi2cClkCfg =
    // {
    //     .clockOff = false,
	//     .mux = 0, // 24MHz oscillator source
	//     .div = 1
    // };
    // /* clang-format on */

    // CLOCK_SetRootClock(I2C_SENSOR_CLOCK_ROOT, &lpi2cClkCfg);
    // CLOCK_EnableClock(I2C_SENSOR_CLOCK_GATE);

    // /*
    //  * i2c_masterConfig.debugEnable = false;
    //  * i2c_masterConfig.ignoreAck = false;
    //  * i2c_masterConfig.pinConfig = kLPI2C_2PinOpenDrain;
    //  * i2c_masterConfig.baudRate_Hz = 100000U;
    //  * i2c_masterConfig.busIdleTimeout_ns = 0;
    //  * i2c_masterConfig.pinLowTimeout_ns = 0;
    //  * i2c_masterConfig.sdaGlitchFilterWidth_ns = 0;
    //  * i2c_masterConfig.sclGlitchFilterWidth_ns = 0;
    //  */
    // LPI2C_MasterGetDefaultConfig(&i2c_masterConfig);

    // /* Change the default baudrate configuration */
    // i2c_masterConfig.baudRate_Hz = I2C_SENSOR_BAUDRATE_HZ;

    // /* Initialize the LPI2C master peripheral */
    // LPI2C_MasterInit(I2C_SENSOR_BASE, &i2c_masterConfig, I2C_SENSOR_CLK_FREQ);
}

static void bsp_core_init_pump_i2c(void)
{
    // lpi2c_master_config_t i2c_masterConfig;

    // /* clang-format off */
    // const clock_root_config_t lpi2cClkCfg =
    // {
    //     .clockOff = false,
	//     .mux = 0, // 24MHz oscillator source
	//     .div = 1
    // };
    // /* clang-format on */

    // CLOCK_SetRootClock(I2C_PUMP_CLOCK_ROOT, &lpi2cClkCfg);
    // CLOCK_EnableClock(I2C_PUMP_CLOCK_GATE);

    // /*
    //  * i2c_masterConfig.debugEnable = false;
    //  * i2c_masterConfig.ignoreAck = false;
    //  * i2c_masterConfig.pinConfig = kLPI2C_2PinOpenDrain;
    //  * i2c_masterConfig.baudRate_Hz = 100000U;
    //  * i2c_masterConfig.busIdleTimeout_ns = 0;
    //  * i2c_masterConfig.pinLowTimeout_ns = 0;
    //  * i2c_masterConfig.sdaGlitchFilterWidth_ns = 0;
    //  * i2c_masterConfig.sclGlitchFilterWidth_ns = 0;
    //  */
    // LPI2C_MasterGetDefaultConfig(&i2c_masterConfig);

    // /* Change the default baudrate configuration */
    // i2c_masterConfig.baudRate_Hz = I2C_PUMP_BAUDRATE_HZ;

    // /* Initialize the LPI2C master peripheral */
    // LPI2C_MasterInit(I2C_PUMP_BASE, &i2c_masterConfig, I2C_PUMP_CLK_FREQ);
}

static int i2c_try_send_stop(i2c_io_t *me)
{
    // twihs_registers_t* base = i2c_periph[me->ui32I2cPort];
    // if (!base)
    // {
    //     return 0;
    // }

    // base->TWIHS_CR = TWIHS_CR_STOP;

    // while (!(base->TWIHS_SR & TWIHS_SR_TXCOMP_Msk))
    // {
    //     if (!i2c_timeout_tick(I2C_TIMEOUT_MS))
    //         return 0;
    // }
    return 1;
}

static void i2c_reset(i2c_io_t *me)
{
    // twihs_registers_t* base = i2c_periph[me->ui32I2cPort];
    // if (!base)
    // {
    //     return;
    // }
    // base->TWIHS_CR = TWIHS_CR_SWRST;
}

static void i2c_gpio_bus_recovery(void)
{
    // // SDA high, SCL output
    // sda_high();

    // for (int i = 0; i < 9; i++)
    // {
    //     scl_high();
    //     delay_us(5);
    //     scl_low();
    //     delay_us(5);
    // }

    // // STOP condition
    // sda_low();
    // delay_us(5);
    // scl_high();
    // delay_us(5);
    // sda_high();
}

static uint32_t i2c_recovery(struct i2c_io_t *me)
{
    if (!me)
    {
        return 0;
    }

    const uint32_t port = me->ui32I2cPort;

    if (port > I2C_MAX_BUS_NUMBER)
    {
        return 0;
    }


        // Level 1: STOP
     if (i2c_try_send_stop(me))
         return 1;

    // // Level 2: reset + reinit
     i2c_reset(me);
    // i2c_twihs_reinit(base);

    // // Level 3: GPIO bus recovery
     i2c_gpio_bus_recovery();
    // i2c_twihs_reinit(base);


    switch (port)
    {
    case 0:
        bsp_core_init_io_expander_i2c(me);
        break;
    case 1:
        bsp_core_init_sensor_i2c();
        break;
    case 2:
        bsp_core_init_pump_i2c();
        break;
    
    default:
        break;
    }    

    return 0;
}


uint32_t i2c_io_send(struct i2c_io_t *me, uint8_t ui8SlaveAddr, const char *buf, int count)
{
    if (!me || !buf || count <= 0)
    {
        return 0;
    }

    const uint32_t port = me->ui32I2cPort;

    if (port > I2C_MAX_BUS_NUMBER)
    {
        i2c_recovery(me);             
        return 0;
    }

    twihs_registers_t* base = i2c_periph[port];
    if (!base)
    {
        i2c_recovery(me);      
        return 0;
    }

        /* Wait bus idle */
    while (!(base->TWIHS_SR & TWIHS_SR_TXCOMP_Msk))
    {
        if(!i2c_timeout_tick(I2C_TIMEOUT_MS))
        {
            i2c_recovery(me);
            return 0;
        }
    }

    base->TWIHS_MMR = TWIHS_MMR_DADR(ui8SlaveAddr) | TWIHS_MMR_IADRSZ(0);
        
    // Multi-Byte Write
    for(int i = 0; i < count; i++)
    {
        while((base->TWIHS_SR & TWIHS_SR_TXRDY_Msk) == 0U)
        {
            if(!i2c_timeout_tick(I2C_TIMEOUT_MS))
            {
                i2c_recovery(me);
                return 0;
            }
        }
        base->TWIHS_THR = TWIHS_THR_TXDATA(buf[i]);
    }

    base->TWIHS_CR = TWIHS_CR_STOP_Msk;

    while (!(base->TWIHS_SR & TWIHS_SR_TXCOMP_Msk))
    {
        if(!i2c_timeout_tick(I2C_TIMEOUT_MS))
        {
            i2c_recovery(me);      
            return 0;
        }
    }

    return (uint32_t)count;
}

uint32_t i2c_io_recv(struct i2c_io_t *me, uint8_t ui8SlaveAddr, char *buf, int count)
{
    if (!me || !buf || count <= 0)
    {
        return 0;
    }

    const uint32_t port = me->ui32I2cPort;
    if (port > I2C_MAX_BUS_NUMBER)
    {
        i2c_recovery(me);
        return 0;
    }

    twihs_registers_t* base = i2c_periph[port];
    if (!base)
    {
        i2c_recovery(me);
        return 0;
    }

        /* 1. Set slave addr + READ */
    base->TWIHS_MMR = TWIHS_MMR_DADR(ui8SlaveAddr) | TWIHS_MMR_IADRSZ(0) | TWIHS_MMR_MREAD(1);

        /* 2. Send START */
    base->TWIHS_CR = TWIHS_CR_START_Msk;

    for (uint32_t i = 0; i < count; i++)
    {
        /* If last byte â?? issue STOP before read */
        if (i == count - 1)
        {
            base->TWIHS_CR = TWIHS_CR_STOP_Msk;
        }

        /* Wait RX ready */
        while (!(base->TWIHS_SR & TWIHS_SR_RXRDY_Msk))
        {
            if(!i2c_timeout_tick(I2C_TIMEOUT_MS))
            {
                i2c_recovery(me);
                return 0;
            }
        }

        buf[i] = (uint8_t)base->TWIHS_RHR;
    }

        /* 3. Wait transfer complete */
    while (!(base->TWIHS_SR & TWIHS_SR_TXCOMP_Msk))
    {
        if(!i2c_timeout_tick(I2C_TIMEOUT_MS))
        {
            i2c_recovery(me);
            return 0;
        }
    }
    return (uint32_t)count;
}