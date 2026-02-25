%{
    #include <stdio.h>
    
    #include "phase4.h"

    int yyerror (char* yaccProvideMessage);
    int yylex (void);

    extern int yylineno;
    extern char* yytext;
    extern FILE*yyin;
    
    unsigned int totalscope=0;
    unsigned int funNum=0;
    
    SymbolTableEntry *currentSymbol;
    void synartishGiaFunction22(struct expr *x);
    
    /* to symbol table */
    struct SymTable SyMTABLE;
    int loopcounter=0;
    int functcounter=0;
    

%}


%start program

%token IF
%token ELSE
%token WHILE
%token FOR
%token FUNCTION
%token RETURN
%token BREAK
%token CONTINUE
%token AND
%token NOT
%token OR
%token LOCAL
%token TRUE
%token FALSE
%token NIL
%token OPERATOR_EQ
%token OPERATOR_NEQ
%token OPERATOR_LEQ
%token OPERATOR_GEQ
%token OPERATOR_AS
%token OPERATOR_PP
%token OPERATOR_P
%token OPERATOR_SS
%token OPERATOR_S
%token OPERATOR_L
%token OPERATOR_G
%token OPERATOR_M
%token OPERATOR_MOD
%token OPERATOR_DIV
%token PUNCTUATION_O_CB
%token PUNCTUATION_C_CB
%token PUNCTUATION_O_P
%token PUNCTUATION_C_P
%token PUNCTUATION_O_SB
%token PUNCTUATION_C_SB
%token PUNCTUATION_S
%token PUNCTUATION_CM
%token PUNCTUATION_D_C
%token PUNCTUATION_C
%token PUNCTUATION_D_D
%token PUNCTUATION_D

%type <exprNode> lvalue
%type <exprNode> assignexpr
%type <exprNode> expr
%type <exprNode> member

%type <exprNode> primary
%type <exprNode> term const
%type <exprNode> call
%type <exprNode> objectdef
%type <symNode> funcdef

%type <stringValue> funcname
%type <intValue> funcbody
%type <symNode> funcprefix 
%type <intValue> ifprefix
%type <intValue> elseprefix
%type <intValue> whilestart
%type <intValue> whilecond
%type <intValue> whilestmt
%type <forNode> forprefix
%type <intValue> N1 N2 N3 
%type <intValue> M

%type<callNode>  callsuffix
%type<callNode>  normcall
%type<callNode>  methodcall 

%type <exprNode> elist commaexpr

%type <indexNode> indexed indexedelem commaindex

%type <stmtNode> stmt statement loopstmt block ifstmt

%token <intValue> INTEGER 
%token <realValue> REAL
%token <stringValue> STRING ID


%union{
    char*   stringValue;
    int     intValue;
    double  realValue;
    struct SymbolTableEntry* symNode;
    struct expr* exprNode;
    struct call* callNode;
    struct indexList* indexNode;
    struct forprefix* forNode; 
    struct stmt_t* stmtNode;
}

%left      OPERATOR_AS 
%left       OR     
%left       AND
%nonassoc   OPERATOR_EQ OPERATOR_NEQ
%nonassoc   OPERATOR_LEQ  OPERATOR_L OPERATOR_GEQ OPERATOR_G
%left       OPERATOR_P OPERATOR_S
%left       OPERATOR_MOD OPERATOR_DIV OPERATOR_M
%right      NOT  OPERATOR_PP OPERATOR_SS OPERATOR_UMIN
%left       PUNCTUATION_D PUNCTUATION_D_D
%left       PUNCTUATION_O_SB PUNCTUATION_C_SB
%left       PUNCTUATION_O_P PUNCTUATION_C_P

%%

loopstart:      {++loopcounter;};
loopend:        {--loopcounter;};
loopstmt:       loopstart stmt loopend {$$=$2;};

funcblockstart: {++functcounter; push_loopstack(loopcounter); loopcounter=0; }; 
funcblockend:   {--functcounter; loopcounter=pop_loopstack();};

program:            statement {printf("program:statement\n");}
                    |{printf("program:<empyt>\n");}
                    ;               


statement:          statement stmt {
                        $$=NULL;
                        $$=make_stmt($$);
                        printf("statement:statement stmt\n");
                        $$->breakList = mergelist($1->breakList, $2->breakList);
                        $$->contList = mergelist($1->contList, $2->contList); 
                    }
                    |stmt {$$=$1; printf("statement: stmt\n");}
                    ;    

