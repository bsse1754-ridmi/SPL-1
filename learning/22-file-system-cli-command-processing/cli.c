#include "cli.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
void cli_init(CliState *state) { if(state) memset(state,0,sizeof(*state)); }
static int find_file(const CliState *state,const char *name) {
    for(int i=0;i<CLI_FILES;i++) if(state->used[i] && strcmp(state->names[i],name)==0) return i;
    return -1;
}
/* Tokenizer intentionally accepts simple whitespace-separated commands, not shell quoting. */
int cli_execute(CliState *state,const char *line,char *out,size_t cap) {
    if(!state || !line || !out || cap==0) return -1;
    out[0]='\0';
    if(strlen(line)>=CLI_LINE) { snprintf(out,cap,"error: line too long"); return -1; }
    char copy[CLI_LINE]; strcpy(copy,line);
    char *args[CLI_ARGS]={0}; int argc=0;
    char *p=copy;
    while(*p) {
        while(isspace((unsigned char)*p)) p++;
        if(!*p) break;
        if(argc==CLI_ARGS) { snprintf(out,cap,"error: too many arguments"); return -1; }
        args[argc++]=p;
        while(*p && !isspace((unsigned char)*p)) p++;
        if(*p) *p++='\0';
    }
    if(!argc) { snprintf(out,cap,"error: empty command"); return -1; }
    if(strcmp(args[0],"exit")==0 && argc==1) { snprintf(out,cap,"bye"); return 1; }
    if(strcmp(args[0],"help")==0 && argc==1) { snprintf(out,cap,"help ls touch rm mv exit"); return 0; }
    if(strcmp(args[0],"ls")==0 && argc==1) {
        size_t used=0;
        for(int i=0;i<CLI_FILES;i++) if(state->used[i]) {
            int n=snprintf(out+used,cap-used,"%s%s",used?" ":"",state->names[i]);
            if(n<0 || (size_t)n>=cap-used) { out[0]='\0'; return -1; }
            used+=(size_t)n;
        }
        if(!used) snprintf(out,cap,"(empty)");
        return 0;
    }
    if((strcmp(args[0],"touch")==0 && argc==2) || (strcmp(args[0],"rm")==0 && argc==2) ||
       (strcmp(args[0],"mv")==0 && argc==3)) {
        if(strlen(args[1])>=CLI_NAME || !args[1][0] || strchr(args[1],'/')) goto invalid;
        int old=find_file(state,args[1]);
        if(strcmp(args[0],"touch")==0) {
            if(old>=0) goto invalid;
            for(int i=0;i<CLI_FILES;i++) if(!state->used[i]) {
                strcpy(state->names[i],args[1]);state->used[i]=1;
                snprintf(out,cap,"created %s",args[1]);return 0;
            }
            goto invalid;
        }
        if(old<0) goto invalid;
        if(strcmp(args[0],"rm")==0) {
            state->used[old]=0;
            snprintf(out,cap,"removed %s",args[1]);return 0;
        }
        if(strlen(args[2])>=CLI_NAME || !args[2][0] || strchr(args[2],'/') || find_file(state,args[2])>=0) goto invalid;
        strcpy(state->names[old],args[2]);
        snprintf(out,cap,"renamed %s to %s",args[1],args[2]);return 0;
    }
invalid:
    snprintf(out,cap,"error: invalid command or argument");return -1;
}
