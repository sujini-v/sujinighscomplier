MEMORY {
    dram_rsvd1   : ORIGIN = 0x20000000, LENGTH = 64K
    dram_memory  : ORIGIN = .,          LENGTH = 512M-64K
    dram_rsvd2	 : ORIGIN = .,		LENGTH = 0K

    flash_rsvd1  : ORIGIN = 0x00000000, LENGTH = 0K
    flash_memory : ORIGIN = .,          LENGTH = 0
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0K
}

