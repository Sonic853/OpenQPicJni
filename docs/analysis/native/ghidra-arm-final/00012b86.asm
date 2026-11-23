; Independent Ghidra disassembly; FUN_00012b86
00012b86	00b5	push {lr}
00012b88	1312	asrs r3,r2,#0x8
00012b8a	0028	cmp r0,#0x0
00012b8c	02d0	beq 0x00012b94
00012b8e	0b70	strb r3,[r1,#0x0]
00012b90	4a70	strb r2,[r1,#0x1]
00012b92	01e0	b 0x00012b98
00012b94	0a70	strb r2,[r1,#0x0]
00012b96	4b70	strb r3,[r1,#0x1]
00012b98	00bd	pop {pc}
