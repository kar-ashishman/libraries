#include<stdio.h>

unsigned int compute_crc(unsigned int data, unsigned char framechkseq) {
    /*
     * Compute 1 byte checksum for the given data.
        * :param data: The input data 24 bit (3 byte) long.
        * :param framechkseq: The frame check sequence, which is a 1 byte long value and should be >= 0x80.
     * :return: 32 byte checksumed data as an integer.
     */
    unsigned char cnt = 31, bitpos;
    unsigned int rem, num;
    if(data == 0) return framechkseq;
    /* Padding to data */
    data <<= 7;
    /* Find first non zero bit */
    while((data & (1 << cnt)) == 0) 
        cnt--;
    /* initialize bit position */
    bitpos = cnt - 7;
    num = (data & (0xFFU << bitpos)) >> bitpos;
    rem = framechkseq;
    while(num >= (1 << 7)){
        rem = num ^ framechkseq;
        while(bitpos > 0) {
            bitpos --;
            rem = (rem << 1) | ((data & (1 << bitpos)) >> bitpos);
            if (rem  >= (1 << 7)) break;
        num = rem & 0xFF;
        }
    }
    return (data | rem);
}



unsigned char check_crc(unsigned int data, unsigned char framechkseq) {
    /*
     * Check if the CRC is valid for the given data.
        * :param data: The input data 32 bit long.
        * :param framechkseq: The frame check sequence, which is a 1 byte long value and should be >= 0x80.
     * :return: True if the CRC is valid, False otherwise.
     */
    unsigned char cnt = 31, bitpos;
    unsigned int rem, num;
    if (data < framechkseq) return 0;
    /* Find first non zero bit */
    while((data & (1 << cnt)) == 0) cnt--;
    /* initialize bit position */
    bitpos = cnt - 7;
    num = (data & (0xFFU << bitpos)) >> bitpos;
    rem = framechkseq;
    while(num >= (1 << 7)){
        rem = num ^ framechkseq;
        while(bitpos > 0) {
            bitpos --;
            rem = (rem << 1) | ((data & (1 << bitpos)) >> bitpos);
            if (rem  >= (1 << 7)) break;
        num = rem & 0xFF;
        }
    }
    return (rem == 0);
}


/*************TESTING****************/
int main(){
    unsigned char framechkseq = 0b10101010;
    unsigned int data = 0x321247;
    unsigned int datawithcrc = compute_crc(data, framechkseq);
    unsigned char datavalid = check_crc(datawithcrc, framechkseq);
    printf("Checksum result: %d", datavalid);
    return 0;
}