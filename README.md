## P1 - Lexical Analyzer
Zachary Gmyr<br>
CS4280 - Program Translation Project

### Overview

This project builds a lexical analyzer in C++ for a small language defined by the course. The scanner reads source input and identifies keywords, identifiers, integers, operators, and delimiters. Each recognized token contains its token type, original text, and source line number. Comments and whitespace are skipped, while invalid input produces a lexical error.

The assignment required designing a deterministic finite-state automaton (DFSA) to recognize the language's tokens and implementing a scanner to process them. I implemented the DFSA as a transition table in `scanner.cpp`. The state diagram and my transition-table spreadsheet are available in [`DFSA/`](DFSA/).

### Language Definitions

| Token | Definition |
| --- | --- |
| Identifiers | `x` followed by zero or more digits, such as `x`, `x1`, `x123` |
| Integers | One or more digits, such as `0`, `12`, `2345` |
| Keywords | `go`, `og`, `if`, `fi`, `loop`, `pool`, `var`, `in`, `out`, `func`, `ret` |
| Operators | `+` `-` `*` `%` `^` `.le` `.lt` `.ge` `.gt` `=` `==` `!=` |
| Delimiters | `(` `)` `{` `}` `[` `]` `;` `:` |
| Comments | Begin with `@` and continue to the end of the line or file |

Tokens are case-sensitive. Whitespace separates tokens when their characters would otherwise combine into a different or invalid token. For example, `x1 x2` requires separation, but `x1=23;` does not.

### Compilation & Usage

Use `make` to compile the project and generate the `P1` executable. Run `make clean` to remove the executable, object files, and temporary input file.

The scanner supports three ways to provide input:

```bash
./P1                    # Keyboard input, Ctrl+D to finish on Linux
./P1 < input.fs26s2     # Standard input redirected from a file
./P1 input              # File argument, appends .fs26s2 automatically
```

For a file in the [`testing/`](testing/) directory, use `./P1 testing/P1_test2`.

### Implementation Notes

I used a table-driven DFSA rather than a separate conditional branch for each token type. The scanner looks ahead at the next character, maps it to a column in the transition table, and follows transitions until it reaches a final state or an error. The lookahead character is left unread when it belongs to the next token, allowing adjacent tokens such as `x1=23;` to be recognized without spaces.

Keywords share a recognition path in the DFSA and are checked against `KEYWORD_TOKENS` to assign their individual token types. Final-state codes are mapped separately to `TokenID` values, which are also used to print descriptive token names. A comment filter handles `@` comments before DFSA processing and preserves newlines so the scanner can track line numbers.

The scanner reports lexical errors for invalid characters and malformed tokens. Test inputs, including the provided cases and additional edge cases, are in [`testing/`](testing/).
