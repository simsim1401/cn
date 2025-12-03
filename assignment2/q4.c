#include <stdio.h>

struct pkt {
    char ch1;
    char ch2[2];
    char ch3;
};

int main() {
    unsigned int num;
    printf("Enter a 4-byte number: ");
    scanf("%u", &num);

    struct pkt p;
    p.ch1 = num & 0xFF;
    p.ch2[0] = (num >> 8) & 0xFF;
    p.ch2[1] = (num >> 16) & 0xFF;
    p.ch3 = (num >> 24) & 0xFF;

    printf("Structure values:\nch1: %u\nch2[0]: %u\nch2[1]: %u\nch3: %u\n",
        p.ch1, p.ch2[0], p.ch2[1], p.ch3);

    unsigned int reconstructed = (unsigned char)p.ch1 |
                                ((unsigned char)p.ch2[0] << 8) |
                                ((unsigned char)p.ch2[1] << 16) |
                                ((unsigned char)p.ch3 << 24);

    printf("Reconstructed Number: %u\n", reconstructed);
    return 0;
}
