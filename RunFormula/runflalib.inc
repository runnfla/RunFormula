//******************************************************
//  RunFormula Unit-aware Expression Scripting Engine
//  Library functions
//  Rev. 6.12.2026

//  Author: Alexander Torubarov
//  Contact: runfla@yandex.com

//  Filename: runflalib.inc

//  Copyright (C) 2026 Alexander Torubarov
//  Licensed under the MIT License.
//  See the LICENSE file in the project root
//  or a copy available at https://opensource.org
//  for full license information.
//******************************************************

// TODO -oRFla.Lib -cRev.2026.00.00:

procedure DataCopy(Src, Dst:pointer; Lng:SizeInt);         //DONE -oRFla.Lib -cRev.2026.04.28: Proc DataCopy
var ps, pd : PByte;
begin
  if Lng<=0 then exit;        // avoid illegal Lng
  ps:=Src+Lng-SI;
  pd:=Dst+Lng-SI;
  while ps>=Src do begin
    PSizeInt(pd)^:=PSizeInt(ps)^;
    dec(pd, SI);
    dec(ps, SI);
  end;
  inc(pd, SIm1);
  inc(ps, SIm1);
  while ps>=Src do begin
    pd^:=ps^;
    dec(pd);
    dec(ps);
  end;
end;

// ===== Exceptions =====

constructor EError.Create(Code:TRunFlaErrCode);
begin                                          //DONE -oRFla.Lib -cRev.2026.06.03: Cstr EError.Create None
  inherited Create(EmptyStr);
  FCode:=Code;
  FPos:=nil;
  FToken:=nil;
end;

constructor EError.Create(Code:TRunFlaErrCode; CharPos:PChar);
begin                                          //DONE -oRFla.Lib -cRev.2026.06.03: Cstr EError.Create CharPos
  inherited Create(EmptyStr);
  FCode:=Code;
  FPos:=CharPos;
  FToken:=nil;
end;

constructor EError.Create(Code:TRunFlaErrCode; Token:PByte);
begin                                          //DONE -oRFla.Lib -cRev.2026.06.03: Cstr EError.Create Token
  inherited Create(EmptyStr);
  FCode:=Code;
  FPos:=nil;
  FToken:=Token;
end;

procedure RaiseError(ErrCode:TRunFlaErrCode);  //DONE -oRFla.Lib -cRev.2026.06.20: Proc RaiseError
begin
  raise EError.Create(ErrCode);
end;

procedure RaiseError(ErrCode:TRunFlaErrCode; CharPos:PChar);     //DONE -oRFla.Lib -cRev.2026.09.13: Proc RaiseError Char
begin
  raise EError.Create(ErrCode, CharPos);
end;

procedure TypeDisallow(VT:TVType);             //DONE -oRFla.Lib -cRev.2026.12.29: Proc TypeDisallow TVType
begin
  case VT of
    VNone  : RaiseError(NoneDisallow);
    VFloat : RaiseError(FloatDisallow);
    VCplex : RaiseError(CplexDisallow);
    VGap, VIGap : RaiseError(RangeDisallow);
    VStr   : RaiseError(StrDisallow);
    VArr   : RaiseError(ArrDisAllow);
  end;
end;

procedure TypeDisallow(X, Y:PValRec);          //DONE -oRFla.Lib -cRev.2026.10.08: Proc TypeDisallow PValRec
begin
  TypeDisallow(CaseType[X^.VType, Y^.VType]);
end;

// ===== Strings =====

function BufZ(Lng:SizeInt):PByte; inline;                  //DONE -oRFla.Lib -cRev.2026.12.04: Inline BufZ
begin
  Result:=GetMem(Lng+1);
  if Result=nil then RaiseError(Malloc);
  Result[Lng]:=0;
end;

function Str2Ptr(constref S:string):PByte; inline;         //DONE -oRFla.Lib -cRev.2026.12.04: Inline Str2Ptr
begin
  Result:=PByte(S);
  if Result=nil then Exit(@CEmptyStr.Zero);
  if PSizeInt(Result)[-2]>=0 then
{$if SI = 8}
    InterlockedIncrement64(PSizeInt(Result)[-2]);
{$else}
    InterlockedIncrement(PSizeInt(Result)[-2]);
{$endif}
end;

