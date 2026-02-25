#include <stdio.h>
#include <stdlib.h>


#include "phase5.h"


double*     numConsts;
unsigned    totalNumConsts;

char**      stringNumConst;//pinakas statherwn string 
unsigned    totalStringConsts;//posa strings einai mesa

char**      nameLibfuncs;
unsigned    totalNameLibFuncs;

struct userfunc*   userFuncs;
unsigned    totalUserFuncs; 

struct instruction*        instructions=(struct instruction*) 0;
unsigned int        currInstr=0;

unsigned char executionFinished = 0;
unsigned       pc= 0;
unsigned       currLine = 0;
unsigned       codeSize  = 0;
struct instruction*   code = (struct instruction*) 0;

#define AVM_ENDING_PC codeSize
int max_globals=0;

void binary_file(){

    FILE* fptr;
    fptr = fopen("filename.abc", "rb");

    int m, m2 = 2025340;
    fread(&m, sizeof(int), 1, fptr);

    if(m!=m2){
        printf("ERROR in binary!");
        exit(1);
    }

    //strings array

    fread(&totalStringConsts, sizeof(unsigned), 1, fptr);

//    printf("totalStringConsts = %d\n",totalStringConsts);

    char** str= malloc(totalStringConsts*(sizeof(char*)));
    stringNumConst = str;

    int i;
    for(i=0;i<totalStringConsts;i++){
        int len;// = strlen(stringNumConst[i]);//posoi xaraktires
        //int len=strlen(ch);
    
        fread(&len, sizeof(int), 1, fptr);
        
        char* ch = malloc(sizeof(char)*(1+len));//oi xaraktires

        fread(ch, sizeof(char), 1+len, fptr);//ta periexomena toy string
        
        stringNumConst[i]=ch;
  //      printf("string =%s\n",stringNumConst[i]);

    }

    //total 

    //string ->size(char*) #null terminated

    fread(&totalNumConsts, sizeof(unsigned), 1, fptr);
    double* in= malloc(totalNumConsts*(sizeof(double)));
    //numConsts = in;
    //printf("totalNumConsts = %d\n",totalNumConsts);

    fread(in, sizeof(double), totalNumConsts , fptr);
    numConsts=in;
    for(i=0;i<totalNumConsts;i++){
        //printf("%f\n", numConsts[i]);
    }
        
        


        ////user funct
    fread(&totalUserFuncs, sizeof(unsigned), 1, fptr);

    //printf("totalUserFuncs = %d\n",totalUserFuncs);

    struct userfunc* str1= malloc(totalUserFuncs*(sizeof(struct userfunc)));
    userFuncs = str1;

 
    for(i=0;i<totalUserFuncs;i++){
        int len;// = strlen(stringNumConst[i]);//posoi xaraktires
        //int len=strlen(ch);
    
        fread(&len, sizeof(int), 1, fptr);
        char* ch = malloc(sizeof(char)*(1+len));//oi xaraktires

        fread(ch, sizeof(char), 1+len, fptr);//ta periexomena toy string
        
       userFuncs[i].id=ch;

        unsigned addr;
        unsigned loc;

        fread(&addr, sizeof(unsigned), 1, fptr);
        fread(&loc, sizeof(unsigned), 1, fptr);//ta periexomena toy string
        
        userFuncs[i].address=addr;
        userFuncs[i].localSize=loc;

    
      //  printf("user funct address=%d id:%s size:%d  \n",userFuncs[i].address, userFuncs[i].id, userFuncs[i].localSize);

    }


    fread(&totalNameLibFuncs, sizeof(unsigned), 1, fptr);
    char** in1= malloc(totalNameLibFuncs*(sizeof(char*)));

    nameLibfuncs = in1;
    //printf("totalNameLibFuncs = %d\n",totalNameLibFuncs);
    for(i=0;i<totalNameLibFuncs;i++){
            int len;
            
            
            fread(&len, sizeof(int), 1, fptr);
            char* ch = malloc(sizeof(char)*(1+len));//oi xaraktires



            fread(ch, sizeof(char), 1+len, fptr);
            nameLibfuncs[i]=ch;
      //  printf("LIB FUNC =%s\n",nameLibfuncs[i]);
            
    }

    //instr

    fread(&currInstr, sizeof(unsigned), 1, fptr);
    //printf("currInstr = %d\n",currInstr);

    struct instruction* instr1= malloc(currInstr*(sizeof(struct instruction)));
    code = instructions = instr1;

    for(i=0;i<currInstr;i++){
        
        
        
        enum vmopcode       opcode;//=instructions[i].opcode;
        struct vmarg        result;//=instructions[i].result;
        struct vmarg        arg1;//=instructions[i].arg1;
        struct vmarg        arg2;//=instructions[i].arg2;
        unsigned            srcLine;//=instructions[i].srcLine;
       
        fread(&opcode, sizeof(enum vmopcode), 1, fptr);
        fread(&result, sizeof(struct vmarg), 1, fptr);
        fread(&arg1, sizeof(struct vmarg), 1, fptr);
        fread(&arg2, sizeof(struct vmarg), 1, fptr);
        fread(&srcLine, sizeof(unsigned), 1, fptr);
        

        instructions[i].opcode = opcode;
        instructions[i].result=result;
        instructions[i].arg1=arg1;
        instructions[i].arg2=arg2;
        instructions[i].srcLine=srcLine;


        if(instructions[i].result.type==global_a && instructions[i].result.valid){
            if(max_globals<instructions[i].result.val){
                max_globals=instructions[i].result.val;
            }
        }
        if(instructions[i].arg1.type==global_a && instructions[i].arg1.valid){
            if(max_globals<instructions[i].arg1.val){
                max_globals=instructions[i].arg1.val;
            }
        }
        if(instructions[i].arg2.type==global_a && instructions[i].arg2.valid){
            if(max_globals<instructions[i].arg2.val){
                max_globals=instructions[i].arg2.val;
            }
        }
       
    }
    codeSize=i;

    
}

