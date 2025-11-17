#include <stdio.h>
#include <string.h>

int main(){
    // unsigned char arrow = '↙';
    char z;
    scanf("%c",&z);
    int x = (z-'A')+1;
    printf("%d", x);
}