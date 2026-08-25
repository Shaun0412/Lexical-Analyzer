# Lexical Analyzer in C

A state-based lexical analyzer implemented in C that reads a C source file, identifies lexemes, classifies them into different token types, and displays the tokenized output along with line numbers.

## Overview

Lexical analysis is the first phase of a compiler. It converts a sequence of characters from a source program into a sequence of meaningful tokens called **lexemes**.

This project implements a hand-written lexical analyzer using a **state-based approach**. The lexer reads the input C source file character by character and transitions between different states depending on the character being processed.

The project was developed to understand the fundamentals of lexical analysis, tokenization, finite state machines, and compiler design concepts while strengthening C programming and file-handling skills.

## Features

The lexer identifies and displays:

- C keywords
- Identifiers
- Integer numbers
- Floating-point numbers
- Character literals
- String literals
- Single-character operators
- Multi-character operators
- Special characters
- Preprocessor directives
- Single-line comments
- Multi-line comments
- Line numbers for tokens

## Token Types

| Token Type | Examples |
|------------|----------|
| Keyword | `int`, `char`, `if`, `return` |
| Identifier | `main`, `count`, `value` |
| Number | `10`, `25.5` |
| Character Literal | `'A'`, `'\n'` |
| String Literal | `"Hello"` |
| Operator | `+`, `-`, `==`, `++`, `+=` |
| Special Character | `(`, `)`, `{`, `}`, `[`, `]`, `;`, `,` |
| Preprocessor | `#include <stdio.h>` |
| Single-line Comment | `// comment` |
| Multi-line Comment | `/* comment */` |

## How It Works

The lexer processes the source file character by character.

A simplified flow is:

```text
C Source File
      |
      v
Read character
      |
      v
Determine current state
      |
      v
Collect lexeme
      |
      v
Classify token
      |
      v
Create Token
      |
      v
Display token and line number
```

The lexer uses different states for different types of lexemes, such as:

- Idle
- Word / Identifier
- Number
- String literal
- Character literal
- Single-line comment
- Multi-line comment
- Preprocessor directive

## State-Based Design

The lexer is implemented using a finite-state-machine style approach.

For example, when a letter is encountered while the lexer is in the idle state:

```text
Idle
 |
 | alphabet / '_'
 v
Word
 |
 | identifier character
 v
Word
 |
 | non-identifier character
 v
Token completed
```

Similarly, numbers are processed by collecting digits and checking whether a decimal point is present to distinguish integer and floating-point numbers.

## Project Structure

```text
Lexical-Analyzer/
│
├── lexer.c
├── lexer.h
├── main.c
├── README.md
└── .gitignore
```

> File names may vary depending on the final project organization.

## Compilation

Compile the project using GCC:

```bash
gcc main.c lexer.c -o lexer
```

## Running the Lexer

Pass the C source file as a command-line argument:

```bash
./lexer source.c
```

For example:

```bash
./lexer test.c
```

## Example Input

```c
#include <stdio.h>

int main()
{
    int a = 10;
    float b = 20.5;

    if (a < b)
    {
        printf("Hello");
    }

    return 0;
}
```

## Example Output

```text
Line Number: 1 Pre-Processor      : #include <stdio.h>
Line Number: 3 Keyword           : int
Line Number: 3 Identifier        : main
Line Number: 3 Operator          : (
Line Number: 3 Operator          : )
Line Number: 4 Keyword           : int
Line Number: 4 Identifier        : a
Line Number: 4 Operator          : =
Line Number: 4 Number            : 10
...
```

## Concepts Practiced

This project helped strengthen the following concepts:

- C programming
- File handling
- Character-by-character file processing
- Strings and string manipulation
- Structures
- Enumerations
- Pointers
- Finite State Machines
- Tokenization
- Lexical analysis
- Compiler design fundamentals

## Limitations

This project implements a selected set of C lexical constructs rather than the complete C language lexical specification.

Advanced constructs such as:

- Hexadecimal and octal constants
- Binary constants
- Exponential notation
- Numeric suffixes
- Escape-sequence validation
- Complex preprocessing behavior
- Full C grammar validation

are outside the scope of this implementation.

Parsing and syntactic validation are also not performed by this lexer. These responsibilities belong to later stages of a compiler.

## Future Improvements

Possible extensions include:

- More complete C numeric literal support
- Escape-sequence validation
- Better lexical error reporting
- Function recognition
- Pointer-related token handling
- User-defined type recognition
- Integration with a parser
- Improved error recovery

## Technologies

- **Language:** C
- **Compiler:** GCC
- **Concept:** Lexical Analysis / Finite State Machine
- **Platform:** Linux / macOS / Windows

## Author

**Shaun Varghese**

## License

This project is intended for educational purposes.
