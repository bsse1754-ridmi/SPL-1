#include "cli.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    CliState state;char out[CLI_LINE];
    cli_init(&state);
    assert(cli_execute(&state,"touch alpha",out,sizeof(out))==0);
    assert(cli_execute(&state,"touch beta",out,sizeof(out))==0);
    assert(cli_execute(&state,"touch alpha",out,sizeof(out))==-1);
    assert(cli_execute(&state,"mv alpha gamma",out,sizeof(out))==0);
    assert(cli_execute(&state,"ls",out,sizeof(out))==0 && strstr(out,"gamma") && strstr(out,"beta"));
    assert(cli_execute(&state,"rm beta",out,sizeof(out))==0);
    assert(cli_execute(&state,"rm missing",out,sizeof(out))==-1);
    assert(cli_execute(&state,"help",out,sizeof(out))==0);
    assert(cli_execute(&state,"exit",out,sizeof(out))==1);
    puts("Learning 22 PASS: parse, create, list, rename, remove, reject invalid commands");
    return 0;
}
