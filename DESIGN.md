Append only logs.

1. Maximum payload size to write to the file
2. CRC
3. Offsets as uint64_t
4. Owner the memory a read returns
5. Syncing
6. Corruption in the middle of the log file



// points:
1. Anything where the last 8 bits are zeros is a multiple of 256. why ??
2. 65521 -> largest prime number that fit in 16 bits and why does that matter ?? ->
3. bit patterns of errors
4. Finite fields, Field axioms
5. why checksum doesn't work
6. Hamming distance
7. Other error detection techniques exist that involve performing complex
transformations on the message to inject it with redundant
information. -> what are those ??