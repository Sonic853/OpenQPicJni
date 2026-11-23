; Independent Ghidra disassembly; Java_com_alensw_jni_JniUtils_gifGetImageHeight
0001535c	00b5	push {lr}
0001535e	002a	cmp r2,#0x0
00015360	0ad0	beq 0x00015378
00015362	507c	ldrb r0,[r2,#0x11]
00015364	137c	ldrb r3,[r2,#0x10]
00015366	0002	lsls r0,r0,#0x8
00015368	1843	orrs r0,r3
0001536a	937c	ldrb r3,[r2,#0x12]
0001536c	d27c	ldrb r2,[r2,#0x13]
0001536e	1b04	lsls r3,r3,#0x10
00015370	1843	orrs r0,r3
00015372	1206	lsls r2,r2,#0x18
00015374	1043	orrs r0,r2
00015376	00e0	b 0x0001537a
00015378	101c	adds r0,r2,#0x0
0001537a	00bd	pop {pc}