procedure DecStrRef(PS:PByte); inline;                     //DONE -oRFla.Lib -cRev.2026.12.27: Inline DecStrRef
begin
  if (PSizeInt(PS)[-2]>0) and
{$if SI = 8}
    (InterlockedDecrement64(PSizeInt(PS)[-2])=0)
{$else}
    (InterlockedDecrement(PSizeInt(PS)[-2])=0)
{$endif}
    then FreeMem(PS-SAnsiRec);
end;

function MakeStrPtr(Lng:SizeInt; PS:PByte=nil; CP:TSystemCodePage=CP_ACP):PByte;
begin                                          //DONE -oRFla.Lib -cRev.2026.12.27: Func MakeStrPtr
  if PS<>nil then CP:=PAnsiRec(PS-SAnsiRec)^.CodePage;
  with PAnsiRec(BufZ(Lng+SAnsiRec))^ do begin
    CodePage:=CP;
    ElementSize:=1;
    Ref:=1;
    Len:=Lng;
    Result:=PByte(@CodePage)+SAnsiRec;
  end;
end;

function Ptr2Str(PS:PSizeInt; ToExt:boolean):string;       //DONE -oRFla.Lib -cRev.2026.12.04: Func Ptr2Str
var L : SizeInt;
begin
  PByte(Result):=nil;
  L:=PS[-1];
  if L=0 then exit;
  if ToExt and (PS[-2]<0) then begin
    PByte(Result):=MakeStrPtr(L, PByte(PS));
    DataCopy(PS, PByte(Result), L);
  end else Result:=string(PS);
end;

function ShrinkStr(P:PByte; Lng:SizeInt):PByte;            //DONE -oRFla.Lib -cRev.2026.12.11: Func ShrinkStr
begin
  if Lng<>0 then begin
    dec(P, SAnsiRec);
    Result:=ReAllocMem(P, Lng+(SAnsiRec+1));
    if Result=nil then begin
      if P<>nil then FreeMem(P);
      RaiseError(Malloc);
    end;
    inc(Result, SAnsiRec);
    PSizeInt(Result)[-1]:=Lng;
    (Result+Lng)^:=0;
  end else begin
    FreeMem(P-SAnsiRec);
    Result:=@CEmptyStr.Zero;
  end;
end;

// ===== Math =====

function Plus(X, Y:SizeInt; out R:SizeInt):boolean; inline;
begin                                     //DONE -oRFla.Lib -cRev.2026.09.08: Inline Plus
  Result:=true;
  if (X=LI) or (Y=LI) then exit;
  R:=X+Y;
  if (R xor X)<0 then if (X xor Y)>=0 then exit;
  Result:=false;
end;

function Mult(X, Y:SizeInt; out R:SizeInt):boolean; inline;
const safe = trunc(sqrt(HI));             //DONE -oRFla.Lib -cRev.2026.09.08: Inline Mult
var ax, ay : SizeInt;
begin
  Result:=true;
  if (X<>0) and (Y<>0) then begin
    if (X=LI) or (Y=LI) then exit;
    ax:=abs(X);
    ay:=abs(Y);
    if ((ax>safe) or (ay>safe)) and ((HI div ax)<ay) then exit;
  end;
  R:=X*Y;
  Result:=false;
end;

function Power(Base:TRFloat; Scale:SizeInt):TRFloat;       //DONE -oRFla.Lib -cRev.2026.10.21: Func Power
begin                        // Base^Scl
  if Scale=1 then Exit(Base);
  if Scale<0 then Base:=1/Base;
  Scale:=abs(Scale);
  Result:=1;
  repeat
    if (Scale and 1)<>0 then Result:=Result*Base;
    Scale:=Scale shr 1;
    if Scale=0 then break;
    Base:=sqr(Base);
  until false;
end;

function Hypot2(const X, Y:TRFloat):TRFloat;               //DONE -oRFla.Lib -cRev.2026.08.27: Func Hypot2
var ax : TRFloat;
begin
  ax:=abs(X)*0.5;
  if Y=0 then Exit(ax);
  Result:=abs(Y)*0.5;
  if X=0 then exit;                      // Smith's algorithm
  if ax<Result then Result:=Result*sqrt(sqr(ax/Result)+1)
    else Result:=ax*sqrt(sqr(Result/ax)+1);
end;

