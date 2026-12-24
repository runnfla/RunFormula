//******************************************************
//  RunFormula Unit-aware Expression Scripting Engine
//  Text functions include file
//  Rev. 15.05.2026

//  Author: Alexander Torubarov
//  Contact: runfla@yandex.com

//  Filename: runflatext.inc

//  Copyright (C) 2026 Alexander Torubarov
//  Licensed under the MIT License.
//  See the LICENSE file in the project root
//  or a copy available at https://opensource.org
//  for full license information.
//******************************************************

// TODO -oRFla.Text -cRev.2026.07.14: Select HF for Extended

function FirstChar(P:PChar; const CharSet:TCharSet):PChar;
var c : char;                                        //DONE -oRFla.Text -cRev.2026.04.29: Func FirstChar
begin
  Result:=P-1;
  repeat
    inc(Result);
    c:=Result^;
    if c=#0 then raise EError.Create(UnexpectedEnd, Result);
  until c>#$20;
  if not (c in CharSet) then raise EError.Create(InvalidChar, Result);
end;

function FindTextFin(P:PChar; QSymb:char=#0):PChar;       //DONE -oRFla.Text -cRev.2026.04.29: Func FindTextFin
var c : char;
begin
  Result:=P-1;
  repeat
    inc(Result);
    c:=Result^;
    if c=QSymb then exit;
    if (QSymb=#0) and (not (c in TextChars)) then exit;
  until c=#0;
  raise EError.Create(UnexpectedEnd, Result);
end;

function BackCompare(P, Fin:PChar; constref S:ShortString; Tail:boolean):SizeInt;
var ps : PByte;                                        //DONE -oRFla.Text -cRev.2026.05.07: Func BackCompare
    L : SizeInt;
begin
  Result:=0;
  L:=PByte(@S)^;
  if Tail then begin
    if (Fin-P)<L then exit;
    P:=Fin-L;
  end else if (Fin-P)<>L then exit;
  ps:=PByte(@S)+1;
  while P<Fin do begin
    if ps^<>PByte(P)^ then exit;
    inc(P);
    inc(ps);
  end;
  Result:=L;
end;

function Hex2Str(I:SizeInt):PByte;                                 //DONE -oRFla.Text -cRev.2026.07.06: Func Hex2Str
const Digits : array[0..$F] of char = '0123456789ABCDEF';
var L : SizeInt = 2;
    p : PChar;
    t : SizeInt;
begin
  t:=I;
  repeat
    inc(L);
    t:=t shr 4;
  until t=0;
  Result:=MakeStrPtr(L);
  p:=PChar(Result+L);
  repeat
    dec(p);
    p^:=Digits[I and $F];
    I:=I shr 4;
  until I=0;
  PWord(Result)^:=Hex0x;
end;

function Num2Str(const F:TRFloat):string;                          //DONE -oRFla.Text -cRev.2026.11.28: Func Num2Str Float
const frmt : TFormatSettings =
        (CurrencyFormat : 0;
         NegCurrFormat : 0;
         ThousandSeparator : #0;
         DecimalSeparator : '.');
begin
  Result:=FloatToStr(F, frmt);
end;

function Num2Str(I:SizeInt):string;                                //DONE -oRFla.Text -cRev.2026.11.28: Func Num2Str Int
begin
  if I<>LI then Result:=IntToStr(I) else Result:=Num2Str(TRFloat(LI));
end;

function IntCapture(P, Fin:PChar; out Done:boolean):SizeInt;       //DONE -oRFla.Text -cRev.2026.04.29: Func IntCapture
var Base : (DecI, HexI, BinI, OctI) = HexI;
    c : char;
begin
  Result:=0;
  Done:=false;
  if PWord(P)^<>Hex0x
    then case (Fin-1)^ of
      '0'..'9' : Base:=DecI;
      'B', 'b' : begin Base:=BinI; dec(Fin); end;
      'E', 'e' : exit;
      'H', 'h' : dec(Fin);
      'Q', 'q' : begin Base:=OctI; dec(Fin); end;
      else RaiseError(InvalidChar, Fin-1);
    end else inc(P, 2);
  while P<Fin do begin
    c:=P^;
    case c of
           '.' : begin
                   if Base=DecI then exit;
                   RaiseError(InvalidChar, P);
                 end;
      '0'..'9' : dec(c, $30);
      'A'..'F' : dec(c, $37);
      '_'      : begin
                   inc(P);
                   continue;
                 end;
      'a'..'f' : dec(c, $57);
      else RaiseError(InvalidChar, P);
    end;
    case Base of
      DecI : begin
               if c>#9 then begin
                 if c=#$E then exit;
                 RaiseError(InvalidChar, P);
               end;
               if Result>(high(SizeInt) div 10) then exit;
               Result:=Result*10+byte(c);
               if Result<0 then exit;
             end;
      HexI : Result:=(Result shl 4) or byte(c);
      BinI : begin
               if c>#1 then RaiseError(InvalidChar, P);
               Result:=(Result shl 1) or byte(c);
             end;
      OctI : begin
               if c>#7 then RaiseError(InvalidChar, P);
               Result:=(Result shl 3) or byte(c);
             end;
    end;
    inc(P);
  end;
  Done:=true;
end;

function FloatCapture(var P:PChar):TRFloat;               //DONE -oRFla.Text -cRev.2026.04.30: Func FloatCapture
const
{$if SFlo = 4} mex = -38; mf = 1E-38; {$endif}
{$if SFlo = 8} mex = -308; mf = 1E-308; {$endif}
{$if SFlo = 10} mex = -4932; mf = 1E-4932; {$endif}
var part : boolean = false;
    frac : SizeInt = 0;
    scl : SizeInt = 0;
    Z, c : char;
begin
  Result:=0;
  repeat
    c:=P^;
    case c of
           '.' : begin
                   if part then raise EError.Create(InvalidChar, P);
                   part:=true;
                 end;
      '0'..'9' : begin
                   Result:=Result*10+(byte(c)-$30);
                   if part then inc(frac);
                 end;
      'E', 'e' : begin
                   inc(P);
                   Z:=P^;
                   if Z in ['+', '-'] then inc(P);
                   repeat
                     c:=P^;
                     if not (c in ['0'..'9']) then begin
                       if c in TextChars then raise EError.Create(InvalidChar, P);
                       break;
                     end;
                     scl:=scl*10+(byte(c)-$30);
                     inc(P);
                   until false;
                   if Z='-' then scl:= -scl;
                   break;
                 end;
      '_'      : ;
      else
        if c in TextChars then raise EError.Create(InvalidChar, P);
        break;
    end;
    inc(P);
  until false;
  dec(scl, frac);
  if scl>mex then Result:=Result*Power(10, scl)
    else Result:=Result*Power(10, scl-mex)*mf;
end;

function EncodePhy(P, Fin:PChar; out Scl, Offs:TRFloat):SizeInt;
var mf : boolean = false;                                      //DONE -oRFla.Text -cRev.2026.07.13: Func PhyCapture
    fp : PChar = nil;
    brc : integer = 0;
    t : TRFloat;
    L, SZ, exp, i : SizeInt;
    flg : boolean;
    c : char;

  function FindPref(PU:PChar; var F:TRFloat):boolean;          //DONE -oRFla.Text -cRev.2026.07.10: Func FindPref
  var j : SizeInt;
      pfin : PChar;
  begin
    Result:=false;
    if L=SZ then exit;
    pfin:=PU+SZ-L;
    for j:=0 to PrefList.Count-1 do with PPrefAbbr(PrefList.List[j])^ do
      if BackCompare(PU, pfin, Abbr, false)>0 then begin
        F:=F*Scale;
        exit;
      end;
    Result:=true;
  end;

begin
  while (P<Fin) and (P^<=#$20) do inc(P);
  while (P<Fin) and ((Fin-1)^<=#$20) do dec(Fin);
//  if P=Fin then RaiseError(UnexpectedEnd);
//  if PWord(P)^=Unt1s then begin                // какой ошибкой возвращать строку из одних пробелов ??
//    inc(P, 2);
//    while (P<Fin) and (P^<=#$20) do inc(P);
//    mf:=true;
//  end;
  SZ:=Fin-P;
  if SZ=0 then RaiseError(UnexpectedEnd);
  for i:=0 to UnitList.Count-1 do with PUnitDesc(UnitList.List[i])^ do begin
    L:=BackCompare(P, Fin, Abbr, false); //(Flag and UPF)=0);
    if L=0 then continue;

    Scl:=Scale;
    Offs:=Offset;
    Result:=Sig;


//    t:=Scale;
//    if FindPref(P, t) then continue;
//    Offs:=Offset;
//    if (Offs<>0) and ((L<SZ) or mf) then raise EError.Create(OffsetUnit, Fin-L);
//    if mf then begin
//      Scl:=1/t;
//      Result:=PhyMult(Sig, -1);
//    end else begin
//      Scl:=t;
//      Result:=Sig;
//    end;
    exit;
  end;

  if P^='1' then inc(P);

  Scl:=1;
  Offs:=0;
  Result:=0;
  while P<=Fin do begin                 // fin point to separator
    c:=P^;
    if c in UnitChars then begin
      if fp=nil then fp:=P;
    end else begin
      if fp<>nil then begin
        SZ:=P-fp;
        L:=0;
        for i:=0 to UnitList.Count-1 do with PUnitDesc(UnitList.List[i])^ do begin
          L:=BackCompare(fp, P, Abbr, (Flag and UPP)=0);
          if L=0 then continue;
          t:=Scale;
          if FindPref(fp, t) then continue;
  //        if Offset<>0 then raise EError.Create(OffsetUnit, P-L);
          exp:=1;
          if c='^' then begin
            fp:=P+1;
            if not (fp^ in ['0'..'9']) then raise EError.Create(InvalidChar, fp);
            P:=FindTextFin(fp);
            exp:=IntCapture(fp, P, flg);
            if not flg then raise EError.Create(InvalidFormat, fp);
            c:=P^;
          end;
          if mf then exp:= -exp;
          Scl:=Scl*Power(t, exp);
          Result:=PhyPlus(Result, PhyMult(Sig, exp));
          break;
        end;
        if L=0 then raise EError.Create(UnknownUnit, fp);
        fp:=nil;
      end;
      case c of
        #0..#$20, '.' : ;
        '(' : inc(brc);
        ')' : begin
                if brc=0 then raise EError.Create(IllegalBracket, P);
                dec(brc);
              end;
        '/' : begin
                if mf then raise EError.Create(InvalidFormat, P);
                if brc<>0 then raise EError.Create(MissingBracket, P);
                mf:=true;
              end;
        '^' : raise EError.Create(InvalidChar, P);
        else if P<Fin then raise EError.Create(InvalidChar, P);
      end;
    end;
    inc(P);
  end;
  if brc<>0 then raise EError.Create(MissingBracket, P);
end;

function DecodePhy(PV:PValRec; NoPref:boolean; out Scl, Offs:TRFloat):string;
var flg : SizeInt = 0;            //DONE -oRFla.Text -cRev.2026.12.03: Func DecodePhy
    fscl : TRFloat = 1;
    emcnt : integer = 0;
    fu : boolean = true;
    dx, dy : TDPhy;
    buf : PSizeInt;
    ulcnt, exp, emns, t, i : SizeInt;
    f, ft : TRFloat;
    b : integer;
begin
  ulcnt:=UnitList.Count-1;
  if ulcnt<0 then RaiseError(UnDecodeDim);
  Offs:=0;
  dx.DI:=PV^.VPhy;
  for i:=0 to ulcnt do with PUnitDesc(UnitList.List[i])^ do
    if (Sig=dx.DI) and ((Flag and UOF)=0) then begin
      flg:=Flag;
      fscl:=Scale;
      Offs:=Offset;
      Result:=Abbr;
      fu:=false;
      break;
  end;
  if fu then begin
    buf:=GetMem((ulcnt+1)*SI);
    if buf=nil then RaiseError(Malloc);
    for i:=0 to ulcnt do buf[i]:=0;
    for i:=0 to ulcnt do with PUnitDesc(UnitList.List[i])^ do begin
      if (Flag and (USG or UOF))<>0 then continue;
      dy.DI:=Sig;
      exp:=HI;
      emns:=LI;
      for b:=0 to SIm1 do if dy.DB[b]<>0 then begin
        t:=dx.DB[b] div dy.DB[b];
        case t of
          LI .. -1 : begin
                       exp:=0;
                       if emns=0 then break;
                       if emns<t then emns:=t;
                     end;
                 0 : begin
                       exp:=0;
                       emns:=0;
                       break;
                     end;
           1 .. HI : begin
                       emns:=0;
                       if exp=0 then break;
                       if exp>t then exp:=t;
                     end;
        end;
      end;
      if exp=0 then begin
        if emns<>0 then begin
          exp:=emns;
          inc(emcnt);
        end else continue;
      end;
      buf[i]:=exp;
      fscl:=Power(Scale, exp)*fscl;
      dx.DI:=PhyMinus(dx.DI, PhyMult(Sig, exp));
      if dx.DI=0 then break;
    end;
    if dx.DI<>0 then begin
      FreeMem(buf);
      RaiseError(UnDecodeDim);
    end;
    PByte(Result):=nil;
    for i:=0 to ulcnt do if buf[i]=1 then with PUnitDesc(UnitList.List[i])^ do begin
      if fu then begin
        flg:=Flag;
        if (flg and UCPP)<>0 then NoPref:=true;
        fu:=false;
      end else Result:=Result+#$20;
      Result:=Result+Abbr;
    end;
    if fu then NoPref:=true;
    for i:=0 to ulcnt do begin
      exp:=buf[i];
      if exp>1 then begin
        if fu then fu:=false else Result:=Result+#$20;
        Result:=Result+PUnitDesc(UnitList.List[i])^.Abbr+'^'+Num2Str(exp);
      end;
    end;
    if emcnt>0 then begin
      if fu then Result:='1';
      Result:=Result+'/';
      if emcnt>1 then Result:=Result+'(';
      fu:=true;
      for i:=0 to ulcnt do begin
        exp:= -buf[i];
        if exp<=0 then continue;
        if fu then fu:=false else Result:=Result+#$20;
        Result:=Result+PUnitDesc(UnitList.List[i])^.Abbr;
        if exp>1 then Result:=Result+'^'+Num2Str(exp);
      end;
      if emcnt>1 then Result:=Result+')';
    end;
    FreeMem(buf);
  end;
  Scl:=fscl;
  if ((flg and UPP)<>0) or NoPref then exit;
  with PV^ do case VType of
    VNone  : exit;
    VCplex : f:=Hypot2(Flo, Img)*2;
    else
      AsBall(PV, f, ft);
      f:=abs(f);
      if f=ft then f:=f*2;
  end;
  f:=(f-Offs)/fscl;
  flg:=flg or UOF;
  for i:=0 to PrefList.Count-1 do with PPrefAbbr(PrefList.List[i])^ do begin
    if (Flag and flg)<>0 then continue;
    ft:=f/Scale;
    if (ft>=1) and (ft<1000) then begin
      Scl:=fscl*Scale;
      Result:=Abbr+Result;
      exit;
    end;
  end;
end;

procedure ParseValue(P, Fin:PChar; PV:PValRec);           //DONE -oRFla.Text -cRev.2026.09.15: Proc ParseValue
type THF = record
       case byte of
         0 : (F : TRFloat);
         1 : (H : array[1..SFlo] of byte);
     end;
const
{$ifdef ENDIAN_LITTLE}
  {$if SFlo = 4}  HF : THF = (H : ($FE, $FF, $7F, $7F)); {$endif}
  {$if SFlo = 8}  HF : THF = (H : ($E7, $FF, $FF, $FF, $FF, $FF, $EF, $7F)); {$endif}
  {$if SFlo = 10} HF : THF = (H : ($00, $00, $00, $00, $00, $00, $00, $80, $FE, $7F)); {$endif}
{$else}
  {$if SFlo = 4}  HF : THF = (H : ($7F, $7F, $FF, $FE)); {$endif}
  {$if SFlo = 8}  HF : THF = (H : ($7F, $EF, $FF, $FF, $FF, $FF, $FF, $E7)); {$endif}
  {$if SFlo = 10} HF : THF = (H : ($7F, $FE, $FF, $FF, $FF, $FF, $FF, $FF, $FF, $FF)); {$endif}
{$endif}
var sig : SizeInt = 0;
    mf : boolean = false;
    flg : boolean = true;
    I, IL : SizeInt;
    F, FL : TRFloat;
    tf : PChar;
    c : char;
begin
  while P<Fin do begin
    c:=P^;
    case c of
      #0..#6, #8..#$20 : ;
      #7, '"', #$27 : begin
                        if mf then RaiseError(InvalidFormat, P);
                        inc(P);
                        case FindTextFin(P, c)-P of
                          1 : I:=PByte(P)^;
                          2 : if P^='^' then begin
                                inc(P);
                                I:=PByte(P)^-$40;
                              end else RaiseError(InvalidFormat, P);
                          else RaiseError(InvalidFormat, P);
                        end;
                        F:=I;
                        sig:=(sig shl 4) or 2;
                        inc(P, 2);
                        continue;
                      end;
      '%', '(', ')', '[', ']' : sig:=(sig shl 4) or (byte(c) and $F);
      '+', ',', ':' : begin
                        case c of
                          '+' : c:=#7;
                          ',' : if (P+1)^ in ['0'..'9'] then RaiseError(CommaDigit, P+1);
                        end;
                        IL:=I;
                        FL:=F;
                        mf:=false;
                        sig:=(sig shl 4) or (byte(c) and $F);
                      end;
      '-'       : begin
                    if mf then RaiseError(InvalidChar, P);
                    mf:=true;
                  end;
      '0'..'9'  : begin
{$ifdef ENDIAN_LITTLE}
                    if PWord(P)^=$2F31 then break;      // 1/
{$else}
                    if PWord(P)^=$312F then break;      // 1/
{$endif};
                    tf:=FindTextFin(P);
                    if flg then I:=IntCapture(P, tf, flg);
                    if flg then begin
                      if mf then I:= -I;
                      F:=I;
                      P:=tf;
                    end else begin
                      F:=FloatCapture(P);
                      if mf then F:= -F;
                    end;
                    sig:=(sig shl 4) or 1;
                    continue;
                  end;
      else
        if c in UnitChars then break;
        RaiseError(InvalidChar, P);
    end;
    inc(P);                                 // 0=1 "=2 %=5 +=7 (=8 )=9 [=B ]=D ,=C :=A
  end;
  with PV^ do begin
    case sig of
  ///    0       : if P=Fin then RaiseError(NoneDisallow) else RaiseError(InvalidFormat);
      1       : if flg then begin             // 0
                  Int:=I;
                  VType:=VInt;
                end else begin
                  Flo:=F;
                  VType:=VFloat;
                end;
      2       : begin                         // "
                  Int:=byte(I);
                  VType:=VChar;
                end;
      $171,                                   // 0+0 0+" "+0 "+"
      $172,
      $271,
      $272,
      $B171D,                                 // [0+0] ["+0]
      $B172D,
      $B271D,
      $B272D  : if (not flg) or Plus(IL, I, Int) or Plus(IL, -I, IBnd) then begin
                  if F>0 then RaiseError(InvalidFormat);
                  Flo:=FL+F;
                  Img:=FL-F;
                  VType:=VGap;
                end else begin
                  if I>0 then RaiseError(InvalidFormat);
                  VType:=VIGap;
                end;
      $1A1,                                   //  0:0 0:" ":0 ":"
      $1A2,
      $2A1,
      $2A2,
      $B1A1D,                                 // [0:0] [0:"] [":0] [":"]
      $B1A2D,
      $B2A1D,
      $B2A2D  : if flg then begin
                  if IL>I then RaiseError(InvalidRange);
                  Int:=IL;
                  IBnd:=I;
                  VType:=VIGap;
                end else begin
                  if FL>F then RaiseError(InvalidRange);
                  Flo:=FL;
                  Img:=F;
                  VType:=VGap;
                end;
      $1AA,                                    // 0:: "::
      $2AA,
      $B1AAD,                                  // [0::] ["::]
      $B2AAD  : if flg then begin
                  Int:=I;
                  IBnd:=HI;
                  VType:=VIGap;
                end else begin
                  Flo:=F;
                  Img:=HF.F;
                  VType:=VGap;
                end;
      $AA1,                                    // ::0 ::"
      $AA2,
      $BAA1D,                                  // [::0] [::"]
      $BAA2D  : if flg then begin
                  if I=LI then RaiseError(InvalidRange);
                  Int:=LI+1;
                  IBnd:=I;
                  VType:=VIGap;
                end else begin
                  Flo:= -HF.F;
                  Img:=F;
                  VType:=VGap;
                end;
      $1715,                                   //  0+0%
      $B1715D : begin                          // [0+0%]
                  if F>0 then RaiseError(InvalidFormat);
                  Flo:=(F*0.01+1)*FL;
                  Img:=(1-F*0.01)*FL;       // test img>flo
                  VType:=VGap;
                end;
      $81C19,                                  // (0,0) (0,") (",0) (",")
      $81C29,
      $82C19,
      $82C29  : begin
                  Flo:=FL;
                  Img:=F;
                  VType:=VCplex;
                end;
      else RaiseError(InvalidFormat);
    end;
    VPhy:=0;
  end;
  if P<Fin then begin
    I:=EncodePhy(P, Fin, F, FL);
    ApplyPhyToPV(PV, I, F, FL);
  end;
end;

