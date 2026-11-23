; Independent Ghidra disassembly; Java_com_alensw_jni_JniUtils_gifGetFrameCount
00017950	8b44240c	MOV EAX,dword ptr [ESP + 0xc]
00017954	85c0	TEST EAX,EAX
00017956	7408	JZ 0x00017960
00017958	8b4031	MOV EAX,dword ptr [EAX + 0x31]
0001795b	c3	RET
00017960	31c0	XOR EAX,EAX
00017962	c3	RET
