# SPDX-License-Identifier: 0BSD
# FICTION only; source reference; RELEASE HOLD; U16.
use strict;
use warnings;
sub uint { defined $_[0] && $_[0]=~/\A(?:0|[1-9][0-9]*)\z/ && $_[0]<=65535 }
sub route {
 my($m,$i)=@_;return 10 unless uint($m)&&uint($i)&&$m<=4&&$i<=9;
 return 9-$i if $m==1||$m==3;
 return $i%2?5+int($i/2):4-int($i/2) if $m==4;return $i;
}
sub append_event {
 my($a,$e,$p,$v)=@_;
 return (2,$a) if @$a!=4||@$e!=5||grep {!uint($_)} (@$a,@$e,$p,$v);
 return (2,$a) if !$a->[0]||$e->[0]!=$a->[0]||$a->[1]==65535||$a->[3]==65535||$e->[1]!=$a->[1]+1||$e->[2]<=$a->[2]||$e->[3]>9||$e->[4]>3||$p>31||$v>31;
 return (0,$a) if $e->[4]!=1||$p!=31||$v!=31;
 return (1,[$a->[0],$e->[1],$e->[2],$a->[3]+1]);
}
my $archive=[1,0,0,0];
for my $m (0..4){die "route" unless join(',',sort {$a <=> $b} map {route($m,$_)} 0..9) eq '0,1,2,3,4,5,6,7,8,9';}
die "centre" unless join(',',map {route(4,$_)} 0..9) eq '4,5,3,6,2,7,1,8,0,9';
for my $m (0..9){for my $c (0..3){for my $p (0..31){for my $v (0..31){
 my($s,$b)=append_event($archive,[1,1,1,$m,$c],$p,$v);my $ok=$c==1&&$p==31&&$v==31;
 die "event" unless $s==($ok?1:0)&&join(',',@$b) eq ($ok?'1,1,1,1':'1,0,0,0');
}}}}
my($s,$b)=append_event($archive,[1,0,1,0,1],31,31);die "negative" unless $s==2&&join(',',@$b) eq '1,0,0,0'&&route(5,0)==10;
print "BIOFIZZ Perl fixture OK; RELEASE HOLD\n";
