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


The JIT-Z Lexer;
Sorry if the comments are inconsistent, because I only used those to understand
what I wrote because of my bad memory.
*/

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
    {"U0",       TOK_U0},
    {"U8",       TOK_U8},
    {"U16",      TOK_U16},
    {"U32",      TOK_U32},
    {"U64",      TOK_U64},
    {"I8",       TOK_I8},
    {"I16",      TOK_I16},
    {"I32",      TOK_I32},
    {"I64",      TOK_I64},
    {"F32",      TOK_F32},
    {"F64",      TOK_F64},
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
		printf("[%i, read_file() of Lexer.c ] ERROR READING FILE '%s'. Maybe check path?\n", NO_FILE, path);	// if the file is not there, throw an error
		exit(1);
	}
	fseek(file, 0L, SEEK_END);
	size_t file_size = ftell(file);																// calculate the file size
	printf("\n[ read_file() of Lexer.c ]\nFILE: '%s'\nSIZE: %liB\n\n\n", path, file_size + 1);
	rewind(file);

	char* buffer = (char*)malloc(file_size + 1); 												// allocate memory for the string + room for a null terminator
	if (!buffer) {
		printf("[%i] NOT ENOUGH MEMORY!\n", ENOMEM);
		exit(1);
	}

	size_t bytes_read = fread(buffer, sizeof(char), file_size, file);							// know how many bytes we read 
	buffer[bytes_read] = '\0';																	// add a null terminator for the +1 to the buffer we addded earlier so we know where to stop/

	fclose(file);
	return buffer;
}

// make a function that uses the buffer that read_file() uses
lexer init_lexer(const char* source) {
	lexer l = {.source_text = source, .pos = 0, .ch = source[0], .line = 1, .col = 1};			// the source is the returned buffer from read_file, we start at position 0
	return l;																					// we return the values we just initialized
}

void advance(lexer* l) {
	l->pos++;
	l->ch = l->source_text[l->pos];

	if (l->source_text[l->pos] == '\n') {
		l->line++;
		l->col = 1;																				// if it is a newline, adjust accordingly
	} else {
		l->col++;
	}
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
	return TOK_ID;																			// if we found nothing, it is not a keyword
}

void jz_syntax_error(lexer* l, char *msg) {
	printf("[JZC] Syntax Error:\nAt line %i, col %i\nNote: %s", l->line, l->col, msg);
}

