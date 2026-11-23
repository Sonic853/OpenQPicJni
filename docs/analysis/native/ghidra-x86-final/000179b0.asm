; Independent Ghidra disassembly; Java_com_alensw_jni_JniUtils_gifSetBkColor
000179b0	8b44240c	MOV EAX,dword ptr [ESP + 0xc]
000179b4	85c0	TEST EAX,EAX
000179b6	7407	JZ 0x000179bf
000179b8	8b542410	MOV EDX,dword ptr [ESP + 0x10]
000179bc	895018	MOV dword ptr [EAX + 0x18],EDX
000179bf	c3	RET
