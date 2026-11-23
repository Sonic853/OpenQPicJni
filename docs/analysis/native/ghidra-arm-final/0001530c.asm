; Independent Ghidra disassembly; Java_com_alensw_jni_JniUtils_gifGetDuration
0001530c	00b5	push {lr}
0001530e	002a	cmp r2,#0x0
00015310	0ad0	beq 0x00015328
00015312	507d	ldrb r0,[r2,#0x15]
00015314	137d	ldrb r3,[r2,#0x14]
00015316	0002	lsls r0,r0,#0x8
00015318	1843	orrs r0,r3
0001531a	937d	ldrb r3,[r2,#0x16]
0001531c	d27d	ldrb r2,[r2,#0x17]
0001531e	1b04	lsls r3,r3,#0x10
00015320	1843	orrs r0,r3
00015322	1206	lsls r2,r2,#0x18
00015324	1043	orrs r0,r2
00015326	00e0	b 0x0001532a
00015328	101c	adds r0,r2,#0x0
0001532a	00bd	pop {pc}
