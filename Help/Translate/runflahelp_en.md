<pre>
//******************************************************
//  RunFormula Unit-aware Expression Scripting Engine
//  RunFormula Help
//  Rev. 22.12.2026

//  Author: Alexander Torubarov
//  Contact: runfla@yandex.com

//  Copyright (C) 2026 Alexander Torubarov
//  Licensed under the MIT License.
//  See the LICENSE file in the project root
//  or a copy available at https://opensource.org
//  for full license information.
//******************************************************

// TODO -oRFla.Help -cRev.2026.00.00:
</pre>

### 1. Overview

The RunFormula module is intended for evaluating mathematical expressions and physical formulas given in text form, with support of a script language and handling of physical dimensions.

Supported value types:\
&nbsp; - integers in decimal, hexadecimal, octal and binary formats\
&nbsp; - floating-point numbers in decimal and scientific notation\
&nbsp; - complex numbers and operations on them\
&nbsp; - intervals and operations on them\
&nbsp; - text strings and ASCII characters

Arithmetic and logical operations: + - * / or and xor not shl (<<) shr (>>) mod div == <> < <= >= > in & (string concatenation) ** (raising to an integer power);\
Variables and their dynamic initialization at runtime via an external callback function are supported;\
There is a basic set of built-in functions and the ability to register and use additional user-defined functions;\
Execution flow control functions: if(), case(), for(), repeat(), exit(), abort(), continue(), break();\
The ability to declare functions directly in the script text and use them afterwards;\
Support for physical dimensions, their checking during execution of operations, automatic calculation of the dimension of the result and automatic conversion of values from one system of units to another;\
The define directive is supported;\
Configurable functionality by means of plug-in modules;\
Compilation of the source script into byte code for repeated execution;\
Minimal dependencies (SysUtils only in the base configuration).

#### 1.a. Integrating RunFormula into a Project

&nbsp; - Copy all files from the `RunFormula` directory (`runformula.pas` and all `.inc` files) into the project or into a separate directory;\
&nbsp; - Edit the `runflaopt.inc` file if additional units need to be included;\
&nbsp; - Add `RunFormula` to the `uses` section of the `interface` or `implementation` section, for example, as follows:
```
implementation
uses RunFormula;
```
or, if a separate directory is used:
```
implementation
uses RunFormula in 'RunFormula/runformula.pas';
```
or specify the path to the `RunFormula` directory in the corresponding compiler option.

#### 1.b. Using RunFormula in a Host Program

The simplest way to use RunFormula is to call the `RunFlaParse` function and pass its result to the `RunFlaExecStr` or `RunFlaExecVrt` function. For example:
```
ShowMessage( RunFlaExecStr( RunFlaParse('9 * 3'))); // displays 27
```
or with physical dimensions:
```
ShowMessage( RunFlaExecStr( RunFlaParse('g = 9.8`N/kg`, t = 5, g * t`s` ** 2 / 2')));  // displays 122.5 m
```
The `RunFlaParse` function compiles the script source text passed through its parameter Fla into byte code. The `RunFlaExecStr/RunFlaExecVrt` functions execute the script byte code passed through their parameter Fla.

The result of the `RunFlaExecStr` function is a text string, and of `RunFlaExecVrt` - a variant record.

See the corresponding help sections for more information.

### 2. RunFormula Script Language Syntax

#### 2.a. Script Format, Comments

A RunFormula script consists of one or more expressions separated by a comma or a semicolon. Free form of writing is used: spaces, tabs and line breaks act as separators where necessary, and are ignored otherwise. Spaces are not allowed inside unbreakable constructs: names, identifiers, numbers, the constructs "function(", "array[", "unit of measurement^exponent".

In all language constructs, a digit is not allowed as the next character after a comma or a semicolon: at least one space or separator should be inserted.

Names of variables, functions, identifiers may contain Latin letters, the underscore character ("_"), and, except for the first character, digits and dots. Case is not significant, except where otherwise specified.

Comments can be written in curly braces or after a double slash. For example:
```
  { text 
    of comment }
  // comment text
```

#### 2.b. Integers

An integer can be specified in decimal, hexadecimal, octal and binary form. For example:
```
  X = 12345;       // integer in decimal form
  X = 0xA12B;      // integer in hexadecimal form
  X = 0a12bH;      // integer in hexadecimal form
  X = 1267Q;       // integer in octal form
  X = 10101b;      // integer in binary form
```
Case is not significant, except for the "0x" prefix. The underscore character ("_") can be used for visual separation of digit groups.

Valid ranges of integers:\
&nbsp; -9223372036854775807 : 9223372036854775807 - in 64-bit systems\
&nbsp; -2147483647 : 2147483647 - in 32-bit systems\
&nbsp; -32767 : 32767 - in 16-bit systems

The minimum system negative integer ( -9223372036854775808 in 64-bit, -2147483648 in 32-bit, -32768 in 16-bit systems) can be used, however in arithmetic operations it is considered out of the valid range and is converted to a floating-point number.

If a decimal number specified in the script is out of the valid range, it is converted to a floating-point number, however for hexadecimal, octal and binary numbers no such check is performed.

The construct "- number" is interpreted as a positive number and a unary minus, with the corresponding operation priority. If a negative number itself must be specified, the unified numeric format (square brackets) should be used. For example:
```
  X = - 3 ** 2;       // result -9
  X = -10 ** 2;       // result -100
  X = [- 3] ** 2;     // result 9
  X = [-10] ** 2;     // result 100
```

#### 2.c. Floating-Point Numbers

A floating-point number can be specified as a number with a decimal point or in scientific notation with an exponent. For example:
```
  X = 12.34;
  X = 0.0;
  X = 0.15;
  X = 1E1;
  X = 0.2e-4;
  X = 23E+34;
```
Case of the character "E" is not significant. The underscore character ("_") can be used for visual separation of digit groups.

As with integers, the construct "- number" is interpreted as a positive number and a unary minus with the corresponding operation priority. If a negative number itself must be specified, the unified numeric format (square brackets) should be used. For example:
```
  X = - 3.5 ** 2;          // result -12.25
  X = -10.2E20 ** 2;       // result -1.0404E42
  X = [- 3.5] ** 2;        // result 12.25
  X = [-10.2E20] ** 2;     // result 1.0404E42
```

#### 2.d. Text Strings

A text string is specified in quotation marks or apostrophes. If a string is written in quotation marks, it may contain apostrophes, and vice versa. For example:
```
  X = '"Ax"' & "'sx'"      // result "Ax"'sx'
```
An empty string is specified as "" or ''.

