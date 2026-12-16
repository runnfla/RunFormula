//*****************************************************
//  RunFormula Expression Scripting Engine
//  RunFormula Demo and Test
//  Rev. 14.04.2026

//  Author: Alexander Torubarov
//  Contact: runfla@yandex.com

//  Filename: RFTestUnit.pas

//  Copyright (C) 2026 Alexander Torubarov
//  Licensed under the MIT License.
//  See the LICENSE file in the project root
//  or a copy available at https://opensource.org
//  for full license information.
//*****************************************************

// TODO -oRFla.Demo -cRev.2026.04.14:

unit RFDemoUnit;

{$mode objfpc}{$H+}

interface

uses
  Classes, SysUtils, Forms, Controls, Graphics, Dialogs, StdCtrls, ExtCtrls,
  SynEdit;

type

  { TDemoForm }

  TDemoForm = class(TForm)
    LoopButton: TButton;
    ByteCodeCheckBox: TCheckBox;
    SaveCheckBox: TCheckBox;
    VrtCheckBox: TCheckBox;
    TestsButton: TButton;
    CloseButton: TButton;
    ExecButton: TButton;
    Label2: TLabel;
    ResultMemo: TMemo;
    ParseButton: TButton;
    Label1: TLabel;
    FlaSynEdit: TSynEdit;
    procedure FormShow(Sender: TObject);
    procedure LoopButtonClick(Sender: TObject);
    procedure ParseButtonClick(Sender: TObject);
    procedure ExecButtonClick(Sender: TObject);
    procedure TestsButtonClick(Sender: TObject);
    procedure CloseButtonClick(Sender: TObject);
  private

  public

  end;

var
  DemoForm: TDemoForm;

implementation

uses
  RunFormula;

{$R *.lfm}

{$include ../RunFormula/runfladef.inc}
{$include ../RunFormula/runflalib.inc}
{$include ../RunFormula/runflaunits.inc}

{ TDemoForm }

const TagName : array[TTag] of string = (
  'Value',
  'Var',
  'Array',
  'Bracket',
  'Code',
  'Func',
  'Call',
  'Text',
  'Local',
  'Subr',
  'None',
  'Do',
  'Expr',
  'Assign',
  'OR',
  'XOR',
  'AND',
  'Equal',
  'NotEqual',
  'Greater',
  'Less',
  'NotLess',
  'NotGreat',
  'IN',
  'Concat',
  'Plus',
  'Minus',
  'PlusQD',
  'MinusQD',
  'Mult',
  'Slash',
  'MultQD',
  'SlashQD',
  'TagVectDot',
  'SHL',
  'SHR',
  'DIV',
  'MOD',
  'Negative',
  'NOT',
  'Power',
  'Phy');

function MyRunFlaVar(constref Name:string; var Save:boolean):TRFVariant;
var v : TValRec;
    s : string;
