#include "SymTable.h"
extern struct SymbolTableEntry* currentSymbol;

void print_Sym(struct SymTable *oSYMTABLE ){
	int i=0;
	struct SymbolTableEntry* scopenext1;

	
	while (i<1000){
		if ( oSYMTABLE->scopehead[i]!=NULL){ 
			scopenext1=oSYMTABLE->scopehead[i];
			printf("\n-----------       Scope #%d       -----------\n\n",i);
			while (scopenext1!=NULL){


				//printf("\n\n%d\n\n", scopenext1->type);

				if(scopenext1->type==0||scopenext1->type==1||scopenext1->type==2){
					
					printf("\"%s\"  ",scopenext1->value.varVal->name);
					if (scopenext1->type==0)
						printf("[global variable]  ");
					if (scopenext1->type==1)
						printf("[local variable ] ");
					if (scopenext1->type==2){
						printf("[formal variable]  ");
					}
						printf("(line %d)  ",scopenext1->value.varVal->line);
						printf("(scope %d)  ",scopenext1->value.varVal->scope);
					printf("\n");
				}else{
					printf("\"%s\"  ",scopenext1->value.varVal->name);
						if (scopenext1->type==3)
						printf("[user function]  ");
						if (scopenext1->type==4){
							printf("[library function]  ");
						}
							printf("(line %d)  ",scopenext1->value.funcVal->line);
							printf("(scope %d)  ",scopenext1->value.funcVal->scope);
					printf("\n");
				}
				scopenext1=scopenext1->scopenext;
			
			}
		}
		i++;
	}
}



/* Return a hash code for pcKey. */
static long int SymTable_hash(const char *pcKey){
	int ui;
	long int uiHash = 0U;
	for (ui = 0U; pcKey[ui] != '\0'; ui++)
	uiHash = uiHash * 5 + pcKey[ui];
	return uiHash%1000;
}


SymbolTableEntry *SymTable_put(struct SymTable *oSYMTABLE,  char *name,  unsigned int line, unsigned int scope,enum SymbolType type){
    Variable * new_node_v;
	Function * new_node_f;
	SymbolTableEntry *new_node_entry;
    unsigned int Hash=0;
	SymbolTableEntry * tmp;

	new_node_entry=(SymbolTableEntry*)malloc(sizeof( SymbolTableEntry));
	new_node_entry->isActive=true;

    assert(name);
	if (type==0||type==1||type==2){
		
		new_node_v=(struct Variable*)malloc(sizeof(struct Variable));
		new_node_v->name=(char*) malloc(strlen(name) + 1);/*+1 logw tou \0*/
		strcpy(new_node_v->name, name);
		
		new_node_v->scope=scope;
		new_node_v->line=line;

		new_node_entry->value.varVal=new_node_v;
		new_node_entry->symbol_type=var_s;
		
	}else{
		new_node_f=(struct Function*)malloc(sizeof(struct Function));
		new_node_f->name=(char*) malloc(strlen(name) + 1);/*+1 logw tou \0*/
		strcpy(new_node_f->name, name);
		
		new_node_f->scope=scope;
		new_node_f->line=line;

		new_node_entry->value.funcVal=new_node_f;

		if(type==3){
			new_node_entry->symbol_type=programfunc_s;
		}else{
			new_node_entry->symbol_type=libraryfunc_s;
		}

	}
	//triti fasi
	new_node_entry->name=(char*) malloc(strlen(name) + 1);/*+1 logw tou \0*/
	strcpy(new_node_entry->name, name);

	new_node_entry->scope=scope;
	new_node_entry->scope=scope;
	new_node_entry->line=line;

	
    
	new_node_entry->type=type;

    Hash=SymTable_hash(name);

	if(oSYMTABLE->head[Hash]!=NULL){
    	new_node_entry->next=oSYMTABLE->head[Hash];
    	oSYMTABLE->head[Hash]=new_node_entry;
	}else{
		new_node_entry->next=NULL;
    	oSYMTABLE->head[Hash]=new_node_entry;
	}


	if(oSYMTABLE->scopehead[scope]==NULL){
    	new_node_entry->scopenext=NULL;
    	oSYMTABLE->scopehead[scope]=new_node_entry;
	}else{
		tmp = oSYMTABLE->scopehead[scope];
		//topothetw sto telos tis listas gia to printing
		new_node_entry->scopenext=NULL;
    	
		while(tmp->scopenext!=NULL){
			tmp=tmp->scopenext;
		}
		tmp->scopenext=new_node_entry;
		
	}
	return new_node_entry;
	
}

int SymTable_init(struct SymTable *oSYMTABLE){
	
    int i;
    for(i=0;i<1000;i++){
        oSYMTABLE->head[i]=NULL;
        oSYMTABLE->scopehead[i]=NULL;
    }
}
/*void?*/
int SymTable_put_Libfunctions(struct SymTable *oSYMTABLE){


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

	
}


//global, local, formal,  userfunc, libfunc      

