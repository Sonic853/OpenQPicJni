; Independent Ghidra disassembly; Java_com_alensw_jni_JniUtils_gifGetImageWidth
0001533c	00b5	push {lr}
0001533e	002a	cmp r2,#0x0
00015340	0ad0	beq 0x00015358
00015342	507b	ldrb r0,[r2,#0xd]
00015344	137b	ldrb r3,[r2,#0xc]
00015346	0002	lsls r0,r0,#0x8
00015348	1843	orrs r0,r3
0001534a	937b	ldrb r3,[r2,#0xe]
0001534c	d27b	ldrb r2,[r2,#0xf]
0001534e	1b04	lsls r3,r3,#0x10
00015350	1843	orrs r0,r3
00015352	1206	lsls r2,r2,#0x18
00015354	1043	orrs r0,r2
00015356	00e0	b 0x0001535a
00015358	101c	adds r0,r2,#0x0
0001535a	00bd	pop {pc}
