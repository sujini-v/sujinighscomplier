/*
*
*                Board Initialization Library
*
*        Copyright 2006 Green Hills Software,Inc.
*
*  This program is the property of Green Hills Software, Inc,
*  its contents are proprietary information and no part of it
*  is to be disclosed to anyone except employees of Green Hills
*  Software, Inc., or as agreed in writing signed by the President
*  of Green Hills Software, Inc.
*
*/

#include <stdio.h>
#include <time.h>
#include <stdint.h>

/* Include declarations for compiler intrinsic functions. */
#include <arm_ghs.h>

#include "at91rm9200.h"


/* Timer profiling: declare the timer profiler interrupt routine,
 * which will tell this module whether the program has been built
 * with the -timer_profile option.
 */
#pragma weak __ghs_manprf_timer_handler
#pragma alignfunc(16)
extern __interrupt void __ghs_manprf_timer_handler(void);


/* Advanced Interrupt Controller */

static void AIC_Disable(uint32_t irq) {
    /* Write to AIC_IDCR register to disable the interrupt. */
    *(volatile uint32_t *)0xfffff124 = 1 << irq;

    /* Write to AIC_ICCR register to clear the interrupt on the controller. */
    *(volatile uint32_t *)0xfffff128 = 1 << irq;
}

static void AIC_Enable(uint32_t irq) {
    /* Write to AIC_IECR register to enable the interrupt. */
    *(volatile uint32_t *)0xfffff120 = 1 << irq;

}

/* AIC_Clear may be useful if interrupt clearing is required */
#if 0
static void AIC_Clear(uint32_t irq) {
    /* Write to AIC_ICCR register to clear the interrupt on the controller. */
    *(volatile uint32_t *)0xfffff128 = 1 << irq;
}
#endif

static void AIC_EndOfInterrupt(void)
{
    /* Write to AIC_EOICR register to indicate end of interrupt treatment. */
    *(volatile uint32_t *)0xfffff130 = 0;
}

static void *AIC_Setup(uint32_t irq, uint32_t srctype,
        uint32_t prior, void *handler) {

    void (*old_handler)(void);
    uint32_t *aic_svr, *aic_smr, irq_bit;

    /* Compute interrupt bit from interrupt number. */
    irq_bit = 0x1 << irq;

    /* Write to AIC_IDCR register to disable the interrupt. */
    *(volatile uint32_t *)0xfffff124 = irq_bit;

    /* Construct pointer to correct AIC_SVR register. */
    aic_svr = (uint32_t *)((char *)0xfffff080 + 4*irq);

    /* Install the new handler and retrieve the previous value. */
    old_handler = (void(*)(void))*(volatile uint32_t *)aic_svr;
    *(volatile void **)aic_svr = handler;

    /* Construct pointer to correct AIC_SMR register. */
    aic_smr = (uint32_t *)((char *)0xfffff000 + 4*irq);

    /* Set priority and srctype. Srctype bit 5 (0x20) indicates level
     * sensitive (0x00) or edge sensitive (0x20).
     */
    *(volatile uint32_t *)aic_smr = srctype | prior;

    /* Write to AIC_ICCR register to clear the interrupt on the controller. */
    *(volatile uint32_t *)0xfffff128 = irq_bit;

    /* Enable the interrupt. */
    AIC_Enable(irq);

    return (void *)old_handler;
}

static void AIC_Init(void)
{
    extern uint32_t __ghsbegin_vector[];
#pragma weak __ghsbegin_vector
    int i;
    uint32_t cpsr;

    for(i=0; i<32; ++i) {
        AIC_Disable(i);
    }

    if (&__ghsbegin_vector != 0) {
        /* If the interrupt vectors are not already located at 0x00000000,
	 * copy the branch instruction into the IRQ vector address. */
        *(uint32_t *)0x00000018 = __ghsbegin_vector[6];
    }

    /* Retrieve CPSR register value using compiler intrinsic function. */
    cpsr = __GETSR();

    /* Zero CPSR register I field to enable IRQ interrupts. */
    cpsr &= ~(0x00000080);

    /* Set CPSR register value using compiler intrinsic function. */
    __SETSR(cpsr);

    /* Clear AIC_DCR fields GMSK and PROT. */
    *(volatile uint32_t *)0xfffff134 = 0x00000000;

}

