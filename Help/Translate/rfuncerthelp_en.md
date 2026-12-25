<pre>
//******************************************************
//  RunFormula Unit-aware Expression Scripting Engine
//  Uncertainty Calculation Add-on Help
//  Rev. 23.11.2026

//  Author: Alexander Torubarov
//  Contact: runfla@yandex.com

//  Copyright (C) 2026 Alexander Torubarov
//  Licensed under the MIT License.
//  See the LICENSE file in the project root
//  or a copy available at https://opensource.org
//  for full license information.
//******************************************************

// TODO -oRFla.UncHelp -cRev.2026.00.00:
</pre>

### Uncertainty Calculation Add-on

#### 1. Introduction

This add-on adds support for calculations with values specified with uncertainty to RunFormula. Unlike the interval arithmetic implemented in the basic set of built-in functions, the functions and operators of this add-on process intervals using the uncertainty propagation method (based on partial derivatives), unless otherwise stated in their description.

This method is used for the processing of experimental data, calculation of uncertainties of indirect measurements, and tolerance analysis, when the deviations are random in nature.

**Note:** If a function or operator takes two or more arguments, the corresponding input values are assumed to be statistically independent. Therefore, the same value should not be used multiple times in an expression: for example, instead of `X *~ X`, use the `unc.pow(X, 2)` function.

The arguments of the functions and operators of the add-on can be intervals, integers, and floating-point numbers (including ASCII characters), unless otherwise stated. The result is an interval.

**Note:** For large relative uncertainties of the arguments, uncertainty propagation loses accuracy, so the result may contain values outside the domain of the function. 

#### 2. Uncertainty-aware arithmetic operators

The following binary arithmetic operators that perform calculations taking into account the uncertainties of the values are implemented:
<pre>
  +~       : addition
  -~       : subtraction
  *~       : multiplication
  /~       : division
</pre>
Uncertainty-aware operators have the same precedence as the corresponding standard arithmetic operators. The operators are available without including this add-on.

#### 3. Uncertainty-aware mathematical functions

`unc.sqrt(<argument>)` - returns the square root of the argument. The argument can have a dimension.

`unc.cbrt(<argument>)` - returns the cube root of the argument. The argument can have a dimension.

`unc.exp(<argument>)` - returns the exponential of the argument

`unc.pow(<base>, <exponent>)` - raises the base to the given power. The midpoint of the base interval must be greater than zero. If the exponent is an integer, the base can have a dimension, and the midpoint of its interval can be arbitrary.

`unc.ln(<argument>)` - returns the natural logarithm of the argument

`unc.log(<argument>, <base>)` - returns the logarithm of the argument to the given base

`unc.sin(<argument>)` - returns the sine of the argument

`unc.cos(<argument>)` - returns the cosine of the argument

`unc.tan(<argument>)` - returns the tangent of the argument

`unc.arctan(<argument>)` - returns the arctangent of the argument

`unc.hypot(<argument 1>, <argument 2>)` - returns the square root of the sum of the squares of the arguments

#### 4. Uncertainty calculation functions

`unc.span(<value 1>, <value 2> [, ... value N])` - calculates the unweighted mean of independent values and its standard uncertainty (standard deviation), combining in quadrature the spread of the values among themselves and their individual independent uncertainties

`unc.accum(<accumulated interval>, <value to add>, <ordinal number>)` - incrementally updates the mean and its standard uncertainty (standard deviation) when a new value is added to the accumulated interval for the given ordinal number of the added value. The value to add is specified as a number. The ordinal number must be an integer starting from 1.

`unc.wmean(<interval 1>, <interval 2> [, ... interval N])` - calculates the weighted mean of independent values and its standard uncertainty (standard deviation) taking into account the Birge ratio. The weight of each value is determined by its uncertainty, so the arguments of the function must be intervals with a non-zero half-width (deviation from the midpoint).

`unc.add(<value>, <uncertainty>)` - adds to the value an independent uncertainty specified as a number, combining in quadrature the uncertainty of the value and the given uncertainty

#### 5. Additional functions

`inflate(<interval>, <coefficient>)` - multiplies the half-width (deviation from the midpoint) of the interval by the given dimensionless coefficient. The midpoint of the interval is not changed. The coefficient must be positive.

