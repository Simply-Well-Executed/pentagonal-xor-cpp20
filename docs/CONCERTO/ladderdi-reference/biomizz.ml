(* SPDX-License-Identifier: 0BSD *)
(* Source-only C7 witness; conservative 30-bit subset; RELEASE HOLD. *)
type status = Hold | Rejected | Exact | Review
let limit = 1073741823
let uint x = x >= 0 && x <= limit
let rec gcd a b = if b=0 then a else gcd b (a mod b)
let pair n d = let g=gcd n d in (n/g,d/g)
let fold product xs =
 if List.length xs>4096 || not(List.for_all uint xs) then Error Rejected
 else if xs=[] then Error Hold
 else List.fold_left (fun acc x -> match acc with Error s -> Error s | Ok v ->
 if (if product then x<>0 && v>limit/x else x>limit-v) then Error Hold
 else Ok(if product then v*x else v+x)) (Ok(if product then 1 else 0)) xs
let sigma = fold false
let pi = fold true
let mean xs = match sigma xs with Error s -> Error s | Ok v -> Ok(pair v (List.length xs))
let experience a e = if not(uint a && uint e) then Error Rejected else if e=0 then Error Hold else Ok(pair a e)
let pigma e o = if not(uint e && uint o) then (Rejected,0) else ((if e=o then Exact else Review),e-o)
let precision x = if uint x && x<=100 then Ok(100-x) else Error Rejected
let p_admit n d = if uint n && uint d && d>0 && n<=d then Exact else Rejected
let () =
 assert(sigma [1;2;3]=Ok 6);assert(pi [1;2;3]=Ok 6);assert(mean [1;2;3]=Ok(2,1));
 assert(experience 1 2=Ok(1,2));assert(pigma 1 2=(Review,-1));assert(precision 50=Ok 50);
 assert(p_admit 1 20=Exact);assert(p_admit 2 1=Rejected)
