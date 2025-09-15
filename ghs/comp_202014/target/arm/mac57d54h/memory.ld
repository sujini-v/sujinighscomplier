MEMORY {

// 0x1e000000: CM4 TCML (code) - 32K
// 0x3e000000: CM4 TCMU (data) - 32K
// 0x3e400000: IOP RAM - 32K
// 0x3ef00000: SRAM_0 - 0.5M
// 0x3ef80000: SRAM_1 - 0.5M
// 0x3f000000: GRAM - 1.3M
    dram_rsvd1   : ORIGIN = 0x3ef00000, LENGTH = 0
    dram_memory  : ORIGIN = .,          LENGTH = 1M
    dram_rsvd2	 : ORIGIN = .,		LENGTH = 0


// 0x18400000: UTEST start
// 0x18800000: data flash start
// 0x18f9c000: code flash start (low and mid)
// 0x19000000: code flash cont. (high)
// 0x20f9c000: code flash mirror
// 0x21000000: code flash mirror cont.
    flash_rsvd1  : ORIGIN = 0x18000000, LENGTH = 0x00f9c000
    flash_memory : ORIGIN = .,          LENGTH = 0x00c64000
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0
}

