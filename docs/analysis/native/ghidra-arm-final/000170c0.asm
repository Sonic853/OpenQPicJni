; Independent Ghidra disassembly; _Unwind_Resume_or_Rethrow
000170c0	00e02de9	stmdb sp!,{sp,lr,pc}
000170c4	ff1f2de9	stmdb sp!,{r0,r1,r2,r3,r4,r5,r6,r7,r8,r9,r10,r11,r12}
000170c8	0030a0e3	mov r3,#0x0
000170cc	0c002de9	stmdb sp!,{r2,r3}
000170d0	04108de2	add r1,sp,#0x4
000170d4	04c08fe2	adr r12,0x170e0
000170d8	01c08ce3	orr r12,r12,#0x1
000170dc	1cff2fe1	bx r12
