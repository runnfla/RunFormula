//******************************************************
//  RunFormula Unit-aware Expression Scripting Engine
//  Definitions include file
//  Rev. 22.09.2026

//  Author: Alexander Torubarov
//  Contact: runfla@yandex.com

//  Filename: runfladef.inc

//  Copyright (C) 2026 Alexander Torubarov
//  Licensed under the MIT License.
//  See the LICENSE file in the project root
//  or a copy available at https://opensource.org
//  for full license information.
//******************************************************

// TODO -oRFla.Def -cRev.2026.04.16:

type
  TTag = (
    TagValue,
    TagVar,
    TagArray,
    TagBracket,
    TagCode,
    TagFunc,              // call build-in function
    TagCall,              // call function in Fla
    TagText,
    TagLocal,
    TagSubr,
    TagNone,
    TagDo,                // pseudo

    TagExpr,              //      <--  anchor,
    TagAssign,            // =    all Operators Tokens should be greater

    TagOR,                // or
    TagXOR,               // xor
    TagAND,               // and
    TagEqual,             // ==
    TagNotEqual,          // <>
    TagGreater,           // >
    TagLess,              // <
    TagNotLess,           // >=
    TagNotGreat,          // <=
    TagIN,                // in
    TagConcat,            // &
    TagPlus,              // +
    TagMinus,             // -
    TagPlusQD,            // +~ quadrature
    TagMinusQD,           // -~ quadrature
    TagMult,              // *
    TagSlash,             // /
    TagMultQD,            // *~ quadrature
    TagSlashQD,           // /~ quadrature
    TagVectDot,           // *.
    TagSHL,               // shl <<
    TagSHR,               // shr >>
    TagDIV,               // div
    TagMOD,               // mod
    TagNegative,          // - unary
    TagNOT,               // not unary
    TagPower,             // **
    TagPhy);              // Phy

  TAnsiRec = packed record                         // from astrings.inc
    CodePage : TSystemCodePage;                    // but packed just in case
    ElementSize : word;
{$ifdef CPU64}
    { align fields  }
    Dummy : DWord;
{$endif CPU64}
    Ref : SizeInt;
    Len : SizeInt;
  end;

  PAnsiRec = ^TAnsiRec;

  TMemList = record
    List : PPointer;          // list of pointers, must be first !!!
    Tail : PPointer;          // tail of last block
    Head : PByte;             // point to first block
    Legs : PByte;             // point to last taken item in chain
    Count : SizeInt;          // in items
    ListLng : SizeInt;        // in items
    Size : SizeInt;           // size of item in bytes
    Grow : SizeInt;           // in items
  end;

  PMemList = ^TMemList;

  TRegFPU = record
    MXCSR  : LongWord;
    CW8087 : word;
  end;

  TVType = (VNone=0, VInt=1, VChar=2, VFloat=3, VRsvd=4, VCplex=5, VGap=6, VIGap=7, VStr=8, VArr=9);

  TValRec = record
    VType : TVType;
    VAlloc : (BC, LV, VP, RV);
    VPhy : SizeInt;
    case byte of
      0 : (Int, IBnd : SizeInt);
      1 : (Flo, Img : TRFloat);
      2 : (Str : PByte);
      3 : (Ansi : PSizeInt);
      4 : (Arr : PMemList);
  end;

  PValRec = ^TValRec;
  PPValRec = ^PValRec;

  TVariable = record
    VarID : SizeInt;
    Value : TValRec;
  end;

  PVariable = ^TVariable;

const
  LI = low(SizeInt);
  HI = high(SizeInt);
  SI = SizeOf(SizeInt);
  SIm1 = SI-1;
  Sint = SizeOf(integer);
  SPtr = SizeOf(pointer);
  SRFloat = SizeOf(TRFloat);
  FALI = abs(TRFloat(LI));
  Cpi = 3.14159265358979323846;
  Celr = 2.71828182845904523536;

  AbbrMaxSize = 15;       // maximum size of unit abbreviation in bytes

  BufSize = $8000;        // bytecode buffer increment
  DefDepth = 64;          // maximum define nesting level
  VarDepth = 4096;        // maximum number of variable lists

  ClsGrow = 32;           // nesting depth step * 2
  SubrGrow = 16;          // subroutine count increment
  DefGrow = 16;           // define count increment
  VarIDGrow = 64;         // unique variable names increment
  FuncGrow = 64;          // function count increment
  VarPoolGrow = 16;       // variable list pool size increment
  VarGrow = 16;           // variables per list increment
  LVStackGrow = 64;       // stack depth increment
  ArgGrow = 32;           // argument buffer increment (total for nested calls)
  UnitDescGrow = 32;
  PrefAbbrGrow = 32;