stmt:               expr PUNCTUATION_S {printf("stmt:expr ;\n");$$=NULL;
                        $$=make_stmt($$);}
                    |ifstmt  {printf("stmt:ifstmt \n");$$=$1;}
                    |whilestmt  {printf("stmt:whilestmt \n");$$=NULL;
                        $$=make_stmt($$);}
                    |forstmt   {printf("stmt:forstmt \n");$$=NULL;
                        $$=make_stmt($$);}
                    |returnstmt{
                        $$=NULL;
                        $$=make_stmt($$);
                        if (functcounter==0){
                            yyerror("Error at return");
                        }
                        printf("stmt:returnstmt \n");
                    }
                    |BREAK PUNCTUATION_S{
                        if (loopcounter==0){
                            yyerror("Error at break");
                        }
                        $$=NULL;
                        $$=make_stmt($$); 
                        $$->breakList = newlist(nextquadlabel());
                        emit(jump,NULL,NULL,0,0,yylineno);             
                    }
                    |CONTINUE PUNCTUATION_S {
                        if (loopcounter==0){
                            yyerror("Error at continue");
                        }
                     
                        $$=NULL;
                        $$=make_stmt($$); 
                        $$->contList = newlist(nextquadlabel()); 
                        emit(jump,NULL,NULL,0,0,yylineno); 
                        
                        printf("stmt:continue ; \n");
                    }    
                    |block {printf("stmt:block \n");$$=$1;}
                    |funcdef  {printf("stmt:funcdef \n");$$=NULL;
                        $$=make_stmt($$);}
                    |PUNCTUATION_S {printf("stmt: ; \n");$$=NULL;
                        $$=make_stmt($$);}
                    ;