/* Timing profiling support: requires the -timer_profile build option*/

/* This uses the Periodic Interval Timer (PIT) within the
   System Timer (ST) unit. It also assumes that no interrupts
   will be caused by the Memory Controller (MC), Debug Unit ,
   Real-Time Clock (RTC), and Power Management Controller (PMC) */

unsigned int __ghs_manprf_timer_ticks_per_sec(void) {

    /* The System Timer module uses the slow clock at 32.768 kHz */
    return 32768;
}

void __ghs_manprf_timer_init(unsigned int ti_count) {

    /* Read ST Period Interval Mode register (ST_PIMR) to check
       if the timer countdown value needs to be changed */
    if(*(volatile uint32_t*)(0xfffffd00 + 0x04) != ti_count) {

        /* Write to ST Period Interval Mode register (ST_PIMR) to set
           the initial timer countdown value. */
        *(volatile uint32_t*)(0xfffffd00 + 0x04) = ti_count;

    }

    /* Enable interrupt in the Advanced Interrupt Controller (AIC) */
    AIC_Setup(1, 0x00, 7, __ghs_manprf_timer_handler);

}

void __ghs_manprf_timer_interrupt_enable(void) {

    /* Write to ST Interrupt Enable register (ST_IER) */
    *(volatile uint32_t*)(0xfffffd00 + 0x14) =
        0x01;           /* Set Periodic Interval Timer Status Interrupt Enable */

}

void __ghs_manprf_timer_interrupt_clear(void) {
    volatile uint32_t st_sr_val;

    /* Read the Status Register (ST_SR) to clear any set bits */
    st_sr_val = *(volatile uint32_t*)(0xfffffd00 + 0x10);

    /* Combine with the Interrupt Mask Register (ST_IMR) */
    st_sr_val = *(volatile uint32_t*)(0xfffffd00 + 0x1c);

    /* PITS (bit 0) should be set, indicating that the Periodic Interval Timer
       caused this interrupt */

     AIC_EndOfInterrupt();

}

static __interrupt void USART_IrqHandler(void) {
    uint32_t USART_Base;
    uint32_t imr, csr;

    /* Determine which UART caused the interrupt.  Assume it's the debug unit for now. */
    int usart = -1;

    if(usart == -1) {
        USART_Base = 0xfffff200;
    } else {
        USART_Base = 0xfffc0000 + 0x4000 * usart;
    }

    /* Do nothing at interrupt level for now; everything's polled.  */

    /* If this was a transmit empty condition, disable that interrupt. */
    /* Read US_IMR */
    imr = *(volatile uint32_t *)(USART_Base + 0x10);
    /* Read US_CSR */
    csr = *(volatile uint32_t *)(USART_Base + 0x14);

    /* Check for TXEMPTY (0x200) interrupt. */
    if(imr & csr & 0x200) {
        /* Write to US_IDR to turn off TXEMPTY interrupt. */
        *(volatile uint32_t *)(USART_Base + 0x0c) = 0x200;

        AIC_EndOfInterrupt();
    } else {
    }
}

