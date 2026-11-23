; Independent Ghidra disassembly; SetLength
00013f12	8368	ldr r3,[r0,#0x8]
00013f14	00b5	push {lr}
00013f16	8b42	cmp r3,r1
00013f18	03dd	ble 0x00013f22
00013f1a	c368	ldr r3,[r0,#0xc]
00013f1c	0022	movs r2,#0x0
00013f1e	8160	str r1,[r0,#0x8]
00013f20	5a54	strb r2,[r3,r1]
00013f22	00bd	pop {pc}