/*
void print_the_instructions(void);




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




void print_the_instructions(void){
        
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

}*/

struct avm_memcell ax,bx,cx;
struct avm_memcell retval;
unsigned top,topsp;

//frod 5
void avm_dec_top (void) {
    if (!top) {
        avm_error("stack overflow");
        executionFinished = 1;
    }
    else
      --top;
}
void avm_push_table_arg(struct avm_table* t) {
    stack[top].type = table_m;
    avm_tableincrefcounter(stack[top].data.tableVal = t);
    ++totalActuals;
   avm_dec_top();
}


struct avm_memcell* avm_tablegetelem(struct avm_table* table, struct avm_memcell* key){return NULL;}
void avm_tablesetelem(struct avm_table* table, struct avm_memcell* key,struct avm_memcell* value){}

/*
#define AVM_TABLE_HASHSIZE 211

struct avm_table_bucket{
    avm_memcell key;
    avm_memcell value;
    struct avm_table_bucket* next;
};

struct avm_table{
    unsigned refCounter;
    struct avm_table_bucket* strIndexed[AVM_TABLE_HASHSIZE];
    avm_table* numIndexed[AVM_TABLE_HASHSIZE];
    unsigned total;
};
*/
void avm_tableincrefcounter(struct avm_table* t){++t->refCounter;}

void avm_tabledecrefcounter(struct avm_table* t){
    assert(t->refCounter>0);
    if(!--t->refCounter){
        avm_tabledestroy(t);
    }
        
}

void avm_tablebucketsinit(struct avm_table_bucket** p){
    for(unsigned i=0; i< AVM_TABLE_HASHSIZE; ++i){
        p[i] =  (struct avm_table_bucket*)0;
    }
}

struct avm_table* avm_tablenew(void){
    struct avm_table* t = (struct avm_table*) malloc(sizeof(struct avm_table));
    AVM_WIPEOUT(*t);
    
    t->refCounter = t->total = 0;
    avm_tablebucketsinit(t->numIndexed);
    avm_tablebucketsinit(t->strIndexed);
    
    return t;
    
}



void avm_memcellclear (struct avm_memcell* m) {
    if (m->type != undef_m) {
        memclear_func_t f = memclearFuncs[m->type];
        if (f)
            (*f)(m);
        m->type = undef_m;
    }
    }

void avm_tablebucketsdestroy(struct avm_table_bucket **p){
    
    for(unsigned i=0;i<AVM_TABLE_HASHSIZE;++i,++p)    {
        for(struct avm_table_bucket *b=*p;b;){
            struct avm_table_bucket* del =b;
            b=b->next;
            avm_memcellclear(&del->key);
            avm_memcellclear(&del->value);
            free(del);
        }
        p[i]=(struct avm_table_bucket*) 0;
    }
}
    
void avm_tabledestroy (struct avm_table *t){
    avm_tablebucketsdestroy(t->strIndexed);
    avm_tablebucketsdestroy(t->numIndexed);
    free(t);
}
/// extern !!!
void memclear_table(struct avm_memcell* m) {
    assert(m->data.tableVal);
    avm_tabledecrefcounter(m->data.tableVal);
}
//extern!!!!
void memclear_string(struct avm_memcell* m) {
    assert(m->data.strVal);
    free(m->data.strVal);
}

static void avm_initstack(void){
    for(unsigned i=0;i<AVM_STACKSIZE; ++i){
        AVM_WIPEOUT(stack[i]);
        stack[i].type=undef_m;
    }
}

unsigned char avm_tobool (avm_memcell* m) {
    assert(m->type >= 0 && m->type < undef_m);
    return (*toboolFuncs[m->type])(m);
}

