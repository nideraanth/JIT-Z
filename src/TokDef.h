/*

Copyright (C) 2026 Ronald Nidera

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <https://www.gnu.org>.


The JIT-Z Lexer
*/

typedef enum {
    // Special
    TOK_EOF = 0,
    TOK_ERROR,
    TOK_NOTHING,
    TOK_ILLEGAL,

    // Literals
    TOK_INT_LIT,
    TOK_FLOAT_LIT,
    TOK_STRING_LIT,
    TOK_CHAR_LIT,

    // Generic
    TOK_ID, // anything that isn't a keyword
    TOK_COMMAND_START,
    TOK_COMMAND_END,

    // Delimiters
    TOK_DOL,
    TOK_DQUOTE,
    TOK_END_DQUOTE,

    // Punctuators
    TOK_LPAREN, TOK_RPAREN,
    TOK_LBRACE, TOK_RBRACE,
    TOK_LBRACKET, TOK_RBRACKET,
    TOK_SEMICOLON, TOK_COMMA,
    TOK_DOT, TOK_QUESTION,
    TOK_COLON, TOK_TILDE,

    // Operators
    TOK_PLUS, TOK_PLUS_PLUS, TOK_PLUS_EQUAL,
    TOK_MINUS, TOK_MINUS_MINUS, TOK_MINUS_EQUAL, TOK_ARROW,
    TOK_STAR, TOK_STAR_EQUAL,
    TOK_SLASH, TOK_SLASH_EQUAL,
    TOK_PERCENT, TOK_PERCENT_EQUAL,
    TOK_ASSIGN, TOK_EQUAL,
    TOK_BANG, TOK_NOT_EQUAL,
    TOK_LESS, TOK_LESS_EQUAL, TOK_SHL,
    TOK_GREATER, TOK_GREATER_EQUAL, TOK_SHR, TOK_SHR_EQUAL,
    TOK_SHL_EQUAL,
    TOK_AMP, TOK_AND,
    TOK_PIPE, TOK_OR,
    TOK_HAT,

    // JZ Keywords (C/HolyC/Rust Mashup)
    TOK_FN,       // Rust
    TOK_IF,       // Shared
    TOK_ELSE,     // Shared
    TOK_WHILE,    // Shared
    TOK_FOR,      // Shared
    TOK_RETURN,   // Shared
    TOK_STRUCT,   // Shared
    TOK_ENUM,     // Shared
    TOK_STATIC,   // Shared
    TOK_EXTERN,   // Shared
    TOK_VOLATILE, // Bare metal necessity
    
    // Primitive Types
    TOK_U0,       // HolyC style void
    TOK_U8, TOK_U16, TOK_U32, TOK_U64,
    TOK_I8, TOK_I16, TOK_I32, TOK_I64,
    TOK_F32, TOK_F64,
    TOK_BOOL,

    // Preprocessor
    TOK_HASH, TOK_INCLUDE,
} tok_type;


typedef struct {
    tok_type type;
    char* value;
} tok;