MEMORY {
    dram_rsvd1   : ORIGIN = 0x08000000, LENGTH = 0K
    dram_memory  : ORIGIN = .,          LENGTH = 192K
    dram_rsvd2	 : ORIGIN = .,		LENGTH = 0K

    flash_rsvd1  : ORIGIN = 0x00000000, LENGTH = 0K
    flash_memory : ORIGIN = .,          LENGTH = 1280K
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0K
   
}

