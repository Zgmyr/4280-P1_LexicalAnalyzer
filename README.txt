1. I used option 3 and designed a DSFA implemented as a transition table. Both the DFSA design and
  the spreadsheet I used to organize state transitions are included under the DFSA/ project directory.
  I will also upload an image of Design.jpg to Canvas as a P1 submission comment. The TRANSITION_TABLE
  array is defined in scanner.cpp, beginning near line 104.

2. Yes, the scanner processes line numbers. scanner() maintains a line counter and increments it when
  a newline (\n) is consumed by the initial state (q0). A newline can finish the current token w/out
  being consumed, and the next call to scanner() will consume it from q0. Comments are processed by
  peekNextChar(), which also does not consume newlines. Each token is reported with its corresponding
  line number.

3. Whitespace (WS) is required between adjacent tokens when their characters would otherwise form an
  invalid or different token. This applies to consecutive identifiers, keywords, and integer sequences.
  Operators & delimiters can generally separate tokens without spaces.

  Ex.  WS required: x123 x456, loop var, 385 x12     (invalid: x123x456, loopvar, 385x12)
       WS optional: x12 = 23 ;                       (valid: x12=23;)

=== Project Information and Additional Comments ===

Author: Zachary Gmyr
Course: CMP SCI 4280 - Program Translation Project
Project: P1 - Lexical Analyzer

Compilation:

  make            Compiles the project and generates the P1 executable
  make clean      Removes executable, object files, and temporary input file

Project Directory:

  P1/
  |-- DFSA/
  |   |-- Design.jpg          DFSA design diagram
  |   `-- lookup_table.xlsx   State-transition spreadsheet
  |-- testing/
  |   |-- P1_test0.fs26s2     Input files used for testing
  |   `-- (etc)
  |-- main.cpp                Input handling and program driver
  |-- scanner.cpp             DFSA implementation and test driver
  |-- scanner.h               Public scanner interface
  |-- token.h                 Token definitions
  |-- Makefile                Build and cleanup rules
  `-- README.txt              Project notes

Lexical Definitions:

  Identifiers:   x followed by zero or more digits (x, x1, x123)
  Integers:      One or more digits (0, 12, 2345)
  Keywords:      go, og, if, fi, loop, pool, var, in, out, func, ret
  Operators:     +  -  *  %  ^  .le  .lt  .ge  .gt  =  ==  !=
  Delimiters:    (  )  {  }  [  ]  ;  :
  Comments:      '@' begins a comment that extends to newline or EOF.

  Alphabet = { L D x l e t g EOF WS ( ) { } [ ] ; : + - * % ^ . = ! }
    L   = Uppercase and lowercase letters except lowercase x, l, e, t, g
    D   = Digits 0-9
    WS  = Space, tab, or newline
    EOF = End-of-file indicator

  Lowercase x, l, e, t, and g each have a dedicated DFSA column.

  The '@' comment marker is not part of the DFSA alphabet. A filter in peekNextChar() consumes comment
  text through the character before newline or EOF, leaving the terminating newline unread.

Error Handling:

  Input/file errors are reported when an input or temporary file cannot be opened. Lexical errors are
  handled by processError() in scanner.cpp. The transition talbe defines errors for identifiers, keyword
  candidates containing digits, integers, and operators. Two additional lexical errors cover characters
  outside teh alphabet (e.g. '$', '/', '_') and alphabetic words that are not reserved keywords. A
  separate internal error handles an unmapped final recognition state.

Keyword Lookup:

  Keyword candidates begin with a letter other than lowercase 'x' and may continue with letters,
  including 'x'. The DFSA returns the FINAL_KW_LOOKUP recognition code for these candidates, and scanner()
  then searches KEYWORD_TOKENS to identify one of the 11 reserved keywords (or reports an undefined word
  error). Each keyword has its own TokenID.

Final States & Token Names:

  TRANSITION_TABLE uses state numbers, negative error codes, and final recognition codes (1000-1023).
  FINAL_STATE_TOKENS maps recognized final codes to TokenID values, except keyword lookup, which is handled
  separately. Keeping these codes independent avoids assigning DFSA recognition values directly to the
  TokenID enum. TokenID values (0-33) index TOKEN_NAMES in scanner.cpp, allowing testScanner() to display
  the token class, instance, and line number.