procedure CplexMult(const FA, FB, FC, FD:TRFloat; out Re, Im:TRFloat); inline;
begin                                       //DONE -oRFla.Lib -cRev.2026.10.21: Inline CplexMult
  Re:=FA*FC-FB*FD;
  Im:=FA*FD+FB*FC;
end;

procedure CplexDiv(const FA, FB, FC, FD:TRFloat; out Re, Im:TRFloat);
var f, t : TRFloat;                         //DONE -oRFla.Lib -cRev.2026.08.27: Proc CplexDiv
begin
  if abs(FC)>=abs(FD) then begin            // Smith's algorithm
    t:=FD/FC;
    f:=FC+FD*t;
    Re:=(FA+FB*t)/f;
    Im:=(FB-FA*t)/f;
  end else begin
    t:=FC/FD;
    f:=FD+FC*t;
    Re:=(FA*t+FB)/f;
    Im:=(FB*t-FA)/f;
  end;
end;

procedure MinMax(A, B:SizeInt; PV:PValRec);                //DONE -oRFla.Lib -cRev.2026.08.25: Proc MinMax Int
begin
  with PV^ do if VType<>VIGap then begin
    if A<=B then begin
      Int:=A; IBnd:=B;
    end else begin
      Int:=B; IBnd:=A;
    end;
    VType:=VIGap;
  end else begin
    if A<=B then begin
      if A<Int then Int:=A;
      if B>IBnd then IBnd:=B;
    end else begin
      if B<Int then Int:=B;
      if A>IBnd then IBnd:=A;
    end;
  end;
end;

procedure MinMax(const A, B:TRFloat; PV:PValRec);          //DONE -oRFla.Lib -cRev.2026.08.25: Proc MinMax Float
begin
  with PV^ do if VType<>VGap then begin
    if A<=B then begin
      Flo:=A; Img:=B;
    end else begin
      Flo:=B; Img:=A;
    end;
    VType:=VGap;
  end else begin
    if A<=B then begin
      if A<Flo then Flo:=A;
      if B>Img then Img:=B;
    end else begin
      if B<Flo then Flo:=B;
      if A>Img then Img:=A;
    end;
  end;
end;

procedure Ball(const C, M:TRFloat; PV:PValRec); inline;    //DONE -oRFla.Lib -cRev.2026.11.01: Inline Ball
begin
  with PV^ do begin
    Flo:=C-M;
    Img:=C+M;
    VType:=VGap;
  end;
end;

// ===== Dimentions =====

function PhyPlus(X, Y:SizeInt):SizeInt;                    //DONE -oRFla.Lib -cRev.2026.05.09: Func PhyPlus
var dx, dy, dr : TDPhy;
    t, i : integer;
begin
  dx.DI:=X;                                     //  X := A + (B xor Z) - Z for universal PhyPlusMinus
  dy.DI:=Y;                                     //  Z = 0 or -1
  for i:=0 to SIm1 do begin
    t:=dx.DB[i]+dy.DB[i];
    if (t>high(ShortInt)) or (t<=low(ShortInt)) then raise EError.Create(DimOver);
    dr.DB[i]:=ShortInt(t);
  end;
  Result:=dr.DI;
end;

function PhyMinus(X, Y:SizeInt):SizeInt;                   //DONE -oRFla.Lib -cRev.2026.05.09: Func PhyMinus
var dx, dy, dr : TDPhy;
    t, i : integer;
begin
  dx.DI:=X;
  dy.DI:=Y;
  for i:=0 to SIm1 do begin
    t:=dx.DB[i]-dy.DB[i];
    if (t>high(ShortInt)) or (t<=low(ShortInt)) then raise EError.Create(DimOver);
    dr.DB[i]:=ShortInt(t);
  end;
  Result:=dr.DI;
end;

function PhyMult(X, M:SizeInt):SizeInt;                    //DONE -oRFla.Lib -cRev.2026.05.09: Func PhyMult
var dx, dr : TDPhy;
    t, i : integer;
begin
  if (M>high(ShortInt)) or (M<=low(ShortInt)) then raise EError.Create(DimOver);
  dx.DI:=X;
  for i:=0 to SIm1 do begin
    t:=dx.DB[i]*M;
    if (t>high(ShortInt)) or (t<=low(ShortInt)) then raise EError.Create(DimOver);
    dr.DB[i]:=ShortInt(t);
  end;
  Result:=dr.DI;
