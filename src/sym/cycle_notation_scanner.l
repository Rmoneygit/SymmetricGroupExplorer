/*
    Author: Ryan Patrick
    Timestamp: 02-Sep-2025
    Purpose: Flex reads this file to generate a cycle notation scanner
 */

%option noyywrap
%option nodefault

%{
#include <cstdlib>
#include <sstream>
#include <stdexcept>
#include "generated/cycle_notation_parser.generated.hpp"
#include "sym/cycle_notation_parser.hpp"
%}

%%
"(" |
")"			{ return yytext[0]; }
[0-9]+		{ yylval.i = atoi(yytext); return NUMBER; }
[ \t]		{ /* Ignore whitespace */}
.			{ 
                std::ostringstream oss;
                oss << "Invalid character: \'" << *yytext << "\'.";
                throw std::exception(oss.str().c_str()); 
            }
%%