/*local global*/
int SymTableLookup(struct SymTable *oSYMTABLE,  char *name,unsigned int scope){

		int index=scope;
		currentSymbol=NULL;
		struct SymbolTableEntry* lookfor=oSYMTABLE->scopehead[index];
		
		int i=0;
		/*lookup in current scope*/
		while(lookfor!=NULL){

			if(lookfor->type==0||lookfor->type==1||lookfor->type==2){

				if(strcmp(lookfor->value.varVal->name,name)==0&&lookfor->isActive==true){
					currentSymbol=lookfor;
					return 1;
				}
			}else{
				if(strcmp(lookfor->value.funcVal->name,name)==0&&lookfor->isActive==true){
					currentSymbol=lookfor;
					return 1;
				}
			}
			
			lookfor=lookfor->scopenext;
		}
		

		
		return 0;

	}









  ///collision  local
int SymTable_isLibFunction(struct SymTable *oSYMTABLE,char *name){
	
	
	struct SymbolTableEntry* scopenext1=oSYMTABLE->scopehead[0];


	while (scopenext1){
	
			

		if(scopenext1->type==4){
			if(strcmp(scopenext1->value.funcVal->name,name)==0){
				return 1;
			}
		}
		scopenext1=scopenext1->scopenext;
	
	
	}
	
	return 0;
} 

void Hide(struct SymTable *oSYMTABLE,unsigned int scope){

	
	struct SymbolTableEntry* lookfor=oSYMTABLE->scopehead[scope];
	while(lookfor){
		lookfor->isActive=0;
		lookfor=lookfor->scopenext;
	}
}

int simplevar(struct SymTable *oSYMTABLE,char *name,unsigned int scope){
		int i=scope;
		currentSymbol=NULL;
		struct SymbolTableEntry* lookfor=oSYMTABLE->scopehead[scope];
		while(i>=0){
			while(lookfor){
				if(lookfor->type==0||lookfor->type==1||lookfor->type==2){

					if(strcmp(lookfor->value.varVal->name,name)==0&&lookfor->isActive==true){
						currentSymbol=lookfor;
						return 1;
					}
				}else{
					if(strcmp(lookfor->value.funcVal->name,name)==0&&lookfor->isActive==true){
						currentSymbol=lookfor;
						return 1;
					}
				}
				lookfor=lookfor->scopenext;
			}

			i--;
			lookfor=oSYMTABLE->scopehead[i];
		}
		
		return 0;
}
	


int globalvar(struct SymTable *oSYMTABLE, char * name ){
	currentSymbol=NULL;
	struct SymbolTableEntry* lookfor=oSYMTABLE->scopehead[0];
	while(lookfor){
		if(lookfor->type==0||lookfor->type==1||lookfor->type==2){
			if(strcmp(lookfor->value.varVal->name,name)==0&&lookfor->isActive==true){
				currentSymbol=lookfor;
				return 1;
			}
		}else{
			if(strcmp(lookfor->value.funcVal->name,name)==0&&lookfor->isActive==true){
				currentSymbol=lookfor;
				return 1;
			}
		}
		lookfor=lookfor->scopenext;
	}
	return 0;
}

int funcdef(struct SymTable *oSYMTABLE, char * name){
	currentSymbol=NULL;
	struct SymbolTableEntry* lookfor = oSYMTABLE->scopehead[0];
	while(lookfor){
		if(lookfor->type==0||lookfor->type==1||lookfor->type==2){
			if(strcmp(lookfor->value.varVal->name,name)==0&&lookfor->isActive==true){
				return 1;
			}
		}else{
			if(strcmp(lookfor->value.funcVal->name,name)==0&&lookfor->isActive==true){
				return 1;
			}
		}
		lookfor=lookfor->scopenext;
	}
	return 0;
}


int formal_arguments(struct SymTable *oSYMTABLE, char * name, unsigned int scope){
	currentSymbol=NULL;
	struct SymbolTableEntry* lookfor = oSYMTABLE->scopehead[scope];
	while(lookfor){
		if(lookfor->type==0||lookfor->type==1||lookfor->type==2){
			if(strcmp(lookfor->value.varVal->name,name)==0&&lookfor->isActive==true){
				return 1;
			}
		}else{
			if(strcmp(lookfor->value.funcVal->name,name)==0&&lookfor->isActive==true){
				return 1;
			}
		}
		lookfor=lookfor->scopenext;
	}
	return 0;


} 
int findscopefound(struct SymTable *oSYMTABLE, char * name, unsigned int scope){
	int i=scope;
	currentSymbol=NULL;
	struct SymbolTableEntry* lookfor=oSYMTABLE->scopehead[scope];
	while(i>=0){
		while(lookfor){
			if(lookfor->type==0||lookfor->type==1||lookfor->type==2){

				if(strcmp(lookfor->value.varVal->name,name)==0&&lookfor->isActive==true){
					return scope;
				}
			}else{
				if(strcmp(lookfor->value.funcVal->name,name)==0&&lookfor->isActive==true){
					return scope;
				}
			}
			lookfor=lookfor->scopenext;
		}

		i--;
		lookfor=oSYMTABLE->scopehead[i];
	}
	
	return 0;
}

int SymTable_isFunction(struct SymTable *oSYMTABLE,char *name,int scope){
	
	
	struct SymbolTableEntry* scopenext1=oSYMTABLE->scopehead[scope];


	while (scopenext1){
	
			

		if(scopenext1->type==4||scopenext1->type==3){
			if(strcmp(scopenext1->value.funcVal->name,name)==0){
				return 1;
			}
		}
		scopenext1=scopenext1->scopenext;
	
	
	}
	
	return 0;
} 

