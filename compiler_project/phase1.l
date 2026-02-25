%{
#include <stdio.h>
#include <stdlib.h>
#include "phase2.h"

int nest = 0;
char *buffer1;
int count;
int numToken=0;

struct alpha_token_t {
  unsigned int     numline;
  unsigned int     numToken;
  char          *content;
  char          *type;
  struct alpha_token_t *alpha_yylex;
  struct alpha_token_t * next;

};

struct alpha_token_t * head=NULL;
struct alpha_token_t * tmp=NULL;

void insert_token(char* yytext, char*type );


%}

ID [a-zA-Z][a-zA-Z0-9_]*
INTEGER [0-9]+[0-9]*
REAL [0-9]*\.[0-9](e|E)?[0-9]*
NEWLINE \n
SPACE [\r \t\v]
STRING \"
COMMENT1 "//".*


%x COMMENT2 INCLUDE

%option noyywrap
%option yylineno
%option outfile = "phase1.c"


%%


"if"        { /*printf("KEYWORD: if\n");insert_token( yytext ,"KEYWORD");*/return IF;}
"else"      { //printf("KEYWORD: else\n");
                insert_token( yytext ,"KEYWORD"); return ELSE;}
"while"     { //printf("KEYWORD: while\n");
                insert_token( yytext ,"KEYWORD");return WHILE;}
"for"       { //printf("KEYWORD: for\n");
                insert_token( yytext ,"KEYWORD");return FOR;}
"function"  { //printf("KEYWORD: function\n");
                insert_token( yytext ,"KEYWORD");return FUNCTION;}
"return"    { //printf("KEYWORD: return\n");
                insert_token( yytext ,"KEYWORD");return RETURN;}
"break"     { //printf("KEYWORD: break\n");
                insert_token( yytext ,"KEYWORD");return BREAK;}
"continue"  { //printf("KEYWORD: continue\n");
                insert_token( yytext ,"KEYWORD");return CONTINUE;}
"and"       { //printf("KEYWORD: and\n");
                insert_token( yytext ,"KEYWORD");return AND;}
"not"       { //printf("KEYWORD: not\n");
                insert_token( yytext ,"KEYWORD");return NOT;}
"or"        { //printf("KEYWORD: or\n");
                insert_token( yytext ,"KEYWORD");return OR;}
"local"     { //printf("KEYWORD: local\n");
                insert_token( yytext ,"KEYWORD");return LOCAL;}
"true"      { //printf("KEYWORD: true\n");
                insert_token( yytext ,"KEYWORD");return TRUE;}
"false"     { //printf("KEYWORD: false\n");
                insert_token( yytext ,"KEYWORD");return FALSE;}
"nil"      { //printf("KEYWORD: nill\n");
                insert_token( yytext ,"KEYWORD");return NIL;}

"=="        { //printf("OPERATOR: ==\n");
                insert_token( yytext ,"OPERATOR");return OPERATOR_EQ ;}
"!="        { //printf("OPERATOR: !=\n");
                insert_token( yytext ,"OPERATOR");return OPERATOR_NEQ;}
"<="        {// printf("OPERATOR: <=\n");
                insert_token( yytext ,"OPERATOR");return OPERATOR_LEQ;}
">="        {// printf("OPERATOR: >=\n");
                insert_token( yytext ,"OPERATOR");return OPERATOR_GEQ;}
"="         {// printf("OPERATOR: =\n");
                insert_token( yytext ,"OPERATOR");return OPERATOR_AS;}
"++"        { //printf("OPERATOR: ++\n");
                insert_token( yytext ,"OPERATOR");return OPERATOR_PP;}
"+"         { //printf("OPERATOR: +\n");
                insert_token( yytext ,"OPERATOR");return OPERATOR_P;}
"--"        { //printf("OPERATOR: --\n");
                insert_token( yytext ,"OPERATOR");return OPERATOR_SS;}
"-"         { //printf("OPERATOR: -\n");
                insert_token( yytext ,"OPERATOR");return OPERATOR_S;}
