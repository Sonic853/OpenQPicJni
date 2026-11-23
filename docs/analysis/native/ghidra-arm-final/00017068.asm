; Independent Ghidra disassembly; _Unwind_RaiseException
00017068	00e02de9	stmdb sp!,{sp,lr,pc}
0001706c	ff1f2de9	stmdb sp!,{r0,r1,r2,r3,r4,r5,r6,r7,r8,r9,r10,r11,r12}
00017070	0030a0e3	mov r3,#0x0
00017074	0c002de9	stmdb sp!,{r2,r3}
00017078	04108de2	add r1,sp,#0x4
0001707c	04c08fe2	adr r12,0x17088
00017080	01c08ce3	orr r12,r12,#0x1
00017084	1cff2fe1	bx r12
