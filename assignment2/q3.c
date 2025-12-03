#include <stdio.h>

int main() {
    unsigned int num;
    printf("Enter an integer: ");
    scanf("%u", &num);

    unsigned char byte1 = (num & 0xFF);
    unsigned char byte2 = (num >> 8) & 0xFF;
    unsigned char byte3 = (num >> 16) & 0xFF;
    unsigned char byte4 = (num >> 24) & 0xFF;

    printf("Bytes: %u %u %u %u\n", byte1, byte2, byte3, byte4);

    return 0;
}
