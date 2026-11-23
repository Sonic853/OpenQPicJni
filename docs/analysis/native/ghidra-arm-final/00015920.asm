; Independent Ghidra disassembly; CallObjectMethod
00015920	0cb4	push {r2,r3}
00015922	13b5	push {r0,r1,r4,lr}
00015924	04ab	add r3,sp,#0x10
00015926	04cb	ldmia r3!,{r2}
00015928	0268	ldr r2,[r0,#0x0]
0001592a	0193	str r3,[sp,#0x4]
0001592c	8c32	adds r2,#0x8c
0001592e	1468	ldr r4,[r2,#0x0]
00015930	049a	ldr r2,[sp,#0x10]
00015932	a047	blx r4
00015934	16bc	pop {r1,r2,r4}
00015936	08bc	pop {r3}
00015938	02b0	add sp,#0x8
0001593a	1847	bx r3
