; Independent Ghidra disassembly; __gnu_thumb1_case_uqi
00015c04	02b4	push {r1}
00015c06	7146	mov r1,lr
00015c08	4908	lsrs r1,r1,#0x1
00015c0a	4900	lsls r1,r1,#0x1
00015c0c	095c	ldrb r1,[r1,r0]
00015c0e	4900	lsls r1,r1,#0x1
00015c10	8e44	add lr,r1
00015c12	02bc	pop {r1}
00015c14	7047	bx lr