expr:               assignexpr {$$=$1; printf("expr: assignexpr \n"); }
                    |expr OPERATOR_P expr {
                        
                        $$=newexpr(arithexpr_e);
                        $$->sym = newtemp();
                        emit(add, $1, $3, $$, 0 , yylineno);
                        
                        synartishGiaFunction22($1);synartishGiaFunction22($3);
                        printf("expr: expr + expr \n"); } 
                    |expr OPERATOR_S expr {
                        $$=newexpr(arithexpr_e);
                        $$->sym = newtemp();
                        emit(sub, $1, $3, $$, 0 , yylineno);
                        
                        synartishGiaFunction22($1);synartishGiaFunction22($3);
                        printf("expr: expr - expr \n");
                    
                    }
                    |expr OPERATOR_M expr {
                         $$=newexpr(arithexpr_e);
                        $$->sym = newtemp();
                        emit(mul, $1, $3, $$, 0 , yylineno);
                        synartishGiaFunction22($1);synartishGiaFunction22($3);
                        printf("expr: expr - expr \n");
                    }
                    |expr OPERATOR_DIV expr {
                        $$=newexpr(arithexpr_e);
                        $$->sym = newtemp();
                        emit(diiv, $1, $3, $$, 0 , yylineno);
                        synartishGiaFunction22($1);synartishGiaFunction22($3);
                        printf("expr: expr / expr \n");
                    
                    }
                    |expr OPERATOR_MOD expr {
                        $$=newexpr(arithexpr_e);
                        $$->sym = newtemp();
                        emit(mod, $1, $3, $$, 0 , yylineno);
                        synartishGiaFunction22($1);synartishGiaFunction22($3);
                        printf("expr: expr %% expr \n");
                    }
                    |expr OPERATOR_LEQ expr {
                        $$ = newexpr(boolexpr_e); 
                        $$->sym = newtemp();

                        emit(if_lesseq, $1, $3, 0, currQuad+3, yylineno); 
                        emit(assign, newexpr_constbool(0),0,$$, 0 ,yylineno); 
                        emit(jump,0,0,0, currQuad+2, yylineno); 
                        emit(assign, newexpr_constbool(1),0,$$, 0 ,yylineno);

                        synartishGiaFunction22($1);synartishGiaFunction22($3);
                        printf("expr: expr <= expr \n");
                    
                    }
                    |expr OPERATOR_L expr  {
                         $$ = newexpr(boolexpr_e); 
                        $$->sym = newtemp();

                        emit(if_less, $1, $3, 0, currQuad+3, yylineno); 
                        emit(assign, newexpr_constbool(0),0,$$, 0 ,yylineno); 
                        emit(jump,0,0,0, currQuad+2, yylineno); 
                        emit(assign, newexpr_constbool(1),0,$$, 0 ,yylineno);


                        synartishGiaFunction22($1);synartishGiaFunction22($3);
                        printf("expr: expr < expr \n");
                    
                    }
                    |expr OPERATOR_GEQ expr {
                        $$ = newexpr(boolexpr_e); 
                        $$->sym = newtemp();

                        emit(if_greatereq, $1, $3, 0, currQuad+3, yylineno); 
                        emit(assign, newexpr_constbool(0),0,$$, 0 ,yylineno); 
                        emit(jump,0,0,0, currQuad+2, yylineno); 
                        emit(assign, newexpr_constbool(1),0,$$, 0 ,yylineno);

                        
                        synartishGiaFunction22($1);synartishGiaFunction22($3);
                        printf("expr: expr >= expr \n");
                    
                    }
                    |expr OPERATOR_G expr {
                         $$ = newexpr(boolexpr_e); 
                        $$->sym = newtemp();

                        emit(if_greater, $1, $3, 0, currQuad+3, yylineno); 
                        emit(assign, newexpr_constbool(0),0,$$, 0 ,yylineno); 
                        emit(jump,0,0,0, currQuad+2, yylineno); 
                        emit(assign, newexpr_constbool(1),0,$$, 0 ,yylineno);

                        
                        synartishGiaFunction22($1);synartishGiaFunction22($3);
                        printf("expr: expr > expr \n");
                    
                    }
                    |expr OPERATOR_EQ expr {
                         $$ = newexpr(boolexpr_e); 
                        $$->sym = newtemp();

                        emit(if_eq, $1, $3, 0, currQuad+3, yylineno); 
                        emit(assign, newexpr_constbool(0),0,$$, 0 ,yylineno); 
                        emit(jump,0,0,0, currQuad+2, yylineno); 
                        emit(assign, newexpr_constbool(1),0,$$, 0 ,yylineno);


                        //synartishGiaFunction22($1);synartishGiaFunction22($3);
                        printf("expr: expr = expr \n");
                    
                    }
                    |expr OPERATOR_NEQ expr {
                         $$ = newexpr(boolexpr_e); 
                        $$->sym = newtemp();

                        emit(if_noteq, $1, $3, 0, currQuad+3, yylineno); 
                        emit(assign, newexpr_constbool(0),0,$$, 0 ,yylineno); 
                        emit(jump,0,0,0, currQuad+2, yylineno); 
                        emit(assign, newexpr_constbool(1),0,$$, 0 ,yylineno);

 
                        //synartishGiaFunction22($1);synartishGiaFunction22($3);
                        printf("expr: expr != expr \n");
                    
                    }
                    |expr OR expr {
                        //
                        $$ = newexpr(boolexpr_e); 
                        $$->sym = newtemp(); 
                        emit(or, $1 , $3, $$, 0 ,yylineno); 
                        //

                        //synartishGiaFunction22($1);synartishGiaFunction22($3);
                        printf("expr: expr or expr \n");
                    
                    }
                    |expr AND expr {
                        //
                        $$ = newexpr(boolexpr_e); 
                        $$->sym = newtemp(); 
                        emit(and, $1 , $3, $$, 0 ,yylineno); 
                        //

                        //synartishGiaFunction22($1);synartishGiaFunction22($3);
                        printf("expr: expr and expr \n");
                    
                    }
                    |term {$$=$1; printf("expr: term \n");}
                    ;



