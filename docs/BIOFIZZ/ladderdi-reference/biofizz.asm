; SPDX-License-Identifier: 0BSD
; UnDecaDi MASM x64 reference, FICTION only, U16 values in DWORD fields.
; Windows x64 ABI. RCX=archive[4], RDX=event[5], R8D=present, R9D=values.
; Fifth argument [rsp+40]=out[4]. Inputs valid readable arrays; output writable.
; Return 0 HOLD, 1 STORY, 2 REJECTED; unchanged output except STORY.
; Output may alias archive. No stack adjustment, no nonvolatile registers.
PUBLIC bf_route_asm
PUBLIC bf_append_asm
.code
bf_route_asm PROC
 cmp ecx,4
 ja bad_route
 cmp edx,9
 ja bad_route
 cmp ecx,1
 je reverse_route
 cmp ecx,3
 je reverse_route
 cmp ecx,4
 jne forward_route
 mov eax,edx
 shr eax,1
 test edx,1
 jnz odd_route
 mov edx,4
 sub edx,eax
 mov eax,edx
 ret
odd_route:
 add eax,5
 ret
reverse_route:
 mov eax,9
 sub eax,edx
 ret
forward_route:
 mov eax,edx
 ret
bad_route:
 mov eax,10
 ret
bf_route_asm ENDP
bf_append_asm PROC
 test rcx,rcx
 jz reject_event
 test rdx,rdx
 jz reject_event
 mov r10,[rsp+40]
 test r10,r10
 jz reject_event
 cmp r8d,31
 ja reject_event
 cmp r9d,31
 ja reject_event
 mov eax,[rcx]
 test eax,eax
 jz reject_event
 cmp eax,65535
 ja reject_event
 cmp eax,[rdx]
 jne reject_event
 mov eax,[rcx+4]
 cmp eax,65535
 jae reject_event
 inc eax
 cmp eax,[rdx+4]
 jne reject_event
 mov eax,[rcx+8]
 cmp eax,65535
 ja reject_event
 mov r11d,[rdx+8]
 cmp r11d,65535
 ja reject_event
 cmp r11d,eax
 jbe reject_event
 cmp DWORD PTR [rcx+12],65535
 jae reject_event
 cmp DWORD PTR [rdx+12],9
 ja reject_event
 cmp DWORD PTR [rdx+16],3
 ja reject_event
 cmp DWORD PTR [rdx+16],1
 jne hold_event
 cmp r8d,31
 jne hold_event
 cmp r9d,31
 jne hold_event
 mov eax,[rcx+12]
 inc eax
 mov r8d,[rcx]
 mov r9d,[rdx+4]
 mov [r10],r8d
 mov [r10+4],r9d
 mov [r10+8],r11d
 mov [r10+12],eax
 mov eax,1
 ret
hold_event:
 xor eax,eax
 ret
reject_event:
 mov eax,2
 ret
bf_append_asm ENDP
END
