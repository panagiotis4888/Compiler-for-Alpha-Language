#include "phase4.h"
#include "SymTable.h"

struct incomplete_jump* ij_head = (struct incomplete_jump*) 0;
unsigned ij_total = 0;



double*     numConsts;
unsigned    totalNumConsts;

char**      stringNumConst;//pinakas statherwn string 
unsigned    totalStringConsts;//posa strings einai mesa

char**      nameLibfuncs;
unsigned    totalNameLibFuncs;

struct userfunc*   userFuncs;
unsigned    totalUserFuncs; 


/// ta evala twra
struct instruction*        instructions=(struct instruction*) 0;
unsigned            total_instr=0;
unsigned int        currInstr=0;

void expand_instruction(void){
    assert (total_instr==currInstr);
    struct instruction* in=(struct instruction *)malloc(NEW_SIZE_IN);
    if (instructions){
        memcpy(in, instructions, CURR_SIZE_IN);
        free(instructions);

    }
    instructions=in;
    total_instr +=EXPAND_SIZE_IN;

}

void emit_instruction( 
    enum vmopcode       opcode,
    struct vmarg        result,
    struct vmarg        arg1,
    struct vmarg        arg2,
    unsigned            srcLine){
        if(currInstr==total_instr)
            expand_instruction();
    
        struct instruction* in=instructions+currInstr++;
        in->opcode=opcode;
        in->arg1=arg1;
        in->arg2=arg2;
        in->result=result;
        in->srcLine=srcLine;
}



//FIX
unsigned consts_newstring(char* s){
    
    int i;                
    for (i =0; i<totalStringConsts; i++){
        if(strcmp(stringNumConst[i],s)==0){
            return i;
        }
    }

    if (totalStringConsts == 0){
        totalStringConsts=1;
        stringNumConst = malloc(sizeof(char*)*totalStringConsts);
        if (!stringNumConst) { 
            printf("error!!!\n");
            return -1;
        }   
        
        stringNumConst[0]=s;
        return 0;
    }else{
        totalStringConsts+=1;
        stringNumConst = realloc(stringNumConst, totalStringConsts * sizeof(char*));
        if (!stringNumConst) {
            printf("fail to reallocate!\n");
            return -1;
        }
        int sz=totalStringConsts;        
        stringNumConst[--sz]=s;    

        return totalStringConsts-1;
    }
    
}



unsigned consts_newnumber(double n){
    int i;                
    for (i =0; i<totalNumConsts; i++){
        if(numConsts[i]==n){
            return i;
        }
    }

    if (totalNumConsts == 0){
        totalNumConsts=1;
        numConsts = malloc(sizeof(double)*totalNumConsts);
        if (!numConsts) { 
            printf("error!!!\n");
            return -1;
        }   
        
        numConsts[0]=n;
        return 0;
    }else{
        totalNumConsts+=1;
        numConsts = realloc(numConsts, totalNumConsts * sizeof(double));
        if (!numConsts) {
            printf("fail to reallocate!\n");
            return -1;
        }
        int sz=totalNumConsts;        
        numConsts[--sz]=n;    

        return totalNumConsts-1;
    }
    
    return 0;
}


unsigned libfuncs_newused(char* s){
    
    int i;                
    for (i =0; i<totalNameLibFuncs; i++){
        if(strcmp(nameLibfuncs[i],s)==0){
            return i;
        }
    }

    if ( totalNameLibFuncs == 0){
         totalNameLibFuncs=1;
        nameLibfuncs = malloc(sizeof(char*)*totalNameLibFuncs);
        if (!nameLibfuncs) { 
            printf("error!!!\n");
            return -1;
        }   
        
        nameLibfuncs[0]=s;
        return 0;
    }else{
        totalNameLibFuncs+=1;
       nameLibfuncs = realloc(nameLibfuncs, totalNameLibFuncs * sizeof(char*));
        if (!nameLibfuncs) {
            printf("fail to reallocate!\n");
            return -1;
        }
        int sz=totalNameLibFuncs;        
        nameLibfuncs[--sz]=s;    

        return totalNameLibFuncs-1;
    }
}