term:               PUNCTUATION_O_P expr PUNCTUATION_C_P {$$=$2;printf("term:( expr )\n");}
                    |OPERATOR_S expr %prec OPERATOR_UMIN {
                        check_arith($expr, "unary minus");
                        $term = newexpr(arithexpr_e);
                        $term->sym = newtemp();
                        emit(uminus,$expr, NULL, $term,0, yylineno);
                        synartishGiaFunction22($2);
                        printf("term: - expr\n");
                    }
                    |NOT expr {
                        $term = newexpr(boolexpr_e);
                        $term->sym = newtemp();
                        emit(not,$expr, NULL, $term,0 , yylineno);
                        printf("term:NOT expr\n");
                    }
                    |OPERATOR_PP lvalue {
                        check_arith($2, "++lvalue");
                        if ($2->type == tableitem_e) {
                            $term = emit_iftableitem($2);
                            emit(add, $term, newexpr_constnum(1), $term, 0 ,yylineno);
                            emit(tablesetelem, $2, $2->index, $term,0,yylineno);
                        }
                        else {
                            emit(add, $lvalue, newexpr_constnum(1), $lvalue,0,yylineno);
                            $term = newexpr(arithexpr_e);
                            $term->sym = newtemp();
                            emit(assign, $lvalue, NULL, $term,0,yylineno);
                        }
                        synartishGiaFunction22($2); 
                        printf("term: ++ lvalue\n");
                    } 
                    |lvalue OPERATOR_PP {      
                                check_arith($lvalue, "lvalue++");
                                $term = newexpr(var_e);
                                $term->sym = newtemp();
                                if ($1->type == tableitem_e) {
                                    expr* val = emit_iftableitem($1);
                                    emit(assign, val, NULL, $term, 0 ,yylineno);
                                    emit(add, val, newexpr_constnum(1), val, 0 ,yylineno);
                                    emit(tablesetelem, $1,  $1->index, val, 0 ,yylineno);
                                }
                                else {
                                    emit(assign, $1, NULL, $term, 0 ,yylineno);
                                    emit(add, $1, newexpr_constnum(1), $1, 0 ,yylineno);
                                }
                                synartishGiaFunction22($1);
                                printf("term: lvalue ++\n");
                    }
                    |OPERATOR_SS lvalue {
                        check_arith($2, "--lvalue");
                        if ($2->type == tableitem_e) {
                            $term = emit_iftableitem($2);
                            emit(sub, $term, newexpr_constnum(1), $term, 0 ,yylineno);
                            emit(tablesetelem, $2, $2->index, $term,0,yylineno);
                        }
                        else {
                            emit(sub, $lvalue, newexpr_constnum(1), $lvalue,0,yylineno);
                            $term = newexpr(arithexpr_e);
                            $term->sym = newtemp();
                            emit(assign, $lvalue, NULL, $term,0,yylineno);
                        }
                        synartishGiaFunction22($2); 
                        printf("term: --lvalue\n");



                        }
                    |lvalue OPERATOR_SS {
                                check_arith($1, "lvalue--");
                                $$ = newexpr(var_e);
                                $$->sym = newtemp();
                                if ($1->type == tableitem_e) {
                                    expr* val = emit_iftableitem($1);
                                    emit(assign, val, NULL, $$, 0 ,yylineno);
                                    emit(sub, val, newexpr_constnum(1), val, 0 ,yylineno);
                                    emit(tablesetelem, $1,  $1->index, val, 0 ,yylineno);
                                }
                                else {
                                    emit(assign, $1, NULL, $$, 0 ,yylineno);
                                    emit(sub, $1, newexpr_constnum(1), $1, 0 ,yylineno);
                                }
                            synartishGiaFunction22($1); 
                            printf("term: lvalue --\n");
                            
                        }
                    |primary {$$=$1;printf("term:primary\n");} 
                    ;


assignexpr : lvalue OPERATOR_AS expr {
            synartishGiaFunction22($1); printf("assignexpr:lvalue = expr\n");
            if ($lvalue->type == tableitem_e) {
                emit( 
                        tablesetelem,
                        $lvalue,
                        $lvalue->index,
                        $expr, // Use result operand for the assigned value
                        0,
                        yylineno);
                
                $assignexpr = emit_iftableitem($lvalue); // Will always emit
                $assignexpr->type = assignexpr_e;
            }
            else {
                    emit( 
                            assign,
                            $expr,
                            NULL,
                            $lvalue,
                            0,
                            yylineno
                    );
                    $assignexpr = newexpr(assignexpr_e);
                    $assignexpr->sym = newtemp();
                    emit(assign, $lvalue, NULL, $assignexpr,0,yylineno);
            }
}

primary:            lvalue {
    
    
    
                    printf("primary:lvalue\n");$$=emit_iftableitem($1);}
                    |call {printf("primary:call\n");$$=$1;}
                    |objectdef {printf("primary:objectdef\n");$$=$1;}
                    |PUNCTUATION_O_P funcdef PUNCTUATION_C_P 
                    {
                        $$= newexpr(programfunc_e);
                        $$->sym=$2;
                        printf("primary: (fundef)\n");
                        
                    }
                    |const {printf("primary:const\n");$$=$1;}
                    ;




