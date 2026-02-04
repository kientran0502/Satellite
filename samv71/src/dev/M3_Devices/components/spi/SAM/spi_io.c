#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "definitions.h"
#include "M3_Devices/components/spi/spi_io.h"
#include "M0_App/Config/error_codes.h"
#include "packs/ATSAMV71Q21B_DFP/component/spi.h"
//#include "peripheral/pio/plib_pio.h"

#define SPI_MAX_BUS_NUMBER 2

static spi_registers_t * const spi_periph[SPI_MAX_BUS_NUMBER + 1] = {
    NULL,
    SPI0_REGS,
    SPI1_REGS
};

static uint32_t const spi_clock_en[SPI_MAX_BUS_NUMBER + 1] = {
    0,
    ID_SPI0,
    ID_SPI1
};

static void spi_enable_clock(uint32_t spiNum)
{
    if (spiNum == 0 || spiNum > SPI_MAX_BUS_NUMBER)
        return;

    uint32_t id = spi_clock_en[spiNum];

    if (id < 32U)
        PMC_REGS->PMC_PCER0 = (1u << id);
    else
        PMC_REGS->PMC_PCER1 = (1u << (id - 32U));
}

bool 	 spi_io_is_busy(SPI_Io_t *me)
{
	return me->busy;
}

#include "FreeRTOS.h"
#include "task.h"
static bool reg_wait_flag(volatile const uint32_t *reg, uint32_t flag,uint32_t timeout_ms)
{
    TickType_t start = xTaskGetTickCount();
    TickType_t timeout = pdMS_TO_TICKS(timeout_ms);

    while (((*reg) & flag) == 0U)
    {
        if ((xTaskGetTickCount() - start) > timeout)
        {
            return false;
        }
        vTaskDelay(pdMS_TO_TICKS(1));   // nh??ng CPU
    }
    return true;
}


uint32_t spi_io_transfer_sync(SPI_Io_t *me, uint8_t	*pui8TxBuff, uint8_t *pui8RxBuff, uint32_t ui32Length)
{
//    if (me->busy) return ERROR_SPI_BUSY;
	me->busy = true;
    
    spi_registers_t *spi = spi_periph[me->ui32SpiPort];
    spi_enable_clock(me->ui32SpiPort);
    
    uint32_t i;
    uint8_t data = 0;
    for (i = 0; i < ui32Length; i++) 
    {
        // Wait for TXE
//        while (!(spi->SPI_SR & SPI_SR_TDRE_Msk)) {}
        if(!reg_wait_flag(&spi->SPI_SR, SPI_SR_TDRE_Msk, 100))
        {
            me->busy = false;
            return ERROR_TIMEOUT;
        }
        data = pui8TxBuff[i];
        spi->SPI_TDR = data;
        // Wait for RXNE
//        while (!(spi->SPI_SR & SPI_SR_RDRF_Msk)) {}
        if(!reg_wait_flag(&spi->SPI_SR, SPI_SR_RDRF_Msk, 100))
        {
            me->busy = false;
            return ERROR_TIMEOUT;
        }
        uint8_t rec = (uint8_t)spi->SPI_RDR;
        pui8RxBuff[i] = rec;
    }
    // Wait for not busy
//    while (!(spi->SPI_SR & SPI_SR_TXEMPTY_Msk)) {}
        if(!reg_wait_flag(&spi->SPI_SR, SPI_SR_TXEMPTY_Msk, 100))
        {
            me->busy = false;
            return ERROR_TIMEOUT;
        }    
    me->busy = false;
    return ERROR_OK;
}

/******************************************************************************/
/*************************** Synchronous Functions ****************************/
/******************************************************************************/

