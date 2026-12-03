#include "hal_edma.h"

void HAL_dma_GetDefaultConfig(edma_config_t *config)
{
    EDMA_GetDefaultConfig(config);
}

void HAL_dma_Init(EDMA_Type *base, edma_config_t *config)
{
    EDMA_Init(base, config);
}

void HAL_dma_CreateHandle(edma_handle_t *handle, EDMA_Type *base, uint32_t channel)
{
    EDMA_CreateHandle(handle, base, channel);
}

void HAL_dma_SetCallback(edma_handle_t *handle, edma_callback callback, void *userData)
{
    EDMA_SetCallback(handle, callback, userData);
}

void HAL_dma_PrepareTransfer(edma_transfer_config_t *config,
                          void *srcAddr,
                          uint32_t srcWidth,
                          void *destAddr,
                          uint32_t destWidth,
                          uint32_t bytesEachRequest,
                          uint32_t transferBytes,
                          edma_transfer_type_t type)
{
    EDMA_PrepareTransfer(config, srcAddr, srcWidth, destAddr, destWidth, bytesEachRequest, transferBytes, type);
}

status_t HAL_dma_SubmitTransfer(edma_handle_t *handle, const edma_transfer_config_t *config)
{
    return EDMA_SubmitTransfer(handle, config);
}

void HAL_dma_StartTransfer(edma_handle_t *handle)
{
    EDMA_StartTransfer(handle);
}

void HAL_dma_EnableChannelInterrupts(EDMA_Type *base, uint32_t channel, uint32_t mask)
{
    EDMA_EnableChannelInterrupts(base, channel, mask);
}

void HAL_dma_DisableChannelInterrupts(EDMA_Type *base, uint32_t channel, uint32_t mask)
{
    EDMA_DisableChannelInterrupts(base, channel, mask);
}

void HAL_dma_StopTransfer(edma_handle_t *handle)
{
    EDMA_StopTransfer(handle);
}

void HAL_dma_AbortTransfer(edma_handle_t *handle)
{
    EDMA_AbortTransfer(handle);
}

void HAL_dma_HandleIRQ(edma_handle_t *handle)
{
    EDMA_HandleIRQ(handle);
}

void HAL_dma_InitChannel(EDMA_Type *base, uint32_t channel, edma_channel_config_t *channelConfig)
{
    EDMA_InitChannel(base, channel, channelConfig);
}