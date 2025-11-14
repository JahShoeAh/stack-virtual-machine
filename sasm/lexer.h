#ifndef LEXER_H
#define LEXER_H

#include <iostream>
#include <vector>

typedef uint8_t byte;
typedef std::vector<std::string> strings;

enum State : byte {
    START,
    READCHAR,
    READBLOCK,
    SKIP,
    DUMP,
    COMMENT,
    END
};

class lexer {
    bool mis_space(char c);
    bool is_special(char c);
    bool is_group(char c);
    char end_char, beg_char;
    public:
    strings lex (std::string s);
};
#endif