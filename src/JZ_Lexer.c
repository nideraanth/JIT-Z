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

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include <stdint.h>
#include <string.h>

#include "JZ_TOKDEF.h"
#define NO_FILE 0x0000003
#define ENOMEM  0x0000012

typedef struct {
    const char* name;
    tok_type type;
} Keyword;

// array of Keyword types
static const Keyword keywords[] = {
    {"fn",       TOK_FN},
    {"if",       TOK_IF},
    {"else",     TOK_ELSE},
    {"while",    TOK_WHILE},
    {"for",      TOK_FOR},
    {"return",   TOK_RETURN},
    {"struct",   TOK_STRUCT},
    {"enum",     TOK_ENUM},
    {"static",   TOK_STATIC},
    {"extern",   TOK_EXTERN},
    {"volatile", TOK_VOLATILE},
    {"u0",       TOK_U0},
    {"u8",       TOK_U8},
    {"u16",      TOK_U16},
    {"u32",      TOK_U32},
    {"u64",      TOK_U64},
    {"i8",       TOK_I8},
    {"i16",      TOK_I16},
    {"i32",      TOK_I32},
    {"i64",      TOK_I64},
    {"f32",      TOK_F32},
    {"f64",      TOK_F64},
    {"bool",     TOK_BOOL},
    {NULL,       TOK_ERROR} // Sentinel
};

typedef struct {
	const char* source_text;																	// the whole file
	int pos;																					// where are we?
	int ch;																						// what is here?

	// for debug
	int line;
	int col;
} lexer;

char* read_file(const char* path) {
	FILE* file = fopen(path, "r");
	if (!file) {
		fprintf(stderr, "[%i] ERROR READING FILE '%s'. Maybe check path?\n", NO_FILE, path);	// if the file is not there, throw an error
		exit(1);
	}
	fseek(file, 0L, SEEK_END);
	size_t file_size = ftell(file);																// calculate the file size
	printf("\nFILE: '%s'\nSIZE: %liB\n", path, file_size + 1);
	rewind(file);

	char* buffer = (char*)malloc(file_size + 1); 												// allocate memory for the string + room for a null terminator
	if (!buffer) {
		fprintf(stderr, "[%i] NOT ENOUGH MEMORY!\n", ENOMEM);
		exit(1);
	}

	size_t bytes_read = fread(buffer, sizeof(char), file_size, file);							// know how many bytes we read 
	buffer[bytes_read] = '\0';																	// add a null terminator for the +1 to the buffer we addded earlier so we know where to stop/

	fclose(file);
	return buffer;
}

// make a function that uses the buffer that read_file() uses
lexer init_lexer(const char* source) {
	lexer l = {.source_text = source, .pos = 0, .ch = source[0]};								// the source is the returned buffer from read_file, we start at position 0
	return l;																					// we return the values we just initialized
}

void advance(lexer* l) {
	l->pos++;
	if (l->source_text[l->pos] == '\0') l->ch = '\0';											// if source_text at pos is '\0', the current character is '\0'
	else l->ch = l->source_text[l->pos];														// if that does not meet the '\0', set the current character to whatevever was the index (pos) pointing to
}

// this is a peek function. this allows the compiler to recognize the difference between '=' and '=='
char peek(lexer* l) {
	if (l->source_text[l->pos] == '\0') return '\0';											// if the current character is the end of the string ('\0'), we return so we do not touch memory we do not own.
	return l->source_text[l->pos + 1];															// return the character at the next index
}

