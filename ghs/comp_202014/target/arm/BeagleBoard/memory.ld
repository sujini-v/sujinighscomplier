MEMORY {
// 16MB of RAM starting at 0x80000000, reserve some for a exception and page tables.
    dram_rsvd1   : ORIGIN = 0x80000000, LENGTH = 32K
    dram_memory  : ORIGIN = .,          LENGTH = 128M-32K
    dram_rsvd2	 : ORIGIN = .,		LENGTH = 0K

// 0 Flash
    flash_rsvd1  : ORIGIN = 0x00000000, LENGTH = 0K
    flash_memory : ORIGIN = .,          LENGTH = 0K
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0K   
}