"<"         { //printf("OPERATOR: <\n");
                insert_token( yytext ,"OPERATOR");return OPERATOR_L;}
">"         { //printf("OPERATOR: >\n");
                insert_token( yytext ,"OPERATOR");return OPERATOR_G;}
"*"         { //printf("OPERATOR: *\n");
                insert_token( yytext ,"OPERATOR");return OPERATOR_M;}
"%"         { //printf("OPERATOR: %% \n");
                insert_token( yytext ,"OPERATOR");return OPERATOR_MOD;}
"/"         { //printf("OPERATOR: / \n");
                insert_token( yytext ,"OPERATOR");return OPERATOR_DIV;}

"{"         {//printf("SYMBOL: {\n");
                insert_token( yytext,"PUNCTUATION" );return PUNCTUATION_O_CB;}
"}"         {//printf("SYMBOL: }\n");
                insert_token( yytext,"PUNCTUATION" );return PUNCTUATION_C_CB;}
"("         {//printf("SYMBOL: (\n");
                insert_token( yytext,"PUNCTUATION" );return PUNCTUATION_O_P;}
")"         {//printf("SYMBOL: )\n");
                insert_token( yytext,"PUNCTUATION" );return PUNCTUATION_C_P;}
"["         {//printf("SYMBOL: [\n");
                insert_token( yytext,"PUNCTUATION" );return PUNCTUATION_O_SB;}
"]"         {//printf("SYMBOL: ]\n");
                    insert_token( yytext,"PUNCTUATION" );return PUNCTUATION_C_SB;}
";"         {//printf("SYMBOL: ;\n");
                insert_token( yytext,"PUNCTUATION" );return PUNCTUATION_S;}
","         {//printf("SYMBOL: ,\n");
                insert_token( yytext,"PUNCTUATION" );return PUNCTUATION_CM;}
"::"         {//printf("SYMBOL: ::\n");
                insert_token( yytext,"PUNCTUATION" );return PUNCTUATION_D_C;}
":"         {//printf("SYMBOL: :\n");
                insert_token( yytext,"PUNCTUATION" );return PUNCTUATION_C;}
".."        {//printf("SYMBOL: ..\n");
                insert_token( yytext,"PUNCTUATION" );return PUNCTUATION_D_D;}
"."         {//printf("SYMBOL: .\n");
                insert_token( yytext,"PUNCTUATION" );return PUNCTUATION_D;}



{ID}        { yylval.stringValue = strdup(yytext); /*printf("IDENTIFIER: %s\n", yytext);*/insert_token(yytext,"ID" );return ID; }
{INTEGER}  { yylval.intValue = atoi(yytext);/*printf("INTEGER: %s\n", yytext);*/ insert_token(yytext,"INTCONST" ); return INTEGER;}
{REAL}      { yylval.realValue = atof(yytext);/*printf("REAL: %s\n", yytext);*/insert_token(yytext, "REALCONST" ); return REAL;}
{STRING}    {          
                        int c;
                        int size = 1;
                        char *buffer = malloc(sizeof(char)*size);//fix realloc malloc
                        int cnt=0;
                        
                        if (!buffer) { 
                            printf("error!!!\n");
                            return -1;
                        }   
                        while ((c = input()) != EOF && c!=0) {
                            if (cnt >= size) { 
                                size *= 2;
                                buffer = realloc(buffer, size * sizeof(char));
                                if (!buffer) {
                                    printf("fail to reallocate buffer!\n");
                                    return -1;
                                }
                            }
                            if (c == '"') { // End of string literal
                                buffer[cnt++]='\0';
                                break;
                            } else if (c == '\\') { // Escape sequences
                                c = input();
                                

                                if (c == '\\') {
                                    buffer[cnt++]='\\';
                                } else if (c == 'n') {
                                    buffer[cnt++]='\n';
                                } else if (c == 't') {
                                    buffer[cnt++]='\t';
                                } else if (c == '"') {
                                    buffer[cnt++]='"';
                                } else {
                                    buffer[cnt++]='\\';
                                    if (cnt >= size) { 
                                        size *= 2;
                                        buffer = realloc(buffer, size * sizeof(char));
                                        if (!buffer) {
                                            printf("fail to reallocate buffer!\n");
                                            return -1;
                                        }
                                    }
                                    buffer[cnt++]=c;    
                                    printf("\nWARNING: unknown escape \\%c\n", c); // Unknown escape sequence
                                }
                            } else {

                                buffer[cnt++]=c;
                                
                            }

                        }

                        //printf("c == %d\n", c);
                        //detect error
                        if(c==EOF || c==0){
                            buffer[cnt++]='\0';
                            printf("\n ERROR %s not a valid string\n", buffer);
                            return 0;
                        }else{
                            yytext=strdup(buffer);
                            //printf("recognized string %s\n", yytext);
                        }
                        insert_token(yytext, "STRING" );
                        yylval.stringValue=strdup(yytext);
                        return STRING;
                    }