In addition to quotation marks and apostrophes, the ASCII character with code 0x7 can be used.

#### 2.e. ASCII Characters

An ASCII character is specified in the form of a text string containing this character. Unlike a string, an ASCII character is interpreted in mathematical operations as an integer corresponding to its code. A control ASCII character can be specified using the "^" prefix. For example:
```
  X = "B" - "A";                     // result 1
  X = "B" & "A";                     // result BA
  X = "One" & "^M" & "^J" & "Two";   // outputs One and Two on 2 lines
  X = abs("^C");                     // result 3
```

#### 2.f. Complex Numbers

A complex number in text form is represented in the following format:

&nbsp; `(real part, imaginary part)`

The real and imaginary parts of a complex number are floating-point numbers.

In a script, a complex number can be specified using the unified numeric format (square brackets). For example:
```
  X = [(14, 0.21)]         // result (14, 0.21)
```
There is also a built-in constant J - imaginary 1.

#### 2.g. Intervals

An interval in text form is represented in the following format:

&nbsp; `[left boundary:right boundary]`

The boundaries of an interval are integers or floating-point numbers. The left boundary of an interval is always less than or equal to the right one. An interval includes its boundaries.

In certain specified cases an interval is required to have integer boundaries. An interval with floating-point boundaries can be converted to an interval with integer boundaries using the built-in trunc() function.

In a script, an interval can be specified using the unified numeric format (square brackets). For example:
```
  X = [10:20];            // interval with integer boundaries
  X = [-1.1:23];          // interval with floating-point boundaries
  X = [-100 : - 23.0];    // interval with floating-point boundaries
  X = ["A" : "Z"];        // interval with integer boundaries [65:90]
```

#### 2.h. Special Value None

There is a special value None - the absence of data. For example:
```
  X = None         // the None value is assigned to variable X
```
For None values, except for the specified cases, only the following operations are allowed:\
&nbsp; - assignment\
&nbsp; - comparison using the "equal" (==) and "not equal" (<>) operations\
&nbsp; - assignment of a physical dimension

**Attention:** When comparing two None values having different physical dimensions, no dimension mismatch error occurs, and the result of the comparison is "not equal".

#### 2.i. Boolean Values

RunFormula has no dedicated boolean values. The following values are interpreted as "false" (False):\
&nbsp; - integer 0\
&nbsp; - floating-point number 0.0\
&nbsp; - complex number (0, 0)\
&nbsp; - interval [0:0]\
&nbsp; - empty text string\
&nbsp; - ASCII character with code 0x0 ("^@")\
&nbsp; - None value of any dimension\
The remaining values are interpreted as "true" (True). Values must be dimensionless (except None).

The result of comparison operations (== <> < > <= >= in) is the integer 0 (False) or -1 (True). 

#### 2.j. Constants

There are built-in constants:
```
  True       : -1 integer
  False      : 0 integer
  None       : no data
  Pi         : 3.14159265358979323846
  E          : 2.71828182845904523536
  J          : imaginary 1
  MinInt     : the minimum integer, equal to -MaxInt
  MaxInt     : the maximum system integer
```
Case is not significant when specifying a constant.

#### 2.k. Value Conversion

When evaluating an expression, a value of one type can be automatically implicitly converted to another type according to the following table:

| | Integer | Floating-Point | Complex | Interval | ASCII Character | String | None |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| **Integer** `->`        | + | + | (X, 0) | [X:X] | - | + | - |
| **Floating-Point** `->` | - | + | (X, 0) | [X:X] | - | + | - |
| **Complex** `->`  | - | - | +      | -     | - | (Re, Im) | - |
| **Interval** `->`     | - | midpoint | (midpoint, 0) | + | - | [L:R] | - |
| **ASCII Character** `->` | + | + | (X, 0) | [X:X] | + | + | - |
| **String** `->`       | - | - | -      | -     | - | + | - |
| **None** `->`         | - | - | -      | -     | - | - | + |

#### 2.l. Operator Brackets

One or more expressions can be enclosed in round parentheses. Expressions in parentheses are evaluated sequentially from left to right. The result of evaluating a group of expressions in parentheses is the result of the last expression.

Expressions in a group are separated by a comma or a semicolon. For example:
```
  5 * (4 - 7);                     // result -15
  5 * (21, 21 + 1; 21 + 2);        // result 115
  5 * (21 + 1; 21 + 2; 100);       // result 500
```
Brackets with expressions can be nested into each other. A comma or a semicolon can be placed after the last expression before the closing bracket.

Instead of round parentheses, the keywords "do" and "end" can be used for the same purpose, for example:
```
  do
    X = 10;
    Y = 20;
    X + Y;
  end         // result 30
```
If a group of expressions was opened with a round parenthesis, it must be closed with a round parenthesis, and, conversely, if the group was opened with the word "do", it must be closed with the word "end".

#### 2.m. Variables and Assignment Operation

Variables can be used in expressions. The value of a variable is set by the assignment operation:

&nbsp; `<variable> = <expression>`

Before being used in an expression, a variable must be defined and initialized by the assignment operation (or dynamically by the variable initialization function). The result of the assignment operation is equal to the assigned value. For example:
```
  X = 2+4;                              // result 6
  abc=18/3;                             // result 6
  ( X = 4, Y = 6.1;  Z = X+Y );         // result 10.1
  14 + ( X=4, Y=6.1;  Z=X+Y ) - 11;     // result 13.1
```
Since the assignment operation is right-associative, a single expression can assign a value to several variables at once, for example:
```
  X = Y = Z = 3; X * Y * Z   // result 27
```

### 3. Mathematical Operations

#### 3.a. Built-in Operators

RunFormula has the following built-in binary and unary operators.

Arithmetic operators:
<pre>
  +       : addition - all types, except strings and None
  -       : subtraction (binary and unary) - all types, except strings and None
  *       : multiplication - all types, except strings and None
  /       : division - all types, except strings and None
  div     : integer division - integers, ASCII characters
  mod     : remainder of integer division - integers, ASCII characters
</pre>
Comparison operators:
<pre>
  ==      : equal - all types
  <>      : not equal - all types
  >       : greater than - integers, floating-point numbers, strings, ASCII characters
  <       : less than - integers, floating-point numbers, strings, ASCII characters
  >=      : greater than or equal - integers, floating-point numbers, strings, ASCII characters
  <=      : less than or equal - integers, floating-point numbers, strings, ASCII characters
  in      : inclusion - all types
