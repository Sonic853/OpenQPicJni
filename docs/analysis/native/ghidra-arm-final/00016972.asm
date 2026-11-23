; Independent Ghidra disassembly; _Unwind_DeleteException
00016972	08b5	push {r3,lr}
00016974	8368	ldr r3,[r0,#0x8]
00016976	011c	adds r1,r0,#0x0
00016978	002b	cmp r3,#0x0
0001697a	01d0	beq 0x00016980
0001697c	0120	movs r0,#0x1
0001697e	9847	blx r3
00016980	08bd	pop {r3,pc}
