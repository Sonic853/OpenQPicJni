; Independent Ghidra disassembly; Java_com_alensw_jni_JniUtils_fsCancelScan
00014ec0	8b44240c	MOV EAX,dword ptr [ESP + 0xc]
00014ec4	8b542410	MOV EDX,dword ptr [ESP + 0x10]
00014ec8	85c0	TEST EAX,EAX
00014eca	7402	JZ 0x00014ece
00014ecc	8810	MOV byte ptr [EAX],DL
00014ece	c3	RET
