#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SRC_LIMIT 512
#define SYMBOL_LIMIT 256
#define TEXT_CAPACITY 30

// Structures

struct optab {
    char name[10];
    char hexcode[3];
};

struct symtab {
    char label[20];
    int value;
};

struct lineInfo {
    int address;
    char lbl[20];
    char op[10];
    char operand[40];
    char comment[128];
    char objectCode[32];
    int isComment;
};

// Utility Functions

void trimNewline(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[len - 1] = '\0';
        len--;
    }
}

int isCommentOnly(const char *s) {
    while (*s && isspace((unsigned char)*s)) s++;
    return (*s == '.');
}

int toDec(const char *s) {
    return (int)strtol(s, NULL, 10);
}

int toHexVal(const char *s) {
    return (int)strtol(s, NULL, 16);
}

int opcodeLookup(const struct optab *table, int size, const char *key) {
    for (int i = 0; i < size; i++)
        if (strcmp(table[i].name, key) == 0)
            return i;
    return -1;
}

int symbolLookup(const struct symtab *table, int count, const char *key) {
    for (int i = 0; i < count; i++)
        if (strcmp(table[i].label, key) == 0)
            return table[i].value;
    return -1;
}

void buildByteObject(const char *operand, char *dest) {
    dest[0] = '\0';
    size_t len = strlen(operand);

    if (len < 3 || operand[1] != '\'' || operand[len - 1] != '\'')
        return;

    if (operand[0] == 'C') {
        char temp[8];
        for (size_t i = 2; i < len - 1; i++) {
            snprintf(temp, sizeof(temp), "%02X", (unsigned char)operand[i]);
            strncat(dest, temp, sizeof(temp));
        }
    } else if (operand[0] == 'X') {
        strncat(dest, operand + 2, len - 3);
    }
}

// MAIN

