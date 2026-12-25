# RunFormula

RunFormula is a module for FreePascal and Lazarus intended to evaluate mathematical expressions and physics formulas provided as text, with scripting language support and physical dimension handling.

Supported data types:\
&nbsp; - integers in decimal, hexadecimal and binary formats\
&nbsp; - floating-point numbers in decimal and scientific notation\
&nbsp; - complex numbers and operations on them\
&nbsp; - intervals and operations on them\
&nbsp; - strings and ASCII characters

Arithmetic and logical operations: + - * / or and xor not shl (<<) shr (>>) mod div == <> < <= >= > in & (string concatenation) ** (integer exponentiation);\
Variables and their runtime initialization via an external callback function;\
A base set of built-in functions and the ability to register and use additional user-defined functions;\
Control flow functions: if(), case(), for(), repeat(), exit(), abort(), continue(), break();\
Ability to define functions directly within the script for later use;\
Support for physical dimensions, their runtime checking, automatic calculation of the resulting dimension, and automatic conversion of values between different unit systems;\
Support for the define directive;\
Extensible functionality via add-on modules;\
Compiling the source script into bytecode for multiple executions;\
Minimal dependencies (only SysUtils in the base configuration).

#### Integrating RunFormula into your project

&nbsp; - Copy all files from the `RunFormula` directory (`runformula.pas` and all `.inc` files) to your project or a separate directory;\
&nbsp; - Edit the `runflaopt.inc` file if you need to include plug-in modules;\
&nbsp; - Add `RunFormula` to the `uses` clause of either the `interface` or `implementation` section. For example, like this:
```pascal
implementation
uses RunFormula;
```
or, if using a separate directory:
```pascal
implementation
uses RunFormula in 'RunFormula/runformula.pas';
```

#### Using RunFormula in a host application

The simplest way is to call `RunFlaParse` function and then pass its output to the `RunFlaExecStr` or `RunFlaExecVrt` functions. For example:
```pascal
ShowMessage( RunFlaExecStr( RunFlaParse('9 * 3')));  // displays 27
```
or, with physical units:
```pascal
ShowMessage( RunFlaExecStr( RunFlaParse('g = 9.8`N/kg`, t = 5, g * t`s` ** 2 / 2')));  // displays 122.5 m
```
The `RunFlaParse` function compiles the source script passed via its Fla parameter into bytecode. The `RunFlaExecStr` or `RunFlaExecVrt` functions execute the script bytecode passed via their Fla parameter.

The result of `RunFlaExecStr` is a string, while `RunFlaExecVrt` returns a variant record.

#### Add-ons

The `Optional` directory contains the following add-on modules:\
&nbsp; - 2D Radius Vector Operations\
&nbsp; - Uncertainty Calculation

For more information on using RunFormula, please refer to the help files in the [Help](https://github.com/runnfla/RunFormula/blob/main/Help) directory (available in both English and Russian). Feel free to ask questions in [Discussions](https://github.com/runnfla/RunFormula/discussions).

\--\
**Author:** Alexander Torubarov\
**Contact:** runfla@yandex.com

Copyright (C) 2026 Alexander Torubarov\
Licensed under the MIT License.\
See the `LICENSE` file in the project root or a copy available at [opensource.org](https://opensource.org) for full license information.
