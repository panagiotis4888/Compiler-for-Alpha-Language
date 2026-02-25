#include "phase4.h"
#include <assert.h>



#define AVM_STACKENV_SIZE 4

#define AVM_STACKSIZE 4096
#define AVM_WIPEOUT(m) memset(&(m),0, sizeof(m))
#define AVM_TABLE_HASHSIZE 211

#define AVM_MAX_INSTRUCTIONS  (unsigned)jump_v


enum avm_memcell_t{
    number_m=0,
    string_m=1,
    bool_m=2,
    table_m=3,
    userfunc_m=4,
    libfunc_m=5,
    nil_m=6,
    undef_m=7
};

struct avm_table;
struct avm_memcell{
    enum avm_memcell_t type;
    union {
        double numVal;
        char* strVal;
        unsigned char boolVal;
        struct avm_table* tableVal;
        unsigned funcVal;
        char* libfuncVal;
    }data;
};

typedef struct avm_table avm_table;


typedef struct avm_memcell avm_memcell;


struct avm_memcell stack[AVM_STACKSIZE];

static void avm_initstack(void);


struct avm_table_bucket{
    struct avm_memcell key;
    struct avm_memcell value;
    struct avm_table_bucket* next;
};

struct avm_table{
    unsigned refCounter;
    struct avm_table_bucket* strIndexed[AVM_TABLE_HASHSIZE];
    struct avm_table_bucket* numIndexed[AVM_TABLE_HASHSIZE];
    unsigned total;
};




struct avm_table* avm_tablenew(void);

void avm_tabledestroy(avm_table* t);

void avm_tableincrefcounter(avm_table* t);
void avm_tabledecrefcounter(avm_table* t);
void avm_tablebucketsinit(struct avm_table_bucket** p);

void avm_memcellclear(avm_memcell*m);
void avm_tablebucketsdestroy(struct avm_table_bucket **p);
typedef void (*memclear_func_t)(avm_memcell*);

void memclear_string(avm_memcell* m);
void memclear_table(avm_memcell* m);


memclear_func_t memclearFuncs[] = {
    0,                /* number   */
    memclear_string,
    0,                /* bool     */
    memclear_table, 
    0,                /* userfunc */
    0,                /* libfunc  */
    0,                /* nil      */
    0                 /* undef    */
};
avm_memcell* avm_translate_operand(struct vmarg* arg, struct avm_memcell* reg);

unsigned totalActuals = 0;
#define AVM_NUMACTUALS_OFFSET    +4
#define AVM_SAVEDPC_OFFSET       +3
#define AVM_SAVEDTOP_OFFSET      +2
#define AVM_SAVEDTOPSP_OFFSET    +1

struct userfunc* avm_getfuncinfo (unsigned address);

typedef double (*arithmetic_func_t)(double x , double y);

double add_impl (double x, double y);
double sub_impl (double x, double y);
double mul_impl(double x, double y);
double div_impl(double x, double y);
double mod_impl(double x, double y);


arithmetic_func_t arithmeticFuncs[] = {
    add_impl,
    sub_impl,
    mul_impl,
    div_impl,
    mod_impl
};

#define AVM_ENDING_PC codeSize

typedef struct instruction instruction;

void avm_assign(avm_memcell* lv, avm_memcell* rv) ;


typedef void (*execute_func_t)(struct instruction*);


void  execute_assign(struct instruction*);

 void execute_uminus (struct instruction*);//

 void execute_and (struct instruction*);//
 void execute_or (struct instruction*);//
 void execute_not (struct instruction*);//

 void execute_jeq (struct instruction*);
 void execute_jne (struct instruction*);//
 void execute_jle (struct instruction*);//
 void execute_jge (struct instruction*);//
 void execute_jlt (struct instruction*);//
 void execute_jgt (struct instruction*);//

 void execute_call (struct instruction*);
 void execute_pusharg (struct instruction*);
 void execute_funcenter (struct instruction*);
 void execute_funcexit (struct instruction*);

 void execute_newtable (struct instruction*);
 void execute_tablegetelem (struct instruction*);
 void execute_tablesetelem (struct instruction*);
 void execute_nop (struct instruction*);//

void execute_arithmetic (struct instruction* instr) ;

/*
#define execute_add execute_arithmetic
#define execute_sub execute_arithmetic
#define execute_mul execute_arithmetic
#define execute_div execute_arithmetic
#define execute_mod execute_arithmetic
*/


void execute_call(instruction* instr);
void execute_jump(instruction* instr);

execute_func_t executeFuncs[]={
	execute_assign,
	execute_arithmetic,
	execute_arithmetic,
	execute_arithmetic,
	execute_arithmetic,
    execute_arithmetic,
	execute_uminus,
	execute_and,
	execute_or,
	execute_not,
	execute_jeq,
	execute_jne,
	execute_jle,
	execute_jge,
	execute_jlt,
	execute_jgt,
	execute_call,
	execute_pusharg,
	execute_funcenter,
	execute_funcexit,
	execute_newtable,
	execute_tablegetelem,
	execute_tablesetelem,
	execute_nop,
    execute_jump
};

//orizoume to N na einai oso to AVM_STACKSIZE dld 4096
#define N AVM_STACKSIZE
char* typeStrings[] = {
    "number",
    "string",
    "bool",
    "table",
    "userfunc",
    "libfunc",
    "nil",
    "undef"
};
char* avm_tostring(avm_memcell* m);


typedef char* (*tostring_func_t)(avm_memcell*);
 char* number_tostring(avm_memcell*);
 char* string_tostring(avm_memcell*);
 char* bool_tostring(avm_memcell*);
 char* table_tostring(avm_memcell*);
 char* userfunc_tostring(avm_memcell*);
 char* libfunc_tostring(avm_memcell*);
 char* nil_tostring(avm_memcell*);
 char* undef_tostring(avm_memcell*);
 
tostring_func_t tostringFuncs[] = {
    number_tostring,
    string_tostring,
    bool_tostring,
    table_tostring,
    userfunc_tostring,
    libfunc_tostring,
    nil_tostring,
    undef_tostring
};

unsigned avm_get_envvalue (unsigned i);

#define avm_error printf

typedef unsigned char (*tobool_func_t)(struct avm_memcell*);

unsigned char number_tobool(struct avm_memcell* m);

unsigned char string_tobool(struct avm_memcell* m) ;

unsigned char bool_tobool(struct avm_memcell* m);

unsigned char table_tobool(struct avm_memcell* m);

unsigned char userfunc_tobool(struct avm_memcell* m) ;

unsigned char libfunc_tobool(struct avm_memcell* m) ;

unsigned char nil_tobool(struct avm_memcell* m) ;

unsigned char undef_tobool(struct avm_memcell* m) ;

tobool_func_t toboolFuncs[] = {
    number_tobool,
    string_tobool,
    bool_tobool,
    table_tobool,
    userfunc_tobool,
    libfunc_tobool,
    nil_tobool,
    undef_tobool
};


typedef void (*library_func_t)(void);
library_func_t avm_getlibraryfunc(char* id);

struct avm_memcell* avm_getactual(unsigned i);
unsigned avm_totalactuals();
void avm_callsaveenvironment(void);
void avm_push_envvalue(unsigned val);
void avm_calllibfunc(char* id) ;
void avm_call_functor(avm_table* t);
void avm_push_table_arg(struct avm_table* t);


void avm_registerlibfunc (char* id,library_func_t addr);