tok_type check_keyword(const char* word) {														// note that Keyword is the struct where u define a keyword's name and token, and keyword is the array of premade tokens and its names
	for (int i = 0; keywords[i].name != NULL; i++) {											// for every keyword's name, until it is empty, if the word the same as current keyword and if it matches, ret the type 
		if (strcmp(word, keywords[i].name) == 0) {
			return keywords[i].type;
		}
	}
	return TOK_NOTHING;																			// if we found nothing, it is not a keyword
}
// remember that l->pos is the numerical coordinate for where we are in the file
tok get_next_token(lexer* l) {

	// while we are not at the end of the file...
	while (l->ch != '\0') {
		while (isspace(l->ch)) advance(l);														// advance until we find something meaningful
		if (l->ch == '\0') return (tok){TOK_EOF, NULL};

		if (isdigit(l->ch)) {
			int start_pos = l->pos;
			while (isdigit(l->ch)) advance(l);

			int length = l->pos - start_pos;
			char* value = malloc(length + 1);
			if (!value) {
				printf("[%i] ENOMEM during lexing, TOK_INT_LIT", ENOMEM);
				exit(1);
			}
			memcpy(value, &l->source_text[start_pos], length);									// copy from where we started, with us measuring the size since where we started counting, and move it to [value].
			value[length] = '\0';

			return (tok){TOK_INT_LIT, value};													// return a integer literal token with the value of [value]
		}
		if (isalpha(l->ch) || l->ch == '_') {													// handle alphanumeric
			int start_pos = l->pos;
			while (isalnum(l->ch) || l->ch == '_') {
				advance(l);
			}

			int length = l->pos - start_pos;
			char* value = malloc(length + 1);												// allocate empty space
			if (!value) {
				printf("[%i] ENOMEM during lexing, GENERIC ALPHA", ENOMEM);					// after we allocate and we check if it is nothing, we can tell  that we don't have enough memory
				exit(1);
			}

			memcpy(value, &l->source_text[start_pos], length);								// we copy the word from source_text to the value we just malloc()'d to
			value[length] = '\0';															// fill the end's extra space with a null terminator

			tok_type type = check_keyword(value);											// we create a new variable to hold the keyword, we put the keyword that check_keyword() returns when we check [value]
			return (tok){type, value};
		}

		// handle punctuators tree
	switch (l->ch) {
   		case '(': advance(l); return (tok){TOK_LPAREN, NULL};
   		case ')': advance(l); return (tok){TOK_RPAREN, NULL};
   		case '{': advance(l); return (tok){TOK_LBRACE, NULL};
   		case '}': advance(l); return (tok){TOK_RBRACE, NULL};
   		case ';': advance(l); return (tok){TOK_SEMICOLON, NULL};

    	// math + assignment
    	case '+': advance(l); switch(l->ch) {
    	case '+': advance(l); return (tok){TOK_PLUS_PLUS, NULL};
    	case '=': advance(l); return (tok){TOK_PLUS_EQUAL, NULL};
    	default: return (tok){TOK_PLUS, NULL}; 
  		}
  		case '-': advance(l); switch(l->ch) {
    	case '-': advance(l); return (tok){TOK_MINUS_MINUS, NULL};
    	case '=': advance(l); return (tok){TOK_MINUS_EQUAL, NULL};
    	case '>': advance(l); return (tok){TOK_ARROW, NULL};
    	default:  return (tok){TOK_MINUS, NULL};
   		}
   		case '*': advance(l); switch(l->ch) {
    	case '=': advance(l); return (tok){TOK_STAR_EQUAL, NULL};
    	default: return (tok){TOK_STAR, NULL};
 		}
   		case '/': advance(l); switch(l->ch) {
    	case '=': advance(l); return (tok){TOK_SLASH_EQUAL, NULL};
    	default: return (tok){TOK_SLASH, NULL};
   		}
  		case '%': advance(l); switch(l->ch) {
    	case '=': advance(l); return (tok){TOK_PERCENT_EQUAL, NULL};
    	default: return (tok){TOK_PERCENT, NULL};
   		}
   		// comparison & logic
  		case '=': advance(l); switch(l->ch) {
    	case '=': advance(l); return (tok){TOK_EQUAL, NULL};
    	default: return (tok){TOK_ASSIGN, NULL};
   		}
   		case '!': advance(l); switch(l->ch) {
    	case '=': advance(l); return (tok){TOK_NOT_EQUAL, NULL};
    	default: return (tok){TOK_BANG, NULL};
   		}
 		case '<': advance(l); switch(l->ch) {
    	case '=': advance(l); return (tok){TOK_LESS_EQUAL, NULL};
    	case '<': advance(l); return (tok){TOK_SHL, NULL};
    	default: return (tok){TOK_LESS, NULL};
  		}
 		case '>': advance(l); switch(l->ch) {
    	case '=': advance(l); return (tok){TOK_GREATER_EQUAL, NULL};
    	case '>': advance(l); return (tok){TOK_SHR, NULL};
    	default: return (tok){TOK_GREATER, NULL};
  		}
   		case '&': advance(l); switch(l->ch) {
    	case '&': advance(l); return (tok){TOK_AND, NULL};
    	default: return (tok){TOK_AMP, NULL};
   		}
  		case '|': advance(l); switch(l->ch) {
    	case '|': advance(l); return (tok){TOK_OR, NULL};
    	default: return (tok){TOK_PIPE, NULL};
   		}
   		case '^': advance(l); return (tok){TOK_HAT, NULL};
   		default: 
   		char illegal_char = l->ch;
   		printf("illegal char '%c' at %i\n", illegal_char, l->pos); 
   		advance(l); return (tok){TOK_ILLEGAL, NULL};
		}
	}
	return (tok){TOK_EOF, NULL};
}
int main() {
	/*
	Remember:
	when read_file() is called, we put the string contents into a char array called buffer,
	since we used 'code = read_file("file.jz")', read_file() puts the contents of buffer into the 'code' variable.
	when we call init_lexer and pass in the 'code' variable, it uses the 'code' variable in a struct that has the contents of 'code' (which is the read file that went from read_file's buffer to init_lexer that put
	it into a struct called 'l' or whatever it is called below here.)
	because we used lexer l = init_lexer(code), we made a new struct named 'l' and initialized everything by copying 'code' (string of code) to l.source_text (or whatever the struct is named) and the ch and pos to 0 
	*/
	char* code = read_file("sample.jz");														// put the file's contents into the buffer that read_file returns,
	lexer l = init_lexer(code);																	// we put the buffer into the source_text element of struct that is called 'l'
	printf("SIZE OF BUFFER: %zuB\n", strlen(l.source_text));									// we make sure the file contains something meaningful, or at least something
	
	// main loop
	tok t;																						// we create a new instance of the struct 'tok'
	do {
		t = get_next_token(&l);																	// t = whatever TOKEN and VALUE get_next_token() returns
		printf("token type: %d, token value = %s\n", t.type, t.value);
		free(t.value);																			// we clear the value
	} while (t.type != TOK_EOF && t.type != TOK_ERROR);
	
	// happy ending
	printf("\nDone Compiling\n");
	printf("Press Enter To Free()");
	getchar();
	free(code);
	return 0;
}