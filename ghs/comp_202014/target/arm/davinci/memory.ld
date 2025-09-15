
MEMORY {

    // Reserve 0x8000 bytes for use by target-resident code or debug monitor
    dram_rsvd1   : ORIGIN = 0x80000000, LENGTH = 0x8000
    dram_memory  : ORIGIN = .,	 	LENGTH = 128M-0x8000
    dram_rsvd2   : ORIGIN = ., 	        LENGTH = 0

    flash_rsvd1  : ORIGIN = 0x00000000, LENGTH = 0
    flash_memory : ORIGIN = .,          LENGTH = 16M
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0

}
