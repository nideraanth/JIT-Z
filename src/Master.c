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

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "TokDef.h"
#include "ERRORS.h"

int g_argc;
char** g_argv;
char* code;

// slaves 
#include "Lexer.c"
#include "Parser.c"
#include "PreProc.c"
#include "Helpers.c"

#define MAX_ARGS 3
int main(int argc, char *argv[]) {
	/*
	Remember:
	when read_file() is called, we put the string contents into a char array called buffer,
	since we used 'code = read_file("file.jz")', read_file() puts the contents of buffer into
	the 'code' variable. When we call init_lexer and pass in the 'code' variable, it uses the
	'code' variable in a struct that has the contents of 'code' (which is the read file that 
	went from read_file's buffer to init_lexer that put it into a struct called 'l' or 
	whatever it is called below here.) because we used lexer l = init_lexer(code), we
	made a new struct named 'l' and initialized everything by copying 'code' (string of code)
	to l.source_text (or whatever the struct is named) and the ch and pos to 0.
	*/
	g_argc = argc;
	g_argv = argv;
	InitCompiler();
	
	// happy ending
	EndCompiler();
	return 0;
}