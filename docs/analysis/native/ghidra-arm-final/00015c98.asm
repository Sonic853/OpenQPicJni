; Independent Ghidra disassembly; __aeabi_uidivmod
00015c98	0029	cmp r1,#0x0
00015c9a	f4d0	beq 0x00015c86
00015c9c	03b5	push {r0,r1,lr}
00015c9e	fff7bdff	bl 0x00015c1c
00015ca2	0ebc	pop {r1,r2,r3}
00015ca4	4243	muls r2,r0
00015ca6	891a	subs r1,r1,r2
00015ca8	1847	bx r3
