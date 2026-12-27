//******************************************************
//  RunFormula Unit-aware Expression Scripting Engine
//  Error codes include file
//  Rev. 27.12.2026

//  Author: Alexander Torubarov
//  Contact: runfla@yandex.com

//  Filename: runflaerr.inc

//  Copyright (C) 2026 Alexander Torubarov
//  Licensed under the MIT License.
//  See the LICENSE file in the project root
//  or a copy available at https://opensource.org
//  for full license information.
//******************************************************

// TODO -oRFla.Err -cRev.2026.00.00:

type
  TRunFlaErrCode = (
    OK = 0,            // OK
    Unknown,           // Unknown Error
    Malloc,            // Memory Allocation Error
    StackOver,         // Stack overflow
    Overflow,          // Float Overflow Error
    FuncExist,         // Function already exists
    InvalidChar,       // Invalid character
    InvalidFormat,     // Invalid string format
    UnexpectedEnd,     // Unexpected End
    NoneDisallow,      // Invalid None operand
    FloatDisallow,     // Invalid Float operand
    CplexDisallow,     // Invalid Complex operand
    StrDisallow,       // Invalid string operand
    RangeDisallow,     // Invalid Range operand
    ArrDisallow,       // Invalid array operand
    DivZero,           // Division by Zero
    MissingBracket,    // One or more closing brackets or block terminators are missing
    IllegalBracket,    // Mismatched bracket or block terminator
    UnknownFunc,       // Function is not found
    VarExpected,       // Variable expected or assign to RO variable
    InvalidVariant,    // Invalid Variant value
    UnknownVar,        // Variable is not found
    ArgNumber,         // Incorrect number of arguments
    DefExists,         // Define already exists
    MaxDepth,          // Maximum depth has been exceeded
    Unsupported,       // Unsupported Feature
    VarExists,         // Variable already exists
    OpExpected,        // Operator, comma or close bracket expected
    NotOpExpected,     // Value, variable, function or open bracket expected
    AssignExpected,    // Assignment expected
    InvalidValue,      // Invalid operand value
    InvalidRange,      // Incorrect range bounds
    IllegalBreak,      // Illegal Break or Continue operation
    DimMismatch,       // Dimensioned quantities mismatch
    DimDisallow,       // Operation not allowed on dimensioned quantity
    DimOver,           // Dimensional exponent overflow
    DimExists,         // Dimensioned quantities already assigned
    DimlessValue,      // Cannot assign units to None, char, string or array value
    UnknownUnit,       // Unit is not found
    UnDecodeDim,       // Can not decode dimension, list of units is incomplete
    RangeType,         // Range bounds must be integers
    CommaDigit,        // Space required between number and comma/semicolon
    EmptyString,       // Empty String disallow
    LoopTimeOut,       // Loop TimeOut
    UserError          // User-defined error      must be last
  );

  TRunFlaError = record
    Code : TRunFlaErrCode;
    Position : integer;
    Last : record
      VType : integer;
      Dim : SizeInt;
      Val, Img : TRFloat;
    end;
  end;

