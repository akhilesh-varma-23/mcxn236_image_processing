#ifndef DMA_MEMTOMEM_H
#define DMA_MEMTOMEM_H

#include <stdint.h>

#include "hal_clock.h"
#include "hal_pinmux.h"
#include "hal_edma.h"
#include "hal_lpuart.h"
#include "MCXN236.h"                  /* Device specific peripheral access layer header file */
// #include "MCXN236_COMMON.h"



int dma_memtomem_main(void);


#endif /* DMA_MEMTOMEM_H */