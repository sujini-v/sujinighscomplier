MEMORY {
    // DRAM
    dram_rsvd1   : ORIGIN = 0x40000000, LENGTH = 64K
    dram_memory  : ORIGIN = .,          LENGTH = 63M-64K
    dram_rsvd2	 : ORIGIN = .,		LENGTH = 0

    // HyperFlash
    flash_rsvd1  : ORIGIN = 0x08000000, LENGTH = 4M
    flash_memory : ORIGIN = .,          LENGTH = 64M-4M
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0  
}

