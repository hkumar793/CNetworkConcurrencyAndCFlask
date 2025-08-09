#ifndef functions_header
#define functions_header

#define urlcount 8

enum {
    ROOT,
    SQUARE,
    CUBE,
    HELLO,
    PRIME,
    PINGPONG,
    FIBONACCI,
    HELLOWORLD
};

const char *list[urlcount] = {
    "/",
    "/square",
    "/cube",
    "/hello",
    "/prime",
    "/pingpong",
    "/fibonacci",
    "/helloworld"
};

const char* root(void *args);
const char* square(void* args);
const char* cube(void *args);
const char* hello(void *args);
const char* prime(void* args);
const char* pingpong(void *args);
const char* fibonacci(void *args);
const char* helloworld(void *args);


#endif