struct userfunc*   userFuncs;
unsigned    totalUserFuncs; 

unsigned userfuncs_newfunc (SymbolTableEntry* sym){
    int i;                
    for (i=0; i<totalUserFuncs; i++){
        if((strcmp(userFuncs[i].id,sym->value.funcVal->name)==0) &&(userFuncs[i].address == sym->taddress)&&(userFuncs[i].localSize == sym->totalLocals )){
            return i;
        }
    }

    if (totalUserFuncs == 0){
        totalUserFuncs=1;
        userFuncs = malloc(sizeof(struct userfunc )*totalUserFuncs);
        if (!userFuncs) { 
            printf("error!!!\n");
            return -1;
        }   
        
        userFuncs[0].id=sym->value.funcVal->name;
        userFuncs[0].address=sym->taddress;
        userFuncs[0].localSize=sym->totalLocals;
        return 0;
    }else{
        totalUserFuncs+=1;
        userFuncs = realloc(userFuncs, totalUserFuncs * sizeof(struct userfunc));
        if (!userFuncs) {
            printf("fail to reallocate!\n");
            return -1;
        }
        int sz=totalUserFuncs;        
        userFuncs[--sz].id=sym->value.funcVal->name;
        userFuncs[sz].address=sym->taddress;
        userFuncs[sz].localSize=sym->totalLocals;
        return totalUserFuncs-1;
    }

}

void make_operand(expr* e, struct vmarg* arg){
    
    if(e==NULL){
        arg->valid=0;
        return;
    }

    arg->valid=1;

    switch(e->type){
        
       case var_e:
       case tableitem_e:
       case arithexpr_e:
       case boolexpr_e:
       case assignexpr_e:
       
       case newtable_e: {
            assert(e->sym);
            arg->val = e->sym->offset;
            arg->name = e->sym->name;

            switch(e->sym->space){
                    case programvar: arg->type = global_a; break;
                    case functionlocal: arg->type = local_a; break;
                    case formalarg: arg->type = formal_a; break;
                    default: assert(0);
                
            }
            break;
        }

        /*Constants*/
        case constbool_e: {
            arg->val = e->boolConst;
            arg->type = bool_a; break;
        }

        case conststring_e: {
            arg->val = consts_newstring(e->strConst);
            arg->type = string_a; break;
        }

        case constnum_e: {
            arg->val= consts_newnumber(e->numConst);
            arg->type=number_a; 
            break;
        }

        case nil_e: arg->type = nil_a; break;
        /*Functions*/
        case programfunc_e:{
            arg->type=userfunc_a;
            arg->val=e->sym->taddress;
            arg->val = userfuncs_newfunc(e->sym);
            break;
        }
        
        case libraryfunc_e:{
            arg->type=libfunc_a;
            arg->val=libfuncs_newused(e->sym->name);
            break;
        }

        default :assert(0);
    }
}





unsigned int nextinstructionlabel(void){
    return  currInstr;
}

void generate_many(quad* qd, enum vmopcode opcode){

    struct instruction t;
    t.opcode = opcode;
    t.srcLine = qd->line;

    make_operand(qd->arg1, &t.arg1);
    make_operand(qd->arg2, &t.arg2);
    make_operand(qd->result, &t.result);
    
    qd->taddress = nextinstructionlabel();
    emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);
    
}

//under construction

int  *currprocessedquad;

/**

struct incomplete_jump {
    unsigned instrNo;
    unsigned   iaddress;
    struct incomplete_jump*  next;
};

*/




void patch_incomplete_jumps() { 
struct incomplete_jump* x = ij_head;

  while(x!=NULL){ 
    if (x->iaddress == nextquadlabel()) 
    {
        instructions[x->instrNo].result.val =nextinstructionlabel(); 
    
    }
    else
    {
     //   printf("asdfasdfasdf %d %d %d\n\n",x->instrNo, x->iaddress, quads[x->iaddress].taddress);
        instructions[x->instrNo].result.val= quads[x->iaddress].taddress; 
    }
     x=x->next;
 } 
}

