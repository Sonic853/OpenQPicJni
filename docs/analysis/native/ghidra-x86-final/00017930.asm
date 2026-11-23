; Independent Ghidra disassembly; Java_com_alensw_jni_JniUtils_gifGetDuration
00017930	8b44240c	MOV EAX,dword ptr [ESP + 0xc]
00017934	85c0	TEST EAX,EAX
00017936	7408	JZ 0x00017940
00017938	8b4014	MOV EAX,dword ptr [EAX + 0x14]
0001793b	c3	RET
00017940	31c0	XOR EAX,EAX
00017942	c3	RET
