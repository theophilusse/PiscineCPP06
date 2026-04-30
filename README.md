# C++ Module 06 - C++ Casts

## Overview

This module covers the four C++ cast operators and when to use each one.
The additional rule for the entire module is: every type conversion must use
a specific C++ cast. The choice will be reviewed during evaluation.

---

## The Four C++ Casts

| Cast | Use Case |
|---|---|
| `static_cast` | Conversions between related types known at compile time (int to float, etc.) |
| `reinterpret_cast` | Reinterpret raw memory as a different type (pointer to integer, etc.) |
| `dynamic_cast` | Safe downcast in a class hierarchy at runtime (requires virtual) |
| `const_cast` | Add or remove const qualifier |

---

## Exercise 00 - Conversion of Scalar Types

### Concept

A `ScalarConverter` class with a single static method `convert(std::string const & s)`
that detects the type of a C++ literal, converts it, and displays it as `char`,
`int`, `float`, and `double`.

### Key Points

- `ScalarConverter` cannot be instantiated: private constructor, no default constructor
- Only one static method: `convert()`
- Must detect the type of the input string first, then convert to the other three
- Uses `static_cast` for numeric conversions between scalar types
- `<climits>`, `<cfloat>`, and `<cmath>` are useful for limits and special values

### Type Detection Logic

```
If input is 'x' (single char in quotes) -> char
Else if input ends with 'f' and contains '.' -> float
Else if input contains '.' -> double
Else if input is purely digits (with optional leading -) -> int
Else check for pseudo-literals: nan, nanf, +inf, -inf, +inff, -inff
```

### Special Cases to Handle

- Non-displayable chars: `char: Non displayable`
- Impossible conversions (nan/inf to int or char): `char: impossible`, `int: impossible`
- Overflow: if value exceeds type range, print `impossible`

### Cast Used

`static_cast` for all scalar conversions since types are known at compile time:
```cpp
char c = static_cast<char>(i);
float f = static_cast<float>(d);
```

### Output Format

```
char: '*'
int: 42
float: 42.0f
double: 42.0
```

Note: floats and doubles always display at least one decimal place (use `std::fixed`
or check if value has no fractional part and add `.0`).

---

## Exercise 01 - Serialization

### Concept

A `Serializer` class with two static methods that convert a `Data*` pointer to
a `uintptr_t` integer and back, without losing the address.

### Key Points

- `Serializer` cannot be instantiated: private constructor
- `uintptr_t` is an unsigned integer type guaranteed to be large enough to hold a pointer
- `Data` must be a non-empty struct (has at least one data member)
- The test must verify that `deserialize(serialize(ptr)) == ptr`

### Cast Used

`reinterpret_cast` because we are reinterpreting raw pointer bits as an integer
and back, with no type relationship between `Data*` and `uintptr_t`:

```cpp
uintptr_t Serializer::serialize(Data* ptr) {
    return reinterpret_cast<uintptr_t>(ptr);
}

Data* Serializer::deserialize(uintptr_t raw) {
    return reinterpret_cast<Data*>(raw);
}
```

### Why Not static_cast?

`static_cast` only works between related types. A pointer and an integer have
no type relationship, so only `reinterpret_cast` is appropriate here.

---

## Exercise 02 - Identify Real Type

### Concept

A `Base` class with a virtual destructor, three empty derived classes `A`, `B`, `C`,
and two `identify()` functions that determine the actual type at runtime.

### Key Points

- `Base`, `A`, `B`, `C` do NOT need Orthodox Canonical Form
- `std::typeinfo` (the `<typeinfo>` header) is forbidden
- `identify(Base* p)` uses pointer `dynamic_cast`: returns NULL on failure
- `identify(Base& p)` uses reference `dynamic_cast`: throws `std::bad_cast` on failure
- Using a pointer inside `identify(Base& p)` is forbidden

### Cast Used

`dynamic_cast` because we need a safe runtime downcast in a class hierarchy.
`Base` must have at least one virtual function (the destructor) for `dynamic_cast`
to work.

```cpp
void identify(Base* p) {
    if (dynamic_cast<A*>(p))      std::cout << "A" << std::endl;
    else if (dynamic_cast<B*>(p)) std::cout << "B" << std::endl;
    else if (dynamic_cast<C*>(p)) std::cout << "C" << std::endl;
}

void identify(Base& p) {
    try { (void)dynamic_cast<A&>(p); std::cout << "A" << std::endl; return; }
    catch (std::exception&) {}
    try { (void)dynamic_cast<B&>(p); std::cout << "B" << std::endl; return; }
    catch (std::exception&) {}
    try { (void)dynamic_cast<C&>(p); std::cout << "C" << std::endl; return; }
    catch (std::exception&) {}
}
```

### Pointer vs Reference dynamic_cast

| | Pointer | Reference |
|---|---|---|
| On failure | Returns NULL | Throws std::bad_cast |
| Test | `if (dynamic_cast<A*>(p))` | `try/catch` |

---

## General Notes on Casts

- Never use C-style casts `(int)x` in this module: always use a named C++ cast
- `static_cast`: compile-time, no runtime overhead, safe between related types
- `reinterpret_cast`: unsafe, no runtime check, only for raw memory reinterpretation
- `dynamic_cast`: runtime overhead, safe, requires at least one virtual function
- `const_cast`: only to add/remove const, never to cast between unrelated types
- The choice of cast is evaluated during defense: be ready to justify it
