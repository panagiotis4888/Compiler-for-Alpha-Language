.PHONY: all clean

all: phase4 phase5 

phase5: phase5.c
	gcc -g -o phase5 phase5.c
	
phase4: phase2.c phase1.c SymTable.c phase3_1.c phase4.c
	gcc -g -o phase4 phase2.c phase1.c SymTable.c phase3_1.c phase4.c

phase2.c: phase2.y
	bison -v --yacc --defines --output=phase2.c phase2.y

phase1.c: phase1.l
	flex phase1.l

clean:
	rm -f phase4 phase1.c phase2.c phase2.h phase5