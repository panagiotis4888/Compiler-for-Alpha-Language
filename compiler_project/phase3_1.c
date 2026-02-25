#include "phase3_1.h"
#include "SymTable.h"

extern int yylineno;
extern     struct SymTable SyMTABLE;

extern     SymbolTableEntry *currentSymbol;
extern unsigned int totalscope;


unsigned programVarOffset=0;
unsigned functionLocalOffset=0;
unsigned formalArgOffset  =0;
unsigned scopeSpaceCounter =1;
char str[10];


quad*               quads=(quad*) 0;
unsigned            total=0;
unsigned int        currQuad=0;

stack1 * SCOPE_OFFSET_STACK = NULL;
stack1 * LOOP_COUNTER_STACK = NULL; 

expr* make_reverse_list(expr* list){
    
    expr *reversed_elist=NULL;
    expr* prev= NULL;

    expr* nn=NULL;
    while (list!=NULL){
        
        nn = list->next;

        list->next = prev;
        prev = list;
        reversed_elist = list->next;
                        
    
        list=nn;
    }
    reversed_elist = prev;
    
    return reversed_elist;
    

}


expr* make_call (expr* lv, expr* reversed_elist) {
        
    expr* func = emit_iftableitem(lv);
    reversed_elist=make_reverse_list(reversed_elist);   
    
    while (reversed_elist) {
        emit(param, reversed_elist, NULL, NULL, 0, yylineno);
        reversed_elist = reversed_elist->next;
        
    }
    emit(call, func,NULL, NULL,0,yylineno);
    expr* result = newexpr(var_e);
    result->sym = newtemp();
    emit(getretval, NULL, NULL, result,0,yylineno);
    return result;
    }




struct expr* get_first(struct expr* elist){
        struct expr* el1=elist;
        if(el1==NULL){
            return NULL; 
        }
        
        return el1;
    }


struct expr* get_last(struct expr* elist){
    struct expr* el1=elist;
    if(el1==NULL){
        return NULL; 
    }
    while(el1->next!=NULL){
        el1 = el1->next; 
    }
    return el1;
}
    

void expand(void){
    assert(total==currQuad);
    quad *p=(quad*)malloc(NEW_SIZE);
    if(quads){
        memcpy(p,quads,CURR_SIZE);
        free(quads);
    }
    quads=p;
    total+=EXPAND_SIZE;
}

void emit(
    iopcode op,
    expr* arg1,
    expr* arg2,
    expr* result,
    unsigned label,
    unsigned line){
        if(currQuad==total)
            expand();
    
        quad*p=quads+currQuad++;
        p->op=op;
        p->arg1=arg1;
        p->arg2=arg2;
        p->result=result;
        p->label=label;
        p->line=line;



}


scopespace_t currscopespace(void){
    if(scopeSpaceCounter==1){
        return programvar;
    }else{
        if(scopeSpaceCounter %2==0){
            return formalarg;
        }else{
            return functionlocal;
        }
    }
}


unsigned currscopeoffset(void){
    switch(currscopespace()){
        case programvar: return programVarOffset;
        case functionlocal: return functionLocalOffset;
        case formalarg: return formalArgOffset;
        default: assert(0);
    }
    
}


void push_scopeoffstack(){
    stack1 *new=(stack1*)malloc(sizeof(stack1));
    
    new->num=currscopeoffset();
    new->next=SCOPE_OFFSET_STACK;

    SCOPE_OFFSET_STACK=new; 
}

void push_loopstack(int counter){
    stack1 *new=(stack1*)malloc(sizeof(stack1));
    
    new->num=counter;
    new->next=LOOP_COUNTER_STACK;

    LOOP_COUNTER_STACK=new; 
}
int pop_loopstack(){
    
    int num = LOOP_COUNTER_STACK->num; 
    LOOP_COUNTER_STACK=LOOP_COUNTER_STACK->next;
    return num;
}
bool isEmpty(){
    return SCOPE_OFFSET_STACK==NULL;
}

int pop(){
    assert(isEmpty()==false);
    int num = SCOPE_OFFSET_STACK->num; 
    SCOPE_OFFSET_STACK=SCOPE_OFFSET_STACK->next;
    return num;
}


void inccurrscopeoffset(void){
    switch(currscopespace()){
        case programvar: ++programVarOffset; break;
        case functionlocal: ++functionLocalOffset; break;
        case formalarg: ++formalArgOffset; break;
        default: assert(0);
    }
}

void enterscopespace(void){
    ++scopeSpaceCounter;
}

void exitscopespace(void){
    assert(scopeSpaceCounter>1); --scopeSpaceCounter;
}


expr* emit_iftableitem(expr* e) {
    if (e->type != tableitem_e) {
        return e;
    }
    else{
        expr* result = newexpr(var_e);
        result->sym = newtemp();
        emit(tablegetelem,e, e->index, result,0,yylineno);
    
        return result;
    }
   
}




