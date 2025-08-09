#ifndef functions_list_header
#define functions_list_header

#include "functions.h"

const char* (*function_list[urlcount])(void *) = {
    root,
    square,
    cube,
    hello,
    prime,
    pingpong,
    fibonacci,
    helloworld
};

#endif