uint32_t spi_io_set_mode(SPI_Io_t *me, uint8_t spi_mode)
{
    if (me == NULL || me->ui32SpiPort == 0 || me->ui32SpiPort > SPI_MAX_BUS_NUMBER)
    {
        return ERROR_INVALID_PARAM;
    }

    // int sem_ret = osSemaphoreTake(&me->lock, 1000);

    // if (sem_ret != pdPASS)
    // {
    //     return (uint32_t)sem_ret;
    // }

    spi_registers_t *spi = spi_periph[me->ui32SpiPort];

    if (!spi)
    {
        // osSemaphoreGiven(&me->lock);
        return ERROR_INVALID_PARAM;
    }

    // delay_init();

    // Ensure module not busy (equiv. to STM32 BSY=0)
    if(!reg_wait_flag(&spi->SPI_SR, SPI_SR_TXEMPTY_Msk, 100))
    {
        return ERROR_TIMEOUT;
    }    
    
        /* Disable SPI */
    spi->SPI_CR = SPI_CR_SPIDIS_Msk;

    /* Select CSR0 (assume NPCS0) */
    uint32_t csr = spi->SPI_CSR[0];

        /* Clear CPOL & NCPHA */
    csr &= ~(SPI_CSR_CPOL_Msk | SPI_CSR_NCPHA_Msk);


    /* Apply mode bits directly (enum already matches SAM bits) */
    if (spi_mode & SPI_CPOL)
        csr |= SPI_CSR_CPOL_Msk;

    if (spi_mode & SPI_NCPHA)
        csr |= SPI_CSR_NCPHA_Msk;

    spi->SPI_CSR[0] = csr;

        /* Enable SPI */
    spi->SPI_CR = SPI_CR_SPIEN_Msk;

    return ERROR_OK;
}


uint32_t spi_io_read_sync(SPI_Io_t *me, uint8_t *pui8RxBuff, uint32_t ui32Length)
{
    spi_registers_t *spi = spi_periph[me->ui32SpiPort];
    spi_enable_clock(me->ui32SpiPort);
    
    uint32_t i;
    for (i = 0; i < ui32Length; i++) {
        // Wait for TXE
//        while (!(spi->SPI_SR & SPI_SR_TDRE_Msk)) {}
        if(!reg_wait_flag(&spi->SPI_SR, SPI_SR_TDRE_Msk, 100))
        {
            return ERROR_TIMEOUT;
        }
        spi->SPI_TDR = 0;//dummy data for clock
        // Wait for RXNE
//        while (!(spi->SPI_SR & SPI_SR_RDRF_Msk)) {}
        if(!reg_wait_flag(&spi->SPI_SR, SPI_SR_RDRF_Msk, 100))
        {
            return ERROR_TIMEOUT;
        }
        uint8_t rec = (uint8_t)spi->SPI_RDR;
        pui8RxBuff[i] = rec;
        }
    // Wait for not busy
//    while (!(spi->SPI_SR & SPI_SR_TXEMPTY_Msk)) {}
        if(!reg_wait_flag(&spi->SPI_SR, SPI_SR_TXEMPTY_Msk, 100))
        {
            return ERROR_TIMEOUT;
        }
    return ERROR_OK;
}

uint32_t spi_io_write_sync(SPI_Io_t *me, uint8_t *pui8TxBuff, uint32_t ui32Length)
{
    spi_registers_t *spi = spi_periph[me->ui32SpiPort];
    spi_enable_clock(me->ui32SpiPort);
    
        /* Enable Master mode, select particular NPCS line for chip select and disable mode fault detection */
    spi->SPI_MR = SPI_MR_MSTR_Msk | SPI_MR_DLYBCS(0)  | SPI_MR_MODFDIS_Msk;
        /* Enable SPI0 */
    spi->SPI_CR = SPI_CR_SPIEN_Msk;
    
    uint32_t i;
    uint8_t data = 0;
    for (i = 0; i < ui32Length; i++) {
        // Wait for TXE
        while (!(spi->SPI_SR & SPI_SR_TDRE_Msk)) {}
//        if(!reg_wait_flag(&spi->SPI_SR, SPI_SR_TDRE_Msk, 100))
//        {
//            return ERROR_TIMEOUT;
//        }
        data = pui8TxBuff[i];
        spi->SPI_TDR = data;
        // Wait for RXNE
        while (!(spi->SPI_SR & SPI_SR_RDRF_Msk)) {}
//        if(!reg_wait_flag(&spi->SPI_SR, SPI_SR_RDRF_Msk, 100))
//        {
//            return ERROR_TIMEOUT;
//        }
        (void)spi->SPI_RDR;
        }
    // Wait for not busy
    while (!(spi->SPI_SR & SPI_SR_TXEMPTY_Msk)) {}
//        if(!reg_wait_flag(&spi->SPI_SR, SPI_SR_TXEMPTY_Msk, 100))
//        {
//            return ERROR_TIMEOUT;
//        }
//    return ERROR_OK;
}


