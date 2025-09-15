MEMORY {

// The Amber-P has 0x20000 of memory at 0x02000000
    dram_rsvd1   : ORIGIN = 0x02000000, LENGTH = 4K
    dram_memory  : ORIGIN = .,          LENGTH = 0x20000-4K
    dram_rsvd2   : ORIGIN = .,          LENGTH = 0

    flash_rsvd1  : ORIGIN = 0x009f0000, LENGTH = 64K
    flash_memory : ORIGIN = .,          LENGTH = 2M
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0
}