struct incomplete_jump* add_incomplete_jump(unsigned instrNo, unsigned   iaddress){
    struct incomplete_jump* incopljmp= malloc(sizeof(struct incomplete_jump));
    if (incopljmp==NULL){
        printf("Error in malloc-- incomplete jump");
        exit(1);
    }

    incopljmp->iaddress=iaddress;
    incopljmp->instrNo=instrNo;
    incopljmp->next=ij_head; 
    
    return incopljmp;
}


void make_numberoperand(struct vmarg* arg, double val){
    arg->val = consts_newnumber(val);
    arg->type = number_a;
    arg->valid=1;
}

void make_booloperand(struct vmarg* arg, unsigned val){
    arg->val = val;
    arg->type =  bool_a;
     arg->valid=1;
}

void generate_relational ( enum vmopcode op, quad* quad) {
        struct instruction t;
        t.opcode = op;
        make_operand(quad->arg1, &t.arg1);
        make_operand(quad->arg2, &t.arg2);
        t.srcLine=quad->line;
        t.result.type = label_a;
        t.result.name = NULL;
        //t.result.valid=0;
        t.result.valid=1;

        if (quad->label  < *currprocessedquad){
            t.result.val = quads[quad->label].taddress;    
        }else{
             ij_head=add_incomplete_jump(nextinstructionlabel(), quad->label);
        }
        quad->taddress = nextinstructionlabel();
        //emit(t);
        emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);

} 

void make_retvaloperand(struct vmarg* arg){
    arg->type = retval_a;
    arg->valid=1;
}


//generate 
void generate_ADD (quad* qd){
    generate_many(qd, add_v);
}

void generate_SUB (quad* qd){
    generate_many( qd,sub_v);
}
void generate_MUL (quad* qd){
    generate_many( qd,mul_v);
}
void generate_DIV (quad* qd){
    generate_many(qd, div_v);
}

void generate_MOD (quad* qd){generate_many(qd,mod_v);}
void generate_TABLECREATE (quad* qd){generate_many(qd, newtable_v);}
void generate_TABLEGETELEM (quad* qd){generate_many(qd, tablegetelem_v);}
void generate_TABLESETELEM (quad* qd){generate_many(qd, tablesetelem_v);}
void generate_ASSIGN (quad* qd){generate_many(qd, assign_v);}


void generate_JUMP(quad* qd){
    generate_relational(jump_v, qd);
}
void generate_IF_EQ (quad* qd){
    generate_relational(jeq_v, qd);
}
void generate_IF_NOTEQ (quad* qd){
    generate_relational(jne_v, qd);
}
void generate_IF_GREATEREQ (quad* qd){
    generate_relational(jge_v, qd);
}
void generate_IF_GREATER (quad* qd){
    generate_relational(jgt_v, qd);
}
void generate_IF_LESS (quad* qd){
    generate_relational(jlt_v, qd);
}
void generate_IF_LESSEQ (quad* qd){
    generate_relational(jle_v, qd);
}
//quad->arg1, &t.arg1
void generate_NOT (quad* quad){
 
 quad->taddress = nextinstructionlabel(); 
 struct instruction t; 
  
 t.opcode = jeq_v; 
 make_operand(quad->arg1, &t.arg1); 
 make_booloperand(&t.arg2, 0); 
 t.result.type = label_a; 
 t.result.val  = nextinstructionlabel()+3; 
 t.result.valid=1;
 t.srcLine = quad->line;
 emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);
  
 t.opcode = assign_v;
 make_booloperand(&t.arg1, 0); 
 reset_operand(&t.arg2); 
 make_operand(quad->result, &t.result); 
 emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);
 
 t.opcode = jump_v; 
 reset_operand (&t.arg1);
 reset_operand(&t.arg2); 
 t.result.type = label_a; 
 t.result.val  = nextinstructionlabel()+2;
 t.result.valid=1;

 emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);
 
 t.opcode = assign_v; 
 make_booloperand(&t.arg1, 1); 
 reset_operand(&t.arg2); 
 make_operand(quad->result, &t.result); 
 emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);
    
}