end;

procedure ApplyPhyToPV(PV:PValRec; Phy:SizeInt; const Scl, Offs:TRFloat);
begin                                                      //DONE -oRFla.Lib -cRev.2026.05.30: Proc ApplyPhyToPV
  with PV^ do begin
    if VPhy<>0 then raise EError.Create(DimExists);
    if VType in [VChar, VStr, VArr] then raise EError.Create(DimlessValue);
    if (Scl<>1) or (Offs<>0) then case VType of
      VInt   : begin
                 VType:=VFloat;
                 Flo:=Int*Scl+Offs;
               end;
      VFloat : Flo:=Flo*Scl+Offs;
      VCplex : begin
                 Flo:=Flo*Scl+Offs;
                 Img:=Img*Scl;
               end;
      VGap   : begin
                 Flo:=Flo*Scl+Offs;
                 Img:=Img*Scl+Offs;
               end;
      VIGap  : begin
                 VType:=VGap;
                 Flo:=Int*Scl+Offs;
                 Img:=IBnd*Scl+Offs;
               end;
    end;
    VPhy:=Phy;
  end;
end;

function AsInt(PV:PValRec):SizeInt; inline;                //DONE -oRFla.Lib -cRev.2026.10.16: Inline AsInt
begin
  with PV^ do if VType in VIntTypes then Result:=Int else TypeDisallow(VType);
end;

function AsFloat(PV:PValRec):TRFloat;                      //DONE -oRFla.Lib -cRev.2026.10.16: Func AsFloat
begin
  with PV^ do case VType of
    VInt, VChar : Result:=Int;
    VFloat : Result:=Flo;
    VGap   : Result:=Flo*0.5+Img*0.5;
    VIGap  : Result:=Int*0.5+IBnd*0.5;
    else TypeDisallow(VType);
  end;
end;

procedure AsCplex(PV:PValRec; out Re, Im:TRFloat);         //DONE -oRFla.Lib -cRev.2026.11.16: Proc AsCplex
begin
  Im:=0;
  with PV^ do case VType of
    VInt, VChar : Re:=Int;
    VFloat : Re:=Flo;
    VCplex : begin
               Re:=Flo;
               Im:=Img;
             end;
    VGap   : Re:=Flo*0.5+Img*0.5;
    VIGap  : Re:=Int*0.5+IBnd*0.5;
    else TypeDisallow(VType);
  end;
end;

procedure AsGap(PV:PValRec; out L, R:TRFloat);             //DONE -oRFla.Lib -cRev.2026.11.16: Proc AsGap
begin
  with PV^ do case VType of
    VInt, VChar : begin L:=Int; R:=Int; end;
    VFloat : begin L:=Flo; R:=Flo; end;
    VGap   : begin L:=Flo; R:=Img; end;
    VIGap  : begin L:=Int; R:=IBnd; end;
    else TypeDisallow(VType);
  end;
end;

function AsRe(PV:PValRec):TRFloat;                         //DONE -oRFla.Lib -cRev.2026.10.16: Func AsRe
begin
  with PV^ do case VType of
    VInt, VChar : Result:=Int;
    VFloat, VCplex : Result:=Flo;
    VGap  : Result:=Flo*0.5+Img*0.5;
    VIGap : Result:=Int*0.5+IBnd*0.5;
    else TypeDisallow(VType);
  end;
end;

function AsIm(PV:PValRec):TRFloat;                         //DONE -oRFla.Lib -cRev.2026.10.16: Func AsIm
begin
  with PV^ do case VType of
    VNone, VStr, VArr : TypeDisallow(VType);
    VCplex : Result:=Img;
    else Result:=0;
  end;
end;

function AsBool(PV:PValRec):boolean;                       //DONE -oRFla.Lib -cRev.2026.10.16: Func AsBool
begin
  with PV^ do begin
    if VPhy<>0 then RaiseError(DimDisallow);
    case VType of
      VNone  : Result:=false;
      VInt, VChar : Result:=Int<>0;
      VFloat : Result:=Flo<>0;
      VCplex, VGap : Result:=(Flo<>0) or (Img<>0);
      VIGap  : Result:=(Int<>0) or (IBnd<>0);
      VStr   : Result:=Ansi[-1]<>0;
      VArr   : RaiseError(ArrDisallow);
    end;
  end;