</pre>
Logical bitwise operators:
<pre>
  and     : logical AND - integers, ASCII characters
  or      : logical OR - integers, ASCII characters
  xor     : logical exclusive OR - integers, ASCII characters
  not     : inversion (unary) - integers, ASCII characters
  shl <<  : shift left - integers, ASCII characters
  shr >>  : shift right - integers, ASCII characters
</pre>
Operator of raising to an integer power:
<pre>
  **      : base - all types, except strings and None; exponent - integers, intervals with integer boundaries, ASCII characters
</pre>
Operator of concatenation of text strings:
<pre>
  &       : all types, except None
</pre>

#### 3.b. Operation Priority

In an expression, mathematical operations are performed according to the following priority:
<pre>
  maximum:  **
                 unary: - not               
                 * / shl (<<) shr (>>) div mod
                 + -
                 &
                 == <> < > <= >= in
                 and
                 or xor
  minimum:   = (assignment)
</pre>
The assignment (=) and raising to an integer power (**) operations are right-associative and are performed sequentially from right to left. For example:
```
  X = 5 ** 2 ** 3;      // result 390625
  X = 5 ** (2 ** 3);    // result 390625
  X = (5 ** 2) ** 3;    // result 15625  
```

#### 3.c. Value Comparison

Comparison of values of some types has the following features.

For complex numbers, intervals and None, the "greater than" (>), "less than" (<), "greater than or equal" (>=), "less than or equal" (<=) operators, as well as the built-in compare() function, are not allowed.

Complex numbers are equal if their real and imaginary parts are equal.

Intervals are equal if their left and right boundaries are equal.

An interval is included in the compared interval (in particular, in the inclusion operator (in) and in the built-in functions in(), case()) if its left and right boundaries lie inside the compared interval. For example:
```
  X = [3:8] in [3:12];    // result -1 (True)
  X = [6:12] in [3:12];   // result -1 (True)
  X = [0:4] in [3:12];    // result 0 (False)
  X = [5:20] in [3:12];   // result 0 (False)
```
When comparing two None values having different physical dimensions, no dimension mismatch error occurs, and the result of the comparison is "not equal". For example:
```
  X = (None`m/s` == None);         // result 0 (False)
  X = (None`m/s` == None`kg`);     // result 0 (False)
  X = (None`m/s` == None`km/h`);   // result -1 (True)
  X = (10`kg` == None);            // dimension mismatch error
  X = (10 == None`kg`);            // dimension mismatch error
  X = (10`kg` == None`kg`);        // result 0 (False)
```
A text string is greater than another string if its length is greater. If the string lengths are equal, character-by-character comparison of the strings is performed, starting from the beginning. The comparison stops at the first differing character, and the string with the greater character code is considered the greater one. Strings are compared case-sensitively (byte-wise). An ASCII character is considered a string of unit length.

### 4. Physical Dimensions

#### 4.a. Units of Measurement

A physical dimension, which is expressed through powers of base units of measurement, can be assigned to a numeric value. The range of the exponent of base units in a dimension is from -127 to 127. In 64-bit systems up to 8 base units are allowed in a dimension, in 32-bit systems - up to 4, in 16-bit systems - up to 2. There can be an unlimited number of derived units of measurement.

#### 4.b. Dimension Syntax

A dimension is specified as a string consisting of units of measurement and the exponents of their powers in the format:

&nbsp; `unit of measurement^exponent`
 
Units of measurement must be separated from each other by a space, a separator or a dot. The exponent "^1" may be omitted. Units of measurement having negative exponents are specified in the dimension after the slash character ("/") with a positive exponent (in the denominator).

Only one slash character ("/") is allowed in a dimension. If the exponents of all units of measurement are negative, they are specified after the "1/" construct. Round parentheses are allowed in the numerator and the denominator of the dimension (except as the first character in the unified numeric format), they are ignored. For example:
```
  [10 m]; [10 m^3 kg]; [10 m/s]; [10 m / s^2]; [10 1/m^2]; [10 1/(m^2 kg)]
```
Units of measurement can have prefixes. For example:
```
  [10 m] + [100 cm];                  // result 11 m 
  [10 m^2] + [1000 mm^2];             // result 10.001 m^2 
  [10 cm/us^2] + [100 m/ms^2];        // result 100.1 Gm/s^2 
``` 
Case is significant for units of measurement and prefixes.

#### 4.c. Assigning Dimensions

A dimension can be assigned to an integer, a floating-point number, a complex number, an interval, a None value. In a script, the dimension can be assigned to the value specified directly, to the value of a variable in an expression (but not to the variable itself), to the value of a group of expressions in parentheses, to the result of a function.

For assignment, the dimension is specified in backticks ("`") after the value. For example:
```
  X = 10 `m/s` + 20`mm/us`;                 // result 20.01 km/s 
  X = 10; X`m` + X`mm`;                     // result 10.01 m 
  X = 10; range(X, X+1)`mm`+1`mm`;          // result [11:12] mm
  X = 10; (X *2)`mm` + (X+2)`cm`;           // 140 mm 
```
When assigning a dimension, the value is converted in accordance with the parameters of the units of measurement, the exponents, the prefixes. For example:
```
  10 `km/h^2`   // result 771.604938271605 um/s^2
```
Repeated assignment of a dimension is not allowed.

### 5. Unified Numeric Format

The unified numeric format is used in all cases when a numeric value is converted into a text string (except for the ASCII character, which is converted into a string of unit length) and when a text string is converted into a numeric value. The unified numeric format can be used in a script to specify numeric values. For this purpose, the text string representing the value is written in square brackets.

#### 5.a. Integers and Floating-Point Numbers

The format of integers and floating-point numbers corresponds to the format of integers and floating-point numbers used in the script. An integer can be specified in decimal, hexadecimal, octal and binary forms. A floating-point number can be specified in the form with a decimal point and in the scientific format. For a negative number, a minus is placed before it. As in the script, range checking is performed for decimal integers with automatic conversion of them to the floating-point type. For example:
```
  X = [-0x10] + [ - 20.3 ]            // integers and floating-point numbers
```

#### 5.b. ASCII Characters

An ASCII character can be specified as a value in the format used in the script. A minus before an ASCII character is not allowed. For example:
```
  X = ["M"] & ['^C']                  // ASCII characters
```

#### 5.c. Complex Numbers

The format of a complex number:

&nbsp; `(real part, imaginary part)`

The real and imaginary parts can be integers and floating-point numbers, if necessary, with a minus sign, and ASCII characters. For example:
```
  X = [( - 12.1, -12.45)]            // complex number 
```

#### 5.d. Intervals

The format of an interval:

&nbsp; `[left boundary:right boundary]`

For all interval formats, square brackets can be omitted, and when an interval is specified in the script text - they must be omitted.

