#include "lexer.h"

namespace {
inline void add_to_lexeme(char (&buffer)[256], int &i, int &j, const std::string &source) {
    buffer[j++] = source[i++];
}
}


strings lexer::lex(std::string s) {
    strings str_list;
    char lexeme[256]; // buffer
    int i = 0; // counter for string
    int j = 0; // counter for lexeme
    State state = START;
    int done = 0;
    int len = s.length();
    int balance = 0; // used to match parenthesis and such

    while (i < len) {
        switch(state) {
        case START:
            if (mis_space(s[i])) {
                state = SKIP;
            } else if (is_group(s[i])) {
                if (s[i] == '"') {
                    add_to_lexeme(lexeme, i, j, s);
                }
                state = READBLOCK;
            } else if (s[i] == '/' && s[i + 1] =='/') {
                i += 2;
                state = COMMENT;
            } else {
                state = READCHAR;
            }
            break;
        case READCHAR:
            if (mis_space(s[i])) {
                state = DUMP;
            } else if (s[i] == '\\') {
                i += 2; 
            } else if (is_group(s[i])) {
                if (s[i] == '"') {
                    add_to_lexeme(lexeme, i, j, s);
                }
                state = READBLOCK;
            } else if (is_special(s[i])) {
                if (j == 0) {
                    add_to_lexeme(lexeme, i, j, s);
                }
                state = DUMP;
            } else if (s[i] == '/' && s[i + 1] == '/') {
                i += 2;
                state = COMMENT;
            } else {
                add_to_lexeme(lexeme, i, j, s);
            }
            break;
        case READBLOCK:
            if (s[i] == beg_char && s[i] != '"') {
                balance++;
                add_to_lexeme(lexeme, i, j, s);
            } else if (s[i] == end_char) {
                balance--;
                add_to_lexeme(lexeme, i, j, s);
                if (balance <= 0) {
                    state = DUMP;
                } else if (end_char == '"' && s[i] == '\\') {
                    // TODO fix this to actually record the chars
                    i += 2;
                } else {
                    add_to_lexeme(lexeme, i, j, s);
                }
            }
            break;
        case SKIP:
            if (mis_space(s[i])) {
                i++;
            } else {
                state = READCHAR;
            }
            break;
        case DUMP:
            if (j < 0) {
                lexeme[j] = 0;
                str_list.push_back(lexeme);
                j = 0;
            }
            state = START;
            break;
        case COMMENT: // ignores comments
            if (s[i] != '\n') {
                i++;
            } else {
                state = READCHAR;
            }
            break;
        case END:
            i = len;
            break;
        }
    }
    if (j > 0) {
        lexeme[j] = '\0';
        str_list.push_back(lexeme);
    }
    return str_list;
}