//#include <stddef.h>
//#include <stdbool.h>
//#include <stdlib.h>
//#include "definitions.h"
//
//
//#define SPI_MAX_BUS_NUMBER 2
//
//static spi_registers_t * const spi_periph[SPI_MAX_BUS_NUMBER + 1] = {
//    NULL,
//    SPI0_REGS,
//    SPI1_REGS
//};
//
//static uint32_t const spi_clock_en[SPI_MAX_BUS_NUMBER + 1] = {
//    0,
//    ID_SPI0,
//    ID_SPI1
//};
//
//static void spi_enable_clock(uint32_t spiNum)
//{
//    if (spiNum == 0 || spiNum > SPI_MAX_BUS_NUMBER)
//        return;
//
//    uint32_t id = spi_clock_en[spiNum];
//
//    if (id < 32U)
//        PMC_REGS->PMC_PCER0 = (1u << id);
//    else
//        PMC_REGS->PMC_PCER1 = (1u << (id - 32U));
//}
//
//bool 	 spi_io_is_busy(SPI_Io_t *me)
//{
//	return me->busy;
//}
//
//uint32_t spi_io_transfer_sync(SPI_Io_t *me, uint8_t	*pui8TxBuff, uint8_t *pui8RxBuff, uint32_t ui32Length)
//{
////    if (me->busy) return ERROR_SPI_BUSY;
//	me->busy = true;
//    
//    spi_registers_t *spi = spi_periph[me->ui32SpiPort];
//    spi_enable_clock(me->ui32SpiPort);
//    
//    uint32_t i;
//    uint8_t data = 0;
//    for (i = 0; i < ui32Length; i++) {
//        // Wait for TXE
//        while (!(spi->SPI_SR & SPI_SR_TDRE_Msk)) {}
//        data = pui8TxBuff[i];
//        spi->SPI_TDR = data;
//        // Wait for RXNE
//        while (!(spi->SPI_SR & SPI_SR_RDRF_Msk)) {}
//        uint8_t rec = (uint8_t)spi->SPI_RDR;
//        pui8RxBuff[i] = rec;
//        }
//    // Wait for not busy
//    while (!(spi->SPI_SR & SPI_SR_TXEMPTY_Msk)) {}
//    me->busy = false;
////    return ERROR_OK;
//}
//
///******************************************************************************/
///*************************** Synchronous Functions ****************************/
///******************************************************************************/
//
//uint32_t spi_io_read_sync(SPI_Io_t *me, uint8_t *pui8RxBuff, uint32_t ui32Length)
//{
//    spi_registers_t *spi = spi_periph[me->ui32SpiPort];
//    spi_enable_clock(me->ui32SpiPort);
//    
//    uint32_t i;
//    for (i = 0; i < ui32Length; i++) {
//        // Wait for TXE
//        while (!(spi->SPI_SR & SPI_SR_TDRE_Msk)) {}
//        spi->SPI_TDR = 0;//dummy data for clock
//        // Wait for RXNE
//        while (!(spi->SPI_SR & SPI_SR_RDRF_Msk)) {}
//        uint8_t rec = (uint8_t)spi->SPI_RDR;
//        pui8RxBuff[i] = rec;
//        }
//    // Wait for not busy
//    while (!(spi->SPI_SR & SPI_SR_TXEMPTY_Msk)) {}
////    return ERROR_OK;
//}
//
//uint32_t spi_io_write_sync(SPI_Io_t *me, uint8_t *pui8TxBuff, uint32_t ui32Length)
//{
//    spi_registers_t *spi = spi_periph[me->ui32SpiPort];
//    spi_enable_clock(me->ui32SpiPort);
//    
//    uint32_t i;
//    uint8_t data = 0;
//    for (i = 0; i < ui32Length; i++) {
//        // Wait for TXE
//        while (!(spi->SPI_SR & SPI_SR_TDRE_Msk)) {}
//        data = pui8TxBuff[i];
//        spi->SPI_TDR = data;
//        // Wait for RXNE
//        while (!(spi->SPI_SR & SPI_SR_RDRF_Msk)) {}
//        (void)spi->SPI_RDR;
//        }
//    // Wait for not busy
//    while (!(spi->SPI_SR & SPI_SR_TXEMPTY_Msk)) {}
////    return ERROR_OK;
//}