The left and right boundaries can be integers and floating-point numbers, if necessary, with a minus sign, and ASCII characters. If the boundaries of an interval are integers or ASCII characters, an interval with integer boundaries is formed. The left boundary of the interval must be less than or equal to the right one. For example:
```
  X = [ - 100:25 ]-[ "^A" : "^Z" ]+["A":200.4]      // intervals
```

#### 5.e. Additional Interval Formats

An interval can be specified in the form of a midpoint and a half-width (deviation from the midpoint):

&nbsp; `[midpoint +- half-width]`
 
For example:
```
  X = [10 +- 0.1]               // interval [9.9:10.1]
```
The midpoint and the half-width (deviation from the midpoint) can be integers and floating-point numbers (the midpoint can be, if necessary, with a minus sign) and ASCII characters. If the midpoint and the half-width (deviation from the midpoint) are integers or ASCII characters, and the interval does not exceed the range of integers, an interval with integer boundaries is formed.

The half-width (deviation from the midpoint) can be specified as a relative deviation in percent, for example:
```
  X = [10+-2%] + [20 +- 5 %]    // result [28.8:31.2]
```
Also, the colon character can be used to specify the minimum left and maximum right boundary. For example:
```
  X = [::0] + [0::];    // result [-9223372036854775807:9223372036854775807]
  X = [::0.0] + [0.0::];  // result [-1.79769313486231E308:1.79769313486231E308]
```

#### 5.f. Physical Dimension
 
After a numeric value, its physical dimension can be specified. The physical dimension must be separated from the last number by at least a space. For example:
```
  X = [10+-2 m/s]  // result [8:12] m/s
``` 
**Note:** When a dimension is assigned to a value in the script itself, it must be specified in backticks. For example:
```
  X = [10 +- 2]`m/s` + [3 +-1 km/h]
```

### 6. Built-in Functions

RunFormula has a predefined set of built-in functions. All functions, except for the specified cases, support all valid argument types.

Functions performing cyclic computations have an optional argument - timeout - the time within which the loop must complete. The timeout is specified as a positive integer number of seconds from the start of script execution. If the timeout is not specified, it equals 10 seconds. If a zero timeout is specified, no control of the loop execution time is performed.

#### 6.a. Execution Flow Control Functions

`abort([result])` - immediate termination of the script. An optional value of the script result can be specified. If the result is not specified, the result of the script will be None.

`exit([result])` - immediate exit from the script function. An optional value of the function result can be specified. If the result is not specified, the result of the function will be None. If `exit([result])` is executed in the global block of the script, the execution of the entire script is immediately terminated (accordingly, the result of the script will be the result specified in the exit() function, or None).

**Note:** For early termination of the script, it is recommended to use the exit() function in the global block, not abort().

`break([result])` - immediate termination of the loop. An optional value of the loop result can be specified. If the result is not specified, the result of the loop will be None.

`continue()` - immediate iteration of the loop

**Attention:** When the exit(), break(), continue() functions are used in the flow of evaluating the actual value of a function argument, their result (or None, if the result is not specified) is passed as the value of the corresponding argument, and the function itself is executed. This can lead to a script execution error.

`if(<condition>, <argument 1> [, argument 2])` - if the condition is true (not equal to 0 (False)), the value of argument 1 is returned. If the condition is false (equal to 0 (False)), the value of argument 2 is returned, if it is specified, otherwise None.

`case(<argument>, <value 1>, <parameter 1> [, ... value N, parameter N] [, else])` - sequentially compares the argument with the values 1 .. N. Upon equality or full inclusion of the argument into a value, the comparison stops and the value of the corresponding parameter is returned. If the argument is not equal (not included) to any of the values, the value of the argument [else] is returned, or, if it is not specified, None.

`repeat(<condition>, <argument> [, timeout])` - cyclically evaluates the value of the argument while the condition is true (not equal to 0 (False)). Returns the last evaluated value of the argument, or None if not a single iteration was performed. For the timeout, see the beginning of the section describing the built-in functions.

`for(<variable>, <argument> [, timeout])` - cyclically evaluates the value of the argument, with the variable taking the next value from the interval from the smaller to the larger at each iteration. The variable must be an interval with integer boundaries. When the argument is evaluated, the variable takes the type of an integer, its modification is not allowed. Returns the last evaluated value of the argument. For the timeout, see the beginning of the section describing the built-in functions. For example:
```
// calculation of the factorial of 10
  Y = 1;
  for(X = [1:10], Y = Y * X);

// calculation of the factorial of 20
  X = range(1, 20); Y = 1;
  for(X, Y = Y * X);
```

`type(<argument>)` - returns an integer corresponding to the type of the argument:\
&nbsp; 0 - None, absence of data\
&nbsp; 1 - integer\
&nbsp; 2 - ASCII character\
&nbsp; 3 - floating-point number\
&nbsp; 4 - reserved\
&nbsp; 5 - complex number\
&nbsp; 6 - interval\
&nbsp; 7 - interval with integer boundaries\
&nbsp; 8 - text string\
&nbsp; 9 - reserved for array

`tick()` - returns an integer corresponding to the current value of the system time counter in milliseconds

#### 6.b. Mathematical Functions

`sqrt(<argument>)` - returns the square root of the argument. The argument can have a dimension.

`cbrt(<argument>)` - returns the cube root of the argument. The argument can have a dimension.

`exp(<argument>)` - returns the exponential of the argument

`pow(<base>, <exponent>)` - raises the base to the specified power

`ln(<argument>)` - returns the natural logarithm of the argument

`log(<argument>, <base>)` - returns the logarithm of the argument with the specified base

`sin(<argument>)` - returns the sine of the argument

`cos(<argument>)` - returns the cosine of the argument

`tan(<argument>)` - returns the tangent of the argument

`arctan(<argument>)` - returns the arctangent of the argument

`abs(<argument>)` - returns the absolute value of the argument. For a complex number, returns its modulus. For an interval, returns the interval of absolute values of all its numbers. For an ASCII character, returns its code.

`hypot(<argument 1>, <argument 2>)` - returns the square root of the sum of the squares of the arguments

#### 6.c. Functions for Complex Numbers

`re(<complex number>)` - returns the real part of the complex number

`im(<complex number>)` - returns the imaginary part of the complex number

`cplex(<real part>, <imaginary part>)` - returns a complex number formed from the specified real and imaginary parts

`arg(<complex number>)` - returns the dimensionless argument (phase) of the complex number. The modulus (absolute value) of the complex number can be obtained using the abs() function.

