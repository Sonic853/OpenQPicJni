; Independent Ghidra disassembly; FUN_00012b62
00012b62	0368	ldr r3,[r0,#0x0]
00012b64	00b5	push {lr}
00012b66	002b	cmp r3,#0x0
00012b68	01dd	ble 0x00012b6e
00012b6a	013b	subs r3,#0x1
00012b6c	0360	str r3,[r0,#0x0]
00012b6e	00bd	pop {pc}