void generate_PARAM (quad* quad){
 quad->taddress = nextinstructionlabel(); 
 struct instruction t; 
 t.opcode = pusharg_v; 

 //
 reset_operand(&t.arg2);//set arg2
 reset_operand(&t.result);//set arg2
 
 make_operand(quad->arg1, &t.arg1); 
 //
 /*t.result.type = label_a; 
 t.result.val  = nextinstructionlabel()+3; 
 t.result.valid=1;
 */
t.srcLine = quad->line;
 
 emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);

}
void generate_CALL (quad* quad){
    quad->taddress = nextinstructionlabel();
    struct instruction t;
    t.opcode = call_v;

    reset_operand(&t.result);
    reset_operand(&t.arg2);//set arg2
    make_operand(quad->arg1, &t.arg1);
    
 /*   t.result.type = label_a;// edw trwgame segmentation
    t.result.val  = nextinstructionlabel()+3; 
    t.result.valid=1;
   */ t.srcLine = quad->line;
    
    emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);
    
 
}
void generate_GETRETVAL (quad* quad){
    quad->taddress = nextinstructionlabel();
    struct instruction t;
    t.opcode = assign_v;
    
    reset_operand(&t.arg2);//set arg2
    make_operand(quad->result, &t.result);
    make_retvaloperand(&t.arg1);
    
    t.srcLine = quad->line;

    emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);

    
}

/*
void generate_FUNCSTART (quad* quad){
    struct func* f = quad->result->sym;
    f->taddress = nextinstructionlabel();
    quad->taddress = nextinstructionlabel();
     //if user func
    userfunc.add(f->id, f->taddress, f->totallocals);
    //else lib func
    push(funcstack,f);

    struct instruction t;
    t.opcode = funcenter_v;
    
    reset_operand(&t.arg2);
    reset_operand(&t.arg1);
    make_operand(quad->result, &t.result);
    emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);

}*/

///Mia stoiva pou pairnei functions 
struct stack_function {
    SymbolTableEntry* f;
    struct stack_function* next;
};

struct stack_function* funcstack = NULL;

/*
void push_f (struct stack_function* stack, struct func* f){
    struct stack_function* new = (struct stack_function*)malloc(sizeof(struct stack_function));
    if (new == NULL) {
        printf("Error in malloc-- push function");
        exit(1);
    }
    new->f = f;
    new->next = stack;
    stack = new;
}*/
void push_f (SymbolTableEntry* f){
    struct stack_function* new = (struct stack_function*)malloc(sizeof(struct stack_function));
    
    if (new == NULL) {
        printf("Error in malloc -- push function");
        exit(1);
    }
    new->f = f;
    new->next = funcstack;
    funcstack = new;
}

SymbolTableEntry* pop_f (){
    if (funcstack == NULL) {
        printf("Error in pop function");
        exit(1);
    }
    SymbolTableEntry* f = funcstack->f;
    struct stack_function* temp = funcstack;
    funcstack = funcstack->next;
    free(temp);
    return f;
}

struct SymbolTableEntry* top(){
    if (funcstack == NULL) {
        printf("Error in top function");
        exit(1);
    }
    return funcstack->f;
}

void generate_FUNCSTART (quad* quad){
    SymbolTableEntry* f = quad->arg1->sym;
    
    f->taddress = nextinstructionlabel();
    quad->taddress = nextinstructionlabel();
    //userfuncs_newfunc(f);
    
    push_f(f);
    struct instruction t;
    t.opcode = funcenter_v;
    
    //
    reset_operand(&t.arg2);
    reset_operand(&t.arg1);
    make_operand(quad->arg1, &t.result);
    emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);
}
//unsigned ap_list_total = 0;


//struct append_list* ap_list_head = (struct append_list*) 0;


struct append_list * append(struct append_list *list, unsigned label){
    struct append_list *n = malloc(sizeof(struct append_list));
    n->integer = label;

    n->next = list;
    list = n;

    return list;
}

