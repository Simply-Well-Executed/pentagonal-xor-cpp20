# SPDX-License-Identifier: 0BSD
# Source-only C7 witness; conservative 31-bit integer subset; RELEASE HOLD.
use strict;
use warnings;
my $limit=2147483647;
sub uint { defined $_[0] && $_[0]=~/\A(?:0|[1-9][0-9]*)\z/ && $_[0]<=$limit }
sub pair { my($n,$d)=@_;my($a,$b)=($n,$d);while($b){($a,$b)=($b,$a%$b)}return [$n/$a,$d/$a] }
sub fold { my($p,@x)=@_;return ("REJECTED",undef) if @x>4096 || grep {!uint($_)} @x;
 return ("HOLD",undef) unless @x;my $v=$p?1:0;
 for my $k(@x){return ("HOLD",undef) if $p?($k && $v>int($limit/$k)):($k>$limit-$v);$v=$p?$v*$k:$v+$k}
 return ("EXACT",$v) }
sub sigma {fold(0,@_)} sub pi7 {fold(1,@_)}
sub mean7 {my($s,$v)=sigma(@_);return ($s,$s eq "EXACT"?pair($v,scalar @_):undef)}
sub experience {my($a,$e)=@_;return ("REJECTED",undef) unless uint($a)&&uint($e);return $e?("EXACT",pair($a,$e)):("HOLD",undef)}
sub pigma {my($e,$o)=@_;return ("REJECTED",undef) unless uint($e)&&uint($o);return ($e==$o?"EXACT":"REVIEW",$e-$o)}
sub precision {return uint($_[0])&&$_[0]<=100?("EXACT",100-$_[0]):("REJECTED",undef)}
sub p_admit {uint($_[0])&&uint($_[1])&&$_[1]>0&&$_[0]<=$_[1]?"EXACT":"REJECTED"}
my($s,$v)=sigma(1,2,3);die "sigma" unless $s eq "EXACT"&&$v==6;
($s,$v)=pi7(1,2,3);die "pi" unless $s eq "EXACT"&&$v==6;
($s,$v)=mean7(1,2,3);die "mean" unless $s eq "EXACT"&&$v->[0]==2&&$v->[1]==1;
($s,$v)=experience(1,2);die "experience" unless $s eq "EXACT"&&$v->[0]==1&&$v->[1]==2;
($s,$v)=pigma(1,2);die "pigma" unless $s eq "REVIEW"&&$v==-1;
($s,$v)=precision(50);die "precision" unless $s eq "EXACT"&&$v==50;
die "p" unless p_admit(1,20) eq "EXACT"&&p_admit(2,1) eq "REJECTED";
