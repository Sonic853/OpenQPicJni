; Independent Ghidra disassembly; FUN_00012b9a
00012b9a	30b5	push {r4,r5,lr}
00012b9c	130e	lsrs r3,r2,#0x18
00012b9e	140c	lsrs r4,r2,#0x10
00012ba0	150a	lsrs r5,r2,#0x8
00012ba2	0028	cmp r0,#0x0
00012ba4	04d0	beq 0x00012bb0
00012ba6	0b70	strb r3,[r1,#0x0]
00012ba8	4c70	strb r4,[r1,#0x1]
00012baa	8d70	strb r5,[r1,#0x2]
00012bac	ca70	strb r2,[r1,#0x3]
00012bae	03e0	b 0x00012bb8
00012bb0	0a70	strb r2,[r1,#0x0]
00012bb2	4d70	strb r5,[r1,#0x1]
00012bb4	8c70	strb r4,[r1,#0x2]
00012bb6	cb70	strb r3,[r1,#0x3]
00012bb8	30bd	pop {r4,r5,pc}
