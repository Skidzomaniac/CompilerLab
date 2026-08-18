#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SYM_LIMIT 256
#define FWD_LIMIT 128
#define MEM_SIZE 65536
#define TEXT_LIMIT 30
#define BLOCK_LIMIT MEM_SIZE

// Structures 

struct optab {
    char name[10];
    char hex[3];
};

struct symtab {
    char id[20];
    int value;                 
    int refList[FWD_LIMIT];
    int refCount;
};

// Lookup Utilities 

int lookupOpcode(struct optab *tab, int n, const char *key){
    for(int i=0;i<n;i++)
        if(strcmp(tab[i].name,key)==0)
            return i;
    return -1;
}

int lookupSymbol(struct symtab *tab, int n, const char *key){
    for(int i=0;i<n;i++)
        if(strcmp(tab[i].id,key)==0)
            return i;
    return -1;
}

// Forward Reference Handling 

void registerForward(struct symtab *sym, int loc){
    if(sym->refCount >= FWD_LIMIT){
        fprintf(stderr,"Error: too many forward references for %s\n",sym->id);
        exit(EXIT_FAILURE);
    }
    sym->refList[sym->refCount++] = loc;
}

void applyPatch(unsigned char *mem, int loc, int addr){
    unsigned short oldVal = (mem[loc] << 8) | mem[loc+1];
    unsigned short xmask = oldVal & 0x8000;
    unsigned short final = (unsigned short)(xmask | (addr & 0x7FFF));
    mem[loc]   = (unsigned char)((final>>8)&0xFF);
    mem[loc+1] = (unsigned char)(final&0xFF);
}

void resolveForwards(struct symtab *sym, unsigned char *mem){
    for(int i=0;i<sym->refCount;i++)
        applyPatch(mem,sym->refList[i],sym->value);
    sym->refCount = 0;
}

// Parsing Helpers

int decValue(const char *txt){
    if(!txt || !txt[0]){
        fprintf(stderr,"Error: expected decimal constant but got empty operand\n");
        exit(EXIT_FAILURE);
    }
    char *end=NULL;
    long v=strtol(txt,&end,10);
    if(!end || *end!='\0'){
        fprintf(stderr,"Error: operand %s must be a decimal constant\n",txt);
        exit(EXIT_FAILURE);
    }
    return (int)v;
}

int hexValue(const char *txt){
    return (int)strtol(txt,NULL,16);
}

void trimNL(char *s){
    size_t l=strlen(s);
    while(l>0 && (s[l-1]=='\n'||s[l-1]=='\r')){
        s[l-1]='\0';
        l--;
    }
}

int isRemarkLine(const char *s){
    while(*s && isspace((unsigned char)*s)) s++;
    return (*s=='.');
}

// Emit Helpers

void writeWord(unsigned char *mem,unsigned char *def,int loc,int val){
    if(loc+2>=MEM_SIZE){
        fprintf(stderr,"Error: address out of bounds\n");
        exit(EXIT_FAILURE);
    }
    mem[loc]=(unsigned char)((val>>16)&0xFF);
    mem[loc+1]=(unsigned char)((val>>8)&0xFF);
    mem[loc+2]=(unsigned char)(val&0xFF);
    def[loc]=def[loc+1]=def[loc+2]=1;
}

void writeChars(const char *op,unsigned char *mem,unsigned char *def,int loc){
    size_t len=strlen(op);
    if(len<3||op[1]!='\''||op[len-1]!='\''){
        fprintf(stderr,"Error: malformed BYTE constant %s\n",op);
        exit(EXIT_FAILURE);
    }
    size_t size=len-3;
    for(size_t i=0;i<size;i++){
        mem[loc+(int)i]=(unsigned char)op[i+2];
        def[loc+(int)i]=1;
    }
}

void writeHex(const char *op,unsigned char *mem,unsigned char *def,int loc){
    size_t len=strlen(op);
    size_t digits=len-3;
    if(digits%2!=0){
        fprintf(stderr,"Error: odd number of hex digits in %s\n",op);
        exit(EXIT_FAILURE);
    }
    for(size_t i=0;i<digits/2;i++){
        char buf[3]={op[2+2*i],op[3+2*i],'\0'};
        unsigned char val=(unsigned char)strtol(buf,NULL,16);
        mem[loc+(int)i]=val;
        def[loc+(int)i]=1;
    }
}

