
MEMORY {
// memory at 0x00000 is either a copy of memory from 0x100000 or 0x200000

// 128 KB of rom starting at 0x00200000; mapped to 0x0 on reset

    irom_rsvd1   : ORIGIN = 0x00100000, LENGTH = 0
    irom_memory  : ORIGIN = .,          LENGTH = 128K
    irom_rsvd2   : ORIGIN = .,          LENGTH = 0

// 16 KB of sram starting at 0x00200000; remapped to 0x0 by startup code

    sram_rsvd1   : ORIGIN = 0x00200000, LENGTH = 0
    sram_memory  : ORIGIN = .,          LENGTH = 16K
    sram_rsvd2   : ORIGIN = .,          LENGTH = 0

// 32 MB of dram starting at 0x20000000

    dram_rsvd1   : ORIGIN = 0x20000000, LENGTH = 0
    dram_memory  : ORIGIN = .,	 	LENGTH = 32M
    dram_rsvd2   : ORIGIN = ., 	        LENGTH = 0

// 2 MB of flash starting at 0x10000000

    flash_rsvd1  : ORIGIN = 0x10000000, LENGTH = 0
    flash_memory : ORIGIN = .,          LENGTH = 2M
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0

}