// remember that l->pos is the numerical coordinate for where we are in the file
tok get_next_token(lexer* l) {
	while (l->ch != '\0' && isspace(l->ch)) advance(l);
	if (l->ch == '\0') return (tok){TOK_EOF, NULL};											// we stop when if hit EOF

	if (l->ch == '0' && (peek(l) == 'x' || peek(l) == 'X')) {								// if it has a hexadecimal prefix
		int start_pos_hex = l->pos;

		advance(l);
		advance(l);
		while (isxdigit(l->ch)) advance(l);

		int length_hex = l->pos - start_pos_hex;
		char* value = malloc(length_hex + 1);
		memcpy(value, &l->source_text[start_pos_hex], length_hex);
		value[length_hex] = '\0';
		if (!value) {
			printf("[%i] ENOMEM during lexing", ENOMEM);
			exit(1);
		}
		return (tok){TOK_INT_LIT, value};
	}
		if (l->ch == '0' && (peek(l) == 'b' || peek(l) == 'B')) {							// if it has a binary prefix
		int start_pos_bin = l->pos;

		advance(l);
		advance(l);
		while (l->ch == '0' || l->ch == '1') advance(l);

		int length_bin = l->pos - start_pos_bin;
		char* value = malloc(length_bin + 1);
		memcpy(value, &l->source_text[start_pos_bin], length_bin);
		value[length_bin] = '\0';
		if (!value) {
			printf("[%i] ENOMEM during lexing", ENOMEM);
			exit(1);
		}
		return (tok){TOK_INT_LIT, value};
	}
		if (isdigit(l->ch)) {
    	int start_pos = l->pos;
    	int is_float = 0;

    	while (isdigit(l->ch) || l->ch == '.') {
    	    if (l->ch == '.') {
    	        if (is_float) break; // Already seen a dot, this is a second one (illegal)
    	        is_float = 1;
    	    }
    	  advance(l);
    	}

    	int length = l->pos - start_pos;
    	char* value = malloc(length + 1);
    	memcpy(value, &l->source_text[start_pos], length);
   		value[length] = '\0';

	    return (tok){is_float ? TOK_FLOAT_LIT : TOK_INT_LIT, value};
	}
	if (isalpha(l->ch) || l->ch == '_') {													// handle alpha
		int start_pos = l->pos;
		while (isalnum(l->ch) || l->ch == '_') advance(l);

		int length = l->pos - start_pos;
		char* value = malloc(length + 1);												// allocate empty space
		if (!value) {
			printf("[%i] ENOMEM during lexing, GENERIC ALPHA", ENOMEM);					// after we allocate and we check if it is nothing, we can tell  that we don't have enough memory
			exit(1);
		}

		memcpy(value, &l->source_text[start_pos], length);								// we copy the word from source_text to the value we just malloc()'d to
		value[length] = '\0';															// fill the end's extra space with a null terminator

		tok_type type = check_keyword(value);											// we create a new variable to hold the keyword, we put the keyword that check_keyword() returns when we check [value]
		if (type == TOK_ID) type = TOK_ID;												// fallback to identifier
		return (tok){type, value};
	}

	// handle punctuators tree
	char current = l->ch;
	switch (current) {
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
   		case '/': { 
    		advance(l);
    		if (l->ch == '/') {
    			while (l->ch != '\n' && l->ch != '\0') {
    				advance(l);
    			}
    			return get_next_token(l);
    		}
    		else if (l->ch == '*') {
    			advance(l);
    			while (!(l->ch == '*' && peek(l) == '/') && l->ch != '\0') {
    				advance(l);
    			}

    			advance(l);
    			advance(l);
    			return get_next_token(l);
    		}
    		else if (l->ch == '=') {
    			advance(l);
    			return (tok){TOK_SLASH_EQUAL, NULL};
    		}
    		else {
    			return (tok){TOK_SLASH, NULL};
    		}
   		}
   		case '\'': {
    		advance(l);																// ignore opening '
    		int start = l->pos;
    		if (l->ch == '\\') advance(l);											// support the actual character
    		advance(l); 

    		if (l->ch != '\'') {
    	    	jz_syntax_error(l, "Expected closing single quote for char literal.");
    	   		return (tok){TOK_ERROR, NULL};
    		}

    		int length = l->pos - start;
    		char* val = malloc(length + 1);
    		memcpy(val, &l->source_text[start], length);
    		val[length] = '\0';

    		advance(l);																// skip closing '
    		return (tok){TOK_CHAR_LIT, val};
    		}
    	case '#': advance(l); return(tok){TOK_HASH, NULL};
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
		case '<': {
    	advance(l); 
    	if (l->ch == '<') { // Potential << or <<=
    	    advance(l);
    	    if (l->ch == '=') {
    	        advance(l); return (tok){TOK_SHL_EQUAL, NULL};
    	    }
    	    return (tok){TOK_SHL, NULL};
    	} 
    	else if (l->ch == '=') {
    	    advance(l); return (tok){TOK_LESS_EQUAL, NULL};
    	}
    	return (tok){TOK_LESS, NULL};
    	}
 		case '>': {
    	advance(l); 
    	if (l->ch == '>') { // Potential >> or >>=
    	    advance(l);
    	    if (l->ch == '=') {
    	        advance(l); return (tok){TOK_SHR_EQUAL, NULL};
    	    }
    	    return (tok){TOK_SHR, NULL};
    	} 
    	else if (l->ch == '=') {
    	    advance(l); return (tok){TOK_GREATER_EQUAL, NULL};
    	}
    	return (tok){TOK_GREATER, NULL};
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
		case '"': {
			advance(l);
			int start = l->pos;

			while (l->ch != '"' && l->ch != '\0') {
				if (l->ch == '\\') advance(l);
				if (l->ch == '\n') l->line++;
				advance(l);
			}
			if (l->ch == '\0') {
				jz_syntax_error(l, "Unterminated string literal! Expected '\"' before EOF\n");
				return (tok){TOK_ERROR, NULL};
			}

			int length = l->pos - start;
			char *val = malloc(length + 1);
			memcpy(val, &l->source_text[start], length);
			val[length] = 0;

			advance(l);
			return (tok){TOK_STRING_LIT, val};
		}
		case ',': advance(l); return (tok){TOK_COMMA, NULL}; 
   		default: 
   			char illegal_char = l->ch;
   			printf("Illegal char '%c' at %i\n", illegal_char, l->pos); 
   			advance(l); return (tok){TOK_ILLEGAL, NULL};
		}
		return (tok){TOK_EOF, NULL};
}

char* tok_to_text(tok t) {
    // We switch on the enum type stored inside the tok struct
    switch (t.type) {
        case TOK_LPAREN:    return "(";
        case TOK_RPAREN:    return ")";
        case TOK_LBRACE:    return "{";
        case TOK_RBRACE:    return "}";
        case TOK_SEMICOLON: return ";";
        case TOK_PLUS:      return "+";
        case TOK_MINUS:     return "-";
        case TOK_STAR:      return "*";
        case TOK_SLASH:     return "/";
        case TOK_ASSIGN:    return "=";
        case TOK_BANG:      return "!";
        case TOK_LESS:      return "<";
        case TOK_GREATER:   return ">";
        case TOK_AMP:       return "&";
        case TOK_PIPE:      return "|";
        case TOK_HAT:       return "^";
        case TOK_PERCENT:   return "%";
        case TOK_HASH:      return "#";

        case TOK_U0:		return "TOK_U0";
        case TOK_U8:		return "TOK_U8";
        case TOK_U16:		return "TOK_U16";
        case TOK_U32:		return "TOK_U32";
        case TOK_U64:		return "TOK_U64";

        case TOK_I8:		return "TOK_I8";
        case TOK_I16:		return "TOK_I16";
        case TOK_I32:		return "TOK_I32";
        case TOK_I64:		return "TOK_I64";
        
        case TOK_RETURN:	return "RETURN";
        case TOK_ID:		return "TOK_ID";
        case TOK_FN:		return "TOK_FN";
        case TOK_INT_LIT: 	return "INT_LIT";
        case TOK_COMMA:		return "TOK_COMMA";
        case TOK_EOF:		return "EOF";
        
        // For complex tokens or literals, we return UNKNOWN or a placeholder
        // because they don't map to a single character.
        default:            return "UNKNOWN"; 
    }
}