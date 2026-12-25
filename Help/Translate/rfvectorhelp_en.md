<pre>
//******************************************************
//  RunFormula Unit-aware Expression Scripting Engine
//  2D Radius Vector Add-on Help
//  Rev. 25.12.2026

//  Author: Alexander Torubarov
//  Contact: runfla@yandex.com

//  Copyright (C) 2026 Alexander Torubarov
//  Licensed under the MIT License.
//  See the LICENSE file in the project root
//  or a copy available at https://opensource.org
//  for full license information.
//******************************************************

// TODO -oRFla.VectHelp -cRev.2026.00.00:
</pre>

### Add-on for 2D Radius Vector operations

#### 1. Introduction

Complex numbers in RunFormula can be used as 2D radius vectors, i.e. vectors in the two-dimensional plane whose origin coincides with the origin of coordinates. In this case, the X coordinate of the vector endpoint corresponds to the real part of the complex number, and the Y coordinate corresponds to the imaginary part.

Built-in operations and functions applicable to complex numbers (arithmetic operations, the arg(), conj(), rect(), abs() functions, etc.) retain their intuitive geometric meaning when a complex number is interpreted as a radius vector.

This add-on extends the vector geometry capabilities by adding specialized functions that have no direct counterpart in standard complex arithmetic.

#### 2. Vector dot product operator

There is a built-in binary operator "*." for computing the dot product of vectors. For example:
```
  [(2, 5)] *. [(7, 12)]      // result 74
```
The vector dot product operator has the same precedence as the arithmetic multiplication operator. The operator is available without including this add-on.

#### 3. Functions for working with 2D radius vectors

`cross(<vector 1>, <vector 2>)` - returns a floating-point number (scalar) equal to the skew (pseudoscalar) product of the vectors

`rotate(<vector>, <angle>)` - rotates the vector by the given angle (in radians)

`norm(<vector>)` - returns a dimensionless unit-length vector co-directional with the argument

`angle(<vector 1>, <vector 2>)` - returns the angle (in radians) between the vectors

`proj(<vector 1>, <vector 2>)` - returns the vector that is the vector projection of vector 1 onto vector 2

`distsq(<point 1>, <point 2>)` - returns the squared distance between two points. It is used to optimize distance comparison without taking the square root.

`perp(<vector>)` - rotates the vector by pi/2 radians (90 degrees counterclockwise). A rotation by -pi/2 radians (90 degrees clockwise) can be performed as `perp( - <vector>)` or `- perp(<vector>)`. 

`lerp(<point 1>, <point 2>, <coefficient>)` - returns a point on the segment between point 1 and point 2. The position of the point is specified by a floating-point coefficient: 0 corresponds to point 1, 1 corresponds to point 2. For coefficient values outside the range 0..1, it extrapolates beyond the segment.

`cmpvect(<vector 1>, <vector 2>)` - compares the lengths of the vectors, returns -1 if the length of vector 1 is less than that of vector 2, 0 if the lengths are equal, 1 if the length of vector 1 is greater than that of vector 2

#### 4. Additional script functions

Vector arithmetic functions can be implemented directly in a RunFormula script. For example:
```
// Reflection of the vector V across a line passing through the origin with normal N
func Reflect(V, N);
  V - proj(V, N)*2
endfunc;

// Central symmetry (reflection) of the point V about the center C
func CenterMirror(V, C);
  C*2 - V
endfunc;

// Midpoint of the segment between the points V and C
func MidPoint(V, C);
  (V + C)/2
endfunc;
```