expr* member_item(expr * lvalue, char * name){
    lvalue = emit_iftableitem(lvalue);
    expr* item = newexpr(tableitem_e);
    item->sym = lvalue->sym;
    item->index = newexpr_conststring(name);
    return item;
}


expr* lvalue_expr(SymbolTableEntry* sym) {
    assert(sym);
    expr* e = (expr*)malloc(sizeof(expr));
    e->sym = sym;

    e->next=(expr*) 0;
    e->sym =sym;

    switch (sym->symbol_type){
        case var_s              :  e->type= var_e; break;
        case programfunc_s      :  e->type = programfunc_e; break;
        case libraryfunc_s          :  e->type = libraryfunc_e; break;
        default                 :  assert(0);
    }
    return e;
}

expr* newexpr(expr_t t){
    expr* e= (expr*) malloc(sizeof(expr));
    memset(e,0,sizeof(expr));
    e->type =t;
    return e;
}

expr* newexpr_conststring (char* s){
    expr* e=newexpr(conststring_e);
    e->strConst= strdup(s);
    return e;
}

expr* newexpr_constbool (unsigned char b){
    expr* e=newexpr(constbool_e);
    e->boolConst=b;
    return e;
}

int tempcounter = 0;
char* newtempname(void) { 
    char str[10];
    snprintf(str, sizeof(str), "_t%d", tempcounter);
    tempcounter++;
    return strdup(str) ;
}

 void resettemp(void) {tempcounter = 0;}
 
 SymbolTableEntry* newtemp(void) {
    char* name =  newtempname();
    currentSymbol=NULL;
    SymTableLookup(&SyMTABLE,name, totalscope);
    SymbolTableEntry* sym = currentSymbol ;
    if (sym == NULL){
        enum SymbolType type;

        if(totalscope==0){
            type=__global;
        }else{
            type=__local;
        }

        currentSymbol=SymTable_put(&SyMTABLE, name, yylineno, totalscope, type);
        currentSymbol->space = currscopespace();
        currentSymbol->offset = currscopeoffset();
        inccurrscopeoffset();
                                
         return currentSymbol;
       
    }else
        return sym;


}


int islabel(iopcode op){
    switch(op){
    case jump: return 1;
        case  if_eq: return 1;
        case if_noteq: return 1;
        case if_greater: return 1;
        case if_less: return 1;
        case if_greatereq: return 1;
        case if_lesseq: return 1;
    default:
         return 0;
    }
}

char* iopcodeToString(iopcode op){
    switch(op){
        case assign: return "assign";
        case add: return "add";
        case sub: return "sub";
        case mul: return "mul";
        case diiv: return "div";
        case mod: return "mod";
        case and : return "and";
        case or : return "or";
        case not : return "not";
        case uminus: return "uminus";
        case tablecreate: return "tablecreate";
        case tablegetelem: return "tablegetelem";
        case tablesetelem: return "tablesetelem";
        
        case jump: return "jump";
        case  if_eq: return "if_eq";
        case if_noteq: return "if_noteq";
        case if_greater: return "if_greater";
        case if_less: return "if_less";
        case if_greatereq: return "if_greatereq";
        case if_lesseq: return "if_lesseq";
        
        case call: return "call";
        case param: return "param";
        case ret: return "ret";

        case getretval: return "getretval";
        case funcstart: return "funcstart";
        case funcend: return "funcend";
        default : assert(0);
    }
}
char *exprToString(expr* e){
    if(e==NULL)return strdup(" ");
    if(e!=NULL && e->sym!=NULL){
        return strdup(e->sym->name);
    }

    char str[50];
    if(e->type==constnum_e){
        snprintf(str, sizeof(str), "%.3f", e->numConst);
        return strdup(str);
    }
    if(e->type==constbool_e){
       
        if (e->boolConst==0){
            return strdup("'false'");
        }else{  
            return strdup("'true'");
        }
    }
    
    if (e->type==conststring_e){
        snprintf(str,sizeof(str), "\"%s\"", e->strConst);
        return strdup(str);
    }
    if(e->type==nil_e){
        snprintf(str,sizeof(str), "nil");
        return strdup(str);
    }
    assert(0);
    return "FIX IT";
}  


