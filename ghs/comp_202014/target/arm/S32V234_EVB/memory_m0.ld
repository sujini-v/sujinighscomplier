MEMORY {
// Vision Seqeuencer RAM memory map
// 0x00000000 : CRAM (64K)
// 0x1ffff000 : PRAM ( 4K) lower half [debug]
// 0x20000000 : PRAM ( 4K) upper half [messaging]
// 0x20001000 : KRAM (16K) internal DAM and CSE only
//
    dram_rsvd1   : ORIGIN = 0x0000000000000000, LENGTH = 0
    dram_memory  : ORIGIN = .,	 	        LENGTH = 64K
    dram_rsvd2   : ORIGIN = ., 	                LENGTH = 0

    flash_rsvd1  : ORIGIN = 0x0000000000000000, LENGTH = 0
    flash_memory : ORIGIN = .,                  LENGTH = 0
    flash_rsvd2  : ORIGIN = .,                  LENGTH = 0
}
