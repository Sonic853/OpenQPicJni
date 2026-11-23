; Independent Ghidra disassembly; _Unwind_GetLanguageSpecificData
00017454	08b5	push {r3,lr}
00017456	fff799fe	bl 0x0001718c
0001745a	c36c	ldr r3,[r0,#0x4c]
0001745c	d879	ldrb r0,[r3,#0x7]
0001745e	1a1d	adds r2,r3,#0x4
00017460	0130	adds r0,#0x1
00017462	8000	lsls r0,r0,#0x2
00017464	1018	adds r0,r2,r0
00017466	08bd	pop {r3,pc}
