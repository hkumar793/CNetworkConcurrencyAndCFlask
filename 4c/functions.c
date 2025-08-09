#include <stdio.h>
#include <stdlib.h>

const char* root(void *args) {
    return "Hello World!!!";
}

const char* square(void* num) {
    if(num!=NULL){
        int n = *(int *)num;
        static char buffer[50];
        snprintf(buffer, sizeof(buffer), "Square of %d is %d", n, n * n);
        return buffer;
    }
    else{
        return "1";
    }
}

const char* cube(void* num) {
    if(num!=NULL){
        int n = *(int *)num;
        static char buffer[50];
        snprintf(buffer, sizeof(buffer), "Cube of %d is %d", n, n * n * n);
        return buffer;
    }
    else    
        return "1";
}

const char* hello(void *args) {
    return "Hello, World!!!";
}

const char* helloworld(void *args) {
    static char buffer[100];
    if(args!=NULL){
        snprintf(buffer, sizeof(buffer), "Hello, %s", (char *)args);
        return buffer;
    }
    else
        return "Hello";
}

const char* fibonacci(void *num) {
    if(num!=NULL){
        int n = *(int *)num;
        static char buffer[50];
        int flag = 0;

        if (n <= 1) {
            return "fibonacci number = 0";
        }

        if (n == 2) {
            return "fibonacci number = 1";
        }
        int a=0,b=1;
        long long int c=0;
        for (int i = 3; i <= n; i++) {
            c=a+b;
            a=b;
            b=c;
        }
        snprintf(buffer, sizeof(buffer), "fibonacci number = %lld",c);
        return buffer;
    }
    else
        return "1";  
}

const char* prime(void* num) {
    if(num!=NULL){
        int n = *(int *)num;
        static char buffer[50];
        int flag = 0;

        if (n <= 2) {
            snprintf(buffer, sizeof(buffer), "False");
            return buffer;
        }

        for (int i = 2; i * i <= n; i++) {
            if (n % i == 0) {
                flag = 1;
                break;
            }
        }
        if(flag)
            snprintf(buffer, sizeof(buffer), "False");
        else
            snprintf(buffer, sizeof(buffer), "True");
        return buffer;
    }
    else
        return "False";
}

const char* pingpong(void *args) {
    static char buffer[100];
    if(args!=NULL){
        snprintf(buffer, sizeof(buffer), "%s", (char *)args);
        return buffer;
    }
    else
        return "Ping Pong!!!";
}

