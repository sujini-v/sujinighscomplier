#include "parts_leds.h"

static volatile unsigned short* const LED1 = (volatile unsigned short*)0xfe840000;
static volatile unsigned short* const LED2 = (volatile unsigned short*)0xfe850000;

extern const int ledCount = 16;

static int isLightsSetup = 0;

static short displayCache1 = 0xff;
static short displayCache2 = 0xff;

void pl_setupLEDs()
{
    *LED1 = displayCache1;
    *LED2 = displayCache2;

    isLightsSetup = 1;
}

const pl_err_t pl_setLED(pl_led_index_t led, pl_state_t state)
{
    if (!isLightsSetup)
	pl_setupLEDs();
    
    if (led < 0 || led >= ledCount)
	return PARTS_LEDS_ERR_FAILURE;
    if (led < 8) {
	int mask = 0x1;
	int i = 0;
	for (; i < led; i++)
	    mask *= 2;
	if (state == PARTS_LEDS_STATE_ON)
	    displayCache1 &= ~mask;
	else
	    displayCache1 |= mask;
    }
    else {
	int mask = 0x1;
	int i = 8;
	for (; i < led; i++)
	    mask *= 2;
	if (state == PARTS_LEDS_STATE_ON)
	    displayCache2 &= ~mask;
	else
	    displayCache2 |= mask;
    }
    *LED1 = displayCache1;
    *LED2 = displayCache2;
    
    return PARTS_LEDS_ERR_SUCCESS;
}

const pl_led_index_t pl_getFirstLED(pl_color_t color)
{
    if ((color == LED_COLOR_ANY || color == LED_COLOR_RED) && ledCount > 0)
	return 0;
    return pl_unknownLED;
}

const pl_color_t pl_getLEDColor(pl_led_index_t led)
{
    if (led < 0 || led >= ledCount)
	return LED_COLOR_ANY;
    return LED_COLOR_RED;
}

const pl_led_size_t pl_getLEDCount(pl_color_t color)
{
    return ledCount;
}