void generate_RETURN (quad* quad){
    quad->taddress=nextinstructionlabel();
    struct instruction t;
    
    t.opcode=assign_v;
    make_retvaloperand(&t.result);
    make_operand(quad->arg1,&t.arg1);
    emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);
    
    SymbolTableEntry* f=top(funcstack);
    f->returnList=append(f->returnList, nextinstructionlabel());
    
    t.opcode=jump_v;
    reset_operand(&t.arg1);
    reset_operand(&t.arg2);
    t.result.type=label_a;
    emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);


}

/*

void patch_incomplete_jumps() { 
struct incomplete_jump* x = ij_head;

  while(x!=NULL){ 
    if (x->iaddress == nextquadlabel()) 
    {
        instructions[x->instrNo].result.val =nextinstructionlabel(); 
    
    }
    else
    {
     //   printf("asdfasdfasdf %d %d %d\n\n",x->instrNo, x->iaddress, quads[x->iaddress].taddress);
        instructions[x->instrNo].result.val= quads[x->iaddress].taddress; 
    }
     x=x->next;
 } 
}

struct append_list{
    unsigned integer;
    struct append_list* next;
};


*/

void backpatch(struct append_list * list, unsigned label){
    struct append_list* x = list;

    while(x!=NULL){
        instructions[x->integer].result.val = label;
        x=x->next;
    } 

} 


void generate_FUNCEND (quad* quad){
    SymbolTableEntry* f=pop_f(funcstack);
    backpatch(f->returnList, nextinstructionlabel());
    quad->taddress = nextinstructionlabel();
    struct instruction t;
   
    t.opcode = funcexit_v;
    reset_operand(&t.arg1);
    reset_operand(&t.arg2);
    make_operand(quad->arg1, &t.result);
    emit_instruction(t.opcode, t.result, t.arg1, t.arg2, quad->line);
}

void generate_UMINUS(quad* quad){

    struct instruction t;
   
    t.opcode = mul_v;
    
    make_operand(quad->result, &t.result);

    make_numberoperand(&t.arg2, -1);
    make_operand(quad->arg1, &t.arg1);

    emit_instruction(t.opcode, t.result, t.arg1, t.arg2, quad->line);




}

void generate_AND(quad* quad){

    quad->taddress = nextinstructionlabel();
        struct instruction t;
        
        t.opcode = jeq_v;
        make_operand(quad->arg1, &t.arg1);
        make_booloperand(&t.arg2, 0);
        t.result.type = label_a;
        t.result.val = nextinstructionlabel()+4;
        t.result.valid=1;
        emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);
        
        make_operand(quad->arg2, &t.arg1);
        t.result.val = nextinstructionlabel()+3;
        emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);


        t.opcode = assign_v;
        make_booloperand(&t.arg1, 1);
        reset_operand(&t.arg2);
        make_operand(quad->result, &t.result);
        emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);
        
        t.opcode = jump_v;
        reset_operand (&t.arg1);
        reset_operand(&t.arg2);
        t.result.type = label_a;
        t.result.val = nextinstructionlabel()+2;
        t.result.valid=1;
        emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);
        
        t.opcode = assign_v;
        make_booloperand(&t.arg1, 0);
        reset_operand(&t.arg2);
        make_operand(quad->result, &t.result);
        emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);



}
void generate_OR(quad* quad){

    quad->taddress = nextinstructionlabel();
    struct instruction t;
    
    t.opcode = jeq_v;
    make_operand(quad->arg1, &t.arg1);
    make_booloperand(&t.arg2, 1);
    t.result.type = label_a;
    t.result.val = nextinstructionlabel()+4;
    t.result.valid=1;
    emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);
    
    make_operand(quad->arg2, &t.arg1);
    t.result.val = nextinstructionlabel()+3;
    emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);


    t.opcode = assign_v;
    make_booloperand(&t.arg1, 0);
    reset_operand(&t.arg2);
    make_operand(quad->result, &t.result);
    emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);
    
    t.opcode = jump_v;
    reset_operand (&t.arg1);
    reset_operand(&t.arg2);
    t.result.type = label_a;
    t.result.val = nextinstructionlabel()+2;
    t.result.valid=1;
    emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);
    
    t.opcode = assign_v;
    make_booloperand(&t.arg1, 1);
    reset_operand(&t.arg2);
    make_operand(quad->result, &t.result);
    emit_instruction(t.opcode, t.result, t.arg1, t.arg2, t.srcLine);
    
}



