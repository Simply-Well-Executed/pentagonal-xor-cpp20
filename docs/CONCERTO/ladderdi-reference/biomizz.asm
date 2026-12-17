; SPDX-License-Identifier: 0BSD
; MASM x64 source-only C7 scalar witnesses; RELEASE HOLD.
; Windows x64: RCX expected, RDX observed, R8 output magnitude,
; R9 output sign (DWORD). EAX status: HOLD=0 REJECTED=1 EXACT=2 REVIEW=3.
PUBLIC biomizz_pigma_asm
PUBLIC biomizz_precision_asm
PUBLIC biomizz_p_admit_asm
.code
biomizz_pigma_asm PROC
 test r8,r8
 jz p_bad
 test r9,r9
 jz p_bad
 xor r10d,r10d
 mov rax,rcx
 sub rax,rdx
 jnc p_store
 neg rax
 mov r10d,1
p_store:
 mov QWORD PTR [r8],rax
 mov DWORD PTR [r9],r10d
 test rax,rax
 mov eax,2
 jz p_done
 mov eax,3
p_done:
 ret
p_bad:
 mov eax,1
 ret
biomizz_pigma_asm ENDP
; RCX loss, RDX output score.
biomizz_precision_asm PROC
 test rdx,rdx
 jz l_bad
 cmp rcx,100
 ja l_bad
 mov rax,100
 sub rax,rcx
 mov QWORD PTR [rdx],rax
 mov eax,2
 ret
l_bad:
 mov eax,1
 ret
biomizz_precision_asm ENDP
; RCX numerator, RDX denominator.
biomizz_p_admit_asm PROC
 test rdx,rdx
 jz a_bad
 cmp rcx,rdx
 ja a_bad
 mov eax,2
 ret
a_bad:
 mov eax,1
 ret
biomizz_p_admit_asm ENDP
END
