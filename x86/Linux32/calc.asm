section .bss     ; uninitialized static dur


section .data    ; initialized static dur
  prompt:    db  "Input a number 1-9 (0 to exit): "
  promptLen: equ $-prompt
  print:     db  "Your total is "
  printlen:  equ $-print


section .text    ; the code CPU churns thru

  global _start  ; makes nasm's default entry _start visible to linker


  increment:
    PUSH EBP       ; push _start's frame onto stack
    MOV  EBP, ESP  ; point EBP at increment's frame
    PUSH 0         ; allocate local var

    ; display request for input
    MOV  EAX, 4
    MOV  EBX, 1
    MOV  ECX, prompt
    MOV  EDX, promptLen
    INT  80h

    ; store input in local var
    MOV  EAX, 3
    MOV  EBX, 0
    LEA  ECX, [EBP-4]
    MOV  EDX, 1
    INT  80h

    SUB  ESP, 4          ; make space on the stack for our trash
    flushBuffer:
    MOV  EAX, 3
    MOV  EBX, 0
    MOV  ECX, ESP        ; overwrite our existing trash
    MOV  EDX, 1
    INT  80h
    CMP  byte[ESP], 0Ah  ; go till we've reached '\n'
    JNE  flushBuffer
    ADD  ESP, 4

    ; add fcn argument and local var
    SUB  dword[EBP-4], '0'    ; convert from ASCII to int
    MOV  EAX, [EBP+8]
    ADD  EAX, [EBP-4]

    MOV  ESP, EBP  ; discard local var
    POP  EBP       ; set EBP to _start's frame
    RET            ; tell the CPU to execute the top of stack


  printInt:
    PUSH EBP
    MOV  EBP, ESP
    SUB  ESP, 4

    MOV  EAX, [EBP+8]
    MOV  [EBP-4], EAX
    MOV  ECX, 10

    decompose:
    ; calc remainder /10
    MOV  EAX, [EBP-4]
    XOR  EDX, EDX
    DIV  ECX
    ; store quotient, push remainder
    MOV  [EBP-4], EAX
    ADD  EDX, '0'
    PUSH EDX
    ; continue if quotient != 0
    CMP  dword[EBP-4], 0
    JNE  decompose

    LEA  ESI, [EBP-4]  ; store addr in ESI to exit when ESP reaches it
    printLoop:
    CMP  ESI, ESP
    JE   exit
    MOV  EAX, 4
    MOV  EBX, 1
    MOV  ECX, ESP
    MOV  EDX, 1
    INT  80h
    ADD  ESP, 4        ; pop printed val
    JMP  printLoop

    exit:
    MOV  ESP, EBP
    POP  EBP
    RET


  _start:
    PUSH 0

    growLoop:
    CALL increment ; push the following CPU instruction onto stack
    CMP  [ESP], EAX
    MOV  [ESP], EAX
    JNE  growLoop

    MOV  EAX, 4
    MOV  EBX, 1
    MOV  ECX, print
    MOV  EDX, printlen
    INT  80h
    CALL printInt

    PUSH 0Ah
    MOV  EAX, 4
    MOV  EBX, 1
    MOV  ECX, ESP
    MOV  EDX, 1
    INT  80h

    MOV  EAX, 1
    MOV  EBX, 0  ; Exit with return code 0
    INT  80h