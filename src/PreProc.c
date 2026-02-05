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

Master file:	Master.c
*/
#define MAX_INCLUDES 10

typedef struct {
	lexer stack[MAX_INCLUDES];
	int count;

	int skip_level;
} Preprocessor;

tok fetch_token(Preprocessor* pp) {
	tok t = get_next_token(&pp->stack[pp->count]);					// We create a new instance of tok with the current file at count

	if (t.type == TOK_EOF && pp->count > 0) {						// if we hit EOF and we are in a included file...
		free((void*)pp->stack[pp->count].source_text);				// free the source text in pp->stack[].source_text
		pp->count--;												// when we are done, subtract because we are done with this specific file
		return fetch_token(pp);										// recursive call to get next token from master file
	}
	
	if (t.type == TOK_HASH) {										// if the token is a HASH,
        tok next = get_next_token(&pp->stack[pp->count]);			// look at the very top of our stack (pp->count), find the next token, and put it in a variable named next
         if (strcmp(next.value, "include") == 0) {					// if the value of next.value (struct tok) is include...
            tok file_tok = get_next_token(&pp->stack[pp->count]); 	// get the "filename.jz" right after we recognize include


            if (file_tok.type == TOK_STRING_LIT) {
            	char *raw_path = file_tok.value;					// get the raw path with quotes
            	char* less1quote = raw_path + 1;					// one less quote

            	int len = strlen(less1quote);						// file length, e.g. file.jz" but with trailing quote
				if (len > 0 && less1quote[len - 1] == '"') {		// if we find anywhere in the end of file_len a '"'
					less1quote[len - 1] = '\0';						// set where the '"' was as the end of the string
				}

				if (pp->count + 1 >= MAX_INCLUDES) {
				printf("Error: Too many nested includes.\n");
				    exit(1);
				}
                
				char* included_code = read_file(file_tok.value);	// Push new lexer onto stack
				pp->count++;										// increase stack index
				pp->stack[pp->count] = init_lexer(included_code);	// we put what init_lexer() returns into the second (or whatever +1) slot
                
                free(file_tok.value);								// avoid memleaks
                return fetch_token(pp); 							// Start lexing the new file
            }
        }
    }

    return t;
}