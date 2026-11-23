; Independent Ghidra disassembly; Java_com_alensw_jni_JniUtils_gifGetFrameCount
0001532c	00b5	push {lr}
0001532e	002a	cmp r2,#0x0
00015330	02d0	beq 0x00015338
00015332	3132	adds r2,#0x31
00015334	1068	ldr r0,[r2,#0x0]
00015336	00e0	b 0x0001533a
00015338	101c	adds r0,r2,#0x0
0001533a	00bd	pop {pc}
