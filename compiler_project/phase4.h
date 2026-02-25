#include "phase3_1.h"



extern quad*               quads;
struct incomplete_jump {
    unsigned instrNo;
    unsigned   iaddress;
    struct incomplete_jump*  next;
};



struct func{
    iopcode             op;
    expr*               result;
    expr*               arg1;
    expr*               arg2;
    int id;
    unsigned            label;
    unsigned            line;
    unsigned            taddress;
    unsigned totallocals;
};




/*struct func{
    iopcode             op;
    struct vmarg        result;
    struct vmarg        arg1;
    struct vmarg        arg2;
    int id;
    unsigned            label;
    unsigned            line;
    unsigned            taddress;
    unsigned totallocals;
};

struct func{
     Function *funcVal;
    unsigned taddress;
    int totalLocals;
    enum SymbolType type;
};*/

enum vmarg_t{
    label_a = 0,
    global_a = 1,
    local_a = 3,
    formal_a = 2,
    number_a = 4,
    string_a = 5,
    bool_a = 6,
    nil_a = 7,
    userfunc_a = 8,
    libfunc_a = 9,
    retval_a = 10
};

struct vmarg{
    enum vmarg_t        type;
    unsigned            val;
    unsigned            valid;
    char * name;
};

enum vmopcode{
    assign_v,   add_v,      sub_v,
    mul_v,      div_v,      mod_v, 
    uminus_v,   and_v,      or_v,
    not_v,      jeq_v,      jne_v,
    jle_v,      jge_v,      jlt_v,
    jgt_v,      call_v,     pusharg_v, 
    funcenter_v,funcexit_v, newtable_v,
    tablegetelem_v, tablesetelem_v, nop_v, jump_v
};

//ta evala twra 
#define             EXPAND_SIZE_IN 1024
#define             CURR_SIZE_IN   (total_instr*sizeof(struct instruction))
#define             NEW_SIZE_IN    (EXPAND_SIZE_IN*sizeof(struct instruction)+CURR_SIZE_IN)//End of 15m



struct instruction{
    enum vmopcode       opcode;
    struct vmarg        result;
    struct vmarg        arg1;
    struct vmarg        arg2;
    unsigned            srcLine;
};

struct userfunc{
    unsigned    address;
    unsigned    localSize;
    char*       id;
};

void make_operand(expr* e, struct vmarg* arg);

void generate_ADD (quad* qd);
void generate_SUB (quad* qd);
void generate_MUL (quad* qd);
void generate_DIV (quad* qd);
void generate_MOD (quad* qd);
void generate_TABLECREATE (quad* qd);
void generate_TABLEGETELEM (quad* qd);
void generate_TABLESETELEM (quad* qd);
void generate_ASSIGN (quad* qd);
void generate_NOT (quad* qd);
void generate_JUMP(quad* qd);
void generate_IF_EQ (quad* qd);
void generate_IF_NOTEQ (quad* qd);
void generate_IF_GREATEREQ (quad* qd);
void generate_IF_GREATER (quad* qd);
void generate_IF_LESS (quad* qd);
void generate_IF_LESSEQ (quad* qd);
void generate_NOT (quad* qd);
void generate_PARAM (quad* qd);
void generate_CALL (quad* qd);
void generate_GETRETVAL (quad* qd);
void generate_FUNCSTART (quad* qd);
void generate_RETURN (quad* qd);
void generate_FUNCEND (quad* qd);

void generate_UMINUS(quad* qd);
void generate_AND(quad* qd);
void generate_OR(quad* qd);

//char* vmopcodeToString(iopcode op);
void generate (void);
unsigned int nextinstructionlabel(void);

unsigned consts_newstring(char* s);

unsigned consts_newnumber(double n);

unsigned libfuncs_newused(char* s);
unsigned userfuncs_newfunc (SymbolTableEntry* sym);
void print_the_instructions(void);
void reset_operand(struct vmarg* arg);
//char *vmargToString(expr* e);
void patch_incomplete_jumps();

void binary_file();