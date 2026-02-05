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

The JIT-Z helper functions;
*/


void InitCompiler(void) {
    printf("\n+=============================================================+");
	printf("\n| [JZC] Copyright (C) Ronald Nidera 2026 : GNU GPL v3 License |");
	printf("\n+=============================================================+");
	if (g_argc < 1) printf("\nUsage: ./JZC_C <file.jz>\n"), exit(1);

	code = read_file(g_argv[1]);															// put the file's contents into the buffer that read_file returns,
	lexer l = init_lexer(code);																	// we put the buffer into the source_text element of struct that is called 'l'
	printf("SIZE OF BUFFER: %zuB\n", strlen(l.source_text));									// we make sure the file contains something meaningful, or at least something
	
	tok t;																						// we create a new instance of the struct 'tok'
	printf("+==[ Lexer ]======================[ JZC Debugger ]======+\n");
	do {
		t = get_next_token(&l);																	// t = whatever TOKEN and VALUE get_next_token() returns
		printf("| Tok Type: %-3d '%-9s' | Token Value: %-12s |\n", t.type, tok_to_text(t), t.value);
		free(t.value);																			// we clear the value
	} while (t.type != TOK_EOF && t.type != TOK_ERROR);
	printf("+=======================================================+\n");
	printf("Line: %-8d\nCol:  %-8i\n", l.line, l.col - 1);
}

void EndCompiler(void) {
	printf("\n[JZC] Done Compiling\n");
	printf("[JZC] Press Enter To Free() ");
	getchar();
	free(code);
}