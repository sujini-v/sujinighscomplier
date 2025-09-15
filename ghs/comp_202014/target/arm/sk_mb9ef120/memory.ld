MEMORY {
    dram_rsvd1   : ORIGIN = 0x50000000, LENGTH = 0K
    dram_memory  : ORIGIN = .,          LENGTH = 2M
    dram_rsvd2	 : ORIGIN = .,		LENGTH = 0K

    flash_rsvd1  : ORIGIN = 0x01000000, LENGTH = 0K
    flash_memory : ORIGIN = .,          LENGTH = 2M
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0K   
}

