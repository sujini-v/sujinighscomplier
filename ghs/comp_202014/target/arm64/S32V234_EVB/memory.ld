MEMORY {
// 0x1e000000:  32KB CM4 TCMU (code)
// 0x1e800000:   4MB SRAM alias
// 0x3e000000:  32KB CM4 TCMU (data)
// 0x3e800000:   4MB SRAM
// 0x80000000: 256MB DDR0
// 0xc0000000: 256MB DDR1
    dram_rsvd1   : ORIGIN = 0x0000000080000000, LENGTH = 0
    dram_memory  : ORIGIN = .,	 	        LENGTH = 256M
    dram_rsvd2   : ORIGIN = ., 	                LENGTH = 0

    flash_rsvd1  : ORIGIN = 0x0000000020000000, LENGTH = 0
    flash_memory : ORIGIN = .,                  LENGTH = 64M
    flash_rsvd2  : ORIGIN = .,                  LENGTH = 0
}
