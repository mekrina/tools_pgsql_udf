#include "postgres.h"
#include "fmgr.h"
#include "utils/builtins.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
PG_MODULE_MAGIC;
Datum testf(PG_FUNCTION_ARGS);
PG_FUNCTION_INFO_V1(testf);
Datum
testf(PG_FUNCTION_ARGS)
{
    
    if (PG_ARGISNULL(0)) {
        ereport(ERROR, (errmsg("The command argument cannot be NULL")));
    }
    
    text *command_text = PG_GETARG_TEXT_P(0);
    char *command = text_to_cstring(command_text);

    FILE *fp;
    char result[1024];
    char *output = malloc(1);  
    output[0] = '\0';  
    fp = popen(command, "r");
    if (fp == NULL) {
        ereport(ERROR, (errmsg("Failed to run command: %s", command)));
    }
    
    while (fgets(result, sizeof(result) - 1, fp) != NULL) {
        size_t len = strlen(output) + strlen(result) + 1;
        output = realloc(output, len);
        strcat(output, result);
    }
    
    pclose(fp);
    
    text *result_text = cstring_to_text(output);
    free(output);  
    PG_RETURN_TEXT_P(result_text);
}
