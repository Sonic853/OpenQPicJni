; Independent Ghidra disassembly; Java_com_alensw_jni_JniUtils_fuCopyFD
000146a6	08b5	push {r3,lr}
000146a8	0020	movs r0,#0x0
000146aa	511c	adds r1,r2,#0x1
000146ac	05d0	beq 0x000146ba
000146ae	591c	adds r1,r3,#0x1
000146b0	03d0	beq 0x000146ba
000146b2	101c	adds r0,r2,#0x0
000146b4	191c	adds r1,r3,#0x0
000146b6	fff7b7fe	bl 0x00014428
000146ba	08bd	pop {r3,pc}
