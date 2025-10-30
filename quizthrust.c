#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
//questions.txt should stricitly follow this format and should lie in same folder
struct Question {//making questions struct to store q of max len 200
    char question[200];
    char options[4][100];//stroing 4 options
    int correctOption;//and storing correct option
};

int main() 
{
    struct Question quiz[10];//storing 10 qs in structs format
    int totalq=0;//q count
    FILE *fp;

    fp =fopen("questions.txt","r");//open file
    if (fp ==NULL) //incase file not found or some issue
    {
        printf("error: could not open questions.txt\n");
        return 1;// help us idnetify where the program is crashing hence we return 1 to identify isuue location
    }

    //read questions fr0m file and store into quiz[] properly using fgets which allows us to print later
    while (!feof(fp) && totalq <10) //make sure files not ended and 10 qs not printed
    {
        fgets(quiz[totalq].question,sizeof(quiz[totalq].question),fp);//fgets stores on line and adds /0 to end and str returned if succcess else null
        for (int i =0; i <4;i++) //storing options
        {
            fgets(quiz[totalq].options[i], sizeof(quiz[totalq].options[i]), fp);//loop 4 times for 4 options
        }
        fscanf(fp,"%d\n", &quiz[totalq].correctOption);//stores correct option/ans
        totalq++;//inc q count
    }
    fclose(fp);//closes file 

    srand(time(0));//randomize questions and seed it w time(0) which counts time from 1970 to rn and for new randome order every run
    int asked[10] ={0}; //track qs alr asked in form of array of size 10 one for each q and stores 0 and 1 in indication if not asked or asked
    int score=0;//counts user score
    int count=0;//question count
    char name[50];//stores users name to add to scoreboard
    int answer;//stores users answer

    printf("enter your first name: ");
    scanf("%s",name);// scanf only gets first name 
    printf("\nWelcome, %s! let's start the quiz!\n\n",name);

    while (count <totalq) //ask each question only once
    {//if q index is x its asking x+1 q in array
        int qIndex=rand()%totalq;//rand gives randome int bw 0 and some large number idek and as div by totalq its always bw 0-9 qindex is bw 0-9
        if (asked[qIndex]==1)//checking if q alr asked
        {
            continue; //skip q and go next loop w/o count++ if already asked
        }
        asked[qIndex] =1;//if not asked mark it as asked and continue w output
        printf("%s",quiz[qIndex].question);//print da questions
        for (int i =0; i <4;i++) //printin 4 options
        {
            printf("%s",quiz[qIndex].options[i]);
        }
        printf("whats your answer (1-4): ");
        scanf("%d", &answer);//inputin user answer

        if (answer==quiz[qIndex].correctOption) //check for correctnedss
        {
            printf("Correct!!\n\n");
            score++;//increase score if answer is correct
        } 
        else 
        {
            printf("wrong! the correct answer: %d\n\n",quiz[qIndex].correctOption);
        }
        count++;//counting q asked
    }

    printf("the quiz is finished!\nYour score: %d/%d\n",score,totalq);

    //write score to scoreboard using append mode
    FILE *scoreFile=fopen("scoreboard.txt","a");
    if (scoreFile==NULL) //incase some file existing error its returns null
    {
        printf("error: could not open scoreboard.txt\n");
        return 1;
    }
    fprintf(scoreFile, "%s %d/%d\n",name, score,totalq);//addinto scorebrd file
    fclose(scoreFile);//closing file

    printf("\n=== SCOREBOARD ===\n"); // display scoreboard
    scoreFile = fopen("scoreboard.txt","r");//printinf scoreFile and displaying all scores and to delete socres open og file and delete all of em manually and in next run program will recreate scoreboard.txt
    if (scoreFile!=NULL) //null incase any error ocuures
    {
        char line[100];//string to temporary store line from file
        while (fgets(line,sizeof(line),scoreFile)) // pritns all available scores and fgets stores on line and adds /0 to end and str returned if succcess else null and each run it moves to next line
        {
            printf("%s",line);// prints everything in stored in line and as fgets alr has \n no need for extra \n in printf
        }
        fclose(scoreFile);//closes file ensuring no memory leaks and other issues
    }
    return 0;
}