void reset_operand(struct vmarg* arg){
    arg->valid=0;
        return;
}

typedef void (*generator_func_t)(quad* qd);
generator_func_t generators[]={
    generate_ASSIGN,
    generate_ADD ,
    generate_SUB ,
    generate_MUL ,
    generate_DIV ,
    generate_MOD ,
    generate_UMINUS,
    generate_AND,
    generate_OR,
    generate_NOT ,
    generate_IF_EQ ,
    generate_IF_NOTEQ ,
    generate_IF_LESSEQ ,
    generate_IF_GREATEREQ ,
    generate_IF_LESS ,
    generate_IF_GREATER ,
    generate_CALL ,
    generate_PARAM ,
    generate_RETURN ,
    generate_GETRETVAL ,
    generate_FUNCSTART ,
    generate_FUNCEND ,
    generate_TABLECREATE ,
    generate_TABLEGETELEM ,
    generate_TABLESETELEM ,
    generate_JUMP

};




void generate (void){
    unsigned i =0;
    currprocessedquad=&i;
    for ( unsigned i=0; i< nextquadlabel(); ++i){
        (generators[quads[i].op])(quads+i);
    }

    patch_incomplete_jumps();
}








/*

    assign_v,   add_v,      sub_v,
    mul_v,      div_v,      mod_v, 
    uminus_v,   and_v,      or_v,
    not_v,      jeq_v,      jne_v,
    jle_v,      jge_v,      jlt_v,
    jgt_v,      call_v,     pusharg_v, 
    funcenter_v,funcexit_v, newtable_v,
    tablegetelem_v, tablesetelem_v, nop_v

*/
char* vmopcodeToString(enum vmopcode op){
    switch(op){
        case assign_v: return "assign";
        case add_v: return "add";
        case sub_v: return "sub";
        case mul_v: return "mul";
        case div_v: return "div";
        case mod_v: return "mod";
        case and_v: return "and";
        case or_v : return "or";
        case not_v : return "not";
        case uminus_v: return "uminus";

        
        case jeq_v: return "jeq";
        case jne_v: return "jne";
        case jgt_v: return "jgt";
        case jlt_v: return "jlt";
        case jge_v: return "jge";
        case jle_v: return "jle";
        
        case call: return "call";
        case pusharg_v: return "pusharg";

        case funcenter_v: return "funcenter";
        case funcexit_v: return "funcexit";
        
        case newtable_v: return "newtable";

        case tablegetelem_v: return "tablegetelem";
        case tablesetelem_v: return "tablesetelem";
        case nop_v: return "nop";
        case jump_v: return "jump";

        default : assert(0);
    }
}

/*
TYPES : 
label_a = 0,
    global_a = 1,
    local_a = 3,
    formal_a = 2,
    number_a = 4,
    string_a = 5,
    bool_a = 6,
    nil_a = 7,
*/


//to string
char *vmargToString(struct vmarg e){
    if(e.valid==0)return strdup(" ");
    if(e.type==label_a)return strdup(" ");
    char str[100];
    char str2[100];
    str2[0]=0;

    switch(e.type){
        case 0:
            sprintf(str,"%s ", "label_a");
            break;
        case 1:
            sprintf(str,"%s ", "global_a");
            break;
        case 2:
            sprintf(str,"%s ", "local_a");
            break;
        case 3:
            sprintf(str,"%s ","formal_a");
            break;            
        case 4:
            sprintf(str,"%s ", "number_a");
            break;
        case 5:
            sprintf(str,"%s ", "string_a");
            break;
        case 6:
            sprintf(str,"%s ", "bool_a");
            break;
        case 7:
            sprintf(str,"%s ", "nil_a");
            break;
        case 8:
            sprintf(str,"%s ", "userfunc_a");
            break;
        case 9:
            sprintf(str,"%s ", "libfunc_a");
            break;
        case 10:
            sprintf(str,"%s ", "retval_a");
            break;
        }

    strcat(str2,str);
    
    if(e.type!=retval_a){
        sprintf(str,",%d ", e.val);
        strcat(str2,str);
    }

    if(e.type==number_a){
        //einai kati apo tous 4 pinakes ektypwnoume kai to onoma
        //printf("numConst");
        sprintf(str,":%.3f ", numConsts[e.val]);
        strcat(str2,str);
    }else if(e.type==string_a){
        //printf("stringNumConst");
        sprintf(str,":\"%s\" ", stringNumConst[e.val]);
        strcat(str2,str);
    }else if(e.type==libfunc_a){
        //printf("nameLibfuncs");
        sprintf(str,":%s ", nameLibfuncs[e.val]);
        strcat(str2,str);
    }
    else if(e.type==userfunc_a){
        //printf("userFuncs");
        sprintf(str,":%s ", userFuncs[e.val].id);
        strcat(str2,str);
    }else if(e.name!=NULL){
        //sprintf(str,":%s ", e.name);
    }
    

    return strdup(str2);
}