lvalue:             ID {printf("lvalue:ID\n");
                  
                
                    if (simplevar(&SyMTABLE, yytext,totalscope)==0){
                        enum SymbolType type;

                        if(totalscope==0){
                            type=__global;
                        }else{
                            type=__local;
                        }

                        currentSymbol=SymTable_put(&SyMTABLE, yytext, yylineno, totalscope, type);
                        currentSymbol->space = currscopespace();
                        currentSymbol->offset = currscopeoffset();
                        inccurrscopeoffset();
                        $$ = lvalue_expr(currentSymbol);
                    }else{
                        /* anaferomaste edw */
                    /*    if(findscopefound(&SyMTABLE, yytext,totalscope)!=0){
                            yyerror("doesnt have access");
                        }*/
                    
                        $$=lvalue_expr(currentSymbol);
              
                    }

                    
                    } 
                    |LOCAL ID {printf("lvalue:LOCAL ID\n");}
                    
                    
                    {
                        
                        int apotelesma = SymTableLookup(&SyMTABLE,yytext,totalscope);
                        
                        /* elegxos kai raise error gia to collision me lib func */
                        //collision elegxos me lib function 
                        int isLibFunction=SymTable_isLibFunction(&SyMTABLE,yytext);
                        if(isLibFunction) {
                            if(totalscope!=0){
                                fprintf(stderr,"\t\t\n\nError:Symbol'%s'conflicts with a library function.\n\n", yytext);
                                yyerror("Error: Symbol conflicts with a library function.");
                            }
                            $$=NULL;
                        }else{


                            if(apotelesma==0){
                                enum SymbolType type;

                                if(totalscope==0){
                                    type=__global;
                                }else{
                                    type=__local;
                                }

                                currentSymbol=SymTable_put(&SyMTABLE, yytext, yylineno, totalscope, type);
                                currentSymbol->space = currscopespace();
                                currentSymbol->offset = currscopeoffset();
                                inccurrscopeoffset();
                                $$=lvalue_expr(currentSymbol);
                        
                            }else{
                                $$=lvalue_expr(currentSymbol);

                                /* anaferomaste ekei */
                            }
                    
                        }
                    
                    
                    
                    }
                    |PUNCTUATION_D_C ID {printf("lvalue: :ID\n");
                    
                     

                        if (globalvar(&SyMTABLE ,yytext)==0){
                                printf("ERROR:no %s\n",yytext);
                                yyerror("ERROR: global var");
                                $$=NULL;  
                        }else{
                            /* anaferomaste edw */
                            
                            $$=lvalue_expr(currentSymbol);

                        }

                              


                    
                    }
                    |member {printf("lvalue:member\n"); $$=$1;}
                    ;

member:             lvalue PUNCTUATION_D ID {
    
                        $member = member_item($lvalue, $3);
                        
                        printf("member:lvalue.ID\n");
                    }
                    |lvalue PUNCTUATION_O_SB expr PUNCTUATION_C_SB {
                        
                        $1= emit_iftableitem($1);
                        $$= newexpr(tableitem_e);
                        $$->sym=$1->sym;
                        $$->index= $3;
                        
                        printf("member:lvalue [expr]\n");
                        
                        
                    }
                    |call PUNCTUATION_D ID {printf("member:call .ID\n");}
                    |call PUNCTUATION_O_SB expr PUNCTUATION_C_SB {printf("member:call [expr]\n");}
                    ;

call:           call PUNCTUATION_O_P elist PUNCTUATION_C_P
                    {
                        $$=make_call($1,$3);
                        printf("call:call(elist)\n");
                    }
                |PUNCTUATION_O_P funcdef PUNCTUATION_C_P PUNCTUATION_O_P elist PUNCTUATION_C_P
                {
                    expr* func=newexpr(programfunc_e);
                    func->sym= $2;
                    $$=make_call(func,$5);
                }
                |lvalue callsuffix{
                    $1=emit_iftableitem($1);
                    if ($callsuffix->method){
                        //get_last($2->elist)->next=$1 ;
                        $1->next = get_first($2->elist);
                        $2->elist=$1;
                        $1=emit_iftableitem(member_item($1,$2->name));
                    }
                    $$=make_call($1,$2->elist);
                    printf("call: lvalue callsuffixf\n");
                }
                ;

callsuffix:   normcall { $$ = $1;printf("callsuffix: normcall\n");}
              |methodcall { $$=$1;printf("callsuffix: methodcall\n");}
              ;

 normcall:      PUNCTUATION_O_P elist PUNCTUATION_C_P{
                    $normcall=malloc(sizeof(struct call));
                    $$=$normcall;

                    $$->elist=$2;
                    $$->method=0;
                    $$->name=NULL;
                    printf("normcall:(elist)\n");
                }    
                ;                 

methodcall: PUNCTUATION_D_D ID PUNCTUATION_O_P elist PUNCTUATION_C_P     {
                    $methodcall=malloc(sizeof(struct call));
                    $$=$methodcall;


                        $$->elist=$4;
                        $$->method=1;
                        $$->name=strdup($2);
                        printf("methodcall:.. ID (elist)\n");
                    }
                    ;

