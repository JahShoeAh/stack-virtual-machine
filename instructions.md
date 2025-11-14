Every instruction has a 2 bit header. Defines what kind of instruction it is.

Instruction format:
header = 2 bits
data = 30 bits

header format:
0 => positive integer
1 => primitive instruction
2 => negative integer
3 => undefined

Justifications:
Why? For compact instructions.

If we have a positive number with the header 0 (0x00) and the remaining 30 bits to be a number, if we leave it alone, the remaining 30 bits will result in a positive 32 bit number
 
If we have negative number with the header 2 (0x10), because the i32 type is signed, it will just result in a negative number