`conj(<complex number>)` - returns the complex conjugate number

`rect(<modulus>, <argument>)` - returns a complex number formed from the specified modulus (absolute value) and argument (phase). The argument must be dimensionless.

#### 6.d. Interval Functions

`left(<interval>)` - returns the left boundary of the interval

`right(<interval>)` - returns the right boundary of the interval

`range(<left boundary>, <right boundary>)` - returns an interval formed from the specified left and right boundaries. The left boundary must be less than or equal to the right one. If the boundaries are integers or ASCII characters, an interval with integer boundaries is returned.

`ball(<midpoint>, <half-width>)` - returns an interval formed from the specified midpoint and half-width (deviation from the midpoint). The half-width must be positive or equal to 0. If the midpoint and the half-width are integers or ASCII characters, an interval with integer boundaries is returned.

`margin(<interval>)` - returns the half-width (deviation from the midpoint) of the interval. The midpoint of the interval can be obtained using the re() function, for example:
```
  X = [10:20]; re(X) & " +- " & margin(X)    // result 15 +- 5
```

`span(<interval 1>, <interval 2> [, ... interval N])` - returns the union of intervals. If all intervals are intervals with integer boundaries, an interval with integer boundaries is returned.

#### 6.e. Rounding Functions

`frac(<argument>)` - returns the fractional part of the argument. The fractional part is always positive and is calculated as the mathematical fractional part of the number, i.e. as the difference between the number and its rounding toward minus infinity. For a complex number, the fractional part is calculated separately for the real and imaginary parts. For an integer and an ASCII character, returns floating-point 0. The function is not allowed for an interval. For example:
```
  X = frac(1.3);    // result 0.3
  X = frac(-1.3);   // result 0.7
```

`trunc(<argument>)` - returns the integer part of the argument. For a complex number and an interval, the integer part is calculated separately for the real and imaginary parts and the boundaries of the interval. When possible, converts the type of the result to an integer and an interval with integer boundaries.

`floor(<argument>)` - rounds the argument to the nearest smaller integer. For a complex number and an interval, rounding is performed separately for the real and imaginary parts and the boundaries of the interval.

`ceil(<argument>)` - rounds the argument to the nearest larger integer. For a complex number and an interval, rounding is performed separately for the real and imaginary parts and the boundaries of the interval.

`round(<argument>)` - rounds the argument. Mathematical rounding to the nearest integer is performed. For a complex number, rounding is performed separately for the real and imaginary parts. For an interval, the left boundary is rounded to the smaller, the right boundary to the larger integer.

`signif(<argument>, <number of digits>)` - rounds the argument to the specified number of digits. A positive number of digits specifies the number of significant high-order digits, a negative one - the number of decimal places after the point (0 - rounding to integers). The number of digits must be an integer. A complex number is rounded in polar coordinates: the modulus (absolute value) - to the specified number of digits, the argument (phase) - always to whole degrees. For an interval, the rounding step is determined by the half-width (deviation from the midpoint), and the midpoint and the half-width of the interval are rounded consistently according to it. For example:
```
X = [1.1234567 : 1.3456789];
X = signif(X, 2);
re(X) & " +- " & signif(margin(X), 2);   // result 1.23 +- 0.11
```

#### 6.f. Functions for Text Strings and ASCII Characters

`length(<string>)` - returns the length of the text string in bytes

`string(<argument>)` - converts the argument into a text string. For None, returns an empty string.

`find(<string>, <pattern> [, offset])` - searches for the first occurrence of the pattern in the text string and returns the position of its beginning. Positions in the string are counted starting from 0. If the pattern is not found, or an empty string is specified, it returns -1. If an optional offset is specified, the search starts from the specified position in the string. The offset must be a positive integer; if it is greater than or equal to the length of the string, the function returns −1. If an empty pattern is specified, it returns 0 or the offset. Comparison of the pattern with the string is performed case-sensitively (byte-wise). 

`substr(<string>, <interval>)` - returns the section of the text string whose start and end positions are specified by an interval with integer boundaries. Positions in the string are counted starting from 0. If the left or right boundary of the interval lies outside the string, it is reduced to the beginning and the end of the string respectively. If the interval lies entirely outside the string, it returns an empty string. If the returned value is a single character, it is returned as an ASCII character.

`replace(<string>, <pattern>, <replacement>)` - searches for all occurrences of the pattern in the text string and replaces them with the string <replacement>. The pattern must be non-empty. Comparison of the pattern with the string is performed case-sensitively (byte-wise).

`val(<string>)` - converts a text string specified in the unified numeric format into a numeric value

`char(<integer>)` - converts the low-order byte of an integer into an ASCII character. The code of an ASCII character can be obtained using the abs() function.

`hexstr(<integer>)` - converts an integer into its text representation in hexadecimal form

#### 6.g. Comparison Functions

`compare(<argument 1>, <argument 2>)` - compares the arguments, returns -1 - if argument 1 is less than argument 2, 0 - if the arguments are equal, 1 - if argument 1 is greater than argument 2. The arguments of the function must be integers or floating-point numbers, text strings or ASCII characters.

`sign(<argument>)` - returns the integer -1, 0, 1 depending on the sign of the argument. Herewith:\
&nbsp; - for a complex number, the result -1 or 1 is determined by the real part. If the real part is equal to 0, then by the imaginary part. If the real and imaginary parts are equal to 0, it returns 0.\
&nbsp; - for an interval, it returns 0 if the number 0 is included in the interval, otherwise the result -1 or 1 is determined by the boundaries of the interval\
&nbsp; - for an ASCII character, it returns 0 if its code is equal to 0 ("^@"), otherwise it returns 1\
&nbsp; - for a text string, it returns 0 if the string is empty, otherwise it returns 1\
&nbsp; - for the None value, the function is not allowed

`in(<argument>, <interval 1> [, ... interval N])` - sequentially compares the argument with the intervals 1 .. N. If the argument is fully included in an interval (is equal for non-intervals), the comparison stops and the function returns -1 (True). If the argument is not included in any interval, it returns 0 (False). The arguments of the function can be of any type.

#### 6.h. Physical Dimension Functions

`match(<argument 1>, <argument 2>)` - compares the dimensions of the arguments, returns -1 (True) if the arguments have the same dimensions, otherwise returns 0 (False)

`qty(<argument>, <dimension>)` - assigns to the dimensionless argument the dimension specified as a text string. If necessary, converts the argument in accordance with the parameters of the dimension, for example:
```
  qty(20, "degC")        // result 293.15 K
```

