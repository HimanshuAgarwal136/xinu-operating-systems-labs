.text                  # This section contains instructions
.globl zfunction       # Make the function visible to C

zfunction:             # The function starts here
    movl 4(%esp), %eax # Copy the argument into eax
    andl $0xFFFFF00F, %eax # I am doing the unsetting of the bits over here
    shll $8, %eax     # Shift EAX left by 8 bits (Equivalent to multiplying by 256)
    orl $0x000000FF, %eax # just setting the last 8 bits to 1
    ret