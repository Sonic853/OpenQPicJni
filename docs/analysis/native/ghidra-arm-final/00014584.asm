; Independent Ghidra disassembly; GetStringUTFChars
00014584	10b5	push {r4,lr}
00014586	0468	ldr r4,[r0,#0x0]
00014588	a923	movs r3,#0xa9
0001458a	9b00	lsls r3,r3,#0x2
0001458c	e358	ldr r3,[r4,r3]
0001458e	9847	blx r3
00014590	10bd	pop {r4,pc}