unsigned avm_get_envvalue (unsigned i) {
    
    assert(stack[i].type == number_m);
    unsigned val = (unsigned) stack[i].data.numVal;
    assert(stack[i].data.numVal == ((double) val));
    return val;
}

/*
double consts_getnumber (unsigned index);
char*  consts_getstring(unsigned index);
char* libfuncs_getused (unsigned index);
struct userfunc* userfuncs_getfunc (unsigned index);
*/

struct avm_memcell* avm_translate_operand(struct vmarg* arg, struct avm_memcell* reg){
    //if(){}

   switch (arg->type){
	
        case global_a: return &stack[AVM_STACKSIZE-1-arg->val];
        case local_a:  return &stack[topsp-arg->val];
        case formal_a: return &stack[topsp+AVM_STACKENV_SIZE+1+arg->val];
        case retval_a: return &retval;
    

        case number_a: {
            reg->type=number_m;
            reg->data.numVal = numConsts[arg->val];//(arg->val);
            return reg;
        }

        case string_a: {
            reg->type = string_m;
            reg->data.strVal = strdup(  stringNumConst[arg->val]  /*consts_getstring(arg->val)*/);
            return reg;
        }
        case bool_a: {
            reg->type=bool_m;
            reg->data.boolVal=arg->val;
            return reg;
        }

        case nil_a: reg->type = nil_m; return reg;

        case userfunc_a: {
            reg->type=userfunc_m;
            reg->data.funcVal = arg->val;
            //reg->data.funcVal =userfuncs_getfunc(arg->val)->address;
            return reg;
        }

        case libfunc_a: {
            reg->type = libfunc_m;
            reg->data.libfuncVal = nameLibfuncs[arg->val];/*libfuncs_getused(arg->val);*/
            return reg;
        }

        default:assert(0);
    }
}

void execute_assign(struct instruction* instr) {
    struct avm_memcell* lv = avm_translate_operand(&instr->result, (struct avm_memcell*)0);
    struct avm_memcell* rv = avm_translate_operand(&instr->arg1, &ax);
    assert(lv && (&stack[N-1] >= lv && lv > &stack[top] || lv == &retval));
    assert(rv);
    avm_assign(lv, rv);
}

void execute_jeq(struct instruction* instr) {
    assert(instr->result.type == label_a);

   struct avm_memcell* rv1 = avm_translate_operand(&instr->arg1, &ax);
    struct avm_memcell* rv2 = avm_translate_operand(&instr->arg2, &bx);

    unsigned char result = 0;

    if (rv1->type == undef_m || rv2->type == undef_m) {
        avm_error("'undef' involved in equality!");
    }
    else if (rv1->type == bool_m || rv2->type == bool_m) {
        result = (avm_tobool(rv1) == avm_tobool(rv2));
    }
    else if (rv1->type == nil_m || rv2->type == nil_m) {
        result = rv1->type == nil_m && rv2->type == nil_m;
    }
    else if (rv1->type != rv2->type) {
        avm_error(
            "%s == %s is illegal!",
            typeStrings[rv1->type],
            typeStrings[rv2->type]
        );
    }
    else { //typeSting : number,string,bool,table, userfunc,libfunc, nil, undef
        if(rv1->type == number_m ){
            if(rv1->data.numVal==rv2->data.numVal){
                result = 1;
            }else{
                result =0;
            }
        }else if(rv1->type == string_m){
            if(strcmp(rv1->data.strVal, rv2->data.strVal)==0){
                result = 1;
            }else{
                result =0;
            }
        }else if(rv1->type == bool_m){
            if(rv1->data.boolVal==rv2->data.boolVal){
                result = 1;
            }else{
                result =0;
            }
        }else if(rv1->type == table_m){
            result=1;//ylopohsh me ta internal
        }else if(rv1->type == userfunc_m){
            if(rv1->data.funcVal == rv2->data.funcVal){
                result = 1;
            }else{
                result =0;
            }
        }else if(rv1->type == libfunc_m){
            if(strcmp(rv1->data.libfuncVal, rv2->data.libfuncVal)==0){
                result = 1;
            }else{
                result =0;
            }
        }
    }

    if (!executionFinished && result)
        pc = instr->result.val;
}

void avm_call_functor(avm_table* t) {
    cx.type = string_m;
    cx.data.strVal = "()";
    avm_memcell* f = avm_tablegetelem(t, &cx);
    if (!f)
        avm_error("in calling table: no '()' element found!");
    else
        if (f->type == table_m)
            avm_call_functor(f->data.tableVal);
        else
        if (f->type == userfunc_a) {
            avm_push_table_arg(t);
            avm_callsaveenvironment();
            pc = f->data.funcVal;
            assert(pc < AVM_ENDING_PC && code[pc].opcode == funcenter_v);
         }
         else
           avm_error("in calling table: illegal '()' element value!");
}

