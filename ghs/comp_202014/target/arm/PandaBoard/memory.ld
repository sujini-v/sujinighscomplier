MEMORY {
    dram_rsvd1   : ORIGIN = 0x80000000, LENGTH = 0
    dram_memory  : ORIGIN = .,          LENGTH = 256M
    dram_rsvd2	 : ORIGIN = .,		LENGTH = 0K

    flash_rsvd1  : ORIGIN = 0x00000000, LENGTH = 0K
    flash_memory : ORIGIN = .,          LENGTH = 0K
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0K   
}

