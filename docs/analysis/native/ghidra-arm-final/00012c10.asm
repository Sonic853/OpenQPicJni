; Independent Ghidra disassembly; CalcValueSize
00012c10	30b5	push {r4,r5,lr}
00012c12	8468	ldr r4,[r0,#0x8]
00012c14	0023	movs r3,#0x0
00012c16	1a1c	adds r2,r3,#0x0
00012c18	a342	cmp r3,r4
00012c1a	08da	bge 0x00012c2e
00012c1c	c568	ldr r5,[r0,#0xc]
00012c1e	1901	lsls r1,r3,#0x4
00012c20	6918	adds r1,r5,r1
00012c22	8968	ldr r1,[r1,#0x8]
00012c24	0429	cmp r1,#0x4
00012c26	00d9	bls 0x00012c2a
00012c28	5218	adds r2,r2,r1
00012c2a	0133	adds r3,#0x1
00012c2c	f4e7	b 0x00012c18
00012c2e	101c	adds r0,r2,#0x0
00012c30	30bd	pop {r4,r5,pc}
