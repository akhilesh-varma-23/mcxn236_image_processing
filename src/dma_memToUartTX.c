#include "dma_memToUartTX.h"


static edma_handle_t dma_handle;
static edma_transfer_config_t dma_cfg;
static volatile bool uart_dma_done = false;
edma_channel_config_t dma_channel_cfg;
static void dma_CallBack(edma_handle_t *handle, void *userData, bool transferDone, uint32_t tcds)
{

    if (transferDone)
    {
        uart_dma_done = true;
    }
}

int main(void)
{
    static const char message[] = "MCX-N236 interrupt UART started\r\n";
    edma_config_t dma_config;
    

    SYSCON->FCCLKSEL[4U] = 2U;
    SYSCON->FLEXCOMMCLKDIV[4U] = 0U;
    HAL_CLOCK_Init(kCLOCK_LPUart4);

    /*
     * P1_8 = FC4_P0 = LPUART4 RX
     * Select ALT2.
     */
    HAL_PINMUX_Init(PORT1, 8U, kPORT_MuxAlt2);

    /*
     * P1_9 = FC4_P1 = LPUART4 TX
     * Select ALT2.
     */
    HAL_PINMUX_Init(PORT1, 9U, kPORT_MuxAlt2);

    uint32_t lpuart_source_clock_hz = CLOCK_GetLPFlexCommClkFreq(4U);
    HAL_uart_init(LPUART4, lpuart_source_clock_hz);

    HAL_CLOCK_Init(kCLOCK_Dma0);

    HAL_dma_GetDefaultConfig(&dma_config);
    HAL_dma_Init(DMA0, &dma_config);
    HAL_dma_CreateHandle(&dma_handle, DMA0, 0U);
    HAL_dma_SetCallback(&dma_handle, dma_CallBack, NULL);

    memset(&dma_channel_cfg, 0, sizeof(dma_channel_cfg));
    dma_channel_cfg.channelRequestSource = kDma0RequestMuxLpFlexcomm4Tx;
    HAL_dma_InitChannel(DMA0, 0U, &dma_channel_cfg);

    HAL_uart_EnableTxDMA(LPUART4, true);

    HAL_dma_PrepareTransfer(&dma_cfg, (void *)message, sizeof(char), (void *)(&(LPUART4->DATA)), sizeof(char), 1U, strlen(message), kEDMA_MemoryToPeripheral);
    HAL_dma_SubmitTransfer(&dma_handle, &dma_cfg);
    HAL_dma_StartTransfer(&dma_handle);

    

    while(1)
    {
        if(uart_dma_done)
        {

        }
    }


}