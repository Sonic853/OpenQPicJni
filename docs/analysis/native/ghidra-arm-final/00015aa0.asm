; Independent Ghidra disassembly; NewDoubleObject
00015aa0	37b5	push {r0,r1,r2,r4,r5,lr}
00015aa2	1d1c	adds r5,r3,#0x0
00015aa4	064b	ldr r3,[0x00015ac0]
00015aa6	141c	adds r4,r2,#0x0
00015aa8	7b44	add r3,pc
00015aaa	1b68	ldr r3,[r3,#0x0]
00015aac	1968	ldr r1,[r3,#0x0]
00015aae	054b	ldr r3,[0x00015ac4]
00015ab0	7b44	add r3,pc
00015ab2	1b68	ldr r3,[r3,#0x0]
00015ab4	1a68	ldr r2,[r3,#0x0]
00015ab6	0094	str r4,[sp,#0x0]
00015ab8	0195	str r5,[sp,#0x4]
00015aba	fff71eff	bl 0x000158fa
00015abe	3ebd	pop {r1,r2,r3,r4,r5,pc}
