; Independent Ghidra disassembly; CallVoidMethod
00014a70	8d6424e4	LEA ESP,[ESP + -0x1c]
00014a74	8b442420	MOV EAX,dword ptr [ESP + 0x20]
00014a78	8d4c242c	LEA ECX,[ESP + 0x2c]
00014a7c	8b10	MOV EDX,dword ptr [EAX]
00014a7e	894c240c	MOV dword ptr [ESP + 0xc],ECX
00014a82	8b4c2428	MOV ECX,dword ptr [ESP + 0x28]
00014a86	890424	MOV dword ptr [ESP],EAX
00014a89	894c2408	MOV dword ptr [ESP + 0x8],ECX
00014a8d	8b4c2424	MOV ECX,dword ptr [ESP + 0x24]
00014a91	894c2404	MOV dword ptr [ESP + 0x4],ECX
00014a95	ff92f8000000	CALL dword ptr [EDX + 0xf8]
00014a9b	8d64241c	LEA ESP,[ESP + 0x1c]
00014a9f	c3	RET
