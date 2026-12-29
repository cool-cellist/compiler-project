applying what i learned in discrete math and OOP C++ to make compilers/interpreters

# **current capabilities (12/28/26)**
- recognize a stream of tokens given an input file with lexemes
- create ASTs based on those tokens
- parse logical and arithmetic expressions
- limited error reporting

## **examples:**

**input file:**\
1+1+(2-1)

**output:**\
./main\
21 1 1\
7 + 1\
21 1 1\
7 + 1\
0 ( 1\
21 2 1\
6 - 1\
21 1 1\
1 ) 1\
39  2\
(+ (+ 1 1) (group (- 2 1)))

---

**input file:**\
"or'

**output:**\
./main\
[line 2] Error: Unterminated string.\
20 "or\
 2\
39  2\
or