`conv(<argument>, <dimension>)` - converts the argument having a dimension into a dimensionless value in accordance with the dimension specified as a text string, for example:
```
  conv(293.15 `K`, "degC")      // result 20
```

`unitstr(<argument>, <with prefix>)` - returns the dimension of the argument as a text string. If the boolean argument <with prefix> is true (not equal to 0 (False)), the selection of a suitable prefix is performed. If the argument has no dimension, it returns an empty string.

### 7. Script Functions

#### 7.a. Using Script Functions

The script can use functions declared directly in the script text (script functions). For example:
```
  func ABC(A, B, C);
    A + B + C
  endfunc;

  ABC(10, 20, 30)       // result 60
```
A script function is declared as follows:
<pre>
  func <name>( <formal variables separated by [,;]> ) [,;]
    one or more expressions separated by [,;]
    the result of the function = the result of the last expression
  endfunc
</pre>
A script function must be declared before its use.

A script function can be declared in any place of the script where specifying an expression is allowed, including inside another script function. The scope of visibility of all script functions is global, regardless of the place of their declaration.

#### 7.b. Local Variables in a Script Function

A script function creates its own local scope of variables. To get or assign the value of a variable, its hierarchical search is performed from the local scope to the global scope of the script. To create a variable (with the ability to initialize it) in the local scope without search, the `local()` function is used. For example:
```
  func ABC(A, B, C);
    local(X, Y=10, Z=A);
    X=2;
    X+Y+Z+B+C;
  endfunc;

  ABC(1, 2, 3)          // result 18
```
Formal variables are also created in the local scope.

#### 7.c. Default Values

When declaring a script function, a default value of the formal variable can be specified, which is used if its actual value is not passed at the call. For example:
```
  func ABC(A, B=15, C=34+23);
    A+B+C
  endfunc;

  ABC(1, 2)    // result 60
```

### 8. Directives

#### 8.a. The define Directive

The directive

&nbsp; `define <identifier> "text"`

sets an alias for the text. After this directive, in the script, the specified text will be substituted instead of the identifier. Identifiers of other aliases can be used in the substituted text. For example:
```
  define MySum " 2 plus 7 "
  define plus  ' + '
  MySum                        // result 9
```
The substituted text is specified in quotation marks or apostrophes.

Using identifiers of aliases inside (as a part of) unbreakable constructs (see the description of the script language format), numbers in the unified numeric format, the physical dimension is not allowed.

### 9. Passing Values between RunFormula and the Host Program

Variant records of the `TRFVariant` type are used for passing values between RunFormula and the host program. The results of the script execution functions `RunFlaExecVrt`, variable initialization `TRunFlaVar`, argument value request `RunFlaArg`, registered user functions `TRunFlaFunc` are records of this type. 

The record `TRFVariant` has the following fields:
<pre>
  VrType            : the type of the passed value
  Dim               : physical dimension (0, if there is no dimension)
  Str               : text string
  Int               : integer
  Float             : floating-point number, real part of a complex number
  Image             : imaginary part of a complex number
  LBound, RBound    : left and right boundaries of the interval
  LIntBnd, RIntBnd  : left and right boundaries of the interval with integer boundaries
</pre>
Depending on the type of the passed value, one or another numeric fields are filled in accordance with the following table:

| Value type in RunFormula | VrType value | Used TRFVariant fields |
| :--- | :---: | :---: |
| integer         | VrInt    | Int   |
| floating-point number  | VrFloat  | Float |
| complex number   | VrCplex  | Float, Image   |
| interval            | VrRange  | LBound, RBound |
| interval with integer boundaries | VrIntRng | LIntBnd, RIntBnd |
| text string    | VrString | Str   |
| ASCII character        | VrString | Str   |
| None                | VrNone   |       |

An ASCII character is passed as a text string of unit length containing this character.

When creating a record `TRFVariant`, the VrType field is initialized with the value VrNone, the Dim field - with the value 0.

For assigning values to records `TRFVariant`, the class functions `TRFVariant.Cplex` and `TRFVariant.Range` can be used for complex numbers and intervals respectively, and for other types - the overloaded assignment operator. For example:
```
function MyRunFlaVar(constref Name : string; var Save : boolean):TRFVariant;
begin
  Result:=TRFVariant.Range(1, 10); // passing an interval with integer boundaries
end;      
```

### 10. Variable Initialization during Script Execution

Variables can be dynamically initialized during script execution with the help of an external callback function (the variable initialization function) of the following type:
<pre>
  TRunFlaVar = function(constref Name : string; var Save : boolean):TRFVariant;
Function parameters:
  Name    : the name of the variable, in lower case, whose value is requested
  Save    : create the variable with the specified value
</pre>
The variable initialization function must be global or be a static method of a class. The pointer to the function is passed to the functions `RunFlaExecStr/RunFlaExecVrt` through the parameter FlaVar.

If the variable initialization function returns the value of the parameter Save equal to True, then a variable with the specified name and value is created in the global scope of the script, and further requests of the value of this variable are not performed.

If the variable initialization function returns the value of the parameter Save equal to False, the request of the value of the variable is performed at each reference to it in the script.

The value of the parameter Save is set to True by default.

For example, let us define the following variable initialization function:
```
function MyRunFlaVar(constref Name : string; var Save : boolean):TRFVariant;
begin
  Result:=InputBox('Get value for variable ' + Name, '', '');
  Save:=False;
end;
```
Let us pass its address to the function `RunFlaExecStr` at the call:
```
ShowMessage(RunFlaExecStr(RunFlaParse('A & A'), Error, @MyRunFlaVar));
```
*For the Error parameter, see the help section on error handling.*\
The result will be the display of a message consisting of two concatenated strings entered by the user.

**Attention:** The parameter Name of the variable initialization function has a correct value only during script execution by the functions `RunFlaExecStr/RunFlaExecVrt`. If the value of the parameter Name is needed also afterwards, it should be copied into a new text string, for example, as follows:
```
  S:=Name;
  UniqueString(S);
```
or
```
  S:=StrPas(PChar(Name));
```
To speed up the search of the variable, the address of the string with the name of the variable, passed through the parameter Name, can be saved, and the search of the variable can further be performed using this saved address.

### 11. Error Handling

#### 11.a. Using the TRunFlaError Record

For obtaining information about an error of execution of the functions `RunFlaParse` and `RunFlaExecStr/RunFlaExecVrt`, a record of the type `TRunFlaError` is used, passed through the parameter Error to these functions.

The record `TRunFlaError` has the following fields:
<pre>
  Code       : the error code from the enumeration TRunFlaErrCode
  Position   : the position of the error in the source text of the script, starting from 0
  Last       : the result of the execution of the last operation
