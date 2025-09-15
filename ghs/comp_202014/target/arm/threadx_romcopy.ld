//
// Program layout for starting in ROM, copying test and data to RAM,
// and then running out of RAM.
//

SECTIONS
{

//
// ROM SECTIONS
//

    .reset                                                  : > flash_memory
    .ROM.boottext   		            ROM(.boottext ) : > .
    .ROM.syscall 		              ROM(.syscall) : > . 
    .ROM.intercall 		            ROM(.intercall) : > .
    .ROM.interfunc 		            ROM(.interfunc) : > .
    
    .rodata 					            : > .
    .execname                                               : > .
    .sdata2 					            : > .

    .secinfo 					            : > . 
    .fixaddr 					            : > .
    .fixtype 					            : > .

    .CROM.sdata  		               CROM(.sdata) : > .
    .CROM.data 			                CROM(.data) : > .
    .CROM.text  		                CROM(.text) : > .
    .CROM.reset                                CROM(.reset) : > .

//
// RAM SECTIONS
//

    .boottext : {
	  // All .text which is reachable between
	  // _start and __ghs_ind_crt1 needs to be
	  // pulled into .boottext and left
	  // uncompressed.
	  crt0.o(.text)
	  libstartup.a(*)(.text)
	  libsys.a(ind_crt1.o)(.text)
     }                                                        > dram_memory
    .syscall					            : > .
    .intercall					            : > .
    .interfunc  				            : > .
    .text 		     			            : > .
   
    .sdabase 					            : > .
    .sbss 					            : > .
    .sdata 					            : > .
    .data 					            : > .
    .bss 					            : > .
    .ghcovfz 					      CLEAR : > .
    .ghcovcz 					      CLEAR : > .
    .ghcovdz 					      CLEAR : > .
    .eventlog               ALIGN(16) PAD(eventlog_reserve) : > .
    .heap                   ALIGN(16) PAD(heap_reserve)     : > .
    .stack                  ALIGN(16) PAD(stack_reserve)    : > .
    .free_mem               ALIGN(16) PAD(free_mem_reserve) : > .

//
// These special symbols mark the bounds of RAM and ROM images of boot code.
// They are used by the GHS startup code (_start and __ghs_ind_crt0).
//
    __ghs_rombootcodestart  =  ADDR(.ROM.boottext);
    __ghs_rombootcodeend    =  ENDADDR(.fixtype);
    __ghs_rambootcodestart  =  ADDR(.boottext);
    __ghs_rambootcodeend    =  ENDADDR(.stack);	

//
// These special symbols mark the bounds of RAM and ROM memory.
// They are used by the MULTI debugger.
//
    __ghs_romstart  = MEMADDR(flash_rsvd1);
    __ghs_romend    = MEMENDADDR(flash_rsvd2);
    __ghs_ramstart  = MEMADDR(dram_rsvd1);
    __ghs_ramend    = MEMENDADDR(dram_rsvd2);

//
// This special symbol marks the the first address executed after the
// ROM to RAM copy is complete.  It is used by the MULTI debugger.
//
    __ghs_after_romcopy = __ghs_ind_crt1;
}

