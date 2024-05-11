#ifndef DET
#define DET
#include "stdbool.h"
#include "stdint.h"

#define E_OK 1 
#define E_NOT_OK 0 

bool Det_ReportError(uint8_t moduleId , uint8_t errorId); 

#endif 