end;

function AsLGap(PV:PValRec):TRFloat;                       //DONE -oRFla.Lib -cRev.2026.10.16: Func AsLGap
begin
  with PV^ do case VType of
    VInt, VChar, VIGap : Result:=Int;
    VFloat, VGap : Result:=Flo;
    else TypeDisallow(VType);
  end;
end;

function AsRGap(PV:PValRec):TRFloat;                       //DONE -oRFla.Lib -cRev.2026.10.16: Func AsRGap
begin
  with PV^ do case VType of
    VInt, VChar : Result:=Int;
    VFloat : Result:=Flo;
    VGap   : Result:=Img;
    VIGap  : Result:=IBnd;
    else TypeDisallow(VType);
  end;
end;

function AsIGap(PV:PValRec):SizeInt; inline;               //DONE -oRFla.Lib -cRev.2026.10.16: Inline AsIGap
begin
  with PV^ do if VType=VIGap then Result:=IBnd else Result:=Int;
end;

procedure AsBall(PV:PValRec; out Cnt, Mgin:TRFloat);
var m : TRFloat = 0;                         //DONE -oRFla.Lib -cRev.2026.11.11: Proc AsBall
    f : TRFloat = 0;
begin
  with PV^ do case VType of
    VInt, VChar : Cnt:=Int;
    VFloat : Cnt:=Flo;
    VGap   : begin
               f:=Flo*0.5;
               m:=Img*0.5;
               Cnt:=m+f;
             end;
    VIGap  : begin
               f:=Int*0.5;
               m:=IBnd*0.5;
               Cnt:=m+f;
             end;
    else TypeDisallow(VType);
  end;
  Mgin:=m-f;
end;

// ===== Text =====
{$include runflatext.inc}

function AsStr(PV:PValRec; ToExt:boolean=false):string;    //DONE -oRFla.Lib -cRev.2026.12.05: Func AsStr
var scl, ofs : TRFloat;
    s : string;             // AsStr must be applied only to uninitialized string
begin
  with PV^ do case VType of
    VNone : if ToExt then PByte(Result):=nil else RaiseError(NoneDisallow);
    VChar : begin
              PByte(Result):=MakeStrPtr(1);
              PByte(Result)^:=byte(Int);
            end;
    VStr  : Result:=Ptr2Str(Ansi, ToExt);
    VArr  : RaiseError(ArrDisallow);
    else
      if VPhy<>0 then s:=DecodePhy(PV, false, scl, ofs);
      if (VPhy<>0) and ((scl<>1) or (ofs<>0)) then case VType of
        VInt   : Result:=Num2Str((Int-ofs)/scl);
        VFloat : Result:=Num2Str((Flo-ofs)/scl);
        VCplex : Result:='('+Num2Str((Flo-ofs)/scl)+', '+Num2Str(Img/scl)+')';
        VGap   : Result:='['+Num2Str((Flo-ofs)/scl)+':'+Num2Str((Img-ofs)/scl)+']';
        VIGap  : Result:='['+Num2Str((Int-ofs)/scl)+':'+Num2Str((IBnd-ofs)/scl)+']';
      end else case VType of
        VInt   : Result:=Num2Str(Int);
        VFloat : Result:=Num2Str(Flo);
        VCplex : Result:='('+Num2Str(Flo)+', '+Num2Str(Img)+')';
        VGap   : Result:='['+Num2Str(Flo)+':'+Num2Str(Img)+']';
        VIGap  : Result:='['+Num2Str(Int)+':'+Num2Str(IBnd)+']';
      end;
      if VPhy<>0 then Result:=Result+#$20+s;
  end;
end;

