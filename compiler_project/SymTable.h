#ifndef SYMTABLE
#define SYMTABLE

#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

//koutaki me metavlitis px x(,=5)
 typedef struct Variable {
    char *name;
    unsigned int scope;
    unsigned int line;
} Variable;

typedef struct Function {
    char *name;
    //List of arguments
    unsigned int scope;
    unsigned int line;
} Function; 

//0,1,2,3,4
enum SymbolType {
    __global, __local, __formal,  __userfunc, __libfunc
};

typedef enum scopespace_t{
    programvar,
    functionlocal,
    formalarg
}scopespace_t;


typedef enum symbol_t {
    var_s, programfunc_s, libraryfunc_s
}symbol_t;

struct append_list{
    unsigned integer;
    struct append_list* next;
};


typedef struct SymbolTableEntry { 
    bool isActive;
    bool isFunction;/*23/3*/
    union {
        Variable *varVal;
        Function *funcVal;
    } value;
    int iaddress;
    int taddress;
    int totalLocals;
    enum SymbolType type;
    struct SymbolTableEntry* next;
    struct SymbolTableEntry* scopenext;

    symbol_t symbol_type;
    char* name;
    scopespace_t space;
    unsigned offset;
    unsigned scope;
    unsigned line;

    struct append_list* returnList;

} SymbolTableEntry;


struct SymTable{
    SymbolTableEntry *head[1000];
    SymbolTableEntry *scopehead[1000];
    int size;
};

int SymTable_init(struct SymTable *oSYMTABLE);
void print_Sym(struct SymTable *oSYMTABLE );
struct SymbolTableEntry *SymTable_put(struct SymTable *oSYMTABLE,  char *name,  unsigned int line, unsigned int scope,enum SymbolType type);
int SymTable_put_Libfunctions(struct SymTable *oSYMTABLE);
int SymTableLookup(struct SymTable *oSYMTABLE,  char *name,unsigned int scope);
int SymTable_isLibFunction(struct SymTable *oSYMTABLE,char *name);
void Hide(struct SymTable *oSYMTABLE,unsigned int scope);
int simplevar(struct SymTable *oSYMTABLE,char *name,unsigned int scope);
/*global .. Kanoume lookup sto SymTable sto global scope
An vrethei kati (H metavliti h synartish ) anaferomaste ekei 
to ::x den kanei pote eisagvgh sto SymTable*/
int globalvar(struct SymTable *oSYMTABLE, char * name );
int formal_arguments(struct SymTable *oSYMTABLE, char * name, unsigned int scope);
int findscopefound(struct SymTable *oSYMTABLE, char * name, unsigned int scope);
int SymTable_isFunction(struct SymTable *oSYMTABLE,char *name,int scope);
#endif