void execute_call(struct instruction* instr) {
    struct avm_memcell* func = avm_translate_operand(&instr->arg1, &ax);
    assert(func);
    switch (func->type) {

        case userfunc_m: {
            avm_callsaveenvironment();
            pc = userFuncs[func->data.funcVal].address;//func->data.funcVal;
            assert(pc < AVM_ENDING_PC);
            assert(code[pc].opcode == funcenter_v);
            break;
        }
        case string_m: avm_calllibfunc(func->data.strVal); break;
        case libfunc_m: avm_calllibfunc(func->data.libfuncVal); break;
        case table_m: avm_call_functor(func->data.tableVal); break;
        default: {
            char* s = avm_tostring(func);
            avm_error("call: cannot bind '%s' to function!", s);
            free(s);
            executionFinished = 1;
        }
    }
}


void avm_assign(avm_memcell* lv, avm_memcell* rv) {
    if (lv == rv)
        return;

    if (lv->type == table_m && rv->type == table_m && lv->data.tableVal == rv->data.tableVal)
        return;

    if (rv->type == undef_m)
      printf("assigning from 'undef' content!");

    avm_memcellclear(lv);

    memcpy(lv, rv, sizeof(avm_memcell));

    if (lv->type == string_m)
        lv->data.strVal = strdup(rv->data.strVal);
    else if (lv->type == table_m)
        avm_tableincrefcounter(lv->data.tableVal);
}
void execute_cycle() {

    //printf("PC = %d\n", pc);

    if (executionFinished){
        //printf("program finished1\n");
        exit(1);
    }else if (pc == AVM_ENDING_PC) {
        executionFinished = 1;
        //printf("program finished2\n");
        exit(1);
    }
    else {
        assert(pc < AVM_ENDING_PC);
        struct instruction* instr = code + pc;
        assert(instr->opcode >= 0 && instr->opcode <= AVM_MAX_INSTRUCTIONS);
        if (instr->srcLine)
            currLine = instr->srcLine;
        unsigned oldPC = pc;
        (*executeFuncs[instr->opcode])(instr);
        if (pc == oldPC)
            ++pc;
    }
}



void execute_funcenter (struct instruction* instr) {
    struct avm_memcell* func = avm_translate_operand(&instr->result, &ax);
    assert(func);
    struct userfunc* funcInfo = &userFuncs[func->data.funcVal];
    func->data.funcVal = userFuncs[func->data.funcVal].address;
    assert(pc == func->data.funcVal);

    totalActuals = 0;
    /*avm_getfuncinfo(pc);*/
    topsp = top;
    top = top - funcInfo->localSize;
}

void execute_funcexit (struct instruction* unused) {
    unsigned oldTop = top;
    top   = avm_get_envvalue(topsp + AVM_SAVEDTOP_OFFSET);
    pc    = avm_get_envvalue(topsp + AVM_SAVEDPC_OFFSET);
    topsp = avm_get_envvalue(topsp + AVM_SAVEDTOPSP_OFFSET);
    while (++oldTop <= top)
        avm_memcellclear(&stack[oldTop]);
}

void execute_pusharg (struct instruction* instr) {
    struct avm_memcell* arg = avm_translate_operand(&instr->arg1, &ax);
    assert(arg);

    avm_assign(&stack[top], arg);
    ++totalActuals;
    avm_dec_top();
}

void execute_newtable (struct instruction* instr) {
    struct avm_memcell* lv = avm_translate_operand(&instr->arg1, (struct avm_memcell*) 0);
    assert(lv && (&stack[N-1] >= lv && lv > &stack[top] || lv==&retval));

    avm_memcellclear(lv);

    lv->type = table_m;
    lv->data.tableVal   = avm_tablenew();
    avm_tableincrefcounter(lv->data.tableVal);
}

void execute_tablegetelem(struct instruction* instr) {
   struct avm_memcell* lv = avm_translate_operand(&instr->result, (struct avm_memcell*) 0);
    struct avm_memcell* t  = avm_translate_operand(&instr->arg1,   (struct avm_memcell*) 0);
   struct avm_memcell* i  = avm_translate_operand(&instr->arg2,   &ax);

    assert(lv && (&stack[-1] >= lv && lv > &stack[top] || lv == &retval));
    assert(t  && &stack[N-1] >= t  && t  > &stack[top]);
    assert(i);

    avm_memcellclear(lv);
    lv->type = nil_m;  

    if (t->type != table_m) {
        avm_error("illegal use of type %s as table!", typeStrings[t->type]);
    }
    else {
       struct avm_memcell* content = avm_tablegetelem(t->data.tableVal, i);
        if (content)
            avm_assign(lv, content);
        else {
            char* ts = avm_tostring(t);
            char* is = avm_tostring(i);
          printf("%s[%s] not found!", ts, is);
          
            free(ts);
            free(is);
        }
    }
}

