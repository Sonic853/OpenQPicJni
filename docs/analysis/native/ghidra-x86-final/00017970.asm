; Independent Ghidra disassembly; Java_com_alensw_jni_JniUtils_gifGetImageWidth
00017970	8b44240c	MOV EAX,dword ptr [ESP + 0xc]
00017974	85c0	TEST EAX,EAX
00017976	7408	JZ 0x00017980
00017978	8b400c	MOV EAX,dword ptr [EAX + 0xc]
0001797b	c3	RET
00017980	31c0	XOR EAX,EAX
00017982	c3	RET
