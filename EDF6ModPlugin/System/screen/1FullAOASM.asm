.data

;extern D3D11_GetNewGrassDensity : proto
extern D3D11_NewGrassDensity : dword
extern ASM_FP32_F0P1 : dword

.code

ASMD3D11_SetGrassDensity proc

	mulss xmm8, D3D11_NewGrassDensity
	movss xmm0, ASM_FP32_F0P1
	maxss xmm0, xmm8
	movss dword ptr [r14+5Ch], xmm0
	;
	xor al, al
	lea r11, [rsp+0E0h]
	mov rbx, [r11+48h]
	movaps xmm6, [r11-10h]
	movaps xmm7, [r11-20h]
	movaps xmm8, [r11-30h]
	mov rsp, r11
	pop r15
	pop r14
	pop r13
	pop r12
	pop rdi
	pop rsi
	pop rbp
	ret 
	int 3

ASMD3D11_SetGrassDensity ENDP

;align 16

END
