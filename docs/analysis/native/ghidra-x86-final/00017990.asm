; Independent Ghidra disassembly; Java_com_alensw_jni_JniUtils_gifGetImageHeight
00017990	8b44240c	MOV EAX,dword ptr [ESP + 0xc]
00017994	85c0	TEST EAX,EAX
00017996	7408	JZ 0x000179a0
00017998	8b4010	MOV EAX,dword ptr [EAX + 0x10]
0001799b	c3	RET
000179a0	31c0	XOR EAX,EAX
000179a2	c3	RET
