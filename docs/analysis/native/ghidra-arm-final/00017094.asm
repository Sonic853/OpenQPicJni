; Independent Ghidra disassembly; _Unwind_Resume
00017094	00e02de9	stmdb sp!,{sp,lr,pc}
00017098	ff1f2de9	stmdb sp!,{r0,r1,r2,r3,r4,r5,r6,r7,r8,r9,r10,r11,r12}
0001709c	0030a0e3	mov r3,#0x0
000170a0	0c002de9	stmdb sp!,{r2,r3}
000170a4	04108de2	add r1,sp,#0x4
000170a8	04c08fe2	adr r12,0x170b4
000170ac	01c08ce3	orr r12,r12,#0x1
000170b0	1cff2fe1	bx r12
