MEMORY {

// 96K of sram starting at 0x00000000 after remap, 32 Bytes of exception vectors at 0x0
    dram_rsvd1   : ORIGIN = 0x00000000, LENGTH = 32
    dram_memory  : ORIGIN = ., 	 	LENGTH = 96K-32
    dram_rsvd2   : ORIGIN = ., 	        LENGTH = 0

// 256K of rom starting at 0x00100000 after remap
    flash_rsvd1  : ORIGIN = 0x00100000, LENGTH = 64K
    flash_memory : ORIGIN = .,          LENGTH = 256K-64K
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0
}
