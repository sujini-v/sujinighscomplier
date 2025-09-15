MEMORY {
    dram_rsvd1   : ORIGIN = 0x10000000, LENGTH = 0K
    dram_memory  : ORIGIN = .,          LENGTH = 2048M
    dram_rsvd2	 : ORIGIN = .,		LENGTH = 0K

    flash_rsvd1  : ORIGIN = 0x00000000, LENGTH = 0K
    flash_memory : ORIGIN = .,          LENGTH = 0
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0K
}