/* 4 Arrays
double*     numConsts;
unsigned    totalNumConsts;

char**      stringNumConst;//pinakas statherwn string 
unsigned    totalStringConsts;//posa strings einai mesa

char**      nameLibfuncs;
unsigned    totalNameLibFuncs;

struct userfunc*   userFuncs;
unsigned    totalUserFuncs; 





*/



/*

double*     numConsts;
unsigned    totalNumConsts;

char**      stringNumConst;//pinakas statherwn string 
unsigned    totalStringConsts;//posa strings einai mesa

char**      nameLibfuncs;
unsigned    totalNameLibFuncs;

struct userfunc*   userFuncs;
unsigned    totalUserFuncs; 

*/


int islabel_v(enum vmopcode op){

    //fix
    switch(op){
        case jump_v: return 1;
        case jeq_v: return 1;
        case jne_v: return 1;
        case jgt_v: return 1;
        case jlt_v: return 1;
        case jge_v: return 1;
        case jle_v: return 1;
    default:
         return 0;
    }
}


void print_the_instructions(void){
    generate(); //create instructions from quads
    
    int i=0;
    printf("\n\n");
    int Width_of_coll=20;
    printf("Instr  Opcode           Result                  Arg1                    Arg2           Label\n");
    printf("---------------------------------------------------------------------------------------------------\n");

    for(i=0;i<currInstr;i++){
        
        printf("%d: ",i);
        printf("%s ",vmopcodeToString(instructions[i].opcode));
        if (i<9){
            printf(" ");
        }
        for (int k=strlen(vmopcodeToString(instructions[i].opcode)); k<Width_of_coll; k++){
           printf(" ");
        }
 
        if(instructions[i].result.valid){
            printf("%s",vmargToString(instructions[i].result));
            for (int k=strlen(vmargToString(instructions[i].result)); k<Width_of_coll; k++){
                printf(" ");
            }
        }else{
            for (int k=0; k<Width_of_coll; k++){
                printf(" ");
            }
        }

        printf("\t");
 
        if(instructions[i].arg1.valid){

            printf("%s",vmargToString(instructions[i].arg1));
            for (int k=strlen(vmargToString(instructions[i].arg1)); k<Width_of_coll; k++){
                printf(" ");
            }

        }else{
            for (int k=0; k<Width_of_coll; k++){
                printf(" ");
            }
        }
        printf("\t");

            
        if(instructions[i].arg2.valid){
            printf("%s ",vmargToString(instructions[i].arg2));
            for (int k=strlen(vmargToString(instructions[i].arg2)); k<Width_of_coll; k++){
                printf(" ");
            }

        }else{
            for (int k=0; k<Width_of_coll; k++){
                printf(" ");
            }
        }
        printf("\t");

    
        if(islabel_v(instructions[i].opcode)){
            printf("label_a, %d \t",instructions[i].result.val);
        }

    
    
        printf("\n");
    }


}

/*

double*     numConsts;
unsigned    totalNumConsts;

char**      stringNumConst;//pinakas statherwn string 
unsigned    totalStringConsts;//posa strings einai mesa

char**      nameLibfuncs;
unsigned    totalNameLibFuncs;

struct userfunc*   userFuncs;
unsigned    totalUserFuncs; 



*/

