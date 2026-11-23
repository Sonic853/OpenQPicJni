; Independent Ghidra disassembly; NewObject
000158fa	0cb4	push {r2,r3}
000158fc	13b5	push {r0,r1,r4,lr}
000158fe	04ab	add r3,sp,#0x10
00015900	04cb	ldmia r3!,{r2}
00015902	0268	ldr r2,[r0,#0x0]
00015904	0193	str r3,[sp,#0x4]
00015906	546f	ldr r4,[r2,#0x74]
00015908	049a	ldr r2,[sp,#0x10]
0001590a	a047	blx r4
0001590c	16bc	pop {r1,r2,r4}
0001590e	08bc	pop {r3}
00015910	02b0	add sp,#0x8
00015912	1847	bx r3
