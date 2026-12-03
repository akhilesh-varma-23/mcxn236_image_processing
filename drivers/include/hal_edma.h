#ifndef HAL_EDMA_H
#define HAL_EDMA_H

#include "fsl_edma.h"

void HAL_dma_GetDefaultConfig(edma_config_t *config);
void HAL_dma_Init(EDMA_Type *base, edma_config_t *config);
void HAL_dma_CreateHandle(edma_handle_t *handle, EDMA_Type *base, uint32_t channel);
void HAL_dma_SetCallback(edma_handle_t *handle, edma_callback callback, void *userData);
void HAL_dma_PrepareTransfer(edma_transfer_config_t *config,
                          void *srcAddr,
                          uint32_t srcWidth,
                          void *destAddr,
                          uint32_t destWidth,
                          uint32_t bytesEachRequest,
                          uint32_t transferBytes,
                          edma_transfer_type_t type);
status_t HAL_dma_SubmitTransfer(edma_handle_t *handle, const edma_transfer_config_t *config);
void HAL_dma_StartTransfer(edma_handle_t *handle);
void HAL_dma_EnableChannelInterrupts(EDMA_Type *base, uint32_t channel, uint32_t mask);
void HAL_dma_DisableChannelInterrupts(EDMA_Type *base, uint32_t channel, uint32_t mask);
void HAL_dma_StopTransfer(edma_handle_t *handle);
void HAL_dma_AbortTransfer(edma_handle_t *handle);
void HAL_dma_HandleIRQ(edma_handle_t *handle);
void HAL_dma_InitChannel(EDMA_Type *base, uint32_t channel, edma_channel_config_t *channelConfig);

#endif /* HAL_EDMA_H */