elist:              expr commaexpr {
                        $elist=$expr;
                        $expr->next=$commaexpr;            
                        printf("elist:expr commaexpr\n");}
                    | {
                        printf("<empty>\n");
                        $elist=NULL;
                    }
                    ;


commaexpr:          commaexpr PUNCTUATION_CM expr {
                         
                        printf("commaexpr:commaexpr,expr \n");
                        
                        expr* e=$$;

                        if (e!=NULL){
                            while(e->next!=NULL){
                                e=e->next;
                            } 
                            e->next=$3;
                            $3->next=NULL;

                           
                        }else{
                            $expr->next=NULL;
                            $$=$expr;     

                        }   
                    } 
                    | {$$=NULL;printf("commaexpr: <empty>\n");}
                    ; 
 //30-4
objectdef:          PUNCTUATION_O_SB elist PUNCTUATION_C_SB  {
                        expr* t = newexpr(newtable_e);
                        t->sym = newtemp();
                        emit(tablecreate, t, NULL, NULL,0,yylineno);
                        for (int i = 0; $elist; $elist = $elist->next)
                            emit(tablesetelem, t, newexpr_constnum(i++), $elist,0,yylineno);
                        $$ = t;
                        printf("objectdef: [elist]\n");
                        
                    }
                    |PUNCTUATION_O_SB indexed PUNCTUATION_C_SB {
                        expr* t = newexpr(newtable_e);
                        t->sym = newtemp();
                        emit(tablecreate, t,  0, 0, 0, yylineno);
                        int i;
                        for (i = 0; $2; $2 = $2->next){
                            emit(tablesetelem,  t, $2->exprecion1, $2->exprecion2,0, yylineno);
                        
                        }

                        $$ = t;
                        printf("objectdef:[indexed]\n");

                    }



indexed:            indexedelem commaindex  {
                        indexList* l=$1;
                        $$ = l;
                        $$->next=$2;
                        printf("indexed:indexedelem commaindex\n");
                    }
                    ;

commaindex:         commaindex PUNCTUATION_CM indexedelem {//san oura
                        printf("commaindex:commaindex , indexedelem\n");
                        $$=insert_indexlist($3,$$);
                    }
                    | { $commaindex=NULL;
                        printf("3 commaindex:<empty>\n");
                        }
                    ;

indexedelem:        PUNCTUATION_O_CB expr PUNCTUATION_C expr PUNCTUATION_C_CB {
                        indexList* l=createNode($2,$4);
                        $$ = l;
                        /*
                        indexList* mainList=NULL;
                        mainList=insert_indexlist(l,mainList);
                        */
                        
                        
                        printf("indexedelem:{expr:expr}\n");
                    } 
                    ;
 
block:              PUNCTUATION_O_CB {totalscope++; printf("\t SCOPE %d \n",totalscope);} statement 
                    { 
                        Hide(&SyMTABLE,totalscope); 
                        totalscope--; 
                        printf("\t SCOPE %d \n",totalscope);
                        
                    } PUNCTUATION_C_CB {printf("block:{stmt}\n");   $block=$statement; }
                    |PUNCTUATION_O_CB  PUNCTUATION_C_CB {
                        $$=NULL;
                        $$=make_stmt($$);
                        printf("block:{<empty>}\n");}
                    ;
 


funcname:           ID{
                        int apotelesma = SymTableLookup(&SyMTABLE,yytext,totalscope);
                        if(apotelesma==0){

                                currentSymbol=NULL;
                                //collision elegxos me lib function 
                                int isLibFunction=SymTable_isLibFunction(&SyMTABLE,yytext);
                                if(isLibFunction) 
                                 {
                                    yyerror("Error: Symbol conflicts with a library function.");
                                 }else{
                                //No collision no same name function, no  metavliti DO put
                                    currentSymbol=SymTable_put(&SyMTABLE, yytext, yylineno, totalscope, __userfunc);
                                 }
                            }else{
                                yyerror("Εrror: Function name already exists.");
                            }
                        $$=$1;

                    } 
                    | {
                        char str[10];
                            snprintf(str, sizeof(str), "$%d", funNum);//metatrepei to funNum se string kai to vazei mesa sto "$+funNum", tou bazoume mexri posous xaraktires na grapsei max
                            funNum++;
                            currentSymbol=SymTable_put(&SyMTABLE,str,yylineno,totalscope, __userfunc);
                            $$=strdup(str);
                    }
                    ;