// MAIN 

int main(){

    struct optab optable[23]={
        {"LDA","00"},{"LDX","04"},{"LDL","08"},{"STA","0C"},
        {"STX","10"},{"STL","14"},{"LDCH","50"},{"STCH","54"},
        {"ADD","18"},{"SUB","1C"},{"MUL","20"},{"DIV","24"},
        {"COMP","28"},{"J","3C"},{"JLT","38"},{"JEQ","30"},
        {"JGT","34"},{"JSUB","48"},{"RSUB","4C"},{"TIX","2C"},
        {"TD","E0"},{"RD","D8"},{"WD","DC"}
    };

    FILE *in=fopen("input.txt","r");
    if(!in){ perror("input.txt"); return 1; }

    unsigned char mem[MEM_SIZE]={0};
    unsigned char defined[MEM_SIZE]={0};
    unsigned short chunkSize[MEM_SIZE]={0};
    int chunkAddr[BLOCK_LIMIT];
    int chunkCount=0;

    struct symtab symbols[SYM_LIMIT];
    int symTotal=0;

    int LC=0,start=0,length=0;
    char prog[7]="NONAME";
    char entrySym[20]="";
    int endSeen=0;

    char buffer[256];

    while(fgets(buffer,sizeof(buffer),in)){
        trimNL(buffer);
        if(buffer[0]=='\0'||isRemarkLine(buffer))
            continue;

        char a[40]={0},b[40]={0},c[60]={0};
        char lbl[20]={0},opc[10]={0},opr[40]={0};

        int n=sscanf(buffer,"%39s %39s %59s",a,b,c);
        int hasLbl=!isspace((unsigned char)buffer[0]);

        if(hasLbl){
            strncpy(lbl,a,sizeof(lbl)-1);
            if(n>1) strncpy(opc,b,sizeof(opc)-1);
            if(n>2) strncpy(opr,c,sizeof(opr)-1);
        }else{
            strncpy(opc,a,sizeof(opc)-1);
            if(n>1) strncpy(opr,b,sizeof(opr)-1);
        }

        if(strcmp(opc,"START")==0){
            start=opr[0]?hexValue(opr):0;
            LC=start;
            if(lbl[0]) strncpy(prog,lbl,sizeof(prog)-1);
            continue;
        }

        if(lbl[0]){
            int idx=lookupSymbol(symbols,symTotal,lbl);
            if(idx>=0){
                if(symbols[idx].value!=-1){
                    fprintf(stderr,"Error: duplicate symbol %s\n",lbl);
                    exit(EXIT_FAILURE);
                }
                symbols[idx].value=LC;
                resolveForwards(&symbols[idx],mem);
            }else{
                strncpy(symbols[symTotal].id,lbl,sizeof(symbols[symTotal].id)-1);
                symbols[symTotal].value=LC;
                symbols[symTotal].refCount=0;
                symTotal++;
            }
        }

        if(strcmp(opc,"END")==0){
            endSeen=1;
            if(opr[0]) strncpy(entrySym,opr,sizeof(entrySym)-1);
            break;
        }

        int opIndex=lookupOpcode(optable,23,opc);

        /* ---- Instruction Handling ---- */
        if(opIndex>=0){
            int instStart=LC;
            int opVal=(int)strtol(optable[opIndex].hex,NULL,16);
            mem[LC]=(unsigned char)opVal;
            defined[LC]=1;

            if(strcmp(opc,"RSUB")==0){
                mem[LC+1]=mem[LC+2]=0;
                defined[LC+1]=defined[LC+2]=1;
                chunkAddr[chunkCount++]=instStart;
                chunkSize[instStart]=3;
                LC+=3;
                continue;
            }

            unsigned short operandVal=0;
            int xbit=0;
            int opLoc=LC+1;
            char symName[40]={0};
            int symIdx=-1;

            if(opr[0]){
                strncpy(symName,opr,sizeof(symName)-1);
                char *comma=strchr(symName,',');
                if(comma && strcmp(comma+1,"X")==0){
                    *comma='\0';
                    xbit=1;
                }

                symIdx=lookupSymbol(symbols,symTotal,symName);
                if(symIdx>=0){
                    if(symbols[symIdx].value!=-1)
                        operandVal=(unsigned short)(symbols[symIdx].value&0x7FFF);
                    else
                        registerForward(&symbols[symIdx],opLoc);
                }else{
                    strncpy(symbols[symTotal].id,symName,sizeof(symbols[symTotal].id)-1);
                    symbols[symTotal].value=-1;
                    symbols[symTotal].refCount=0;
                    registerForward(&symbols[symTotal],opLoc);
                    symIdx=symTotal++;
                }
            }

            if(xbit) operandVal|=0x8000;

            mem[opLoc]=(unsigned char)((operandVal>>8)&0xFF);
            mem[opLoc+1]=(unsigned char)(operandVal&0xFF);
            defined[opLoc]=defined[opLoc+1]=1;

            if(symIdx>=0 && symbols[symIdx].value!=-1)
                applyPatch(mem,opLoc,symbols[symIdx].value);

            chunkAddr[chunkCount++]=instStart;
            chunkSize[instStart]=3;
            LC+=3;
            continue;
        }

        if(strcmp(opc,"WORD")==0){
            int st=LC;
            writeWord(mem,defined,LC,decValue(opr));
            chunkAddr[chunkCount++]=st;
            chunkSize[st]=3;
            LC+=3;
            continue;
        }

        if(strcmp(opc,"BYTE")==0){
            int st=LC;
            if(opr[0]=='C'){
                int len=(int)(strlen(opr)-3);
                writeChars(opr,mem,defined,LC);
                chunkSize[st]=len;
                LC+=len;
            }else{
                int bytes=(int)((strlen(opr)-3)/2);
                writeHex(opr,mem,defined,LC);
                chunkSize[st]=bytes;
                LC+=bytes;
            }
            chunkAddr[chunkCount++]=st;
            continue;
        }

        if(strcmp(opc,"RESW")==0){ LC+=3*decValue(opr); continue; }
        if(strcmp(opc,"RESB")==0){ LC+=decValue(opr); continue; }

        fprintf(stderr,"Error: unknown opcode %s\n",opc);
        exit(EXIT_FAILURE);
    }

    fclose(in);

    if(!endSeen){
        fprintf(stderr,"Error: END directive missing\n");
        return 1;
    }

    for(int i=0;i<symTotal;i++)
        if(symbols[i].value==-1){
            fprintf(stderr,"Error: undefined symbol %s\n",symbols[i].id);
            return 1;
        }

    length=LC-start;

    int entry=start;
    if(entrySym[0]){
        int idx=lookupSymbol(symbols,symTotal,entrySym);
        if(idx<0){
            fprintf(stderr,"Error: undefined execution start symbol %s\n",entrySym);
            return 1;
        }
        entry=symbols[idx].value;
    }

    FILE *out=fopen("output.txt","w");
    if(!out){ perror("output.txt"); return 1; }

    fprintf(out,"H%-6s%06X%06X\n",prog,start&0xFFFFFF,length&0xFFFFFF);

    int i=0;
    while(i<chunkCount){
        int recStart=-1;
        int total=0;
        char text[2*TEXT_LIMIT+1];
        int offset=0;
        int lastAddr=-1;
        unsigned short lastLen=0;
        text[0]='\0';

        while(i<chunkCount){
            int addr=chunkAddr[i];
            unsigned short size=chunkSize[addr];
            if(size==0){ i++; continue; }

            if(recStart<0) recStart=addr;
            else if(addr!=lastAddr+lastLen) break;
            if(total+size>TEXT_LIMIT) break;

            for(int j=0;j<size;j++)
                offset+=snprintf(text+offset,sizeof(text)-offset,"%02X",mem[addr+j]);

            total+=size;
            lastAddr=addr;
            lastLen=size;
            i++;
        }

        fprintf(out,"T%06X%02X%s\n",recStart&0xFFFFFF,total&0xFF,text);
    }

    fprintf(out,"E%06X\n",entry&0xFFFFFF);
    fclose(out);
    return 0;
}
