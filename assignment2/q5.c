#include <stdio.h>

void check_endianness() {
    unsigned int num = 1;
    char *ptr = (char*)&num;
    if (*ptr)
        printf("Host is Little Endian\n");
    else
        printf("Host is Big Endian\n");
}

void print_bytes(unsigned int num) {
    char *ptr = (char*)&num;
    printf("Bytes: ");
    for (int i = 0; i < 4; i++)
        printf("%02x ", ptr[i]);
    printf("\n");
}

unsigned int convert_endianness(unsigned int num) {
    return ((num >> 24) & 0xff) |
           ((num << 8) & 0xff0000) |
           ((num >> 8) & 0xff00) |
           ((num << 24) & 0xff000000);
}

int main() {
    unsigned int num;
    printf("Enter an integer: ");
    scanf("%u", &num);

    check_endianness();
    printf("Original bytes: ");
    print_bytes(num);

    unsigned int converted = convert_endianness(num);
    printf("Converted bytes: ");
    print_bytes(converted);
    printf("Converted Number: %u\n", converted);

    return 0;
}