static int USART_Init(int usart) {
    uint32_t USART_Base = 0xfffc0000 + 0x4000 * usart;
    uint32_t main_clock_freq, baud_val, mckr;
    /* Initialize UART to transmit/receive at 9600 BPS, N81 */

    /* Allow -1 to specify the debug UART. */
    if(usart == -1) {
        USART_Base = 0xfffff200;
    }

    /* Compute the main clock frequency. */

    /* Read PMC_MCKR, Master Clock Register. */
    mckr = *(volatile uint32_t *)0xfffffc30;
    main_clock_freq = 180000000;

    /* Main clock frequency is processor clock divided by 1, 2, 3, or 4. */
    main_clock_freq /= 1 + ((mckr &= 0x000000300) >> 8);

    /* Write to US_IDR to disable USART interrupts. */
    *(volatile uint32_t *)(USART_Base + 0x0c) = 0xffffffff;

    /* Write to US_MR to set No Parity and Normal mode. */
    *(volatile uint32_t *)(USART_Base + 0x04) = 0x00000800;

    /* Write to US_CR. */
    *(volatile uint32_t *)(USART_Base + 0x00) =
        0x004 | /* RSTRX */
        0x008 | /* RSTTX */
        0x020 | /* RXDIS */
        0x080 | /* TXDIS */
        0x100;  /* RSTSTA */

    /* Set baudrate, performing some integer math to round to closest value. */
    baud_val = ((main_clock_freq * 2)/(9600 * 16));
    baud_val = (baud_val >> 1) + (baud_val & 0x1);
    /* Write to US_BRGR. */
    *(volatile uint32_t *)(USART_Base + 0x20) = baud_val;

    /* Write to US_TTGR */
    *(volatile uint32_t *)(USART_Base + 0x28) = 0x00000000;

    /* PDC registers. */

    /* Disable use of the PDC for this peripheral. */
    *(volatile uint32_t *)(USART_Base + 0x120) =
        0x00000020 | /*  */
        0x00000002;  /*  */

    /* Write to US_CR */
    *(volatile uint32_t *)(USART_Base + 0x00) =
        0x010 | /* RXEN */
        0x040;  /* TXEN */


    /* INTEGRITY enables: TXEMPTY (0x200) when transmitting characters. */
    /* INTEGRITY enables: RXRDY (0x200)| OVRE (0x20) | FRAME (0x40) |
       PARE (0x80) when initializing/configuring the device. */
    /* Enable end of transmit interrupt. */
    /* Write to US_IER */
    *(volatile uint32_t *)(USART_Base + 0x08) =
        0x1    | /* RXRDY */
        0x20   | /* OVRE */
        0x40   | /* FRAME */
        0x80;    /* PARE */

    /* Setup PMC (Power Management Controller) */

    /* Configure PIO controller to peripheral mode. */

    /* Setup interrupt source. */
    if(usart == -1) {
        AIC_Setup(1, 0x00, 7, USART_IrqHandler);
    } else {
        /* USART peripheral IDs are 6, 7, 8, 9. */
        AIC_Setup(6 + usart, 0x00, 7, USART_IrqHandler);
    }

    /* Success */
    return 0;

}

int __ghs_board_serial_receive(int usart, char *chr) {
    uint32_t USART_Base = 0xfffc0000 + 0x4000 * usart;

    /* Allow -1 to specify the debug UART. */
    if(usart == -1) {
        USART_Base = 0xfffff200;
    }
    /* Read US_CSR. Check RXRDY */
    if(0x01 & *(volatile uint32_t *)(USART_Base + 0x14)) {
        /* Read character from US_RHR */
        *chr = (char)*(volatile uint32_t *)(USART_Base + 0x18);
        return 0;
    } else
        return -1; /* Failure */
}

int __ghs_board_serial_transmit(int usart, char chr) {
    uint32_t USART_Base = 0xfffc0000 + 0x4000 * usart;

    /* Allow -1 to specify the debug UART. */
    if(usart == -1) {
        USART_Base = 0xfffff200;
    }
    /* Read US_CSR. Check TXRDY */
    if(0x02 & *(volatile uint32_t *)(USART_Base + 0x14)) {

        /* Write character to US_THR */
        *(volatile uint32_t *)(USART_Base + 0x1c) = chr;

        /* Enable TXEMPTY (0x200). */
        /* Enable end of transmit interrupt. */
        /* Write to US_IER */
        *(volatile uint32_t *)(USART_Base + 0x08) = 0x200;  /* TXEMPTY */

        return 0;
    } else
        return -1; /* Failure */
}

/* Force __ghs_board_setup to be pulled into the linked program. */
void __ghsautoimport_ghs_board_devices_init(void){}

void __ghs_board_devices_init(void) {
    AIC_Init();

    /* Assembly language board setup code. */
    __ghs_board_devices_init_asm();

    /* If using -timer_profile, do not use the DBGU (-1)
       because both the DBGU and the ST have the same
       AIC peripheral identifier (1). */
    if(__ghs_manprf_timer_handler == 0) {
	USART_Init(-1);

	/* Setup I/O library calls to use the debug USART (-1) . */
	__ghs_altio_init(-1);
    }
}
