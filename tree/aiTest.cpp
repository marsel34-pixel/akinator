
#include <stdio.h>
#include <stdlib.h>
int askAI(const char* name, char *bufferForAnswer)
{
    char *bufferForCommand = (char*)calloc(30000, 1);

    sprintf(bufferForCommand, 
             "chcp 65001 >nul && llm -m openrouter/openai/gpt-4.1 \"%s\"", name);

        printf("%s\n", bufferForCommand);
    FILE* fp = popen(bufferForCommand, "r");
    if (fp == NULL)
    {
        printf("Error: Failed to run command.\n");
        return -1;
    }

    fgets(bufferForAnswer, 3000, fp);
    //printf("%s\n", bufferForAnswer);
    pclose(fp);
    return 0;
}

// int main()
// {
//     char answer[3000] = {};
//     askAI("You are an expert Akinator question writer. Write ONE short, translite on russian question answerable as Yes / No ."

// "Context:"
// "- Category: wars"
// "- if answer Yes: ww1"
// "- if answer NO: ww2"

// "Rules:"
// //"- Maximize information gain; avoid questions with obvious Yes/No answers.
// //- Don't repeat asked questions.
// //"- Try to come up with questions that apply to more than just this one war."
// "- Don't name candidates or ask Is it name?"
// "- Prefer common, stable, discriminative traits."
// //- Use "Is your character...?" or "Does your character...?"

// "Output only the question, ending with ?. If impossible, output: NO_USEFUL_QUESTION, answer", answer);
//     printf("%s", answer);
// }
