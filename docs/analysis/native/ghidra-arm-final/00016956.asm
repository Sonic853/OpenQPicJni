; Independent Ghidra disassembly; __gnu_Unwind_Resume_or_Rethrow
00016956	08b5	push {r3,lr}
00016958	c368	ldr r3,[r0,#0xc]
0001695a	002b	cmp r3,#0x0
0001695c	02d1	bne 0x00016964
0001695e	fff7a7ff	bl 0x000168b0
00016962	04e0	b 0x0001696e
00016964	cb6b	ldr r3,[r1,#0x3c]
00016966	0b64	str r3,[r1,#0x40]
00016968	0022	movs r2,#0x0
0001696a	fff73eff	bl 0x000167ea
0001696e	08bd	pop {r3,pc}
