(* SPDX-License-Identifier: 0BSD *)
(* FICTION only; source reference; RELEASE HOLD; U16. *)
let uint x = x >= 0 && x <= 65535
let route m i =
 if not (uint m && uint i) || m>4 || i>9 then 10
 else if m=1 || m=3 then 9-i
 else if m=4 then (if i mod 2=1 then 5+i/2 else 4-i/2) else i
let append a e p v =
 let (s,r,t,n)=a and (s2,r2,t2,m,c)=e in
 if not (List.for_all uint [s;r;t;n;s2;r2;t2;m;c;p;v]) ||
 s=0 || s2<>s || r=65535 || n=65535 || r2<>r+1 || t2<=t || m>9 || c>3 || p>31 || v>31 then (2,a)
 else if c<>1 || p<>31 || v<>31 then (0,a)
 else (1,(s,r2,t2,n+1))
let () =
 let a=(1,0,0,0) in
 for m=0 to 4 do
  let ids=List.init 10 (route m) in assert(List.sort compare ids=List.init 10 (fun i->i))
 done;
 assert(List.init 10 (route 4)=[4;5;3;6;2;7;1;8;0;9]);
 for m=0 to 9 do for c=0 to 3 do for p=0 to 31 do for v=0 to 31 do
 assert(append a (1,1,1,m,c) p v=(if c=1 && p=31 && v=31 then (1,(1,1,1,1)) else (0,a)))
 done done done done;
 assert(append a (1,0,1,0,1) 31 31=(2,a) && route 5 0=10);
 print_endline "BIOFIZZ OCaml fixture OK; RELEASE HOLD"
