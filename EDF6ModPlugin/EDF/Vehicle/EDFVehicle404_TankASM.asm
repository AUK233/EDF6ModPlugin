
.data

extern Vehicle404_Tank_Initialization : proto
;extern hudShowSupportSlotRetAddr : qword

.code

ASMeVehicle404_Tank_Initialization proc

	mov rcx, rsi
	call Vehicle404_Tank_Initialization
	mov rax, rsi
	lea r11, [rsp+0A0h]
	mov rbx, [r11+40h]
	mov rbp, [r11+48h]
	mov rsp, r11
	pop r15
	pop r14
	pop r12
	pop rdi
	pop rsi
	ret 
	int 3

ASMeVehicle404_Tank_Initialization ENDP

;align 16

END