procedure AsVrt(PV:PValRec; out V:TRFVariant);             //DONE -oRFla.Lib -cRev.2026.12.05: Proc AsVrt
begin
  with PV^ do begin;
    TVType(V.VrType):=VType;
    case TVType(V.VrType) of
      VInt   : V.Int:=Int;
      VChar  : begin
                 V.Str:=EmptyStr;
                 PByte(V.Str):=MakeStrPtr(1);
                 PByte(V.Str)^:=byte(Int);
                 V.VrType:=VrString;
               end;
      VFloat : V.Float:=Flo;
      VCplex : begin V.Float:=Flo; V.Image:=Img; end;
      VGap   : begin V.LBound:=Flo; V.RBound:=Img; end;
      VIGap  : begin V.LIntBnd:=Int; V.RIntBnd:=IBnd; end;
      VStr   : begin
                 V.Str:=EmptyStr;
                 V.Str:=Ptr2Str(Ansi, true);
               end;
      VArr   : RaiseError(ArrDisallow);
    end;
    V.Dim:=VPhy;
  end;
end;

function ValCopy(Src, Dst:PValRec):PValRec;                //DONE -oRFla.Lib -cRev.2026.05.10: Func ValCopy
begin
  Result:=Dst;
  with Result^ do begin
    VType:=Src^.VType;
    case VType of
      VInt, VChar : Int:=Src^.Int;
      VFloat : Flo:=Src^.Flo;
      VCplex, VGap : begin
                       Flo:=Src^.Flo;
                       Img:=Src^.Img;
                     end;
      VIGap : begin
                Int:=Src^.Int;
                IBnd:=Src^.IBnd;
              end;
      VStr  : begin
                Str:=Src^.Str;
                if Ansi[-2]>0 then
{$if SI = 8}
                  InterlockedIncrement64(Ansi[-2]);
{$else}
                  InterlockedIncrement(Ansi[-2]);
{$endif}
              end;
    end;
    VPhy:=Src^.VPhy;
  end;
end;

function Compare(L, R:PValRec; Ineq:boolean=false):SizeInt;      //DONE -oRFla.Lib -cRev.2026.11.28: Func Compare
var fa, fb, fc, fd : TRFloat;
    IL, IR : SizeInt;

  function DiffStr:SizeInt;                                //DONE -oRFla.Lib -cRev.2026.11.28: Func DiffStr
  var lng : SizeInt;                       // diffsize = 8
      px, py, fin : PByte;                 // ansistrings, null terminator is used
  begin
    lng:=L^.Ansi[-1];
    Result:=lng-R^.Ansi[-1];
    if (Result<>0) or (lng=0) then exit;
    py:=R^.Str;
    px:=L^.Str;
    Result:=px^-py^;
    if Result<>0 then exit;
    fin:=px+lng-SI;
    while px<=fin do begin
      if PSizeInt(px)^<>PSizeInt(py)^ then break;
      inc(py, SI);
      inc(px, SI);
    end;
    inc(fin, SI);
    while px<fin do begin
      if px^<>py^ then break;
      inc(py);
      inc(px);
    end;
    Result:=px^-py^;
  end;

  function DiffChar(C:SizeInt; Ansi:PSizeInt):SizeInt;     //DONE -oRFla.Lib -cRev.2026.11.29: Func DiffChar
  begin
    case Ansi[-1] of
      0 : Result:=1;
      1 : Result:=C-PByte(Ansi)^;
      else Result:=-1;
    end;
  end;

begin
  Result:=0;
  case CaseType[L^.VType, R^.VType] of
    VNone  : begin
               if Ineq then RaiseError(NoneDisallow);
               if (L^.VType=VNone) and (R^.VType=VNone) then begin
                 if L^.VPhy=R^.VPhy then exit;
               end else if L^.VPhy<>R^.VPhy then RaiseError(DimMismatch);
             end;
    VInt   : begin
               if L^.VPhy<>R^.VPhy then RaiseError(DimMismatch);
               if L^.Int=R^.Int then exit;
               if L^.Int>R^.Int then Exit(1);
             end;
    VFloat : begin
               if L^.VPhy<>R^.VPhy then RaiseError(DimMismatch);
               fa:=AsFloat(L); fb:=AsFloat(R);
               if fa=fb then exit;
               if fa>fb then Exit(1);
             end;
    VCplex : begin
               if Ineq then RaiseError(CplexDisallow);
               if L^.VPhy<>R^.VPhy then RaiseError(DimMismatch);
               AsCplex(L, fa, fb); AsCplex(R, fc, fd);
               if (fa=fc) and (fb=fd) then exit;
             end;
    VGap   : begin
               if Ineq then RaiseError(RangeDisallow);
               if L^.VPhy<>R^.VPhy then RaiseError(DimMismatch);
               AsGap(L, fa, fb); AsGap(R, fc, fd);
               if (fa=fc) and (fb=fd) then exit;
               if (fa>=fc) and (fb<=fd) then Exit(2);
             end;
    VIGap  : begin
               if Ineq then RaiseError(RangeDisallow);
               if L^.VPhy<>R^.VPhy then RaiseError(DimMismatch);
               IL:=AsIGap(L); IR:=AsIGap(R);
               if (IR=IL) and (L^.Int=R^.Int) then exit;
               if (L^.Int>=R^.Int) and (IL<=IR) then Exit(2);
             end;
    VStr   : begin
               if L^.VType=VChar then IL:=DiffChar(L^.Int, R^.Ansi)
                 else if R^.VType=VChar then IL:= -DiffChar(R^.Int, L^.Ansi)
                 else IL:=DiffStr;
               if IL=0 then exit;
               if IL>0 then Exit(1);
             end;
    VArr   : RaiseError(ArrDisallow);
  end;
  Result:= -1;
