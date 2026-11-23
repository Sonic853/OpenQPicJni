; Independent Ghidra disassembly; FUN_00012b70
00012b70	00b5	push {lr}
00012b72	0b78	ldrb r3,[r1,#0x0]
00012b74	4a78	ldrb r2,[r1,#0x1]
00012b76	0028	cmp r0,#0x0
00012b78	02d0	beq 0x00012b80
00012b7a	1802	lsls r0,r3,#0x8
00012b7c	1043	orrs r0,r2
00012b7e	01e0	b 0x00012b84
00012b80	1002	lsls r0,r2,#0x8
00012b82	1843	orrs r0,r3
00012b84	00bd	pop {pc}