</pre>
The type of the record `TRunFlaError` and the enumeration of error codes `TRunFlaErrCode` are defined in the file `runflaerr.inc`.

When an error occurs, the corresponding values are written to the Code and Position fields. If the function `RunFlaParse` is executed without errors, the code OK (0) is written to the Code field. If the functions `RunFlaExecStr/RunFlaExecVrt` are executed without errors, the Code and Position fields are not changed.

#### 11.b. Global Variable RunFlaErrCode

The error code of the functions `RunFlaParse`, `RunFlaExecStr/RunFlaExecVrt` and `RunFlaFuncReg` is written also to the global variable `RunFlaErrCode`. The error code is written to the variable `RunFlaErrCode` if its value is equal to the code OK (0).

#### 11.c. Results of the RunFlaParse and RunFlaExecStr/RunFlaExecVrt Functions in Case of an Error

When an error occurs in the functions `RunFlaParse` and `RunFlaExecStr`, their result will be an empty string, and of `RunFlaExecVrt` - the None value.

When an empty string is passed as a script (the parameter Fla) to the functions `RunFlaParse` and `RunFlaExecStr/RunFlaExecVrt`, their result will also be an empty string or None, but no error occurs in this case.

**Note:** Passing a non-empty, correct script containing no expressions (for example, containing only a comment) to the function `RunFlaParse` is equivalent to passing an empty string.

#### 11.d. Raising an Error by the User

In the variable initialization function `TRunFlaVar` and in registered user functions `TRunFlaFunc`, there is the possibility to interrupt the computation and raise an error with a code from the enumeration `TRunFlaErrCode`. For this purpose, the procedure `RunFlaRaise` is used. For example:
```
function MyCatFunc(ArgCount : SizeInt; Context : pointer):TRFVariant;
begin
  if ArgCount<>2 then RunFlaRaise(ArgNumber);   // control of the number of arguments
  Result:=RunFlaArgAsStr(-2, Context) + RunFlaArgAsStr(-1, Context);
end;
```

#### 11.e. Error Text Message

For converting an error code into a text message, the enumeration `RunFlaErrorMsg` defined in the file `runflamsg.inc` can be used. For example:
```
procedure TForm1.ExecButtonClick(Sender: TObject);
var Error : TRunFlaError;
begin
  ShowMessage(RunFlaExecStr(RunFlaParse('9 * 3x', Error), Error));
  ShowMessage(RunFlaErrorMsg[Error.Code].ErrMsg + ' at position: ' + IntToStr(Error.Position));
end;
```
The inclusion of the file `runflamsg.inc` is implemented in the file `runflaopt.inc` and can be changed by the user. In the RunFormula module itself, the enumeration of text messages `RunFlaErrorMsg` is not used.

### 12. Registered User Functions

#### 12.a. User Functions

It is possible to register and use in the script additional user functions. A user function must have the following type:
<pre>
  TRunFlaFunc = function(ArgCount : SizeInt; Context : pointer):TRFVariant;
Function parameters:
  ArgCount  : the number of passed arguments
  Context   : pointer to the context, needed for obtaining the values of arguments
</pre>
A user function must be global or be a static method of a class.

#### 12.b. Registration of a User Function

Before use, a user function must be registered with the help of the function `RunFlaFuncReg`, having the following parameters: Name - the name of the registered function in lower case, Func - pointer to the registered function.

If an error of registration occurs, the function `RunFlaFuncReg` will return an error code from the enumeration `TRunFlaErrCode`, or the code OK (0) if there is no error. Also, the error code will be written to the global variable `RunFlaErrCode` if its value is equal to the code OK (0).

User functions are registered in a global enumeration, therefore their one-time registration before compilation or execution of a series of scripts is sufficient.

Multiple repeated registration of a user function, registration with a change of the address of the function and redefinition of built-in functions are allowed. Upon repeated registration, the function `RunFlaFuncReg` will return the error code FuncExist, but the address of the user function will be changed.

#### 12.c. Obtaining the Values of Arguments

For obtaining the values of arguments of a user function, the function `RunFlaArg` is used, having the following parameters: Offset - the negative offset of the argument, Context - pointer to the context from the header of the user function.

The offset of the argument Offset is calculated as follows:

&nbsp; `<number of the argument, starting from 0> - ArgCount`

For example, the offsets for a function having 3 arguments:

&nbsp; name(<offset = -3>, <offset = -2>, <offset = -1>)

**Attention:** The value of an argument (including those of built-in functions) is evaluated each time it is requested by the function `RunFlaArg`. If no request is performed, the value of the argument is not evaluated.

In addition, there is the function `RunFlaArgAsStr`, returning the value of the argument in the form of a text string.

#### 12.d. Example of a User Function

Let us define the user function `MyIF()`:
```
function MyIF(ArgCount : SizeInt; Context : pointer):TRFVariant;
begin
  if ArgCount<>3 then RunFlaRaise(ArgNumber);  // control of the number of arguments
  if RunFlaArg(-3, Context) > 0           // testing the first argument
    then Result:=RunFlaArg(-2, Context)   // if >0 return the second
    else Result:=RunFlaArg(-1, Context);  // otherwise the third
end;
```
Let us register the function `MyIF()` with error control:
```
if RunFlaFuncReg('myif', @MyIF)<>OK then ShowMessage('Registration Error');
```
Now, the result of the script
```
  X=10, Y=20, MyIf(10, X+10, Y-20)
```
will be 20. At the same time, the evaluation of the third argument (Y-20) is not performed.

### 13. Byte Code Execution

The result of the function `RunFlaParse` (the byte code of the script) can be saved and repeatedly executed by the functions `RunFlaExecStr/RunFlaExecVrt`. At the same time, the following conditions must be observed:\
&nbsp; - user functions must be registered to the same extent as at the call of the function `RunFlaParse`;\
&nbsp; - for obtaining information about an error, the Code field of the record `TRunFlaError` and the global variable `RunFlaErrCode` must be initialized with the value OK (0);\
&nbsp; - when the configuration of plug-in modules changes, as well as when the source code of RunFormula changes, the compilation of the script into byte code must be performed anew with the help of the function `RunFlaParse`.

### 14. Plug-in Modules

Additional modules extending the capabilities of RunFormula can be connected to it. The connection of modules is performed in the file `runflaopt.inc` by the directive `$include` with specifying the path to the file of the plug-in module. After changing the configuration of plug-in modules, recompilation of RunFormula is required.

For the use of plug-in modules, see the help files attached to them.

### A. Predefined Units of Measurement