end;

// ===== MemList routines =====

function MemListGetLast(constref MemList:TMemList):pointer; inline;
begin                                                    //DONE -oRFla.Lib -cRev.2026.04.18: Inline MemListGetLast
  with MemList do Result:=List[Count-1];
end;

function MemListIsLegs(constref MemList:TMemList; Index:SizeInt):boolean; inline;
begin                                                    //DONE -oRFla.Lib -cRev.2026.04.18: Inline MemListIsLegs
  with MemList do Result:=List[Index]=Legs;
end;

function StretchList(var MemList:TMemList; Index:SizeInt):pointer;
var p, lst, old : PPointer;                              //DONE -oRFla.Lib -cRev.2026.04.18: Func StretchList
    L : SizeInt;
begin
  with MemList do begin
    L:=Size*Grow;
    Result:=GetMem(L+SPtr);
    if Result=nil then RaiseError(Malloc);
    Legs:=Result;
    Tail^:=Result;
    Tail:=Result+L;
    Tail^:=nil;
    L:=ListLng+Grow;
    lst:=GetMem(L*SPtr);
    if lst=nil then begin
      FreeMem(Result);
      RaiseError(Malloc);
    end;
    p:=lst+Index;
    if ListLng>0 then begin
      old:=List;
      DataCopy(old, lst, Index*SPtr);
      DataCopy(old+Index, p+1, (ListLng-Index)*SPtr);
      FreeMem(old);
    end;
    p^:=Result;
    List:=lst;
    ListLng:=L;
  end;
end;

procedure MemListInit(var MemList:TMemList; ListSize, ListGrow:SizeInt);
begin                                               //DONE -oRFla.Lib -cRev.2026.04.18: Proc MemListInit
  with MemList do begin
    Tail:=@Head;
    Count:=0;
    ListLng:=0;
    Size:=ListSize;
    Grow:=ListGrow;
  end;
end;

procedure MemListFree(var MemList:TMemList);        //DONE -oRFla.Lib -cRev.2026.04.18: Proc MemListFree
var p, q : PByte;
    L : SizeInt;
begin
  with MemList do begin
    if ListLng=0 then exit;
    FreeMem(List);
    L:=Size*Grow;
    p:=Head;
  end;
  repeat
    q:=PPointer(p+L)^;
    FreeMem(p);
    p:=q;
  until p=nil;
end;

procedure MemListClear(var MemList:TMemList);       //DONE -oRFla.Lib -cRev.2026.04.18: Proc MemListClear
var p, q : PByte;                      // clear sorted list
    L : SizeInt;
begin
  with MemList do begin
    if ListLng=0 then exit;
    Count:=0;
    L:=Size;
    q:=Head;
    Legs:=q-L;
    ListLng:=Grow;              // 1 block
    L:=ListLng*L;               // Size*Grow = size of block in bytes
  end;
  inc(q, L);                    // q --> tail of first block
  p:=PPointer(q)^;              // p --> head of second block
  PPointer(q)^:=nil;
  while p<>nil do begin
    q:=PPointer(p+L)^;
    FreeMem(p);
    p:=q;
  end;
end;

function MemListFind(constref MemList:TMemList; P, Fin:pointer):SizeInt;
var L : SizeInt = 0;                                //DONE -oRFla.Lib -cRev.2026.04.18: Func MemListFind
    R, d, diff : SizeInt;                       // find index in sorted list
    px, py : PByte;                             // if not found, return inverted index
