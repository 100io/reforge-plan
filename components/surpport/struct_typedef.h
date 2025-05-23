#ifndef STRUCT_TYPEDEF_H
#define STRUCT_TYPEDEF_H

#define STANDARD_INPUT 1

#define RTOS_MODE      0

#if STANDARD_INPUT == 1

#include "stdint.h"

#else
typedef signed char int8_t;
typedef signed short int int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;

/* exact-width unsigned integer types */
typedef unsigned char uint8_t;
typedef unsigned short int uint16_t;
typedef unsigned int uint32_t;

#endif

typedef unsigned long long uint64_t;
typedef unsigned char bool_t;
typedef float fp32;
typedef double fp64;


#endif



