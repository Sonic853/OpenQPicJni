; Independent Ghidra disassembly; ReleaseStringUTFChars
00014592	10b5	push {r4,lr}
00014594	0468	ldr r4,[r0,#0x0]
00014596	aa23	movs r3,#0xaa
00014598	9b00	lsls r3,r3,#0x2
0001459a	e358	ldr r3,[r4,r3]
0001459c	9847	blx r3
0001459e	10bd	pop {r4,pc}
