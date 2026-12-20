# Formatting
This document is for anyone who might work on this alongside me. It is an attempt to explain how I prefer to format/name things so the code doesn't end up looking like an eldritch monster when done.  

## Naming
Local variables are named using camelCase. Functions are named using `CamelCase`. There are cases where this can be violated slightly by adding `_Blah` to names, but this should be reserved for when two variables would otherwise have the same name.  
Global non-constant variables have `g_` prefixed onto them, and static non-constant variables have `s_` prefixed onto them.  
Constants should be named `using_snake_case` to distinguish them from non-constant variables. Capitalization isn't important, so while lower case is preferred it doesn't matter.  

## Name Length
Variables and functions have a soft name length of 30 and a hard length of 40. If a variable or function is 40 characters or more it should be shortened to make things more readable.  

## Spacing
Every file should use 4 spaces instead of tabs. This is to keep the spacing consistent, and if a file is found that violates this anywhere it should be fixed immediately.  
On top of this the code should be formatted using the following rules
```c
// Align declarations to the last letter of the longest variable name
double                 shortName = 0.0;
double stupidLongNameForNoReason = 1.0;
// Align uses(?) to the first letter of the longest variable name and align the = sign
shortName                 = 0.0;
stupidLongNameForNoReason = 0.0;
// Align interspersed uses and declarations with a single space
shortName = 0.0;
double newShortName = 0.0;
stupidLongNameForNoReason = 0.0;
```

## Function Parameters
These follow the same naming and spacing scheme as variables, with one additional rule. Function parameters should be kept on one line unless using multiple is obviously better for readability, or when the number of parameters crosses four.  
I know "obviously better" is not obvious, but I cannot describe it in words. Instead follow the examples as best as possible, and just do what feels right. My own following of this rule is kinda terrible so it isn't super important so long as it isn't terrible.  
  
Preferred
```c
void Function0(double p, double a) {
}
void Function1(double p, double a, double d) {
}
void Function2(double p, double a, double d, double d) {
}
void Function3(
    double p, 
    double a, 
    double d, 
    double d, 
    double i 
) {
}
void Function4(
    double p, 
    double a, 
    double d, 
    double d, 
    double i, 
    double n 
) {
}
void Function5(
    double p, 
    double a, 
    double d, 
    double d, 
    double i, 
    double n, 
    double g 
) {
}
// And so on
```
  
Also good : 
```c
void Function0(double p, double a) {
}
void Function1(double p, double a, double d) {
}
void Function2(double p, double a, double d, double d) {
}
void Function3(
    double p, double a, double d, double d, 
    double i 
) {
}
void Function4(
    double p, double a, double d, double d, 
    double i, double n 
) {
}
void Function5(
    double p, double a, double d, double d, 
    double i, double n, double g 
) {
}
// And so on
```
  
Not as good : 
```c
void Function0(double p, double a) {
}
void Function1(double p, double a, double d) {
}
void Function2(
    double p, double a, double d, 
    double d) {
}
void Function3(
    double p, double a, double d, 
    double d, double i 
) {
}
void Function4(
    double p, double a, double d, 
    double d, double i, double n 
) {
}
void Function5(
    double p, double a, double d, 
    double d, double i, double n, 
    double g 
) {
}
// And so on
```
  
This is terrible : 
```c
void Function0(double p, double a) {
}
void Function1(double p, double a, double d) {
}
void Function2(double p, double a, double d, double d) {
}
void Function3(double p, double a, double d, double d, double i) {
}
void Function4(double p, double a, double d, double d, double i, double n) {
}
void Function5(double p, double a, double d, double d, double i, double n, double g) {
}
// And so on
```