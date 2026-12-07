// design:

1. Record layout - 
2. Max payload: 1 MB
3. Offsets: uint64_t, counting from 0
4. Read memory: the library mallocs the result and the caller frees it
5. Sync: explicit durlog_sync(), using F_FULLFSYNC
6. Recovery: a bad record at the end gets truncated; a bad record with more bytes after it makes open refuse with a corrupt error
7. Errors: an enum, plus a function that returns a readable message

// Implementation:

Width 32
Poly 0x04C11DB7
Init 0xFFFFFFFF
RefIn true
RefOut true
XorOut 0xFFFFFFFF
Check 0xCBF43926


// Notes:

1. Double-Layer Guard -> XORing checksum with 0xFFFFFFFF:

Initial Value - Forces the algorithm to "wake up" immediately, detecting leading zeros.
Final XOR - Inverts the output bits, detecting trailing zeros and enabling the hardware "magic remainder" trick(For standard CRC-32, this magic number is 0x2144DF1C, why ?)
2. why pwrite over write