void binary_file(){

    FILE* fptr;

    
    fptr = fopen("filename.abc", "wb");

    //strings array

    int m = 2025340;
    fwrite(&m, sizeof(int), 1, fptr);

    fwrite(&totalStringConsts, sizeof(unsigned), 1, fptr);

//    printf("totalStringConsts = %d\n",totalStringConsts);

    int i;
    for(i=0;i<totalStringConsts;i++){
        int s = strlen(stringNumConst[i]);//posoi xaraktires
        char* ch=stringNumConst[i];//oi xaraktires
        int len=strlen(ch);
        
        fwrite(&s, sizeof(int), 1, fptr);
        fwrite(ch, sizeof(char), 1+len, fptr);//ta periexomena toy string
        //an theloume size tou kathe character 
        //fwrite(&len, sizeof(int), 1, fptr);
        //kai meta tous xaraktires tous strings --ADO
    }


    //number total
    fwrite(&totalNumConsts, sizeof(unsigned), 1, fptr);

//    printf("totalNumConsts = %d\n",totalNumConsts);
    
    for(i=0;i<totalNumConsts;i++){
       
        double ch = numConsts[i];//oi arithmoi
        
        fwrite(&ch, sizeof(double), 1, fptr);
        
    }

    //user func
    fwrite(&totalUserFuncs, sizeof(unsigned), 1, fptr);
  //  printf("totalUserFuncs = %d\n",totalUserFuncs);
    
    
    for(i=0;i<totalUserFuncs;i++){
        //int s =sizeof(userFuncs[i]);//posoi xaraktires
        //oi xaraktires
        unsigned addr=userFuncs[i].address;
        unsigned loc=userFuncs[i].localSize;
        char* id_f=userFuncs[i].id;

         
        int len=strlen(id_f);
        fwrite(&len, sizeof(int), 1, fptr);
        fwrite(id_f, sizeof(char), 1+len, fptr);
    
    
        fwrite(&addr, sizeof(unsigned), 1, fptr);
        fwrite(&loc, sizeof(unsigned), 1, fptr);//ta periexomena toy string
        //an theloume size tou kathe character 
        //fwrite(id_f, sizeof(char), 1, fptr);
        //kai meta tous xaraktires tous strings --ADO
    }

    //lib func
    fwrite(&totalNameLibFuncs, sizeof(unsigned), 1, fptr);
    //printf("totalUserFuncs = %d\n",totalNameLibFuncs);
    
    for(i=0;i<totalNameLibFuncs;i++){
        //int s = sizeof(nameLibfuncs[i]);//posoi xaraktires
        char* ch=nameLibfuncs[i];//oi xaraktires
        int len=strlen(ch);
        
        fwrite(&len, sizeof(int), 1, fptr);
        fwrite(ch, sizeof(char), 1+len, fptr);
        
    }

    //inst

    /*
    struct instruction*        instructions=(struct instruction*) 0;
    unsigned            total_instr=0;
    unsigned int        currInstr=0;
    */

    fwrite(&currInstr, sizeof(unsigned), 1, fptr);
    //printf("currInstr = %d\n",currInstr);
    
    for(i=0;i<currInstr;i++){
        
        //struct instruction* ch=&instructions[i];//
        
        enum vmopcode       opcode=instructions[i].opcode;
        struct vmarg        result=instructions[i].result;
        struct vmarg        arg1=instructions[i].arg1;
        struct vmarg        arg2=instructions[i].arg2;
        unsigned            srcLine=instructions[i].srcLine;
       
        fwrite(&opcode, sizeof(enum vmopcode), 1, fptr);
        fwrite(&result, sizeof(struct vmarg), 1, fptr);
        fwrite(&arg1, sizeof(struct vmarg), 1, fptr);
        fwrite(&arg2, sizeof(struct vmarg), 1, fptr);
        fwrite(&srcLine, sizeof(unsigned), 1, fptr);
        
    }





    fclose(fptr);
}
