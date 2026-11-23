; Independent Ghidra disassembly; __aeabi_idivmod
00015d48	0029	cmp r1,#0x0
00015d4a	f3d0	beq 0x00015d34
00015d4c	03b5	push {r0,r1,lr}
00015d4e	fff7afff	bl 0x00015cb0
00015d52	0ebc	pop {r1,r2,r3}
00015d54	4243	muls r2,r0
00015d56	891a	subs r1,r1,r2
00015d58	1847	bx r3
