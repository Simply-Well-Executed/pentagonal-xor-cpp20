-- SPDX-License-Identifier: 0BSD
-- FICTION only; Lua 3L candidate source; RELEASE HOLD; U16.
-- Fixed scalar arguments, 1-based table cells, no imports.
function uint(x)
 return type(x)=="number" and x>=0 and x<=65535 and x==floor(x)
end
function route(m,i)
 if not uint(m) or not uint(i) or m>4 or i>9 then return 10 end
 if m==1 or m==3 then return 9-i end
 if m==4 then
  local h=floor(i/2)
  if i-2*h==1 then return 5+h else return 4-h end
 end
 return i
end
function append_event(a,e,p,v)
 local i
 for i=1,4 do if not uint(a[i]) then return 2,a end end
 for i=1,5 do if not uint(e[i]) then return 2,a end end
 if not uint(p) or not uint(v) or a[1]==0 or e[1]~=a[1] or a[2]==65535 or a[4]==65535 or e[2]~=a[2]+1 or e[3]<=a[3] or e[4]>9 or e[5]>3 or p>31 or v>31 then return 2,a end
 if e[5]~=1 or p~=31 or v~=31 then return 0,a end
 return 1,{a[1],e[2],e[3],a[4]+1}
end
function fixture()
 local a={1,0,0,0}
 local centre={4,5,3,6,2,7,1,8,0,9}
 local m,i,c,p,v,s,b,id,seen
 for m=0,4 do
  seen={}
  for i=0,9 do
   id=route(m,i)
   if id>9 or seen[id] or (m==4 and id~=centre[i+1]) then return nil end
   seen[id]=1
  end
 end
 for m=0,9 do for c=0,3 do for p=0,31 do for v=0,31 do
  s,b=append_event(a,{1,1,1,m,c},p,v)
  if c==1 and p==31 and v==31 then
   if s~=1 or b[1]~=1 or b[2]~=1 or b[3]~=1 or b[4]~=1 then return nil end
  elseif s~=0 or b~=a then return nil end
 end end end end
 s,b=append_event(a,{1,0,1,0,1},31,31)
 if s~=2 or b~=a or route(5,0)~=10 then return nil end
 return 1
end
assert(fixture())
print("BIOFIZZ Lua fixture OK; RELEASE HOLD")
