#include "sum.h"

#include "Det.h"

static bool CheckOverflow(uint8_t a, uint8_t b)
{
    if ((UINT8_MAX - a) < b) {
        return 1;
    }
    return 0 ; 
}
uint8_t unsigned_sum(uint8_t a, uint8_t b)
{
    if(CheckOverflow(a,b) == 1)
    {
        // Handle overflow condition
        Det_ReportError(SUM_FUNC,SUM_OVERFLOW); 
        return 0 ;
    }
    else 
    {
        uint8_t sum = (a+b) ; 
        return sum ;
    }
}