MEMORY {
    // The exception vectors are at 0x0, and the lower part of DRAM is
    // not accessible live, so exclude them.
    dram_rsvd1   : ORIGIN = 0x00000000, LENGTH = 8M
    dram_memory  : ORIGIN = .,          LENGTH = 256M-8M
    dram_rsvd2	 : ORIGIN = .,		LENGTH = 0K

    // No Flash Support
    flash_rsvd1  : ORIGIN = 0xf0000000, LENGTH = 0K
    flash_memory : ORIGIN = .,          LENGTH = 0K
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0K   
}

