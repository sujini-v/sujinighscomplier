#include "parts_switch.h"

/* if there are no switches the following function can be used */
int ps_getMode () {
    static unsigned int i=0;
    unsigned int mode;
    mode = i/20;
    i++;
    return mode;
}