begin
  Save:=false;
  s:=InputBox('', 'Get value for variable: '+Name+#$D#$A+ 'Use a leading apostrophe to pass a string', '');
  if length(s)=0 then begin
    Result.VrType:=VrNone;
    exit;
  end;
  if s[1]=#$27 then begin
    Result.Str:=RightStr(s, length(s)-1);
    Result.VrType:=VrString;
    exit;
  end;
  ParseValue(PChar(s), PChar(s)+length(s), @v);
  with v do begin
    TVType(Result.VrType):=VType;
    case VType of
      VInt   : Result.Int:=Int;
      VChar  : begin Result.Str:=char(Int); Result.VrType:=VrString; end;
      VFloat : Result.Float:=Flo;
      VCplex : begin Result.Float:=Flo; Result.Image:=Img; end;
      VGap   : begin Result.LBound:=Flo; Result.RBound:=Img; end;
      VIGap  : begin Result.LIntBnd:=Int; Result.RIntBnd:=IBnd; end
    end;
    Result.Dim:=VPhy;
  end;
end;

function AppendResult(ArgCount:SizeInt; Context:pointer):TRFVariant;
begin
  DemoForm.ResultMemo.Text:=DemoForm.ResultMemo.Text+RunFlaArgAsStr(-1, Context);
  Result.VrType:=VrNone;
end;

procedure TDemoForm.ParseButtonClick(Sender: TObject);
const Digits: array[0..$F] of char = '0123456789ABCDEF';
var Error : TRunFlaError;
    cod, info, S : string;
    sz, L : SizeInt;
    p, bp, fin : PByte;
    sp : PChar;
begin
  ResultMemo.Clear;
  RunFlaFuncReg('appendresult', @AppendResult);
  cod:=RunFlaParse(FlaSynEdit.Text, Error);
  with Error do if Code<>OK then begin
    ResultMemo.Text:='ERROR at Position '+IntToStr(Position)+': '+RunFlaErrorMsg[Code].ErrMsg;
    FlaSynEdit.SelStart:=Position+1;
    FlaSynEdit.SelEnd:=Position+2;
    exit;
  end;
  p:=PByte(cod);
  fin:=p+PToken(p)^.Size;
  while p<fin do with PToken(p)^ do begin
    case Tag of
      TagValue, TagText : sz:=Size;
      TagVar, TagFunc, TagCall : sz:=IndexTokenSize;
      TagArray, TagBracket, TagCode, TagLocal, TagSubr, TagNone, TagExpr : sz:=ExprTokenSize;
      else sz:=OpTokenSize
    end;
    SetLength(S, sz*3);
    bp:=p;
    sp:=pointer(S);
    for L:=1 to sz do begin
      sp^:=Digits[bp^ shr 4];
      inc(sp);
      sp^:=Digits[bp^ and $F];
      inc(sp);
      sp^:=#$20;
      inc(sp);
      inc(bp);
    end;
    ResultMemo.Append(S);
    info:=IntToStr(p-PByte(cod))+': Tag '+TagName[Tag]+
      ', Position '+IntToStr(Source)+', Token size '+IntToStr(sz);
    if Tag<TagAssign then info:=info+', Next '+IntToStr(p-PByte(cod)+Size);
    case Tag of
      TagValue : begin
                   with ValRec do case VType of
                   VNone  : S:=': None';
                   VInt   : S:=': Int = '+IntToStr(Int)+' [0x'+IntToHex(Int)+']';
                   VChar  : begin
                              S:=': Char = ';
                              if (Int>$20) and (Int<$7F) then S:=S+'"'+char(Int)+'" ';
                              S:=S+'[0x'+IntToHex(Int)+']';
                            end;
                   VFloat : S:=': Float = '+FloatToStr(Flo);
                   VCplex : S:=': Complex = ('+FloatToStr(Flo)+','+FloatToStr(Img)+')';
                   VGap   : S:=': Range = ['+FloatToStr(Flo)+':'+FloatToStr(Img)+']';
                   VIGap  : S:=': Integer Range = ['+IntToStr(Int)+':'+IntToStr(IBnd)+']';
                   end;

                   S:=S+' Phy: '+IntToHex(ValRec.VPhy);

                 end;
      TagVar : S:=': ID '+IntToStr(Index)+' <'+
                 string(fin+PSizeInt(fin+Index*SI+OpTokenSize)^+OpTokenSize)+'>';
      TagFunc : S:=': Index '+IntToStr(Index);
      TagCall : S:=': Address '+IntToStr(p-PByte(cod)-Index);
      TagText : S:=': Text "'+string(@Text)+'" (length '+IntToStr(length(string(@Text)))+')';
      else SetLength(S, 0);
    end;
    ResultMemo.Append(info+S);
    ResultMemo.Append('');
    inc(p, sz);
  end;
end;

procedure TDemoForm.LoopButtonClick(Sender: TObject);
var err : TRunFlaError;
    v : TRFVariant;
    s, src : string;
    i : SizeInt;
    tick : QWord;
    vr : boolean;
begin
  ResultMemo.Clear;
  try
    i:=StrToInt(InputBox('Loop count:', '', ''));
  except
    exit;
  end;
  src:=FlaSynEdit.Text;
  vr:=VrtCheckBox.Checked;
  if ByteCodeCheckBox.Checked then begin
    src:=RunFlaParse(src, err);
    tick:=GetTickCount64;
    if err.Code=OK then for i:=1 to i do begin
      if vr then v:=RunFlaExecVrt(src, err) else s:=RunFlaExecStr(src, err);
      if err.Code<>OK then break;
    end;
  end else begin
    tick:=GetTickCount64;
    for i:=1 to i do begin
      s:=RunFlaParse(src, err);
      if vr then v:=RunFlaExecVrt(s, err) else s:=RunFlaExecStr(s, err);
      if err.Code<>OK then break;
    end;
  end;
  with err do if Code<>OK then begin
    ResultMemo.Text:='ERROR at Position '+IntToStr(Position)+': '+RunFlaErrorMsg[Code].ErrMsg;
    FlaSynEdit.SelStart:=Position+1;
    FlaSynEdit.SelEnd:=Position+2;
  end else begin
    src:='Done at '+FloatToStr((GetTickCount64-tick)/1000)+' sec';;
    ShowMessage(src);
    ResultMemo.Append(src);
    if not vr then ResultMemo.Append(s);
  end;
end;

procedure TDemoForm.FormShow(Sender: TObject);
var UnitDesc : TUnitDesc;
    PrefAbbr : TPrefAbbr;
begin
  MemListInit(UnitList, SizeOf(TUnitDesc), UnitDescGrow);
  for UnitDesc in DimUnits do PUnitDesc(MemListAdd(UnitList))^:=UnitDesc;
  MemListInit(PrefList, SizeOf(TPrefAbbr), PrefAbbrGrow);
  for PrefAbbr in UnitPrefixes do PPrefAbbr(MemListAdd(PrefList))^:=PrefAbbr;
end;

procedure TDemoForm.ExecButtonClick(Sender: TObject);
var FlaError : TRunFlaError;
    s : string;
begin
  RunFlaFuncReg('appendresult', @AppendResult);
  ResultMemo.Clear;
  if VrtCheckBox.Checked then
    with RunFlaExecVrt(RunFlaParse(FlaSynEdit.Text, FlaError), FlaError, @MyRunFlaVar) do begin
      case VrType of
        VrNone   : s:='None';
        VrInt    : s:='Int: '+IntToStr(Int);
        VrFloat  : s:='Float: '+FloatToStr(Float);
        VrCplex  : s:='Cplex: ('+FloatToStr(Float)+', '+FloatToStr(Image)+')';
        VrRange  : s:='Range: ['+FloatToStr(LBound)+':'+FloatToStr(RBound)+']';
        VrIntRng : s:='Int range: ['+IntToStr(LIntBnd)+':'+IntToStr(RIntBnd)+']';
        VrString : if PByte(Str)<>nil then s:='String: "'+Str+'"' else s:='Empty string'
      end;
      if Dim<>0 then s:=s+', Dim: '+IntToHex(Dim);
    end else s:=RunFlaExecStr(RunFlaParse(FlaSynEdit.Text, FlaError), FlaError, @MyRunFlaVar);
  with FlaError do if Code<>OK then begin
    ResultMemo.Text:='ERROR at Position '+IntToStr(Position)+': '+RunFlaErrorMsg[Code].ErrMsg;
    FlaSynEdit.SelStart:=Position+1;
    FlaSynEdit.SelEnd:=Position+2;
    exit;
  end;
  ResultMemo.Append(s);
end;

procedure TDemoForm.TestsButtonClick(Sender: TObject);
var T : TTag;
    Token : TToken;
    Info, s : string;
    flg : boolean;
    i, j : SizeInt;
    k : integer;
    p : pointer;
    VT : TVType;
    MemList : TMemList;
    Lst : TStringList;
    UnitDesc : TUnitDesc;
    PrefAbbr : TPrefAbbr;

  function YN(b:boolean):string;
  begin
    if b then Result:=': yes' else Result:=': NO';
  end;

begin
  ResultMemo.Clear;
  s:='0123456789';
  p:=@s[10];
  ResultMemo.Append('Is PSizeInt[-1] = (PSizeInt-1)^'+YN(PSizeInt(p)[-1]=(PSizeInt(p)-1)^));
  ResultMemo.Append('Is PSizeInt[-1] = (pointer-SI)^'+YN(PSizeInt(p)[-1]=PSizeInt(PByte(p)-SI)^));
  ResultMemo.Append('Is PByte(string) = @string[1]'+YN(PByte(s)=@s[1]));
  with MemList do p:=@List;
  ResultMemo.Append('Is PMemList = @TMemList.List'+YN(p=@MemList));
  flg:=true;
  SetLength(s, 12);
  with PAnsiRec(PByte(s)-SAnsiRec)^ do begin
    flg:=flg and (Len=12);
    flg:=flg and (Ref=1);
    flg:=flg and (ElementSize=1);
  end;
  ResultMemo.Append('Is TAnsiRec valid'+YN(flg));
  s:='0123456789';
  ResultMemo.Append('Is PSizeInt(string)[-1] = length(stirng)'+YN(PSizeInt(s)[-1]=10));
  ResultMemo.Append('Is PSizeInt(string)[-2] = stirng ref'+YN(PSizeInt(s)[-2]= -1));
  ResultMemo.Append('Is SAnsiRec = SizeInt * 3'+YN(SAnsiRec=SI*3));
  SetLength(s, 0);
  ResultMemo.Append('Is SetLength(S, 0) = nil'+YN(PByte(s)=nil));
  SetLength(info, 0);
  s:=s+info;
  ResultMemo.Append('Is nil & nil = nil'+YN(PByte(s)=nil));
  flg:=true;
  Lst:=TStringList.Create;
  Lst.Sorted:=true;
  Lst.CaseSensitive:=true;
  for UnitDesc in DimUnits do begin
    Info:=UnitDesc.Abbr;
    if Lst.Find(Info, k) then begin
      ResultMemo.Append('Unit duplicated: '+Info);
      flg:=false;
    end else begin
      Lst.Append(Info);
      if (UnitDesc.Flag and UPP)=0 then for PrefAbbr in UnitPrefixes do begin
        s:=PrefAbbr.Abbr+Info;
        if Lst.Find(s, k) then begin
          ResultMemo.Append('Unit duplicated: '+s);
          flg:=false;
        end else Lst.Append(s);
      end;
    end;
  end;
  Lst.Destroy;
  ResultMemo.Append('Is Unit List valid'+YN(flg));
  ResultMemo.Append('Size of SizeInt = '+IntToStr(SI));
  ResultMemo.Append('Size of integer = '+IntToStr(Sint));
  ResultMemo.Append('Size of pointer = '+IntToStr(SPtr));
  ResultMemo.Append('Size of TRFloat = '+IntToStr(SFlo));
  ResultMemo.Append('Size of TTag = '+IntToStr(SizeOf(TTag)));
  ResultMemo.Append('Size of TAnsiRec = '+IntToStr(SAnsiRec));
  ResultMemo.Append('Size of TValRec = '+IntToStr(SValRec));
  ResultMemo.Append('Size of TUnitDesc = '+IntToStr(SizeOf(TUnitDesc)));
  ResultMemo.Append('Size of TPrefAbbr = '+IntToStr(SizeOf(TPrefAbbr)));
  ResultMemo.Append('Size of OpToken = '+IntToStr(OpTokenSize));
  ResultMemo.Append('Size of ExprToken = '+IntToStr(ExprTokenSize));
  ResultMemo.Append('Size of IndexToken = '+IntToStr(IndexTokenSize));

  ResultMemo.Append('Done.');

  exit;





  Info:='Tag Name Check: ';
  flg:=true;
  for T in TTag do begin
    str(T, S);
    if 'Tag'+TagName[T]<>S then begin
      ResultMemo.Append(Info+'ERROR (Tag'+TagName[T]+' <=> '+S+')');
      flg:=false;
    end;
  end;
  if flg then ResultMemo.Append(Info+'OK');
end;

procedure TDemoForm.CloseButtonClick(Sender: TObject);
begin
  Close;
end;

end.

