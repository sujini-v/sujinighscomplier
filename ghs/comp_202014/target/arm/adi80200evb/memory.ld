// Reserve memory at the beginning of flash for Cygmon and Angel.

MEMORY {

    dram_rsvd1   : ORIGIN = 0xc0000000, LENGTH = 0
    dram_memory  : ORIGIN = .,	 	LENGTH = 32M
    dram_rsvd2   : ORIGIN = ., 	        LENGTH = 0

    flash_rsvd1  : ORIGIN = 0x00000000, LENGTH = 0x48000
    flash_memory : ORIGIN = .,          LENGTH = 1M-0x48000
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0

}
