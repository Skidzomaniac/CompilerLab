%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Symbol table entry */
typedef struct STEntry {
    char *name;
    int first_line;
    struct STEntry *next;
} STEntry;

STEntry *sym_table = NULL;

FILE *token_file = NULL;
FILE *st_file = NULL;

int line_num = 1;
int error_found = 0;

/* Insert identifier into symbol table if not present */
void st_insert(const char *name) {
    STEntry *cur = sym_table;
    while (cur) {
        if (strcmp(cur->name, name) == 0) return;
        cur = cur->next;
    }
    STEntry *entry = (STEntry *)malloc(sizeof(STEntry));
    entry->name = strdup(name);
    entry->first_line = line_num;
    entry->next = sym_table;
    sym_table = entry;
}

void write_token(const char *type, const char *val) {
    fprintf(token_file, "Line %d: <%s, %s>\n", line_num, type, val);
}
%}

%option noyywrap

/* Definitions */
DIGIT           [0-9]
NONZERO         [1-9]
DIGIT_SEQ       {DIGIT}+
INT_CONST       {NONZERO}{DIGIT}*
FRAC_CONST1     {DIGIT_SEQ}?\.{DIGIT_SEQ}
FRAC_CONST2     {DIGIT_SEQ}\.
FLOAT_CONST     ({FRAC_CONST1}|{FRAC_CONST2})
ID_NONDIGIT     [a-zA-Z_]
IDENTIFIER      {ID_NONDIGIT}({ID_NONDIGIT}|{DIGIT})*
ESCAPE          (\\\'|\\\"|\\\?|\\\\|\\a|\\b|\\f|\\n|\\r|\\t|\\v)
C_CHAR          ([^'\\\n]|{ESCAPE})
S_CHAR          ([^"\\\n]|{ESCAPE})

%%

 /* -------- Keywords -------- */
"break"         { write_token("KEYWORD", "break"); }
"default"       { write_token("KEYWORD", "default"); }
"return"        { write_token("KEYWORD", "return"); }
"void"          { write_token("KEYWORD", "void"); }
"case"          { write_token("KEYWORD", "case"); }
"float"         { write_token("KEYWORD", "float"); }
"short"         { write_token("KEYWORD", "short"); }
"double"        { write_token("KEYWORD", "double"); }
"char"          { write_token("KEYWORD", "char"); }
"for"           { write_token("KEYWORD", "for"); }
"signed"        { write_token("KEYWORD", "signed"); }
"while"         { write_token("KEYWORD", "while"); }
"else"          { write_token("KEYWORD", "else"); }
"unsigned"      { write_token("KEYWORD", "unsigned"); }
"long"          { write_token("KEYWORD", "long"); }
"_Bool"         { write_token("KEYWORD", "_Bool"); }
"continue"      { write_token("KEYWORD", "continue"); }
"if"            { write_token("KEYWORD", "if"); }
"static"        { write_token("KEYWORD", "static"); }
"do"            { write_token("KEYWORD", "do"); }
"int"           { write_token("KEYWORD", "int"); }

 /* -------- Identifier -------- */
{IDENTIFIER}    {
    write_token("IDENTIFIER", yytext);
    st_insert(yytext);
}

 /* -------- Constants -------- */
{INT_CONST}     { write_token("INTEGER_CONSTANT", yytext); }

"0"             { write_token("INTEGER_CONSTANT", yytext); }

{FLOAT_CONST}   { write_token("FLOAT_CONSTANT", yytext); }

\'{C_CHAR}\'    { write_token("CHARACTER_CONSTANT", yytext); }

\'{C_CHAR}{2,}\' {
    fprintf(token_file, "Line %d: ERROR - Multi-character constant '%s'\n", line_num, yytext);
    fprintf(stderr, "Line %d: ERROR - Multi-character constant '%s'\n", line_num, yytext);
    error_found = 1;
}

 /* -------- String Literal -------- */
\"{S_CHAR}*\"   { write_token("STRING_LITERAL", yytext); }

 /* -------- Punctuators -------- */
"["             { write_token("PUNCTUATOR", "["); }
"]"             { write_token("PUNCTUATOR", "]"); }
"("             { write_token("PUNCTUATOR", "("); }
")"             { write_token("PUNCTUATOR", ")"); }
"{"             { write_token("PUNCTUATOR", "{"); }
"}"             { write_token("PUNCTUATOR", "}"); }
"."             { write_token("PUNCTUATOR", "."); }
"->"            { write_token("PUNCTUATOR", "->"); }
"++"            { write_token("PUNCTUATOR", "++"); }
"--"            { write_token("PUNCTUATOR", "--"); }
"&"             { write_token("PUNCTUATOR", "&"); }
"*"             { write_token("PUNCTUATOR", "*"); }
"+"             { write_token("PUNCTUATOR", "+"); }
"-"             { write_token("PUNCTUATOR", "-"); }
"~"             { write_token("PUNCTUATOR", "~"); }
"!"             { write_token("PUNCTUATOR", "!"); }
"/"             { write_token("PUNCTUATOR", "/"); }
"%"             { write_token("PUNCTUATOR", "%"); }
"<<"            { write_token("PUNCTUATOR", "<<"); }
">>"            { write_token("PUNCTUATOR", ">>"); }
"<"             { write_token("PUNCTUATOR", "<"); }
">"             { write_token("PUNCTUATOR", ">"); }
"<="            { write_token("PUNCTUATOR", "<="); }
">="            { write_token("PUNCTUATOR", ">="); }
"=="            { write_token("PUNCTUATOR", "=="); }
"!="            { write_token("PUNCTUATOR", "!="); }
"^"             { write_token("PUNCTUATOR", "^"); }
"|"             { write_token("PUNCTUATOR", "|"); }
"&&"            { write_token("PUNCTUATOR", "&&"); }
"||"            { write_token("PUNCTUATOR", "||"); }
"?"             { write_token("PUNCTUATOR", "?"); }
":"             { write_token("PUNCTUATOR", ":"); }
";"             { write_token("PUNCTUATOR", ";"); }
"..."           { write_token("PUNCTUATOR", "..."); }
"="             { write_token("PUNCTUATOR", "="); }
"*="            { write_token("PUNCTUATOR", "*="); }
"/="            { write_token("PUNCTUATOR", "/="); }
"%="            { write_token("PUNCTUATOR", "%="); }
"+="            { write_token("PUNCTUATOR", "+="); }
"-="            { write_token("PUNCTUATOR", "-="); }
"<<="           { write_token("PUNCTUATOR", "<<="); }
">>="           { write_token("PUNCTUATOR", ">>="); }
"&="            { write_token("PUNCTUATOR", "&="); }
"^="            { write_token("PUNCTUATOR", "^="); }
"|="            { write_token("PUNCTUATOR", "|="); }
","             { write_token("PUNCTUATOR", ","); }
"#"             { write_token("PUNCTUATOR", "#"); }

 /* -------- Comments -------- */
"/*"            {
    /* Multi-line comment: consume until */ 
    int c, prev = 0;
    while ((c = input()) != EOF) {
        if (c == '\n') line_num++;
        if (prev == '*' && c == '/') break;
        prev = c;
    }
    if (c == EOF) {
        fprintf(token_file, "Line %d: ERROR - Unterminated multi-line comment\n", line_num);
        fprintf(stderr, "Line %d: ERROR - Unterminated multi-line comment\n", line_num);
        error_found = 1;
    }
}

"//".*          { /* Single-line comment: consumed by .* up to newline, newline handled below */ }

 /* -------- Whitespace -------- */
\n              { line_num++; }
[ \t\r]+        { /* skip */ }

 /* -------- Unterminated string/char literals -------- */
\'[^'\n]*\n     {
    fprintf(token_file, "Line %d: ERROR - Unterminated character constant\n", line_num);
    fprintf(stderr, "Line %d: ERROR - Unterminated character constant\n", line_num);
    line_num++;
    error_found = 1;
}

\"[^"\n]*\n     {
    fprintf(token_file, "Line %d: ERROR - Unterminated string literal\n", line_num);
    fprintf(stderr, "Line %d: ERROR - Unterminated string literal\n", line_num);
    line_num++;
    error_found = 1;
}

 /* -------- Unknown characters -------- */
.               {
    fprintf(token_file, "Line %d: ERROR - Unknown character '%s'\n", line_num, yytext);
    fprintf(stderr, "Line %d: ERROR - Unknown character '%s'\n", line_num, yytext);
    error_found = 1;
}

%%

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (!input_file) {
        fprintf(stderr, "Error: Cannot open input file '%s'\n", argv[1]);
        return 1;
    }

    token_file = fopen("a3_230101119_token.txt", "w");
    if (!token_file) {
        fprintf(stderr, "Error: Cannot open token output file\n");
        fclose(input_file);
        return 1;
    }

    st_file = fopen("a3_230101119_st.txt", "w");
    if (!st_file) {
        fprintf(stderr, "Error: Cannot open symbol table output file\n");
        fclose(input_file);
        fclose(token_file);
        return 1;
    }

    yyin = input_file;
    yylex();

    /* Write symbol table */
    fprintf(st_file, "%-30s %s\n", "Identifier", "First Occurrence (Line)");
    fprintf(st_file, "%-30s %s\n", "----------", "----------------------");

    /* Collect entries into array for sorted output */
    int count = 0;
    STEntry *cur = sym_table;
    while (cur) { count++; cur = cur->next; }

    STEntry **arr = (STEntry **)malloc(count * sizeof(STEntry *));
    cur = sym_table;
    for (int i = 0; i < count; i++) { arr[i] = cur; cur = cur->next; }

    /* Sort by first occurrence line */
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (arr[i]->first_line > arr[j]->first_line) {
                STEntry *tmp = arr[i]; arr[i] = arr[j]; arr[j] = tmp;
            }
        }
    }

    for (int i = 0; i < count; i++) {
        fprintf(st_file, "%-30s %d\n", arr[i]->name, arr[i]->first_line);
    }

    free(arr);

    fclose(input_file);
    fclose(token_file);
    fclose(st_file);

    if (error_found) {
        fprintf(stderr, "Lexical analysis completed with errors.\n");
        return 1;
    }

    printf("Lexical analysis completed successfully.\n");
    printf("Tokens written to: a3_230101119_token.txt\n");
    printf("Symbol table written to: a3_230101119_st.txt\n");
    return 0;
}