//15.35
void execute_tablesetelem (struct instruction* instr) {
    struct avm_memcell* t    = avm_translate_operand(&instr->arg1,  (struct avm_memcell*) 0);
    struct avm_memcell* i    = avm_translate_operand(&instr->arg2,    &ax);
    struct avm_memcell* c    = avm_translate_operand(&instr->result,    &bx);

    assert(t &&  &stack[N-1] >= t && t > &stack[top] );
    assert(i && c);

    if (t->type != table_m)
        avm_error("illegal use of type %s as table!", typeStrings[t->type]);
    else
        avm_tablesetelem(t->data.tableVal, i, c);
}


void execute_arithmetic (struct instruction* instr) {
    struct avm_memcell* lv  = avm_translate_operand(&instr->result,(struct avm_memcell*)0);
    struct avm_memcell* rv1 = avm_translate_operand(&instr->arg1,&ax);
    struct avm_memcell* rv2 = avm_translate_operand(&instr->arg2,&bx);

    assert(
        lv &&
        ( &stack[N-1] >= lv && lv > &stack[top] || lv == &retval )
    );
    assert(rv1 && rv2);

    if (rv1->type != number_m || rv2->type != number_m) {
        avm_error("not a number in arithmetic!");
        executionFinished = 1;
    }
    else {
        arithmetic_func_t op = arithmeticFuncs[instr->opcode - add_v];
        avm_memcellclear(lv);
        lv->type = number_m;
        lv->data.numVal  = (*op)(rv1->data.numVal, rv2->data.numVal);
    }
}



struct avm_memcell* avm_getactual (unsigned i) {
    assert(i < avm_totalactuals());
    return &stack[topsp + AVM_STACKENV_SIZE+1+i];
}

