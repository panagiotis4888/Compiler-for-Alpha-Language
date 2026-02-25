#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "SymTable.h"


//page 15-frod
typedef enum expr_t{
    var_e,
    tableitem_e,
    
    programfunc_e,
    libraryfunc_e,

    arithexpr_e,
    boolexpr_e,
    assignexpr_e,

    constnum_e,
    constbool_e,
    conststring_e,
    newtable_e,
    
    nil_e,
}expr_t;


typedef struct indexList{
    struct expr* exprecion1;
    struct expr* exprecion2;  
    struct indexList *next;
}indexList;


typedef struct forprefix{
    int test;
    int enter;
}forprefix;

typedef struct stack1{
    int num;
    struct stack1* next;
}stack1;

extern stack1 * SCOPE_OFFSET_STACK; /* head tis stoivas */

extern stack1 * LOOP_COUNTER_STACK; /* head tis stoivas */


void push_loopstack(int counter);
int pop_loopstack();


typedef struct expr{
    expr_t              type;
    SymbolTableEntry*             sym;
    struct expr*               index;
    double              numConst;

    char*               strConst;
    unsigned char       boolConst;
    struct expr*               next;   
}expr;


//28 29/4
struct call {
    expr* elist;
    unsigned char method;
    char* name;

};

typedef struct stmt_t {
    int breakList, contList;
}stmt_t;


typedef enum iopcode{
    assign,     add,        sub,
    mul,        diiv,        mod,
    uminus,     and,        or,
    not,        if_eq,      if_noteq,
    if_lesseq,  if_greatereq, if_less,
    if_greater,     call,     param,
    ret,        getretval,      funcstart,
    funcend,        tablecreate,
    tablegetelem,    tablesetelem, jump
}iopcode;

typedef struct quad{
    iopcode             op;
    expr*               result;
    expr*               arg1;
    expr*               arg2;
    unsigned            label;
    unsigned            line;
    unsigned            taddress;
}quad;


#define             EXPAND_SIZE 1024
#define             CURR_SIZE   (total*sizeof(quad))
#define             NEW_SIZE    (EXPAND_SIZE*sizeof(quad)+CURR_SIZE)//End of 15m

expr* emit_iftableitem(expr*e);

scopespace_t currscopespace(void);


extern unsigned programVarOffset;
extern unsigned functionLocalOffset;
extern unsigned formalArgOffset;
extern unsigned scopeSpaceCounter;


expr* lvalue_expr(SymbolTableEntry* sym);
// 38
void expand(void);

void emit(
    iopcode op,
    expr* arg1,
    expr* arg2,
    expr* result,
    unsigned label,
    unsigned line);


scopespace_t currscopespace(void);

unsigned currscopeoffset(void);

void inccurrscopeoffset(void);

void enterscopespace(void);

void exitscopespace(void);

expr* emit_iftableitem(expr* e);
void print_the_quads(void);

//char *exprToString(expr* e);
//char* iopcodeToString(iopcode op);

extern int tempcounter;
char* newtempname(void);
void resettemp(void);
SymbolTableEntry* newtemp(void);

expr* newexpr(expr_t t);
expr* newexpr_conststring (char* s);
expr* newexpr_constbool (unsigned char b);

expr* newexpr_constnum(double i);
void check_arith (expr* e, const char* context);
expr* make_call (expr* lv, expr* reversed_elist);



expr* member_item(expr *lvalue,char * name);
unsigned nextquadlabel(void);
void patchlabel (unsigned quadNo,unsigned label);
void restorecurrscopeoffset(unsigned n);
void resetfunctionlocalsoffset(void);
void resetformalargsoffset(void);



//struct expr* get_last(struct expr* elist);	
struct expr* get_first(struct expr* elist);

int pop();
bool isEmpty();
void push_scopeoffstack();
unsigned int istempname (char* s);
unsigned int istempexpr (expr* e);
indexList* createNode(expr* e1, expr* e2);

indexList* insert_indexlist(indexList* node, indexList* lista );


stmt_t* make_stmt (stmt_t* s);

int newlist (int i);
int mergelist (int l1, int l2);
void patchlist (int list, int label);

//33-frod break:     break;  
/*{ $break.breaklist = newlist(nextquad()); emit(jump, _); } 
continue:           continue;  
{ $ continue.contlist = newlist(nextquad()); emit(jump, _); } 
stmts:           stmt { $stmts = $stmt; } 
stmts:           stmts1 stmt  
{  
$stmts.breaklist = merge($stmts1.breaklist, $stmt.breaklist); 
$stmts. contlist  = merge($stmts1. contlist, $stmt. contlist);  
} */

//end33



//45-9sto 9

extern unsigned int        currQuad;