type
  TToken = packed record
    Tag : TTag;
{$if (SizeOf(TTag) and (Sint - 1)) > 0}
    Dummy : array[0..(SizeOf(TTag) or (Sint-1))] of byte;
{$endif}
    Source : integer;                   //aligning to Size of Integer
    Size : SizeInt;
    case byte of
      0 : (Index : SizeInt);
      1 : (ValRec : TValRec);
      2 : (AnsiRec : TAnsiRec;
           Text : char);
  end;

  PToken = ^TToken;

  TFlow = (NML = 0, RSL, EXT, BRK, CON);

  TContext = record
    LVStack    : TMemList;           // list of TValRec
    VarPool    : TMemList;           // list of TMemList
    FuncArg    : TMemList;           // list of PByte
    RunFlaVar  : TRunFlaVar;
    TermResult : PValRec;
    VarTable   : PByte;              // point to offset table in bytecode
    ProcToken  : PByte;
    ByteCode   : PByte;
    PoolIndex  : SizeInt;            // variable list index in VarPool
    Flow       : TFlow;
    Tick       : SizeInt;
  end;

  TFlaFunc = function(ArgCount:SizeInt; var Context:TContext):PValRec;

  TFlaRec = record
  ID : PByte;
  Lng : SizeInt;
  IsUser : boolean;
    case byte of
      0 : (Func : TFlaFunc);
      1 : (UserFunc : TRunFlaFunc);
      2 : (Index : SizeInt);
      3 : (PText : PByte);
      4 : (PChr : PChar);
  end;

  PFlaRec = ^TFlaRec;

  TDPhy = packed record
    case byte of
      0 : (DI : SizeInt);
      1 : (DB : array[0..SIm1] of ShortInt);
  end;

  EError = class(Exception)
    FCode : TRunFlaErrCode;
    FPos : pointer;
    FToken : PByte;
    constructor Create(Code:TRunFlaErrCode);
    constructor Create(Code:TRunFlaErrCode; CharPos:PChar);
    constructor Create(Code:TRunFlaErrCode; Token:PByte);
  end;

  EFlaAbort = class(Exception);

  TCharSet = set of char;

  TUnitDesc = record
    Sig : SizeInt;                // must be not zero
    Scale : TRFloat;              // Scale must be positive
    Offset : TRFloat;             // K = (C * 1.0) + 273.15
    Flag : integer;
    Abbr : string[AbbrMaxSize];
  end;

  PUnitDesc = ^TUnitDesc;

  TPrefAbbr = record
    Scale : TRFloat;
    Flag : integer;
    Abbr : string[AbbrMaxSize];
  end;

  PPrefAbbr = ^TPrefAbbr;

