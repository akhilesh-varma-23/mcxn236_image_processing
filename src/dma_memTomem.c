#include "dma_memTomem.h"

static edma_handle_t dma_handle;
static edma_transfer_config_t dma_cfg;
static volatile bool dma_done = false;

static void dma_CallBack(edma_handle_t *handle, void *userData, bool transferDone, uint32_t tcds)
{

    if (transferDone)
    {
        dma_done = true;
    }
}

int dma_memtomem_main(void)
{
    edma_config_t dma_config;

    HAL_CLOCK_Init(kCLOCK_Dma0);

    HAL_dma_GetDefaultConfig(&dma_config);
    HAL_dma_Init(DMA0, &dma_config);
    HAL_dma_CreateHandle(&dma_handle, DMA0, 0U);
    HAL_dma_SetCallback(&dma_handle, dma_CallBack, NULL);

    uint8_t src[32] = {0};
    uint8_t des[32] = {0};

    for (int i = 0; i < 32; i++)
    {
        src[i] = i;
    }

    HAL_dma_PrepareTransfer(&dma_cfg, (void *)src, sizeof(uint8_t), (void *)des, sizeof(uint8_t), 1U, sizeof(src), kEDMA_MemoryToMemory);
    HAL_dma_SubmitTransfer(&dma_handle, &dma_cfg);
    HAL_dma_StartTransfer(&dma_handle);

    while (!dma_done)
    {
    }

    bool status = true;
    for (uint32_t i = 0; i < 32U; i++)
    {
        if (src[i] != des[i])
        {
            status = false;
            break;
        }
    }

    if(status == true){
        while (1);
    }
    
}