`tcrit(<confidence probability>, <degrees of freedom>)` - calculates the two-sided critical Student's t coefficient for the given confidence probability and number of degrees of freedom. The calculation uses the Cornish-Fisher expansion based on Acklam's rational approximation of the normal distribution quantile.

#### 6. Examples of confidence interval calculation for a series of measurements

`Example 1:` Three voltage measurements were made with a voltmeter having an accuracy of +-1.5% of the measured value, and with a voltmeter having an accuracy of +-1 V. It is necessary to determine the mean value of the voltage and its confidence interval with a probability of 0.95. RunFormula script:
```
// measurement results
X11 = 229 `V`;
X12 = 227 `V`;
X13 = 230 `V`;

X21 = 230 `V`;
X22 = 231 `V`;
X23 = 229 `V`;

// calculation of the mean value and spread for each series
V1 = unc.span(X11, X12, X13);
V2 = unc.span(X21, X22, X23);

// adding the systematic instrument error
V1 = unc.add(V1, re(V1) * 0.015 / sqrt(3));
V2 = unc.add(V2, 1 `V` / sqrt(3));

// calculation of the overall mean value and spread
V = unc.wmean(V1, V2);

// expanded uncertainty, coverage factor k = 2 corresponds to a confidence probability of ~0.95
U = inflate(V, 2);  // result [228.306159470776:231.362541235513] V

// output of the result
U = conv(signif(U, 2), "V");
"(" & re(U) & " +- " & signif(margin(U), 2) & ") V"
```
`Example 2:` It is necessary to perform 100 readings of a voltage sensor with a pause of 0.2 seconds and determine the mean value and its confidence interval with a probability of 0.95. RunFormula script:
```
X = None;
for(N = [1:100],
  do
    X = unc.accum(X, D `V`, N);   // variable D - sensor reading
    
    T = tick() + 200;
    repeat((tick() - T) < 0, none);    // 0.2 s delay
    
  end, 0);

// expanded uncertainty with a probability of 0.95: Student's coefficient t(0.95, 99) = ~1.984
Z = inflate(X, tcrit(0.95, 100 - 1));  // result

// output of the result
Z = signif(Z, 2);
S = unitstr(re(Z), true);
Z = conv(Z, S);
"(" & re(Z) & " +- " & signif(margin(Z), 2) & ") " & S;    
```

#### 7. Measurement uncertainty evaluation according to the GUM

A brief reference on measurement uncertainty evaluation according to the international GUM (Guide to the Expression of Uncertainty in Measurement) methodology.

**Basic concepts**

`Standard deviation` - the square root of the sum of the squared differences between each value in the data set and their overall mean, divided by the number of values minus 1:

&nbsp; s = sqrt( sum((x[i] - x_mean) ** 2) / (N - 1))

`Type A uncertainty` - statistical: estimated from the spread of repeated measurements. For a series of N measurements, the standard uncertainty of the mean is calculated as:

&nbsp; u_A = s / sqrt(N)

The result is the standard deviation of the mean, not of an individual measurement: as N increases, it decreases as 1/sqrt(N).

`Type B uncertainty` - non-statistical: the instrument specification error, tolerances, influence of conditions. If the error limit theta (interval +-theta) is known and no other information about the distribution is available, a uniform distribution is assumed according to the GUM. Its standard deviation:

&nbsp; u_B = theta / sqrt(3)

*Where sqrt(3) comes from: for a uniform distribution on the interval +-theta, the variance is theta ** 2 / 3, and the standard uncertainty is the standard deviation, i.e. sqrt(theta ** 2 / 3) = theta / sqrt(3).*

`Standard uncertainty` - a single number: the standard deviation or its equivalent for type B. It is in this form that the contributions are combined with each other.

`Expanded uncertainty` - an interval +-U that covers the true value with a given probability:

&nbsp; U = k * u_c,

where the combined standard uncertainty is:

&nbsp; u_c = sqrt(u_1 ** 2 + u_2 ** 2 + ... )

**Quadrature addition**