funcprefix:          FUNCTION funcname {
                        
                        $$=currentSymbol;
                        //////////////////////////////////////////
                        emit(jump,NULL, NULL, 0,0,yylineno);
                        $$->iaddress = nextquadlabel();
                        /////////
                        emit(funcstart, lvalue_expr($$),NULL,NULL,0,yylineno);
                        push_scopeoffstack();
                        enterscopespace();
                        resetformalargsoffset();                    
                    }
                                    

funcargs:          PUNCTUATION_O_P {totalscope++;} idlist {totalscope--;} PUNCTUATION_C_P 
                    { 
                        enterscopespace();   
                        resetfunctionlocalsoffset();
                    }
                    ;
funcbody:          funcblockstart block funcblockend
                    { 
                        $funcbody = currscopeoffset(); 
                        exitscopespace();  
                    }
                    
                    ;

funcdef:            funcprefix funcargs funcbody
                    {
                        exitscopespace(); 
                        $funcprefix->totalLocals = $funcbody;  
                        int offset  = pop();  
                        restorecurrscopeoffset(offset);  
                        $funcdef = $funcprefix;   
                        ///////////////////////////////////////////////////////////
                        patchlabel($1->iaddress-1, nextquadlabel()+1);
                        ///////////////
                        emit(funcend, lvalue_expr($funcprefix), NULL, NULL,0,yylineno);
                        
                    }
                    


const:              INTEGER  {printf("const: INTEGER");
                        $const = newexpr(constnum_e);
                        $const->numConst= $1;
                    }
                    | STRING  {printf("const: STRING");
                            $const = newexpr(conststring_e);
                            $const->strConst = $1;
                    }
                    | NIL  {printf("const: NIL");
                        $const = newexpr(nil_e);
                    }
                    | TRUE  {printf("const: TRUE");
                        $const = newexpr(constbool_e);
                        $const->boolConst=1;
                    }
                    | FALSE  {printf("const: FALSE");
                        $const = newexpr(constbool_e);
                        $const->boolConst=0;
                    }
                    | REAL {printf("const: REAL");
                        $const = newexpr(constnum_e);
                        $const->numConst= $1;
                    }
                    ;

                  
idlist:             ID {
                                     int result=formal_arguments(&SyMTABLE, yytext, totalscope) ;
                                        printf("\t SCOPE: FUN %d \n",totalscope);
                                        if (result ==1 ){
                                            yyerror("Error: Param name exists.");
                                           
                                        }else{
                                            if (SymTable_isLibFunction(&SyMTABLE, yytext)){
                                                yyerror("Error: Symbol conflicts with a library function.");
                                            }else{
                                                currentSymbol=SymTable_put(&SyMTABLE, yytext, yylineno,totalscope,__formal );
                                                currentSymbol->space = currscopespace();
                                                currentSymbol->offset = currscopeoffset();
                                                inccurrscopeoffset();
                                
                                            }

                                        }
                                        }commaidlist {printf("idlist:ID commaidlist\n");}
                    | {printf("idlist:<empty>\n");}
                    ;

commaidlist:        commaidlist PUNCTUATION_CM ID {
                    
                                     int result=formal_arguments(&SyMTABLE, yytext, totalscope) ;
                                        printf("\t SCOPE: FUN %d \n",totalscope);
                                        if (result ==1 ){
                                            yyerror("Error: Param name exists.");
                                           
                                        }else{
                                            if (SymTable_isLibFunction(&SyMTABLE, yytext)){
                                                yyerror("Error: Symbol conflicts with a library function.");
                                            }else{
                                                currentSymbol=SymTable_put(&SyMTABLE, yytext, yylineno,totalscope,__formal );
                                                currentSymbol->space = currscopespace();
                                                currentSymbol->offset = currscopeoffset();
                                                inccurrscopeoffset();
                                            }

                                        }
                        printf("commaidlist: commaidlist ,ID\n");
                    }
                    | {printf("commaidlist:<empty>\n");}
                    ;                    
 


ifprefix: IF PUNCTUATION_O_P  expr PUNCTUATION_C_P{
                emit(if_eq, $expr, newexpr_constbool(1), NULL, nextquadlabel() + 2, yylineno );
                $ifprefix = nextquadlabel();
                emit(jump, NULL, NULL, 0,0,yylineno);
                printf("ifstmt:IF (expr) stmt\n");
            }
            ;   
elseprefix:  ELSE{
                $elseprefix = nextquadlabel();
                emit(jump, NULL, NULL, 0, 0,yylineno);
                printf("ifstmt: IF (expr) stmt  ELSE stmt \n");
            }
            ;
            
