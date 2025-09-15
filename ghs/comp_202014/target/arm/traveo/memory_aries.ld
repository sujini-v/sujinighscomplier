MEMORY {

// The Aries has 0x10000 of memory at 0x00000000
// It also has 0x4000 at 0x02000000, but we're not using that here
    dram_rsvd1   : ORIGIN = 0x00000000, LENGTH = 0x1000
    dram_memory  : ORIGIN = .,          LENGTH = 0x10000-0x1000
    dram_rsvd2   : ORIGIN = .,          LENGTH = 0

    flash_rsvd1  : ORIGIN = 0x009f0000, LENGTH = 64K
    flash_memory : ORIGIN = .,          LENGTH = 4M
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0
}
