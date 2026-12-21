// SPDX-License-Identifier: 0BSD
// Fiction-only MASM x64 companion fixture; native qualification pending.
extern "C" unsigned bf_route_asm(unsigned,unsigned);
extern "C" unsigned bf_append_asm(const unsigned*,const unsigned*,unsigned,unsigned,unsigned*);
int main(){
 const unsigned centre[10]={4,5,3,6,2,7,1,8,0,9};
 for(unsigned m=0;m<5;++m)for(unsigned i=0;i<10;++i)
  if(bf_route_asm(m,i)!=(m==4?centre[i]:m==1||m==3?9-i:i))return 1;
 if(bf_route_asm(5,0)!=10||bf_route_asm(0,10)!=10)return 2;
 const unsigned a[4]={1,0,0,0};
 for(unsigned m=0;m<10;++m)for(unsigned c=0;c<4;++c)
 for(unsigned p=0;p<32;++p)for(unsigned v=0;v<32;++v){
  unsigned e[5]={1,1,1,m,c},b[4]={9,7,6,5};
  bool ok=c==1&&p==31&&v==31;
  if(bf_append_asm(a,e,p,v,b)!=(ok?1u:0u))return 3;
  if(ok?(b[0]!=1||b[1]!=1||b[2]!=1||b[3]!=1):
        (b[0]!=9||b[1]!=7||b[2]!=6||b[3]!=5))return 4;
 }
 unsigned e[5]={1,0,1,0,1},b[4]={9,7,6,5};
 if(bf_append_asm(a,e,31,31,b)!=2||b[0]!=9)return 5;
 return 0;
}
