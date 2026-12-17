-- SPDX-License-Identifier: 0BSD
-- Historical Lua 3 candidate; bounded 16-bit subset, not executed; RELEASE HOLD.
function biomizz_uint(x)
 return type(x)=="number" and x>=0 and x<=65535 and x==floor(x)
end
function biomizz_pair(n,d)
 local a,b,r
 a=n; b=d
 while b~=0 do r=a-floor(a/b)*b; a=b; b=r end
 return n/a,d/a
end
function biomizz_fold(x,n,p)
 local i,v,k
 if n<0 or n>4096 or n~=floor(n) then return "REJECTED" end
 if n==0 then return "HOLD" end
 v=0; if p==1 then v=1 end
 for i=1,n do
  k=x[i]; if not biomizz_uint(k) then return "REJECTED" end
  if p==1 then
   if k~=0 and v>floor(65535/k) then return "HOLD" end
   v=v*k
  else
   if k>65535-v then return "HOLD" end
   v=v+k
  end
 end
 return "EXACT",v
end
function biomizz_sigma(x,n) return biomizz_fold(x,n,0) end
function biomizz_pi(x,n) return biomizz_fold(x,n,1) end
function biomizz_mean(x,n)
 local s,v,a,b
 s,v=biomizz_sigma(x,n)
 if s~="EXACT" then return s end
 a,b=biomizz_pair(v,n); return s,a,b
end
function biomizz_experience(a,e)
 local n,d
 if not biomizz_uint(a) or not biomizz_uint(e) then return "REJECTED" end
 if e==0 then return "HOLD" end
 n,d=biomizz_pair(a,e);return "EXACT",n,d
end
function biomizz_pigma(e,o)
 if not biomizz_uint(e) or not biomizz_uint(o) then return "REJECTED" end
 if e==o then return "EXACT",0 end
 return "REVIEW",e-o
end
function biomizz_precision(x)
 if not biomizz_uint(x) or x>100 then return "REJECTED" end
 return "EXACT",100-x
end
function biomizz_p_admit(n,d)
 if biomizz_uint(n) and biomizz_uint(d) and d>0 and n<=d then return "EXACT" end
 return "REJECTED"
end