Independent uncertainty contributions are added in quadrature (by variances - squared standard deviations), not arithmetically: sqrt(u_1 ** 2 + u_2 ** 2). Arithmetic addition gives an overstated (but reliable) interval; the modern convention is quadrature.

The key homogeneity rule: only standard uncertainties (standard deviation equivalents) can be added in quadrature. You must not mix the expanded uncertainty of one term with the limit of another - before addition, all contributions are converted to the form of a standard uncertainty, and the coverage factor is applied once, at the very end of the calculation.

**Where k = 2 comes from**

The coverage factor k = 2 is a generally accepted GUM convention. For the normal distribution, the exact value for 95% is k_0.95 = 1.96; the two is a rounding up, covering approximately 95.45%. When the combined uncertainty contains uniform contributions (e.g., instrument errors), the actual coverage at k = 2 is somewhat above 95% - the interval turns out to be slightly conservative.

An alternative for strict cases is the Student's t coefficient t(alpha, df) with the effective number of degrees of freedom (according to the Welch-Satterthwaite formula). For df > ~20 it practically coincides with k = 2, so for typical laboratory measurements the k = 2 convention is usually sufficient. See the `tcrit()` function in Example 2 - there it is pure type A with N = 100, and instead of two, the exact Student's coefficient is used.

**Module functions**

| Step of the procedure | Function | What it does |
| --- | --- | --- |
| Mean and u_A from a series | unc.span(x1, x2, ...) | center - mean, half-width - s / sqrt(N) |
| Incrementing the series by one reading | unc.accum(R, X, N) | updates the mean and u_A as a new reading arrives |
| Adding a type B contribution | unc.add(X, u_B) | u_c = sqrt(u_X ** 2 + u_B ** 2), center unchanged; the contribution is specified as a number |
| Combining series of different instruments | unc.wmean(X1, X2) | weighted mean with weights 1 / u ** 2, consistency check (Birge ratio) |
| Expanded uncertainty | inflate(X, k) | U = k * u_c; applied last |
| Student's coefficient | tcrit(alpha, df) | for a strict interval with pure type A |

**Typical schemes**
```
// One instrument, a series of N readings:

R = unc.span(x1, x2, x3);          // u_A - random spread only
R = unc.add(R, theta/sqrt(3));     // + u_B (instrument), once
Z = inflate(R, 2);                 // ~95% interval


// Many readings with accumulation:

X = unc.accum(X, D, N);              // in a loop over readings
Z = inflate(X, tcrit(0.95, N - 1));  // pure type A, Student's coefficient


// Two instruments:

X1 = unc.span(x11, x12, x13); 
R1 = unc.add(X1, theta1 / sqrt(3));
X2 = unc.span(x21, x22, x23);
R2 = unc.add(X2, theta2 / sqrt(3));
W  = unc.wmean(R1, R2);              // weights by uncertainties
Z  = inflate(W, 2);
```
With several instruments, each series gets its "own" instrument systematic. A systematic common to all instruments (for example, the error of the standard against which both instruments are calibrated) is a correlated contribution: averaging does not reduce it, so it is added once at the end, after the `unc.wmean()` function.

**Typical mistakes**

`- Passing an interval instead of a number to the unc.add() function.` The interval center will be treated as a contribution to the standard deviation: the uncertainty will inflate by orders of magnitude, the weight of the precise instrument in the `unc.wmean()` function will be zeroed out, and the result will degrade to the data of the less precise instrument.

`- Passing readings already burdened with the instrument error of one instrument to the unc.span() function.` The instrument systematic is a common (correlated) contribution for all of its readings: averaging does not suppress it. But inside the `unc.span()` function such contributions are processed as independent random errors and suppressed as 1/sqrt(N). In the limiting case (if all readings are equal), the uncertainty will even become zero. The instrument error should be added through the `unc.add()` function after `unc.span()` once.

`- Applying the inflate() function to an intermediate result and then adding another contribution.` The coverage factor will accumulate twice, the interval will become incorrect.

`- Mixing confidence levels - adding a new standard uncertainty to the expanded uncertainty (k = 2, ~95%).` The result is interpreted neither as a 95% interval nor as a standard uncertainty.

`- Multiplying the instrument limit by 1/sqrt(3) twice` - "already in standard deviations" and "once again for safety".