const
  TextChars : TCharSet = ['.', '0'..'9', 'A'..'Z', '_', 'a'..'z'];
  FirstChars : TCharSet = ['A'..'Z', '_', 'a'..'z'];
  UnitChars : TCharSet = ['0'..'9', 'A'..'Z', 'a'..'z', #$80..#$FF];

  CVnone : TValRec = (VType : VNone; VAlloc : BC; VPhy : 0);

  CEmptyStr : packed record
      AnsiRec : TAnsiRec;
      Zero    : byte;
    end = (AnsiRec : (CodePage : CP_ACP; ElementSize : 1;
{$ifdef CPU64}
      Dummy : 0;
{$endif CPU64}
      Ref : -1; Len : 0); Zero : 0);

  OpTokenSize = PtrUInt(@TToken(nil^).Size);
  ExprTokenSize = PtrUInt(@TToken(nil^).Index);
  IndexTokenSize = ExprTokenSize+SI;

  SAnsiRec = SizeOf(TAnsiRec);
  SValRec = SizeOf(TValRec);
  SFlaRec = SizeOf(TFlaRec);

{$ifdef ENDIAN_LITTLE}
  Hex0x = $7830;     // 0x
{$else}
  Hex0x = $3078;
{$endif}

  // Units control flags
  UOF  = 1;                // output forbidden
  USG  = 2;                // single unit, compounding prohibited
  UPP  = 4;                // prefix prohibited
  UCPP = 8;                // compounding prefix prohibited

  OpLevel : array[TTag] of byte = (
    0,       // TagValue
    0,       // TagVar
    0,       // TagArray
    0,       // TagBracket
    0,       // TagCode
    0,       // TagFunc
    0,       // TagCall
    0,       // TagText
    0,       // TagLocal
    0,       // TagSubr
    0,       // TagNone
    0,       // TagDo

    0,       // TagExpr
    11,      // TagAssign     =    right-associative, allow A = B = 10

    20,      // TagOR         or
    20,      // TagXOR        xor
    30,      // TagAND        and
    40,      // TagEqual      ==
    40,      // TagNotEqual   <>
    40,      // TagGreater    >
    40,      // TagLess       <
    40,      // TagNotLess    >=
    40,      // TagNotGreat   <=
    40,      // TagIN         in
    50,      // TagConcat     &
    60,      // TagPlus       +
    60,      // TagMinus      -         10-5-2 = 3, not 7
    60,      // TagPlusQD,    +~
    60,      // TagMinusQD,   -~
    70,      // TagMult       *
    70,      // TagSlash      /
    70,      // TagMultQD     *~
    70,      // TagSlashQD    /~
    70,      // TagVectDot    *.
    70,      // TagSHL        shl <<
    70,      // TagSHR        shr >>
    70,      // TagDIV        div
    70,      // TagMOD        mod
    80,      // TagNegative   - unary
    80,      // TagNOT        not
    91,      // TagPower      **   right-associative, 4**3**2 = 4**9
   120);     // TagPhy must have highest priority

  VIntTypes = [VInt, VChar];
  VIGapTypes = [VInt, VChar, VIGap];

  CaseType : array[TVType, TVType] of TVType = (
// results: VNone VInt VFloat VCplex VGap VIGap VStr VArr
//           VNone  VInt    VChar   VFloat  VRsvd  VCplex  VGap    VIGap   VStr    VArr
{ VNone  } ( VNone, VNone,  VNone,  VNone,  VRsvd, VNone,  VNone,  VNone,  VNone,  VArr),
{ VInt   } ( VNone, VInt,   VInt,   VFloat, VRsvd, VCplex, VGap,   VIGap,  VFloat, VArr),
{ VChar  } ( VNone, VInt,   VInt,   VFloat, VRsvd, VCplex, VGap,   VIGap,  VStr,   VArr),
{ VFloat } ( VNone, VFloat, VFloat, VFloat, VRsvd, VCplex, VGap,   VGap,   VFloat, VArr),
{ VRsvd  } ( VRsvd, VRsvd,  VRsvd,  VRsvd,  VRsvd, VRsvd,  VRsvd,  VRsvd,  VRsvd,  VArr),
{ VCplex } ( VNone, VCplex, VCplex, VCplex, VRsvd, VCplex, VCplex, VCplex, VCplex, VArr),
{ VGap   } ( VNone, VGap,   VGap,   VGap,   VRsvd, VCplex, VGap,   VGap,   VGap,   VArr),
{ VIGap  } ( VNone, VIGap,  VIGap,  VGap,   VRsvd, VCplex, VGap,   VIGap,  VGap,   VArr),
{ VStr   } ( VNone, VFloat, VStr,   VFloat, VRsvd, VCplex, VGap,   VGap,   VStr,   VArr),
{ VArr   } ( VArr,  VArr,   VArr,   VArr,   VArr,  VArr,   VArr,   VArr,   VArr,   VArr));

var
  FuncList : TMemList;      // list of TFlaRec
  UnitList : TMemList;
  PrefList : TMemList;

