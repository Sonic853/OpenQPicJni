; Independent Ghidra disassembly; Java_com_alensw_jni_JniUtils_gifSetBkColor
0001537c	00b5	push {lr}
0001537e	002a	cmp r2,#0x0
00015380	06d0	beq 0x00015390
00015382	190a	lsrs r1,r3,#0x8
00015384	1376	strb r3,[r2,#0x18]
00015386	5176	strb r1,[r2,#0x19]
00015388	190c	lsrs r1,r3,#0x10
0001538a	1b0e	lsrs r3,r3,#0x18
0001538c	9176	strb r1,[r2,#0x1a]
0001538e	d376	strb r3,[r2,#0x1b]
00015390	00bd	pop {pc}