unsigned avm_totalactuals (void) {
    return avm_get_envvalue(topsp + AVM_NUMACTUALS_OFFSET);
}
void execute_uminus (struct instruction* instr){}

 void execute_and (struct instruction* instr){}
 void execute_or (struct instruction* instr){}
 void execute_not (struct instruction*){}
 
 void execute_jne (struct instruction* instr){

    assert(instr->result.type == label_a);

    struct avm_memcell* rv1 = avm_translate_operand(&instr->arg1, &ax);
    struct avm_memcell* rv2 = avm_translate_operand(&instr->arg2, &bx);

    unsigned char result = 0;
 
     if (rv1->type == undef_m || rv2->type == undef_m) {
         avm_error("'undef' involved in equality!");
     }
     else if (rv1->type == bool_m || rv2->type == bool_m) {
         result = (avm_tobool(rv1) != avm_tobool(rv2));
     }
     else if (rv1->type == nil_m || rv2->type == nil_m) {
         result = rv1->type != nil_m || rv2->type != nil_m;
     }
     else if (rv1->type != rv2->type) {
         avm_error(
             "%s == %s is illegal!",
             typeStrings[rv1->type],
             typeStrings[rv2->type]
         );
     }
     else { //typeSting : number,string,bool,table, userfunc,libfunc, nil, undef
         if(rv1->type == number_m ){
             if(rv1->data.numVal!=rv2->data.numVal){
                 result = 1;
             }else{
                 result =0;
             }
         }else if(rv1->type == string_m){
             if(strcmp(rv1->data.strVal, rv2->data.strVal)!=0){
                 result = 1;
             }else{
                 result =0;
             }
         }else if(rv1->type == bool_m){
             if(rv1->data.boolVal!=rv2->data.boolVal){
                 result = 1;
             }else{
                 result =0;
             }
         }else if(rv1->type == table_m){
             result=0;//ylopohsh me ta internal
         }else if(rv1->type == userfunc_m){
             if(rv1->data.funcVal != rv2->data.funcVal){
                 result = 1;
             }else{
                 result =0;
             }
         }else if(rv1->type == libfunc_m){
             if(strcmp(rv1->data.libfuncVal, rv2->data.libfuncVal)!=0){
                 result = 1;
             }else{
                 result =0;
             }
         }
     }
 
     if (!executionFinished && result)
         pc = instr->result.val;
 }
 void execute_jle (struct instruction* instr){
    assert(instr->result.type == label_a);

    struct avm_memcell* rv1 = avm_translate_operand(&instr->arg1, &ax);
    struct avm_memcell* rv2 = avm_translate_operand(&instr->arg2, &bx);

    unsigned char result = 0;
 
     if (rv1->type == undef_m || rv2->type == undef_m) {
         avm_error("'undef' involved in <= !");
     }
     else if (rv1->type == bool_m || rv2->type == bool_m) {
        avm_error("'bool' involved in <= !");
     }
     else if (rv1->type == nil_m || rv2->type == nil_m) {
        avm_error("'nil' involved in <= !");
     }
     else if (rv1->type != rv2->type) {
         avm_error(
             "%s <= %s is illegal!",
             typeStrings[rv1->type],
             typeStrings[rv2->type]
         );
     }
     else { //typeSting : number,string,bool,table, userfunc,libfunc, nil, undef
         if(rv1->type == number_m ){
             if(rv1->data.numVal<=rv2->data.numVal){
                 result = 1;
             }else{
                 result =0;
             }
         }else if(rv1->type == string_m){
            if(strcmp(rv1->data.strVal,rv2->data.strVal)<=0){
                 result = 1;
             }else{
                 result =0;
             }
         }else{
            avm_error("invalid type involved in <= !");
         }
     }
 
     if (!executionFinished && result)
         pc = instr->result.val;

 }


 void execute_jge (struct instruction* instr){
 assert(instr->result.type == label_a);

    struct avm_memcell* rv1 = avm_translate_operand(&instr->arg1, &ax);
    struct avm_memcell* rv2 = avm_translate_operand(&instr->arg2, &bx);

    unsigned char result = 0;
 
     if (rv1->type == undef_m || rv2->type == undef_m) {
         avm_error("'undef' involved in >= !");
     }
     else if (rv1->type == bool_m || rv2->type == bool_m) {
        avm_error("'bool' involved in >= !");
     }
     else if (rv1->type == nil_m || rv2->type == nil_m) {
        avm_error("'nil' involved in >= !");
     }
     else if (rv1->type != rv2->type) {
         avm_error(
             "%s >= %s is illegal!",
             typeStrings[rv1->type],
             typeStrings[rv2->type]
         );
     }
     else { //typeSting : number,string,bool,table, userfunc,libfunc, nil, undef
         if(rv1->type == number_m ){
             if(rv1->data.numVal>=rv2->data.numVal){
                 result = 1;
             }else{
                 result =0;
             }
         }else if(rv1->type == string_m){
            if(strcmp(rv1->data.strVal,rv2->data.strVal)>=0){
                 result = 1;
             }else{
                 result =0;
             }
         }else{
            avm_error("invalid type involved in >= !");
         }
     }
 
     if (!executionFinished && result)
         pc = instr->result.val;
    
 }
 void execute_jlt (struct instruction* instr){
     assert(instr->result.type == label_a);

    struct avm_memcell* rv1 = avm_translate_operand(&instr->arg1, &ax);
    struct avm_memcell* rv2 = avm_translate_operand(&instr->arg2, &bx);

    unsigned char result = 0;
 
     if (rv1->type == undef_m || rv2->type == undef_m) {
         avm_error("'undef' involved in < !");
     }
     else if (rv1->type == bool_m || rv2->type == bool_m) {
        avm_error("'bool' involved in < !");
     }
     else if (rv1->type == nil_m || rv2->type == nil_m) {
        avm_error("'nil' involved in < !");
     }
     else if (rv1->type != rv2->type) {
         avm_error(
             "%s < %s is illegal!",
             typeStrings[rv1->type],
             typeStrings[rv2->type]
         );
     }
     else { //typeSting : number,string,bool,table, userfunc,libfunc, nil, undef
         if(rv1->type == number_m ){
             if(rv1->data.numVal<rv2->data.numVal){
                 result = 1;
             }else{
                 result =0;
             }
         }else if(rv1->type == string_m){
            if(strcmp(rv1->data.strVal,rv2->data.strVal)<0){
                 result = 1;
             }else{
                 result =0;
             }
         }else{
            avm_error("invalid type involved in < !");
         }
     }
 
     if (!executionFinished && result)
         pc = instr->result.val;
    

 }

 void execute_jgt (struct instruction* instr){
    assert(instr->result.type = label_a);

    struct avm_memcell* rv1 = avm_translate_operand(&instr->arg1, &ax);
    struct avm_memcell* rv2 = avm_translate_operand(&instr->arg2, &bx);

    unsigned char result = 0;
 
     if (rv1->type == undef_m || rv2->type == undef_m) {
         avm_error("'undef' involved in > !");
     }
     else if (rv1->type == bool_m || rv2->type == bool_m) {
        avm_error("'bool' involved in > !");
     }
     else if (rv1->type == nil_m || rv2->type == nil_m) {
        avm_error("'nil' involved in > !");
     }
     else if (rv1->type != rv2->type) {
         avm_error(
             "%s < %s is illegal!",
             typeStrings[rv1->type],
             typeStrings[rv2->type]
         );
     }
     else { //typeSting : number,string,bool,table, userfunc,libfunc, nil, undef
         if(rv1->type == number_m ){
             if(rv1->data.numVal>rv2->data.numVal){
                 result = 1;
             }else{
                 result =0;
             }
         }else if(rv1->type == string_m){
            if(strcmp(rv1->data.strVal,rv2->data.strVal)>0){
                 result = 1;
             }else{
                 result =0;
             }
         }else{
            avm_error("invalid type involved in > !");
         }
     }
 
     if (!executionFinished && result)
         pc = instr->result.val;
    
 }



 void execute_nop (struct instruction* instr ){
    
 }

 void execute_jump(struct instruction* instr){
    pc=instr->result.val;  
 }