ifstmt:     ifprefix stmt{
                $$=$2;
                patchlabel($ifprefix, nextquadlabel());
            }
            |ifprefix stmt elseprefix stmt{
                patchlabel($1, $3 + 1);
                patchlabel($3, nextquadlabel());
                $$=NULL;
                $$=make_stmt($$);
                        
                $$->breakList = mergelist($2->breakList, $4->breakList);
                $$->contList = mergelist($2->contList, $4->contList);

            }
            ;

whilestart:     WHILE
                {
                    $$ = nextquadlabel();
                }
                ;

whilecond:      PUNCTUATION_O_P expr PUNCTUATION_C_P
                    {
                        emit(if_eq, $expr, newexpr_constbool(1), NULL, nextquadlabel() + 2,yylineno);
                        $$ = nextquadlabel();
                        emit(jump, NULL, NULL, 0,0,yylineno);
                    }
                    ;
 
 whilestmt:         whilestart whilecond loopstmt
                    {
                        emit(jump, NULL, NULL, 0, $1,yylineno);
                        patchlabel($2,   nextquadlabel());
                        patchlist($3->breakList, nextquadlabel());
                        patchlist($3->contList,  $1);
                        printf("whilestmt: WHILE (expr) stmt\n");
                        
                    }
                    ;


N3: { $N3 = nextquadlabel(); emit(jump,NULL,NULL,0,0,yylineno); };
N2: { $N2 = nextquadlabel(); emit(jump,NULL,NULL,0,0,yylineno); };
N1: { $N1 = nextquadlabel(); emit(jump,NULL,NULL,0,0,yylineno); };
M:  { $M = nextquadlabel();  };

forprefix:    FOR PUNCTUATION_O_P elist PUNCTUATION_S M expr PUNCTUATION_S  
                {
                    $$=(forprefix*)malloc(sizeof(forprefix));
                    struct forprefix* temp = $$;
                    temp->test    = $M;
                    temp->enter = nextquadlabel();
                    emit(if_eq, $expr, newexpr_constbool(1), 0,0,yylineno);
                }
                ;
forstmt:    forprefix N1 elist PUNCTUATION_C_P N2 loopstmt N3
            {
                patchlabel($1->enter, $5+1);  
                patchlabel($2, nextquadlabel());   

                patchlabel($5, $1->test); 
                patchlabel($7, $2+1); // closure jump
                patchlist($6->breakList, nextquadlabel());
                patchlist($6->contList, $N1+1); 
                printf("forstmt: FOR( elist; expr; elist) stmt\n");
            }
            ;
/*                 
forstmt:            FOR PUNCTUATION_O_P  elist PUNCTUATION_S expr PUNCTUATION_S elist PUNCTUATION_C_P loopstmt {printf("forstmt: FOR( elist; expr; elist) stmt\n");} 
                    ;
*/              

 returnstmt:    RETURN PUNCTUATION_S { 
                        emit(ret, NULL,0,0,0,yylineno); 
                    
                    } 
                | RETURN expr PUNCTUATION_S { 
                        emit(ret, $2,0,0,0,yylineno);
                    
                    }
                ; 

/*
returnstmt:         RETURN PUNCTUATION_S {printf("returnstmt:RETURN ;\n");}
                    |RETURN expr{ 
                        
                    }  PUNCTUATION_S {printf("returnstmt:RETURN expr;\n");}
                    ;
*/





%%

 
int yyerror(char* yaccProvideMessage){
    fprintf(stderr, "%s: at line %d, before token: %s\n", yaccProvideMessage, yylineno, yytext);
    fprintf(stderr, "INPUT NOT VALID\n");
    exit(1);

}

void synartishGiaFunction22(struct expr *y){
    if(y==NULL)return;
    struct SymbolTableEntry *x = y->sym;
    if(x!=NULL && (x->type==3||x->type==4)){
            yyerror("ERROR , function misuse!");
    }   
}

int main(int argc, char** argv){
    
    if(argc > 1){
        if(!(yyin = fopen(argv[1],"r"))){
            fprintf(stderr,"Cannot read file: %s\n", argv[1]);
            return 1;
        }
    }else{
        yyin = stdin;
    }

    SymTable_init(&SyMTABLE);

    SymTable_put_Libfunctions(&SyMTABLE);

    yyparse();
   
    
 //   print_Sym(&SyMTABLE );
 
    print_the_quads();

    

    print_the_instructions();



    binary_file();

    return 0;

}