begin                          // DiffSize = 4
  d:=Fin-P;
  R:=MemList.Count-1;
  while L<=R do begin
    Result:=L+((R-L) shr 1);
    with PFlaRec(MemList.List[Result])^ do begin
      diff:=d-Lng;
      if diff=0 then begin
        py:=ID;
        px:=P;
        diff:=(px^ and $DF)-(py^ and $DF);
        if diff=0 then begin
          dec(Fin, Sint);
          while px<=Fin do begin
            if ((PInteger(px)^ xor PInteger(py)^) and $DFDFDFDF)<>0 then break;
            inc(py, Sint);
            inc(px, Sint);
          end;
          inc(Fin, Sint);
          while px<Fin do begin
            if ((px^ xor py^) and $DF)<>0 then break;
            inc(py);
            inc(px);
          end;
          if px=Fin then exit;
          diff:=(px^ and $DF)-(py^ and $DF);
        end;
      end;
    end;
    if diff>0 then L:=Result+1 else R:=Result-1;
  end;
  Result:=not L;
end;

function MemListAdd(var MemList:TMemList):pointer;      //DONE -oRFla.Lib -cRev.2026.04.18: Func MemListAdd
var p : PPointer;
    cnt : SizeInt;
begin                         // add item on top of unsorted list
  with MemList do begin
    cnt:=Count;
    if cnt<ListLng then begin
      p:=List+cnt;
      if (cnt>0) and (p[-1]=Legs) then begin
        inc(Legs, Size);
        Result:=Legs;
        p^:=Result;
      end else Result:=p^;
    end else Result:=StretchList(MemList, cnt);
    inc(Count);
  end;
end;

function MemListInsert(var MemList:TMemList; Index:SizeInt):pointer;
var p : PPointer;                                       //DONE -oRFla.Lib -cRev.2026.04.18: Func MemListInsert
    cnt : SizeInt;
begin                                       // insert item in Index position of sorted list
  with MemList do begin
    cnt:=Count;
    if cnt<ListLng then begin
      p:=List+Index;
      DataCopy(p, p+1, (cnt-Index)*SPtr);
      inc(Legs, Size);
      Result:=Legs;
      p^:=Result;
    end else Result:=StretchList(MemList, Index);
    inc(Count);
  end;
end;

// ===== Context routines =====

procedure FreeValue(PV:PValRec);                              //DONE -oRFla.Lib -cRev.2026.04.18: Proc FreeValue
var i : SizeInt;
begin
  with PV^ do case VType of
    VStr : DecStrRef(Str);
    VArr : with Arr^ do begin
             for i:=Count-1 downto 0 do FreeValue(List[i]);
             MemListFree(PMemList(@List)^);
             FreeMem(@List);
           end;
  end;
end;

procedure PostArg(var Context:TContext);                      //DONE -oRFla.Lib -cRev.2026.04.18: Proc PostArg TermResult
begin
  with Context do if TermResult^.VAlloc=LV then begin
    FreeValue(TermResult);
    dec(LVStack.Count);
  end;
end;

procedure PostArg(PV:PValRec; var Context:TContext);          //DONE -oRFla.Lib -cRev.2026.06.10: Proc PostArg PV
begin
  if PV^.VAlloc=LV then begin
    FreeValue(PV);
    dec(Context.LVStack.Count);
  end;
end;

function NewLV(var Context:TContext):PValRec;                 //DONE -oRFla.Lib -cRev.2026.04.18: Func NewLV
begin
  Result:=MemListAdd(Context.LVStack);
  with Result^ do begin
    VType:=VNone;
    VAlloc:=LV;
    VPhy:=0;
  end;
end;

procedure CreateVarList(var Context:TContext);                //DONE -oRFla.Lib -cRev.2026.04.18: Proc CreateVarList
begin
  with Context.VarPool do begin
    if Count>=VarDepth then raise EError.Create(MaxDepth);
    if (ListLng=0) or MemListIsLegs(PMemList(@List)^, Count-1)
      then MemListInit(PMemList(MemListAdd(PMemList(@List)^))^, SizeOf(TVariable), VarGrow)
      else inc(Count);
  end;
end;