double add_impl (double x, double y){return x+y;}
double sub_impl (double x, double y){return x-y;}
double mul_impl(double x, double y){ return x*y;}
double div_impl(double x, double y){ return x/y;}
double mod_impl(double x, double y){return ((unsigned) x) % ((unsigned) y);}    



/*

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
*/

char* number_tostring(struct avm_memcell* a){
    
    char* x=malloc(sizeof(char)*100);
    
    snprintf(x, 100, "%lf",a->data.numVal);

    return x;
}


 char* string_tostring(struct avm_memcell* a ){
    
    char* x=malloc(sizeof(char)*100);

    snprintf(x, 100, "%s",a->data.strVal);

    
    return x;
}

 char* bool_tostring(struct avm_memcell* a){

    //char* x=malloc(sizeof(char)*100);
    if (a->data.boolVal==0){
        return strdup("false");
    }else{
        return strdup("true");
    }

}
 char* table_tostring(struct avm_memcell* a){

    char* x=malloc(sizeof(char)*100);

    snprintf(x, 100, "%s","TABLE [] ");

    
    return x;   
    
}

 char* userfunc_tostring(struct avm_memcell* a)
 {
    /*na to ftiaksoume*/

    
    char* x=malloc(sizeof(char)*100);

    
    snprintf(x, 100,"USERFUNC: %s",userFuncs[a->data.funcVal].id);
    
    return x;   

}

 char* libfunc_tostring(struct avm_memcell* a){

    char* x=malloc(sizeof(char)*100);

    snprintf(x, 100, "%s",a->data.libfuncVal);
    
    return x;   

}

 char* nil_tostring(struct avm_memcell* a){
    char* x=malloc(sizeof(char)*100);

    snprintf(x, 100, "%s","nil");

    
    return x;   
}
 char* undef_tostring(struct avm_memcell* a ){
    char* x=malloc(sizeof(char)*100);

    snprintf(x, 100, "%s","undef");

    return x;
}

char* avm_tostring(struct avm_memcell* m) {
    assert(m->type >= 0 && m->type <= undef_m);
    return (*tostringFuncs[m->type])(m);
}

unsigned char number_tobool(struct avm_memcell* m) {return m->data.numVal != 0;}
unsigned char string_tobool(struct avm_memcell* m) {return m->data.strVal[0] != '\0';}
unsigned char bool_tobool(struct avm_memcell* m) {return m->data.boolVal;}
unsigned char table_tobool(struct avm_memcell* m) { return 1;}
unsigned char userfunc_tobool(struct avm_memcell* m) { return 1;}
unsigned char libfunc_tobool(struct avm_memcell* m) {return 1;}
unsigned char nil_tobool(struct avm_memcell* m) {return 0;}
unsigned char undef_tobool(struct avm_memcell* m) {return 0;}

void avm_push_envvalue(unsigned val) {
    stack[top].type        = number_m;
    stack[top].data.numVal = val;
    avm_dec_top();
}

void avm_callsaveenvironment(void) {
    avm_push_envvalue(totalActuals);
    assert(code[pc].opcode == call_v);
    avm_push_envvalue(pc + 1);
    avm_push_envvalue(top + totalActuals + 2);
    avm_push_envvalue(topsp);
}


void avm_calllibfunc(char* id) {
    library_func_t f = avm_getlibraryfunc(id);
    if (!f) {
        avm_error("unsupported lib func '%s' called!", id);
        executionFinished = 1;
    }
    else {
        avm_callsaveenvironment();
        topsp = top;
        totalActuals = 0;
        (*f)();
        if (!executionFinished)
            execute_funcexit((instruction*)0);
    }
}






/*
	SymTable_put(oSYMTABLE,"print",0,0,__libfunc);
	SymTable_put(oSYMTABLE,"input",0,0,__libfunc);
	SymTable_put(oSYMTABLE,"objectmemberkeys",0,0,__libfunc);
	SymTable_put(oSYMTABLE,"objecttotalmembers",0,0,__libfunc);
	SymTable_put(oSYMTABLE,"objectcopy",0,0,__libfunc);
	SymTable_put(oSYMTABLE,"totalarguments",0,0,__libfunc);
	SymTable_put(oSYMTABLE,"argument",0,0,__libfunc);
	SymTable_put(oSYMTABLE,"typeof",0,0,__libfunc);
	SymTable_put(oSYMTABLE,"strtonum",0,0,__libfunc);
	SymTable_put(oSYMTABLE,"sqrt",0,0,__libfunc);
	SymTable_put(oSYMTABLE,"cos",0,0,__libfunc);
	SymTable_put(oSYMTABLE,"sin",0,0,__libfunc);

*/



