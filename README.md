This project is a regular expression engine built in C++ from first principles.
It parses a regex, constructs an Abstract Syntax Tree (AST), compiles it into a Non-deterministic Finite Automaton (NFA) using Thompson’s construction, and simulates the NFA to check if a string matches the regex.

## Features
  - Converts infix regex to postfix using the **Shunting Yard Algorithm**
  - Builds an **Abstract Syntax Tree (AST)** from postfix notation
  - Implements **Thompson’s Construction** to build an ε-NFA
  - Each operator handled - Union, Concatenation, Kleene Star, Grouping
  - Supports **ε-closure** expansion
  - Matches full strings against the regex
  - Enter a regex, then test multiple input strings
  - Type `QUIT` to stop
  - Optional NFA dump (`dump_nfa`) to visualize state transitions
    
## Might work on this
- Add more operators:
  - Kleene Plus (`+`) = one or more
  - Optional (`?`) = zero or one
  - Character classes (`[a-z]`, `[0-9]`)
- Improve performance:
  - Convert NFA → DFA using **subset construction**
  - Implement **DFA minimization** (Hopcroft’s algorithm)- **Debugging**
  - Replace `unordered_set` with **bitsets** for faster state tracking
