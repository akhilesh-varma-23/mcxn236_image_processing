#include "dma_echo.h"


static edma_handle_t dma_handle;
static edma_transfer_config_t dma_cfg;
static volatile bool uart_dma_done_rx = false;
static volatile bool uart_dma_done_tx = false;
edma_channel_config_t dma_channel_cfg;
static void dma_CallBack_RX(edma_handle_t *handle, void *userData, bool transferDone, uint32_t tcds)
{

    if (transferDone)
    {
        uart_dma_done_rx = true;
    }
}

static void dma_CallBack_TX(edma_handle_t *handle, void *userData, bool transferDone, uint32_t tcds)
{

    if (transferDone)
    {
        uart_dma_done_tx = true;
    }
}

int main(void)
{
    static char rx_buffer[100];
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
    HAL_dma_SetCallback(&dma_handle, dma_CallBack_RX, NULL);
    

    memset(&dma_channel_cfg, 0, sizeof(dma_channel_cfg));
    dma_channel_cfg.channelRequestSource = kDma0RequestMuxLpFlexcomm4Rx;
    HAL_dma_InitChannel(DMA0, 0U, &dma_channel_cfg);

    HAL_uart_EnableRxDMA(LPUART4, true);
    HAL_uart_EnableTxDMA(LPUART4, true);

    HAL_dma_PrepareTransfer(&dma_cfg, (void *)(&(LPUART4->DATA)), sizeof(char), (void *)rx_buffer, sizeof(char), 1U, sizeof(rx_buffer), kEDMA_PeripheralToMemory);
    HAL_dma_SubmitTransfer(&dma_handle, &dma_cfg);
    HAL_dma_StartTransfer(&dma_handle);

    

    while(1)
    {
        if(uart_dma_done_rx)
        {
            uart_dma_done_rx = false;
 
            HAL_dma_CreateHandle(&dma_handle, DMA0, 1U);
            HAL_dma_SetCallback(&dma_handle, dma_CallBack_TX, NULL);
            memset(&dma_channel_cfg, 0, sizeof(dma_channel_cfg));
            dma_channel_cfg.channelRequestSource = kDma0RequestMuxLpFlexcomm4Tx;
            HAL_dma_InitChannel(DMA0, 1U, &dma_channel_cfg);

            HAL_dma_PrepareTransfer(&dma_cfg, (void *)rx_buffer, sizeof(char), (void *)(&(LPUART4->DATA)), sizeof(char), 1U, sizeof(rx_buffer), kEDMA_MemoryToPeripheral);
            HAL_dma_SubmitTransfer(&dma_handle, &dma_cfg);
            HAL_dma_StartTransfer(&dma_handle);

        }

            if(uart_dma_done_tx)
            {
                while(1)
                {

                }

            }

        
    }


}