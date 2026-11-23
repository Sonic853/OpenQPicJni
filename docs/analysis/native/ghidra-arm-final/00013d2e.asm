; Independent Ghidra disassembly; CallVoidMethod
00013d2e	0cb4	push {r2,r3}
00013d30	13b5	push {r0,r1,r4,lr}
00013d32	04ab	add r3,sp,#0x10
00013d34	04cb	ldmia r3!,{r2}
00013d36	0268	ldr r2,[r0,#0x0]
00013d38	0193	str r3,[sp,#0x4]
00013d3a	f832	adds r2,#0xf8
00013d3c	1468	ldr r4,[r2,#0x0]
00013d3e	049a	ldr r2,[sp,#0x10]
00013d40	a047	blx r4
00013d42	13bc	pop {r0,r1,r4}
00013d44	08bc	pop {r3}
00013d46	02b0	add sp,#0x8
00013d48	1847	bx r3