The file `runflaunits.inc` defines the units of measurement that are present in RunFormula by default, and their conversion coefficients to SI units.
<pre>
Electromagnetics:
  F       // Capacitance (Farad)
  H       // Inductance (Henry)
  Ohm     // Resistance (Ohm)
  S       // Conductance (Siemens)
  V       // Voltage (Volt)
  Wb      // Magnetic Flux (Weber)
  W       // Power (Watt)
  T       // Magnetic Induction (Tesla)
  C       // Charge (Coulomb)
  Hz      // Frequency (Hertz)
  Wh      // Watt-hour : 3600
  Ah      // Ampere-hour : 3600

Mass volume area:
  g       // Metric Gram : 1E-3
  t       // Metric Ton : 1E+3
  l       // Liter : 1E-3
  ha      // Hectare : 1E+4

Mechanics:
  J       // Energy (Joule)
  Pa      // Pressure (Pascal)
  N       // Force (Newton)
  atm     // Pressure (Standard Atmosphere) : 101325
  bar     // Pressure (bar) : 1E+5
  mmHg    // Pressure (mmHg) : 133.3223684210526316
  mmH2O   // Pressure (mmH2O) : 9.80665
  kgf     // Kilogram-force : 9.80665
  ch      // Metric Horsepower : 735.49875
  rpm     // Revolutions per minute : 1/60

Optics:
  lm      // Luminous Flux (Lumen)
  lx      // Illuminance (Lux)

Thermo:
  degC    // Temperature (Celsius) : degC*1.0+273.15
  cal     // Calorie : 4.184
  Btu     // British Thermal Unit : 1055.05585262
  degF    // Temperature (Fahrenheit) : degF*5/9+(273.15-32*5/9)

Nuclear:
  eV      // Electronvolt (eV) : 1.602176634E-19
  R       // Roentgen : 2.58E-4
  Sv      // Equivalent Dose (Sievert)
  Ci      // Curie : 3.7E+10
  Bq      // Activity (Becquerel)
  Gy      // Absorbed Dose (Gray)
  b       // Cross-section (Barn) : 1E-28
  u       // Unified atomic mass unit : 1.66053906892E-27
  ang     // Angstrom : 1E-10

Speed:
  km/h    // Speed (km/h) : 1/3.6
  mph     // Miles per hour : 0.44704
  kn      // Knots : 1852/3600

Time:
  min     // Minute : 60
  h       // Hour : 3600
  d       // Day : 86400
  wk      // Week : 604800
  mo      // Month : 2629800
  yr      // Year : 31557600

Astronomical:
  au      // Astronomical Unit : 149597870700
  ly      // Light Year : 9460730472580800
  pc      // Parsec : 30856775814913673

US units:
  psi     // Pound-force per Square Inch : 6894.757293168361
  hp      // Horsepower : 745.69987158227022
  lbf     // Pound-force : 4.4482216152605
  in      // Inch : 0.0254
  ft      // Foot : 0.3048
  yd      // Yard : 0.9144
  mi      // Mile : 1609.344
  nmi     // Nautical Mile : 1852
  ac      // Acre : 4046.8564224
  lb      // Pound : 0.45359237
  oz      // Ounce : 0.45359237/16
  ton     // Short Ton : 907.18474
  st      // Stone : 6.35029318
  gal     // Gallon : 0.003785411784
  qt      // Quart : 0.003785411784/4
  pt      // Pint : 0.003785411784/8
  floz    // Fluid Ounce : 0.003785411784/128

CGS units:
  Fr      // Franklin : 3.335640951981520737E-10
  Bi      // Biot : 10
  Mx      // Maxwell : 1E-8
  G       // Gauss : 1E-4
  Oe      // Oersted : 79.57747154594766788
  Gi      // Gilbert : 0.7957747154594766788
  dyn     // Dyne : 1E-5
  erg     // Erg : 1E-7
  ba      // Barye : 0.1
  P       // Poise : 0.1
  St      // Stokes : 1E-4
  Kz      // Kayser : 100
  ph      // Phot : 10000
  sb      // Stilb : 10000
  Lb      // Lambert : 3183.098861837906715

SI units: J N Th I T M L
  A       // Current (Ampere)
  K       // Temperature (Kelvin)
  kg      // Mass (Kilogram)
  m       // Length (Meter)
  s       // Time (Second)
  mol     // Amount of Substance (Mole)
  cd      // Luminous Intensity (Candela)
</pre>

### B. Interface Functions and Procedures

```
function RunFlaParse(constref Fla:string; out Error:TRunFlaError):string;
```
Compiles the source text of the script into byte code. Parameters of the function:\
&nbsp; `Fla` - the source text of the script\
&nbsp; `Error` - the record with information about the error\
&nbsp;

```
function RunFlaExecStr(constref Fla:string; var Error:TRunFlaError; FlaVar:TRunFlaVar=nil):string;
```
Executes the byte code of the script, returns the result in the form of a text string. Parameters of the function:\
&nbsp; `Fla` - the byte code of the script\
&nbsp; `Error` - the record with information about the error\
&nbsp; `FlaVar` - pointer to the callback variable initialization function\
&nbsp;

```
function RunFlaExecVrt(constref Fla:string; var Error:TRunFlaError; FlaVar:TRunFlaVar=nil):TRFVariant;  
```
Executes the byte code of the script, returns the result in the form of a variant record. Parameters of the function:\
&nbsp; `Fla` - the byte code of the script\
&nbsp; `Error` - the record with information about the error\
&nbsp; `FlaVar` - pointer to the callback variable initialization function\
&nbsp;

```
function RunFlaArg(Offset:SizeInt; Context:pointer):TRFVariant;
```
Returns the value of an argument of a user function. Parameters of the function:\
&nbsp; `Offset` - the negative offset of the argument\
&nbsp; `Context` - pointer to the context\
&nbsp;

```
function RunFlaArgAsStr(Offset:SizeInt; Context:pointer):string;
```
Returns the value of an argument of a user function in the form of a text string. Parameters of the function:\
&nbsp; `Offset` - the negative offset of the argument\
&nbsp; `Context` - pointer to the context\
&nbsp;

```
procedure RunFlaRaise(ErrCode:TRunFlaErrCode);
```
Raises an error with the specified code. Parameter of the procedure:\
&nbsp; `ErrCode` - the error code\
&nbsp;

```
function RunFlaFuncReg(constref Name:string; Func:TRunFlaFunc):TRunFlaErrCode;
```
Registers a user function. Parameters of the function:\
&nbsp; `Name` - the name of the function in lower case\
&nbsp; `Func` - pointer to the registered function
