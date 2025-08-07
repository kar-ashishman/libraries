def compute_crc(data: int, framechkseq: int)-> int:
    """ Compute 1 byte checksum for the given data.
    :param data: The input data 24 bit (3 byte) long.
    :param framechkseq: The frame check sequence, which is a 1 byte long value and should be >= 0x80.
    :return: 32 byte checksumed data as an integer.
    """   
    # When data is zero
    if data == 0:
        return(framechkseq)
    # Initialize the data with padding to form a 32-bit integer
    data = (data << 7)
    # Find the first non-zero bit in the data
    cnt = 31
    while (data & (1 << cnt) == 0):
        cnt  -= 1
    # Initialize bit position
    bitpos = cnt - 7
    num = (data & (0xFF << bitpos)) >> bitpos
    rem = framechkseq
    while(num >= (1 << 7)):
        rem = num ^ framechkseq
        while(bitpos > 0):
            bitpos -= 1
            rem = (rem << 1) | ((data & (1 << bitpos)) >> bitpos)
            if (rem  >= (1 << 7)):
                break
        num = rem & 0xFF
    return(data | rem)

def check_crc(data: int, framechkseq: int) -> bool:
    """ Check if the CRC is valid for the given data.
    :param data: The input data 32 bit long.
    :param framechkseq: The frame check sequence, which is a 1 byte long value and should be >= 0x80.
    :return: True if the CRC is valid, False otherwise.
    """
    if data < framechkseq:
        return False
    # Find the first non-zero bit in the data
    cnt = 31
    while (data & (1 << cnt) == 0):
        cnt  -= 1
    # Initialize bit position
    bitpos = cnt - 7
    num = (data & (0xFF << bitpos)) >> bitpos
    rem = framechkseq
    while(num >= (1 << 7)):
        rem = num ^ framechkseq
        while(bitpos > 0):
            bitpos -= 1
            rem = (rem << 1) | ((data & (1 << bitpos)) >> bitpos)
            if (rem  >= (1 << 7)):
                break
        num = rem & 0xFF
    return(rem == 0)


############################################ Testing
framechkseq = 0b10101010
data = 0x321247
datawithcrc = compute_crc(data, framechkseq)
datavalid = check_crc(datawithcrc, framechkseq)
print(datavalid)