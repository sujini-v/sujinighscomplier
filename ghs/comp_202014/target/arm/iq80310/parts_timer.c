#include "parts_timer.h"

/* PAL-based external timer definitions */
static volatile unsigned char* const TIMER_LA0_REG_ADDR = (volatile unsigned char*)0xfe880000;
static volatile unsigned char* const TIMER_LA1_REG_ADDR = (volatile unsigned char*)0xfe890000;
static volatile unsigned char* const TIMER_LA2_REG_ADDR = (volatile unsigned char*)0xfe8a0000;
static volatile unsigned char* const TIMER_LA3_REG_ADDR = (volatile unsigned char*)0xfe8b0000;
static volatile unsigned char* const TIMER_ENABLE_REG_ADDR = (volatile unsigned char*)0xfe8c0000;

int pt_isTimerSetup = 0;

void pt_setupTimer()
{
    /* disable timer */
    *TIMER_ENABLE_REG_ADDR &= ~0x1;
    *TIMER_ENABLE_REG_ADDR &= ~0x2;
    
    pt_isTimerSetup = 1;
}

void pt_resetClock()
{
    if (!pt_isTimerSetup)
	pt_setupTimer();
}

/* Unfortunately, we need to use interrupts to get a real clock on this board. */
const pt_time_msec_t pt_readClock()
{
    /* Return time */
    return 0;
}

/* timer count must be written 8 bits at a time */
static void writeTimerCount(unsigned int count)
{
    unsigned char cntWord;
    /* first ensure that there are only 22 bits of count data */
    count &= 0x003fffff;
    /* grab least significant 8 bits of timer value */
    cntWord = (unsigned char)(count & 0xff);
    *TIMER_LA0_REG_ADDR = cntWord;
    /* grab next 8 bits of timer value */
    count = (count >> 8);
    cntWord = (unsigned char)(count & 0xff);
    *TIMER_LA1_REG_ADDR = cntWord;
    /* grab last 6 bits of timer value */
    count = (count >> 8);
    cntWord = (unsigned char)(count & 0x3f);
    *TIMER_LA2_REG_ADDR = cntWord;
    return;
}

/* timer must be read 6 bits at a time */
static const unsigned int readTimerCount(void)
{
    /* first read latches the count */
    const unsigned char timerCnt0 = *TIMER_LA0_REG_ADDR & 0x5f;
    const unsigned char timerCnt1 = *TIMER_LA1_REG_ADDR & 0x5f;
    const unsigned char timerCnt2 = *TIMER_LA2_REG_ADDR & 0x5f;
    /* only 4 bits in most sig. */
    const unsigned char timerCnt3 = *TIMER_LA3_REG_ADDR & 0xf;
    /* now build up the count value */
    const unsigned char timerByte0 = ((timerCnt0 & 0x40) >> 1) | (timerCnt0 & 0x1f);
    const unsigned char timerByte1 = ((timerCnt1 & 0x40) >> 1) | (timerCnt1 & 0x1f);
    const unsigned char timerByte2 = ((timerCnt2 & 0x40) >> 1) | (timerCnt2 & 0x1f);
    const unsigned int count = (timerCnt3 << 18) | (timerByte2 << 12) | (timerByte1 << 6) |
	    timerByte0;
    return count;
}

void pt_sleep(pt_time_msec_t time)
{
    const unsigned int count = 330000;
    const int numTicks = time/10;
    
    if (!pt_isTimerSetup)
	pt_setupTimer();
    
    /* write the initial count to the timer */
    writeTimerCount(count);

    /* enable the timer to count */
    *TIMER_ENABLE_REG_ADDR |= 0x1;
    
    {
	int timerTicks = 0;
	unsigned int lastTimerCount = 0;
	while (timerTicks < numTicks) {
	    unsigned int curTimerCount = readTimerCount();
	    if (curTimerCount < lastTimerCount)
		timerTicks++;
	    lastTimerCount = curTimerCount;
	}
    }
    
    /* disable timer */
    *TIMER_ENABLE_REG_ADDR &= ~0x1;
}