void print_the_quads(void){ FILE* fptr;
    char data[550];

    fptr = fopen("quads.txt", "w");

    if (fptr == NULL) 
        printf("The file is not opened.");
    else{
        printf("The file is now opened.\n");
      
       



    int i=0;
    printf("\n\n");
    fputs("\n\n",fptr);
    int Width_of_coll=16;
    printf("Quad    Opcode           Result          Arg1            Arg2             Label\n");
    fputs("Quad         Opcode           Result          Arg1            Arg2             Label\n",fptr);

    printf("------------------------------------------------------------------------------\n");
    fputs("-------------------------------------------------------------------------------------\n",fptr);

    
    for(i=0;i<currQuad;i++){
        
        printf("%d: ",i+1);
        fprintf(fptr, "\n %d:     ", i+1);
       
        printf("\t%s ",iopcodeToString(quads[i].op));
        
        
        
        
        if (i >=9){
            fputs("    ",fptr);
        }else {
            fputs("     ",fptr);
        }
        fprintf(fptr,"%s ", iopcodeToString(quads[i].op));
        
        
        
        int j=strlen(iopcodeToString(quads[i].op));
        for(int k=0;k<Width_of_coll-j;k++){
            printf(" ");
            fputs(" ",fptr);

        }

        
        
        if(quads[i].result){
            printf("%s",exprToString(quads[i].result));
            fprintf(fptr,"%s", exprToString(quads[i].result));

            for(int k=strlen(exprToString(quads[i].result));k<Width_of_coll;k++){
                printf(" ");
                fputs(" ",fptr);
            }
        }else{
            for(int k=0;k<Width_of_coll;k++){
                printf(" ");
                fputs(" ",fptr);
            }
        }
 
        if(quads[i].arg1){

            printf("%s",exprToString(quads[i].arg1));
            fprintf(fptr,"%s", exprToString(quads[i].arg1));
            for(int k=strlen(exprToString(quads[i].arg1));k<Width_of_coll;k++){
                printf(" ");
                fputs(" ",fptr);
            }

        }else{
            for(int k=0;k<Width_of_coll;k++){
                printf(" ");
                fputs(" ",fptr);
            }
        }
            
        if(quads[i].arg2){
            printf("%s ",exprToString(quads[i].arg2));
            fprintf(fptr,"%s", exprToString(quads[i].arg2));
            for(int k=strlen(exprToString(quads[i].arg2));k<Width_of_coll;k++){
                printf(" ");
                fputs(" ",fptr);
                
                
                
                

            }

        }else{
            for(int k=0;k<Width_of_coll;k++){
                printf(" ");
                fputs(" ",fptr);
            }
        }
        
        if(islabel(quads[i].op)){
            if((quads[i].op)==10||(quads[i].op)==11||(quads[i].op)==12||(quads[i].op)==13||(quads[i].op)==14||(quads[i].op)==15){
                printf("%d\t",quads[i].label+1);
                fprintf(fptr,"%d", quads[i].label+1);
                fputs("     ",fptr);
                
            }else{
                printf(" %d",quads[i].label+1);
                fprintf(fptr,"%d", quads[i].label+1);
                fputs("    ",fptr);
            }
        }

           
        printf("\n");
        fputs("\n",fptr);
    }

      
        fclose(fptr);
        printf("successfully written in file "
               "quads.txt\n");
       
    }


}



expr* newexpr_constnum(double i){
    expr* e = newexpr(constnum_e);
    e->numConst = i;   
    return e;
}

void check_arith (expr* e, const char* context) {
    if ( e->type == constbool_e ||
    e->type == conststring_e ||
    e->type == nil_e ||
    e->type == newtable_e ||
    e->type == programfunc_e ||
    e->type == libraryfunc_e ||
    e->type == boolexpr_e )
    fprintf(stderr, "Illegal expr used in %s!", context);
    }


   void resetformalargsoffset(void)
   {
    formalArgOffset = 0;
   }
   
   void resetfunctionlocalsoffset(void)
   {
    functionLocalOffset = 0;
   }
   
   void restorecurrscopeoffset(unsigned n)
   {
    switch(currscopespace()){
        case programvar: programVarOffset = n; break;
        case functionlocal: functionLocalOffset = n; break;
        case formalarg: formalArgOffset = n; break;
        default: assert(0);
    }
   }

   unsigned nextquadlabel(void){
    return currQuad;
   }

   


   void patchlabel (unsigned quadNo,unsigned label){
     assert(quadNo<currQuad);
     quads[quadNo].label=label;
   }
   
   unsigned int istempname (char* s) {
        return *s == '_';
   }
    unsigned int istempexpr (expr* e) {
        return e->sym && istempname(e->sym->name);
    }


    indexList* createNode(expr* e1, expr* e2){
        indexList* il = (indexList*)malloc(sizeof(indexList));
        il->exprecion1 = e1;
        il->exprecion2 = e2;
        il->next = NULL;
        return il;
    }
    
    indexList* insert_indexlist(indexList* node, indexList* lista ){
        indexList* list=lista;

        if (list!=NULL){
            while (list->next!=NULL){
                list=list->next; 
            }
            list->next = node;
        }else {
            return node;
        }
        
        return lista;
}

   
stmt_t* make_stmt (stmt_t* s){
     if(s==NULL)
        s = (stmt_t*)malloc(sizeof(stmt_t));
     s->breakList = s->contList = 0;
     return s; 
}

int newlist (int i){ 
    quads[i].label = 0; 
    return i; 
}



int mergelist (int l1, int l2) {
        if (!l1)
            return l2;
        else
        if (!l2)
            return l1;
        else {
            int i = l1;
            while (quads[i].label)
                i = quads[i].label;
            quads[i].label = l2;
            return l1;
        }
}

void patchlist (int list, int label) {
    while (list) {
        int next = quads[list].label;
        quads[list].label = label;
        list = next;
    }
}