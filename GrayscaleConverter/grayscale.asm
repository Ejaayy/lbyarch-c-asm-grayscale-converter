
section .data
    divisor dq 255.0

section .text
global imgCvtGrayIntToDouble

imgCvtGrayIntToDouble:
    ; RCX = input array
    ; RDX = output array
    ; R8 = total number of pixels

    XOR R9, R9
    ; Optimization: Load divisor into XMM1 once before the loop
    MOVSD XMM1, [rel divisor]

convert_loop:
    CMP R9, R8
    JAE done

    ; Read integer pixel and convert to double
    MOVZX EAX, byte [RCX + R9]
    XORPD XMM0, XMM0
    CVTSI2SD XMM0, EAX

    ; Divide by 255.0
    DIVSD XMM0, XMM1

    ; Store the converted double
    MOVSD [RDX + R9*8], XMM0

    INC R9
    JMP convert_loop

done:
    RET
