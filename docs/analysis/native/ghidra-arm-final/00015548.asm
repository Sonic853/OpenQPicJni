; Independent Ghidra disassembly; RemoveAll
00015548	10b5	push {r4,lr}
0001554a	041c	adds r4,r0,#0x0
0001554c	c068	ldr r0,[r0,#0xc]
0001554e	0028	cmp r0,#0x0
00015550	01d0	beq 0x00015556
00015552	01f0a7ff	bl 0x000174a4
00015556	0023	movs r3,#0x0
00015558	e360	str r3,[r4,#0xc]
0001555a	a360	str r3,[r4,#0x8]
0001555c	6360	str r3,[r4,#0x4]
0001555e	10bd	pop {r4,pc}
