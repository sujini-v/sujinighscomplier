MEMORY {

// The 926, 946, 966 1026 and 1136 core modules have 1MB of SSRAM
// and has a DIMM slot which can accomodate an additional 256MB of SDRAM.
// In addition, if it is plugged into an Integrator motherboard it can access
// motherboard memory and memory of other Integrator modules.
// The SSRAM is mapped to 0x10800000 and also to 0x0000000 once the remap
// operation has taken place (until then flash is mapped to 0x0000000).
// If the DIMM slot is populated it is mapped to 0x80000000 for core 0
// SSRAM should contain the vectors at 0x0 and then the 16K translation table

    sram_rsvd1   : ORIGIN = 0x10800000,	LENGTH = 0x1000
    sram_ttbase  : ORIGIN = .,		LENGTH = 16K
    sram_memory  : ORIGIN = .,		LENGTH = 1M - 0x1000 - 16K

// This is set up to assume only access to the core. If attached to a
// motherboard the global access regions can be used to access the full 256M
    dram_rsvd1   : ORIGIN = 0x00100000,	LENGTH = 0
    dram_memory  : ORIGIN = .,		LENGTH = 256M - 1M
//    dram_rsvd1   : ORIGIN = 0x80000000,	LENGTH = 0
//    dram_memory  : ORIGIN = .,		LENGTH = 256M
    dram_rsvd2   : ORIGIN = .,		LENGTH = 0

    flash_rsvd1  : ORIGIN = 0x24000000, LENGTH = 0x1000
    flash_memory : ORIGIN = .,          LENGTH = 32M - 0x1000
    flash_rsvd2  : ORIGIN = .,          LENGTH = 0
}