{COMMENT1}  { /*printf("COMMENT1: %s\n", yytext); insert_token("LINE COMMENT", "COMMENT" );*/ }

"/"+"*" {
    nest = 1;
    int size = 1;
    char *buffer1 = (char*)malloc(sizeof(char)*1);
    int count=0;

    BEGIN(COMMENT2);
}

<COMMENT2>{
    "/"+"*"  {/* ena i perissotera / kai ena asteri */
         nest++;
         //printf("\nnew comment:"); 
    }
    "*"+"/" {/*ena i perissotera * kai ena / */
         nest--;
         if (nest == 0) {
            insert_token("BLOCK COMMENT", "COMMENT" );
            //printf("Comment\n");
            BEGIN(INITIAL);
         } else {
            insert_token("BLOCK NESTED COMMENT", "COMMENT" );
            //printf("\tNested comment\n");
         }

    }
    <<EOF>> { 
        printf("\nERROR not a valid block comment\n");
        return 0;
    }
    [^*/\n]+ { 
        
        //printf("RULE 1 - [%s]\n", yytext);
    } 
    [*/] { 
        //printf("RULE 2 - [%s]\n", yytext);
        
    }
    \n { 
    }
   
}


{SPACE}     {   ;}

{NEWLINE}   {}
.           { printf("UNKNOWN: %s\n", yytext); }


<<EOF>>     {  return 0; }
%%
void insert_token(char* yytext, char *type){
    if(head==NULL){ 
        struct alpha_token_t * new;
        new= malloc(sizeof(struct alpha_token_t)); 
        new->content = strdup(yytext);
        new->type = strdup(type);
        new->next=NULL; 
        head = new;
        tmp =new;
    }else{
        struct alpha_token_t* new; 
        new= malloc(sizeof(struct alpha_token_t));
        new->content = strdup(yytext);
        new->type = strdup(type); 
        new->next=NULL;

        tmp->next = new;
        tmp=tmp->next;
    }
    tmp->numline=yylineno;
    tmp->numToken=++numToken;
}

/*
int main(int argc, char** argv) {
    
    if (argc>1){
        if (!(yyin= fopen(argv[1],"r") )){
            fprintf(stderr, "Cannot read file: %s\n", argv[1]);
            return 1;
        }
    }
    else
        yyin= stdin;

    
    if (argc > 2) {  
        if (!(yyout = fopen(argv[2], "w"))) {
            fprintf(stderr, "Cannot write to file: %s\n", argv[2]);
            return 1;
        }
    } else {
        yyout = stdout;  
    }
    yylex();

    printf("\n\n\n\n----------------------------------\n\n");   

    struct alpha_token_t *current = head;
        while (current) {
            if(strcmp("STRING",current->type)==0){
                printf("%d\t%d\t\"%s\"\t%s\n", current->numline, current->numToken,current->content, current->type);
            }else{
                printf("%d\t%d\t%s\t%s\n", current->numline, current->numToken,current->content, current->type);
            }
            current = current->next;
        }

    return 0;
}
*/