struct library_func_t_list{
    char* name;//onoma
    library_func_t lib;//ylopoihsh function pointer
    struct library_func_t_list* next;
};


typedef struct library_func_t_list library_func_t_list;

struct library_func_t_list* head_lib=NULL; 

void avm_registerlibfunc (char* id, library_func_t addr){

    struct library_func_t_list* lis=(library_func_t_list*)malloc(sizeof(library_func_t_list));
    lis->name=strdup(id);
    lis->lib=addr;
    lis->next= NULL;

    //insert
    if (head_lib==NULL){
        head_lib=lis;

        head_lib->next=NULL;
        return ;
    }
    
    struct library_func_t_list* tmp = head_lib;
    while(tmp->next!=NULL){
        tmp=tmp->next;
    }

    tmp->next=lis;
    return;
}

library_func_t avm_getlibraryfunc(char *str){
    library_func_t_list *head=head_lib;
    int found=0;
    //assert(head);
   while(found!=1&&head){
        if(!strcmp(str,head->name)){
            found=1;
            break;
        } 
        head=head->next;
   }
   if(found==1){
    return head->lib;
   }else{
    return NULL;
   }
}

void libfunc_print(void){
    unsigned n = avm_totalactuals();
    for(unsigned i = 0; i<n; ++i){
        char* s = avm_tostring(avm_getactual(i));
        //puts(s); 
        printf("%s ",s);
        free(s);
    }
}

//15.26
/*extern void avm_push_table_arg(avm_table* t) {
    stack[top].type = table_m;
    avm_tableincrefcounter(stack[top].data.tableVal = t);
    ++totalActuals;
   avm_dec_top();
}*/

void libfunc_typeof(void){
    unsigned n = avm_totalactuals();

    if(n!=1)
        avm_error("one argument (not %d) expected in 'typeof'", n);
    else{

        avm_memcellclear(&retval);
        retval.type =  string_m;
        retval.data.strVal = strdup(typeStrings[avm_getactual(0)->type]);
    }
}


void libfunc_argument(){
    
    //pairnoume to topsp tis synartisis pou mas kalese
    unsigned p_topsp = avm_get_envvalue(topsp + AVM_SAVEDTOPSP_OFFSET);
    //arxikopoioume to retval pou einai kataxwritis
    avm_memcellclear(&retval);

    if (!p_topsp) { //elegxos
        avm_error("argument' called outside a function!");
        retval.type = nil_m;
    }
    else {
    
        //to i osto argument xrisimopoiwntas to orisma pou dothike stin argument (avm_getactual(0))
        //elegxos oti to avm_getactual(0) einai 1
        unsigned n = avm_totalactuals();

        if(n!=1)
            avm_error("one argument (not %d) expected in 'argument'", n);
        else if(avm_getactual(0)->type!=number_m){
            avm_error("argument should be number ");
        }else if((int)(avm_getactual(0)->data.numVal)>=avm_get_envvalue(p_topsp + AVM_NUMACTUALS_OFFSET)){
            avm_error("wrong argument number oute of range");
        }else{
            avm_memcell am = stack[p_topsp + 4 + (int)(avm_getactual(0)->data.numVal) + 1];;
            if(am.type==string_m){
                retval.data.strVal = strdup(am.data.strVal);
				retval.type = string_m;
            }else if(am.type==libfunc_m){
                retval.data.libfuncVal = strdup(am.data.libfuncVal);
				retval.type = libfunc_m;
            }else{
                retval=am;
            }
        } 

    }

}

void libfunc_totalarguments(void) {

    unsigned p_topsp = avm_get_envvalue(topsp + AVM_SAVEDTOPSP_OFFSET);
    avm_memcellclear(&retval);

    if (!p_topsp) { 
        avm_error("'totalarguments' called outside a function!");
        retval.type = nil_m;
    }
    else {

        retval.type = number_m;
        retval.data.numVal    = avm_get_envvalue(p_topsp + AVM_NUMACTUALS_OFFSET);
    }
}



void avm_initialize(void) {
    avm_initstack();

    avm_registerlibfunc("print", libfunc_print);
    avm_registerlibfunc("typeof", libfunc_typeof);
    avm_registerlibfunc("totalarguments", libfunc_totalarguments);
    avm_registerlibfunc("argument", libfunc_argument);
    
    top = AVM_STACKSIZE-1-max_globals-1;

    //printf("TOP = %d\n", top);


    /* Same for all the rest library functions. */
}


int main(){
    binary_file();
//    print_the_instructions();
    avm_initialize();
    for(;;){
        execute_cycle();
        //if(ex)
    }
}

