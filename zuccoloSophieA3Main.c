/**************************zuccoloSophieA3Main.c**************************
Student Name: Sophie Zuccolo	Email Id: szuccolo
Due Date: November 25th 2024	Course Name: CIS 1300

I have exclusive control over this submission via my password.
By including this statement in this header comment, I certify that:
1) I have read and understood the University policy on academic integrity.
2) I have completed the Computing with Integrity Tutorial on Moodle; and
3) I have achieved at least 80% in the Computing with Integrity Self Test.

I assert that this work is my own. I have appropriately acknowledged any
and all material that I have used, whether directly quoted or paraphrased.
Furthermore, I certify that this assignment was prepared by me specifically
for this course.

Compiling the program
The program should be compiled using the following flags: -Wall -std=c99

Compiling:
gcc -Wall -std=c99 zuccoloSophieA3.c zuccoloSophieA3Main.c
or
gcc -Wall -std=c99 zuccoloSophieA3.c zuccoloSophieA3Main.c -o assn3

Running:
./a.out data.txt
or
./assn3 data.txt
*************************************************************************/

#include "givenA3.h"
#include <stdlib.h>

/*
Main calls tasks 1-6, with 2-6 called by menu choices in a do while loop
Input parameters int argc for number of command-line arguments and
2D char array argv of the strings given in the command-line
Returns -1 if file in command-line not found, 0 otherwise
*/
int main (int argc, char * argv[]) {

    //Menu and task 1 variables
    int read;
    char choiceChar [50];
    int choice;

    //2D arrays to store data from file
    char playerNames [NUMBER_PLAYERS][MAX_LEN_PNAME];
    char countryNames [NUMBER_PLAYERS][MAX_LEN_CNAME];
    int data [NUMBER_PLAYERS][6];

    //Task 2 variables
    char whichCountry [MAX_LEN_CNAME];
    int numFromCountry;

    //Task 3 variables (whichOne used in Task 6 as well)
    int whichOne = 0;
    char ageChoice [50];
    int howMany = 0;
    int age;

    //Task 4 variables
    float avgAces;
    int lower;
    char lowerChar [50];
    int upper;
    char upperChar [50];

    //Task 6 variables
    int numTop;
    char numTopChar [50];
    char whichOneChar [50];

    //Calling task 1 with file name from command line
    read = readFromFile(argv[1],playerNames,countryNames,data);

    //If Task 1 returns -1 for file not found, return -1 in main to stop program
    if (read == -1){
      printf("Error: File not found\n");
      return read;
    }

    //Do while loop for menu driven code to call tasks 2-6. Will loop until the user enters 6 to exit
    do {

        //Printing menu options
        printf ("\nHere is the menu - enter a number between 1 and 6 \n\n");
        printf ("1.   Given a country name, find the total number of players from that country \n");
        printf ("2.   Based on user’s choice, find the age and count of the youngest or oldest player (s) \n");
        printf ("3.   Find the average number of aces among players ranked from x to y \n");
        printf ("4.   Print a vertical histogram of the number of matches played \n");
        printf ("5.   Rank the top N players based on the number of aces, double faults or Service Games Won \n");
        printf ("6.   Exit \n");

        //Do while to validate menu choice
        do{

            /*Reading user's choice
            Whenever I read input in this program, I use fgets to read as a string and then convert to int if necessary
            This is input validation to avoid entering a string for an int, or a string with spaces that's read multiple times, etc*/
            printf ("Enter your choice: ");
            fgets (choiceChar,50,stdin);
            choiceChar[strlen(choiceChar)-1] = '\0'; //fgets stores enter/newline, have to remove it
            choice = atoi(choiceChar); //The TA Eason taught me about the atoi function and recommended I use it in this scenario

            if (choice < 1 || choice > 6){
                printf("\nInvalid input. Please enter a number between 1 and 6\n");
            }

        }while(choice < 1 || choice > 6);

        //Switch statement to call tasks based on user's choice
        switch (choice) {
            case 1:

                //Reading which country to pass into Task 2. If they don't enter a country, it'll just say 0 players from there
                //fgets used to avoid strings with spaces causing issues
                printf("\nWhich country? ");
                fgets(whichCountry,MAX_LEN_CNAME,stdin);
                whichCountry[strlen(whichCountry)-1] = '\0';

                printf("\n");
                //Calling Task 2
                numFromCountry = howManyFromCountryX(playerNames,countryNames,data,whichCountry);
                printf("\n%s has %d ranked players\n",whichCountry,numFromCountry);
                break;

            case 2:

                //Do while loop to ensure 1 (old) or 2 (young) is passed in to Task 3. whichOne value is the condition
                //fgets used to avoid strings with spaces causing issues
                do{
                    whichOne = 0;
                    //Reading string from user
                    printf("\nType old for oldest or young for youngest: ");
                    fgets (ageChoice,50,stdin);
                    ageChoice[strlen(ageChoice)-1] = '\0';

                    if (strcmp(ageChoice,"young") == 0){ //strcmp to see if they entered young

                        //Calling Task 3 and passing in 2 (young)
                        whichOne = 2;
                        age = oldOrYoung (data,whichOne,&howMany);

                        //If else for singular/plural tense
                        if (howMany == 1){
                            printf("\nThere is %d player who is the youngest, and their age is %d\n",howMany,age);
                        }
                        else{
                            printf("\nThere are %d players who are the youngest, and their age is %d\n",howMany,age);
                        }

                    }
                    else if (strcmp(ageChoice,"old") == 0){ //strcmp to see if they entered old

                        //Calling Task 3 and passing in 1 (old)
                        whichOne = 1;
                        age = oldOrYoung (data,whichOne,&howMany);

                        //If else for singular/plural tense
                        if (howMany == 1){
                            printf("\nThere is %d player who is the oldest, and their age is %d\n",howMany,age);
                        }
                        else{
                            printf("\nThere are %d players who are the oldest, and their age is %d\n",howMany,age);
                        }

                    }
                    else{ //else for error text if they didn't enter old or young
                        printf("\nInvalid input, please enter old or young\n");
                    }

                }while (whichOne == 0);

                break;

            case 3:

                upper = 0;
                lower = 0;
                printf("\n");

                //Do while loops to ensure upper and lower are greater than 0 and within the number of players
                //Earlier method used to avoid strings being passed through
                do{
                    printf("Enter an integer: ");
                    fgets (lowerChar,50,stdin);
                    lowerChar[strlen(lowerChar)-1] = '\0';
                    lower = atoi(lowerChar);
                }while (lower < 1 || lower > NUMBER_PLAYERS);

                do{
                    printf("Enter another integer: ");
                    fgets (upperChar,50,stdin);
                    upperChar[strlen(upperChar)-1] = '\0';
                    upper = atoi(upperChar);
                }while (upper < 1 || upper > NUMBER_PLAYERS);

                //Calling Task 4, passing in validated lower and upper
                avgAces = avgNumberAcesRanksXToY (data,lower,upper);

                //Conditional statement for error text if Task 4 returns -1 for lower being greater than upper
                if (avgAces == -1){
                    printf("\nInvalid input: lower is greater than upper\n");
                }
                else{
                    printf("\nAverage of aces for all players ranked %d to %d = %.2f\n",lower,upper,avgAces);
                }

                break;

            case 4:

                //Calling Task 5
                printVerticalHistogramMatches (data);

                break;

            case 5:

                whichOne = 0;
                numTop = 0;

                printf("\n");

                //Do while to ensure 1, 2, or 3 is read for whichOne
                //Earlier method used to avoid strings being passed through
                do{

                    printf("Enter 1 if you want to rank top N players based on the number of aces, 2 for number of double faults, 3 for number of service games won: ");
                    fgets (whichOneChar,50,stdin);
                    whichOneChar[strlen(whichOneChar)-1] = '\0';
                    whichOne = atoi(whichOneChar);

                }while(whichOne < 1 || whichOne > 3);

                printf("\n");

                //Do while to ensure the number of players data shown is greater than 0 and within the number of players
                //Earlier method used to avoid strings being passed through
                do{

                  printf("How many players data do you want to see? ");
                  fgets (numTopChar,50,stdin);
                  numTopChar[strlen(numTopChar)-1] = '\0';
                  numTop = atoi(numTopChar);

                }while(numTop < 1 || numTop > NUMBER_PLAYERS);

                printf("\n");
                //Calling Task 6
                rankTopN (playerNames,countryNames,data,whichOne,numTop);

                break;

            case 6: printf ("Goodbye\n");
                break;
        }


    } while (choice != 6); //Menu loop is exited once 6 is entered

    return 0;

}
