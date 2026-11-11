# Halo Programming Language Documentation

## Introduction

Halo is a statically-typed, high-level programming language that emphasizes code clarity, purity, and strict conventions. The language draws inspiration from Python (for readability), C/C++ (for performance and structure), and modern languages (for safety features).

### About the Name

The name "Halo" was chosen for two reasons:

1. **Alphabetic Convention**: Programming languages often follow an alphabetical ordering where languages closer to "A" tend to be lower-level (Assembly, C), while languages closer to "Z" tend to be higher-level. "H" sits after "C" (one of Halo's inspirations) but not too far into the alphabet, reflecting that Halo maintains strict rules and doesn't abstract away everything.

2. **Philosophy**: The concept of clarity and purity in code is the core philosophy of Halo, making the name a perfect fit—a "halo" represents purity and excellence.

---

## Table of Contents

1. [Comments](#comments)
2. [Variables and Constants](#variables-and-constants)
3. [References and Copies](#references-and-copies)
4. [zero State](#zero-state)
5. [Functions](#functions)
6. [Generators](#generators)
7. [Structures](#structures)
8. [Classes](#classes)
9. [Templates and Placeholders](#templates-and-placeholders)
10. [Enumerations](#enumerations)
11. [Control Flow](#control-flow)
12. [Loops](#loops)
13. [Keywords and Operators](#keywords-and-operators)
14. [Imports](#imports)
15. [Built-in Types](#built-in-types)
16. [Naming Conventions](#naming-conventions)
17. [Code Quality Flags](#code-quality-flags)

---

## Comments

Halo supports two types of comments:

### Single-line Comments
```halo
# This is a single-line comment (like Python)
```

### Multi-line Comments
```halo
#*
    This is a multi-line comment.
    It can span multiple lines.
*#
```

---

## Variables and Constants

### Variable Declaration

Variables are declared using the `let` keyword with explicit type annotations:

```halo
let five: Integer = 5                    # Initialized variable
let five: Integer(5) # it is possible to initialize this way too (mainly for multiple arguments)
let value: Integer                        # Uninitialized variable (accessing triggers error)
```

### Multiple Variable Declaration (Packing/Unpacking)

Halo supports packing and unpacking values similar to Python:

```halo
# Multiple variables from multiple values
let a: Integer, b: Integer = 10, 20

# Unpacking from iterables (generators work too)
let c: Integer, d: Integer, e: List<Integer> = some_big_list
# Mutable collections can be filled if they support the "__append__" operator overload
```

### Constants

Constants are immutable and declared with the `constant` keyword:

```halo
constant TEN: Integer = 10
constant CONSTANT_VALUE: Integer = zero
```

---

## References and Copies

By default, Halo uses **references** for object assignment. However, there are specific cases where copies are made automatically:

### Reference Assignment (Default)

```halo
let point_value: Point = Point(10, 5)
let ref_value: Point = point_value    # Reference (same object)
```

### Forced Copy

Use the `copy` keyword to force a copy:

```halo
let copy_value: Point = copy point_value
```

### Automatic Copy Scenarios

Halo automatically creates copies in these situations:

1. **Scope elevation** (target variable outlives source):
```halo
let variable1: Integer
{
    let variable2: Integer = 10
    variable1 = variable2    # Copy: variable2 will die before variable1
}
```

2. **Returning local variables**:
```halo
function test() -> Integer {
    let variable: Integer = 10
    return variable    # Returns a copy to avoid stack reference issues
}
```

3. **Assigning zero state**:
```halo
let variable3: Integer = zero    # Copies zero state (constants use reference)
```

---

## zero State

Halo's `zero` is unique—it is **neither a value nor a type**, but a **state**.

### Concept

`zero` represents the "zero-like" state of an object:
- `Integer` → `0`
- `String` → `""`
- `List` → `[]`
- Structures → default attribute values

### Usage

```halo
# Comparing with zero checks for zero-like state
TEN == zero    # false
TEN < zero     # false
TEN > zero     # true
```

**Note**: Using `zero` on objects without a defined zero state triggers an error.

### Structures and zero

Since structures cannot have methods, their zero state is defined by:
- Default attributes use their default values
- Non-default attributes use the zero value of their type

For example, `Person` would have zero state: `Person("", 0, "right")`

### Classes and zero

Classes can define custom zero behavior:

```halo
class PersonObject from Person {
    function __zero__() -> this {}    # Returns the zero instance
}
```

---

## Functions

### Basic Function Definition

```halo
function hello(name: String) -> Boolean {
    if name == "": return false
    print("Hi,", name)
    return true
}
```

### Functions Without Return Values

If a function returns nothing, skip the return type:

```halo
function hello_no_check(name: String) {
    print("Hi,", name)
}
```

---

## Generators

Generators produce sequences of values:

```halo
generator fibonacci(max: Integer) -> Integer {
    let a: Integer, b: Integer = 0, 1
    repeat max {
        yield a
        a, b = b, a + b
    }
}
```

The return type indicates the type of yielded values.

---

## Structures

Structures are data containers without methods:

```halo
structure Person {
    let name: String
    let age: Integer
    let main_hand: String = "right"       # Default value
    static let value: Integer = 20         # Shared across all instances
    static constant VALUE: Integer = 20    # Static and constant
    constant VALUE: Integer = 30           # Implicit static (same as static constant)
}

let some_dude: Person = Person("paule", 30)
# Defaults are optional in constructor; static members are not included
```

### Inheritance

Structures support multiple inheritance with priority order:

```halo
structure Worker from Person, Object {
    let work: String                        # New attributes (before defaults)
    age = 20                                # Override parent default
    value = 25                              # Override parent static
    constant VALUE = 40                     # Override constant
}
```

---

## Classes

Classes extend structures with methods and access control:

```halo
class PersonObject from Person {
    let health_points: Integer              # Implicit public
    private let max_health_points: Integer  # Private attribute

    function __new__(max_health_points: Integer) {
        this                    # Current class (child if called from child)
        this.super              # Combined parent class (following priority)
        self                    # Current object
        self.super              # Parent class with current object as self

        self.max_health_points = max_health_points
        self.health_points = self.max_health_points
    }

    function __null__() -> this {}          # zero instance constructor

    function talk(target: PersonObject, message: String) -> String {
        return target.name + ", " + message
    }
}
```

---

## Templates and Placeholders

Templates define interfaces that types must satisfy:

```halo
template PersonLike {
    let name: String
    function talk(PersonObject, String) -> String
}
```

### Templates from Bases

Templates can inherit from existing types:

```halo
placeholder Type
template Collection<Type> from List<Type> {
    exclude function add    # Exclude a method from requirements
    # Any excluded members must exist in at least one base
}
```

### Using Templates as Types

```halo
placeholder Type
function sum(collection: Collection<Type>) -> Type {
    let total: Type = zero
    for item in collection { total += item }
    return total
}
```

### Placeholders (Generic Types)

Placeholders are like C++ templates, defined immediately before use:

```halo
placeholder Type1, Type2
class DoubleTypeContainer<Type1, Type2> from List<Type1> {
    let attribut: Type2              # Cannot initialize with literal
    let attribut2: Type2 = zero      # Can initialize with zero
}
```

---

## Enumerations

Enumerations are integer-based (Integer32 by default, Integer64 if needed):

```halo
enumeration Positions2D {
    UP = 1, DOWN,        # DOWN = 2
    LEFT, RIGHT,         # LEFT = 3, RIGHT = 4
    NONE = 0             # Custom value (order not required)
    # Next value would be 5 (next available after 0)
}
```

### Enumeration Inheritance

```halo
enumeration Positions3D from Positions2D {
    FORWARD, BACKWARD    # FORWARD = 5, BACKWARD = 6
}
```

### Enumerations as Integers

Enumerations can be used where integers are expected:

```halo
function move(direction: Positions3D, amount: Float) {
    # direction is treated as Integer
}
```

---

## Control Flow

### Conditionals

```halo
# Standard
if condition {
    # ...
}
else if condition {
    # ...
}
else {
    # ...
}

# Compact (one-line)
if condition: action()
else if condition: action()
else: action()
```

### Match Statements

```halo
# Standard
match value {
    case option1 {
        # ...
    }
    case option2 {
        # ...
    }
    default {
        # ...
    }
}

# Compact
match value {
    case option1: action()
    case option2: action()
    default: action()
}
```

---

## Loops

### While Loops

```halo
# Standard
while condition {
    # ...
}

# One-line
while condition : action()
```

### Do-While Loops

```halo
# Standard
do {
    # ...
} while condition

# Compact
do action()
while condition
```

### Count Loops

```halo
for i in 10 {
    # Iterates 10 times
}
```

### For-Each Loops

```halo
# Standard
for item in iterator {
    # ...
}

# One-line
for item in iterator : action()
```

### Infinite Loops

```halo
loop {
    # Infinite loop
}
```

### Repeat Loops (No Counter)

```halo
repeat 10 {
    # Repeats 10 times without counter
}
```

### Loop Control

```halo
continue    # Skip to next iteration
break       # Exit loop
```

---

## Keywords and Operators

### Object Operations

```halo
free object              # Free an object
item in object           # Calls object.__contains__(item)
object is type           # Type check (returns Boolean)
exists var               # Check if variable is initialized
copy var                 # Force copy
exit code                # Exit program with code
```

---

## Imports

### Library Imports

```halo
import lib                          # Import library (access via lib.something)
import function from lib            # Import specific function
```

### External C/C++ Libraries

```halo
import external <lib.h>             # Import C/C++ library
import function from external <lib.h>  # Import specific function
```

**Requirements for external libraries**:
- Must use C ABI
- Must have C or C++ header file (`.hlh` for Halo header)

---

## Built-in Types

### Primitive Types

```halo
Integer[32/64]    # Default: 32
Float[32/64]      # Default: 64
String
Character
Boolean
```

### Collection Types

```halo
List              # Dynamic array
Array             # Fixed size
Set               # Hash-based set (like Python)
Dictionary        # Key-value store
```

### Generator Utilities

```halo
enumerate         # Like Python's enumerate
range             # Like Python's range
read              # Read iterable with rules: read(iterable, start, stop, step)
```

---

## Naming Conventions

Halo enforces strict naming conventions:

| Element | Convention | Example |
|---------|------------|---------|
| Functions | `snake_case` | `my_function` |
| Generators | `snake_case` | `my_generator` |
| Variables | `snake_case` | `my_variable` |
| Constants | `UPPERCASE` | `MY_CONSTANT` |
| Structures | `TitleCase` | `MyStructure` |
| Classes | `TitleCase` | `MyClass` |
| Enumerations | `TitleCase` | `MyEnumeration` |

### Full Name Rule

All names must be written in full (no abbreviations like `len` or `str`). This rule does **not** trigger warnings (too complex to check).

---

## Code Quality Flags

### `--strict-naming`

Triggers errors for naming convention violations.

### `--force-clean-code`

A stricter mode recommended for executable builds. Triggers **errors** for:

- Functions longer than 5 lines
- Functions with more than one indentation level
- Classes longer than 80 lines
- Repeated code (identical or near-identical blocks)

### Warning-Only Checks (Default)

These trigger warnings but not errors:

- **Repeated code patterns** (suggests making a function):
```halo
let string_a: String = "hello"
for character: String in string_a : character = to_uppercase(character)

# ... some code ...

let string_b: String = "hello"
for character: String in string_b : character = to_uppercase(character)
```

- **Functions sharing argument names/types** (suggests making a class)
- **Constants sharing a prefix** (suggests making an enumeration)

### Version Stability

- Conditions for `--force-clean-code` only change in major versions
- New conditions go through warning phase first
- Warning-to-error migrations are announced multiple versions in advance

---

## Summary

Halo is a language that prioritizes:

1. **Clarity**: Explicit types, strict naming, readable syntax
2. **Purity**: Well-defined zero states, clear reference/copy semantics
3. **Safety**: Multiple inheritance with priority, templates, strict mode options
4. **Performance**: Low-level control when needed, efficient memory usage

The language balances high-level convenience (Python-like syntax, generators, comprehensions) with low-level control (explicit types, memory management, C interop), making it suitable for both rapid development and performance-critical applications.

---

*This documentation may be incomplete as the language is still evolving.*