int main() {

    struct optab optab[23] = {
        {"LDA","00"},{"LDX","04"},{"LDL","08"},{"STA","0C"},
        {"STX","10"},{"STL","14"},{"LDCH","50"},{"STCH","54"},
        {"ADD","18"},{"SUB","1C"},{"MUL","20"},{"DIV","24"},
        {"COMP","28"},{"J","3C"},{"JLT","38"},{"JEQ","30"},
        {"JGT","34"},{"JSUB","48"},{"RSUB","4C"},{"TIX","2C"},
        {"TD","E0"},{"RD","D8"},{"WD","DC"}
    };

    struct lineInfo lines[SRC_LIMIT];
    struct symtab symtab[SYMBOL_LIMIT];

    int totalLines = 0;
    int symCount = 0;
    int LOCCTR = 0;
    int startAddr = 0;
    int progLength = 0;

    char progName[7] = "NONAME";
    char execSymbol[20] = "";

    FILE *input = fopen("input.txt", "r");
    if (!input) {
        perror("input.txt");
        return 1;
    }

    char buffer[256];

    // PASS 1 

    while (fgets(buffer, sizeof(buffer), input)) {

        trimNewline(buffer);
        if (buffer[0] == '\0')
            continue;

        if (totalLines >= SRC_LIMIT) {
            fprintf(stderr, "Error: too many source lines\n");
            exit(EXIT_FAILURE);
        }

        struct lineInfo *curr = &lines[totalLines];
        memset(curr, 0, sizeof(*curr));
        curr->address = LOCCTR;

        if (isCommentOnly(buffer)) {
            curr->isComment = 1;
            strncpy(curr->comment, buffer, sizeof(curr->comment) - 1);
            totalLines++;
            continue;
        }

        char t1[40]={0}, t2[40]={0}, t3[60]={0};
        int count = sscanf(buffer,"%39s %39s %59s",t1,t2,t3);
        int hasLabel = !isspace((unsigned char)buffer[0]);

        if (hasLabel) {
            strncpy(curr->lbl,t1,sizeof(curr->lbl)-1);
            if(count>=2) strncpy(curr->op,t2,sizeof(curr->op)-1);
            if(count>=3) strncpy(curr->operand,t3,sizeof(curr->operand)-1);
        } else {
            strncpy(curr->op,t1,sizeof(curr->op)-1);
            if(count>=2) strncpy(curr->operand,t2,sizeof(curr->operand)-1);
        }

        if (strcmp(curr->op,"START")==0) {
            startAddr = toHexVal(curr->operand);
            LOCCTR = startAddr;
            curr->address = LOCCTR;
            if(curr->lbl[0])
                strncpy(progName,curr->lbl,sizeof(progName)-1);
            totalLines++;
            continue;
        }

        if (curr->lbl[0]) {
            if (symbolLookup(symtab,symCount,curr->lbl) != -1) {
                fprintf(stderr,"Error: duplicate symbol %s\n",curr->lbl);
                exit(EXIT_FAILURE);
            }
            strncpy(symtab[symCount].label,curr->lbl,sizeof(symtab[symCount].label)-1);
            symtab[symCount++].value = LOCCTR;
        }

        if (strcmp(curr->op,"END")==0) {
            if(curr->operand[0])
                strncpy(execSymbol,curr->operand,sizeof(execSymbol)-1);
            totalLines++;
            break;
        }

        int opIndex = opcodeLookup(optab,23,curr->op);

        if(opIndex>=0 || strcmp(curr->op,"WORD")==0)
            LOCCTR+=3;
        else if(strcmp(curr->op,"RESW")==0)
            LOCCTR+=3*toDec(curr->operand);
        else if(strcmp(curr->op,"RESB")==0)
            LOCCTR+=toDec(curr->operand);
        else if(strcmp(curr->op,"BYTE")==0){
            size_t len=strlen(curr->operand);
            if(curr->operand[0]=='C')
                LOCCTR+=(int)(len-3);
            else
                LOCCTR+=(int)((len-3+1)/2);
        }
        else{
            fprintf(stderr,"Error: unknown opcode %s\n",curr->op);
            exit(EXIT_FAILURE);
        }

        totalLines++;
    }

    fclose(input);

    progLength = LOCCTR - startAddr;

    /* Write Intermediate File */

    FILE *inter = fopen("intermediate.txt","w");
    if(!inter){ perror("intermediate.txt"); return 1; }

    for(int i=0;i<totalLines;i++){
        if(lines[i].isComment){
            fprintf(inter,"    \t%s\n",lines[i].comment);
            continue;
        }
        fprintf(inter,"%04X\t%-6s\t%-6s\t%-10s\n",
                lines[i].address & 0xFFFF,
                lines[i].lbl[0]?lines[i].lbl:"",
                lines[i].op,
                lines[i].operand[0]?lines[i].operand:"");
    }

    fclose(inter);

    // PASS 2 

    for(int i=0;i<totalLines;i++){
        lines[i].objectCode[0]='\0';

        if(lines[i].isComment) continue;
        if(strcmp(lines[i].op,"START")==0 || strcmp(lines[i].op,"END")==0)
            continue;

        if(strcmp(lines[i].op,"RSUB")==0){
            strcpy(lines[i].objectCode,"4C0000");
            continue;
        }

        if(strcmp(lines[i].op,"RESW")==0 || strcmp(lines[i].op,"RESB")==0)
            continue;

        if(strcmp(lines[i].op,"WORD")==0){
            int val=toDec(lines[i].operand);
            snprintf(lines[i].objectCode,sizeof(lines[i].objectCode),
                     "%06X",val & 0xFFFFFF);
            continue;
        }

        if(strcmp(lines[i].op,"BYTE")==0){
            buildByteObject(lines[i].operand,lines[i].objectCode);
            continue;
        }

        int opIndex=opcodeLookup(optab,23,lines[i].op);
        if(opIndex<0){
            fprintf(stderr,"Error: opcode %s missing in OPTAB\n",lines[i].op);
            exit(EXIT_FAILURE);
        }

        int addr=0;
        int xflag=0;

        if(lines[i].operand[0]){
            char copy[40];
            strncpy(copy,lines[i].operand,sizeof(copy)-1);
            copy[sizeof(copy)-1]='\0';

            char *comma=strchr(copy,',');
            if(comma && strcmp(comma+1,"X")==0){
                *comma='\0';
                xflag=1;
            }

            addr=symbolLookup(symtab,symCount,copy);
            if(addr<0){
                fprintf(stderr,"Error: undefined symbol %s\n",copy);
                exit(EXIT_FAILURE);
            }
        }

        if(xflag) addr|=0x8000;

        int opcodeVal=(int)strtol(optab[opIndex].hexcode,NULL,16);
        int objVal=(opcodeVal<<16)|(addr & 0xFFFF);

        snprintf(lines[i].objectCode,sizeof(lines[i].objectCode),
                 "%06X",objVal & 0xFFFFFF);
    }

    // Write Object File

    FILE *out=fopen("output.txt","w");
    if(!out){ perror("output.txt"); return 1; }

    fprintf(out,"H%-6s%06X%06X\n",
            progName,startAddr & 0xFFFFFF,progLength & 0xFFFFFF);

    int textStart=-1;
    int textLen=0;
    char textRecord[2*TEXT_CAPACITY+1];
    textRecord[0]='\0';

    for(int i=0;i<totalLines;i++){

        if(lines[i].isComment) continue;
        if(strcmp(lines[i].op,"START")==0) continue;

        if(strcmp(lines[i].op,"END")==0){
            if(textLen>0)
                fprintf(out,"T%06X%02X%s\n",
                        textStart & 0xFFFFFF,
                        textLen & 0xFF,
                        textRecord);
            break;
        }

        const char *obj=lines[i].objectCode;

        if(obj[0]=='\0'){
            if(strcmp(lines[i].op,"RESW")==0 ||
               strcmp(lines[i].op,"RESB")==0){
                if(textLen>0){
                    fprintf(out,"T%06X%02X%s\n",
                            textStart & 0xFFFFFF,
                            textLen & 0xFF,
                            textRecord);
                    textLen=0;
                    textRecord[0]='\0';
                    textStart=-1;
                }
            }
            continue;
        }

        int bytes=(int)(strlen(obj)/2);

        if(textLen==0)
            textStart=lines[i].address;

        if(textLen+bytes>TEXT_CAPACITY){
            fprintf(out,"T%06X%02X%s\n",
                    textStart & 0xFFFFFF,
                    textLen & 0xFF,
                    textRecord);
            textLen=0;
            textRecord[0]='\0';
            textStart=lines[i].address;
        }

        strcat(textRecord,obj);
        textLen+=bytes;
    }

    int execAddr=startAddr;
    if(execSymbol[0]){
        int resolved=symbolLookup(symtab,symCount,execSymbol);
        if(resolved<0){
            fprintf(stderr,"Error: undefined execution start symbol %s\n",execSymbol);
            return 1;
        }
        execAddr=resolved;
    }

    fprintf(out,"E%06X\n",execAddr & 0xFFFFFF);
    fclose(out);

    return 0;
}
