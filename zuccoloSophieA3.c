/**************************zuccoloSophieA3.c**************************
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
*********************************************************************/

#include "givenA3.h"
#include <stdlib.h>

/*
Task 1 takes a string file name as input and populates the corresponding arrays with data via call by reference
Input parameter string file name, output parameters 2D char arrays playerNames and countryNames and 2D int array data
Returns -1 if file can't be read, 1 otherwise
*/
int readFromFile (char fName [30], char playerNames [NUMBER_PLAYERS][MAX_LEN_PNAME], char countryNames [NUMBER_PLAYERS][MAX_LEN_CNAME], int data [NUMBER_PLAYERS][6]){

  //Initializing variables and a char array to temporarily hold a last name
  int i, j;
  char lastName[MAX_LEN_PNAME];

  //Creating file variable, opening in read mode, and returning -1 if file not found
  FILE* inFile;

  inFile = fopen(fName,"r");

  if (inFile == NULL){
    return -1;
  }

  //Reading the data for number of players. The data is in the same order for every player
  for (i = 0; i < NUMBER_PLAYERS; i++){

    //Reading the player's first name into playerNames
    fscanf(inFile,"%s",playerNames[i]);
    //Clearing the last name string
    strcpy(lastName,"");
    /*Reading the player's last name into the temporary string, adding a space after the first name, then
    adding the last name after the space, so the whole name is in one string*/
    fscanf(inFile,"%s",lastName);
    strcat(playerNames[i]," ");
    strcat(playerNames[i],lastName);

    //Reading the country name and a loop to read the rest of the data for the player
    fscanf(inFile,"%s",countryNames[i]);

    for (j = 0; j < 6; j++){
      fscanf(inFile,"%d",&data[i][j]);
    }

  }

  fclose(inFile);

  return 1;

}

/*
Task 2 displays all the players from a given country and returns the total number of players from that country
Input parameters playerNames, countryNames, data, and a string of which country
Returns the number of players from this country
*/
int howManyFromCountryX (char playerNames [NUMBER_PLAYERS][MAX_LEN_PNAME], char countryNames [NUMBER_PLAYERS][MAX_LEN_CNAME], int data [NUMBER_PLAYERS][6], char whichCountry [MAX_LEN_CNAME]){

  int i;
  int comp = 0;
  int count = 0;

  //Loop to check all players in the data set
  for (i = 0; i < NUMBER_PLAYERS; i++){

    //strcmp function checks to see if the player's country matches the given one, prints if so
    comp = strcmp(whichCountry, countryNames[i]);

    if (comp == 0){

      count++; //increasing count of how many from that country
      printf("%s, %s, (Rank %d)\n",playerNames[i],countryNames[i],data[i][0]);

    }
  }

  return count;

}

/*
Task 3 finds the age of the oldest or youngest player and how many are the oldest or youngest
Input parameters int array of data, int 1 or 2 to choose oldest or youngest
Output parameter pointer to int of how many players are the oldest or youngest
Returns an int of the age of the oldest or youngest player
*/
int oldOrYoung (int data [NUMBER_PLAYERS][6], int whichOne, int * howMany){

  int i, j;
  int age = data[0][1]; //set age variable to the first age in the dataset
  *howMany = 0;

  if (whichOne == 1){  //For oldest, cycle through all and replace if a greater age is found
    for (i = 1; i < NUMBER_PLAYERS; i++){

      if (age <= data[i][1]){
        age = data[i][1];
      }

    }
  }
  else if (whichOne == 2){  //For youngest, cycle through all and replace if a lesser age is found
    for (i = 1; i < NUMBER_PLAYERS; i++){

      if (data[i][1] <= age){
        age = data[i][1];
      }

    }
  }

  //Cycle through again to find how many players are that age
  for (j = 0; j < NUMBER_PLAYERS; j++){

    if (age == data[j][1]){
      *howMany = *howMany + 1; //call by reference
    }

  }

  return age;

}

/*
Task 4 calculates the average number of aces by players from rank lower to upper
Input parameters are int array of data, and int lower and upper
Returns a float of the average number of aces, or -1 if lower is greater than upper
*/
float avgNumberAcesRanksXToY (int data[NUMBER_PLAYERS][6], int lower, int upper){

  float avgAces = 0;
  int sum = 0;
  int i;
  float count = 0;

  //Returning -1 if lower is greater than upper (can't caluculate)
  if (lower > upper){
    return -1;
  }

  //getting the sum of the aces and counting how many are in the sum
  for (i = lower; i <= upper; i++){

    sum = sum + data[i-1][3];
    count++;

  }

  //calculating average
  avgAces = sum / count;

  return avgAces;

}

/*
Task 5 prints a vertical histogram of the number of matches played by players in order of rank
Input parameter is the int array of data
Returns void
*/
void printVerticalHistogramMatches (int data [NUMBER_PLAYERS][6]){

  int i, j, k, r, c;
  //set both to the first number of matches in the data set
  int subtract = data[0][2];
  int max = data[0][2];

  printf("\n");

  //prints the matches at the top, if statement used to ensure proper spacing for 1 or 2 digits
  for (i = 0; i < NUMBER_PLAYERS; i++){

    if (data[i][2] / 10 == 0){
      printf("  %d",data[i][2]);
    }
    else{
      printf(" %d",data[i][2]);
    }

  }

  printf("\n");

  //Cycling through to find highest and lowest number of matches
  for (j = 1; j < NUMBER_PLAYERS; j++){

    if (subtract > data [j][2]){
      subtract = data[j][2];
    }

    if (max < data[j][2]){
      max = data[j][2];
    }
  }

  //getting the number to subtract for the algorithm
  subtract = subtract - 1;

  //Creating a 2D char array with height of the maximum bar, width the number of bars plus appropriate spacing
  char graph[max-subtract][2+3*NUMBER_PLAYERS];

  //Nested for loop to populate the array with spaces
  for (r = 0; r < max-subtract; r++){
    for (c = 0; c < 2+3*NUMBER_PLAYERS; c++){
      graph[r][c] = ' ';
    }
  }

  /*Nested loop to create bars of *. Outer loop repeats for each bar
  Inner loop is for how tall the bar is based on the algorithm (matches value-minimum values of matches-1)
  Works backwards up through the rows to create a bar, then moves to the next appropriate collum and repeats */
  for (c = 0; c < NUMBER_PLAYERS; c++){

    for (r = 0; r < (data[c][2]-subtract); r++){

      graph[max-subtract-1-r][2+(c*3)] = '*';

    }

  }

  //Nested for loop to print the 2D char array
  for (r = 0; r < max-subtract; r++){
    for (c = 0; c < 2+3*NUMBER_PLAYERS; c++){
      printf("%c",graph[r][c]);
    }
    printf("\n");
  }

  //prints the ranks at the bottom, if statement used to ensure proper spacing for 1 or 2 digits
  for (k = 0; k < NUMBER_PLAYERS; k++){

    if (data[k][0] / 10 == 0){
      printf("  %d",data[k][0]);
    }
    else{
      printf(" %d",data[k][0]);
    }

  }

  printf("\n");

}

/*
Task 6 ranks the top n players based on aces, double faults, or service games and prints them
Input parameters are arrays of playerNames, countryNames, and data; int of which category chosen, int of how many top players to display
Returns void
*/
void rankTopN (char playerNames [NUMBER_PLAYERS][MAX_LEN_PNAME], char countryNames [NUMBER_PLAYERS][MAX_LEN_CNAME], int data [NUMBER_PLAYERS][6], int whichOne, int n){

  int i, j, k, l;
  int temp;
  //array to copy data values into that we can sort and change the order of, preserve original copy
  int dataSort[NUMBER_PLAYERS][2];

  //Copying relevant data into our sorting array
  for (i = 0; i < NUMBER_PLAYERS; i++){

    dataSort[i][0] = data[i][0];
    dataSort[i][1] = data[i][whichOne+2];

  }

  /*Nested for loop to sort relevant data from highest to lowest
  Putting each element into its proper place, each element is compared against the others and swapped if necessary
  Loops to check each element and to cycle through every element for each
  */
  for (k = 0; k < NUMBER_PLAYERS; k++){

    for (j = 1; j < NUMBER_PLAYERS; j++){

      //since sorting from highest to lowest, swaps if an element is larger than the previous one
      if (dataSort[j-1][1] < dataSort[j][1]){

        //temp is used during the swap
        temp = dataSort[j-1][1];
        dataSort[j-1][1] = dataSort[j][1];
        dataSort[j][1] = temp;

        //Ranks are swapped too to stay with their corresponding datapoint
        temp = dataSort[j-1][0];
        dataSort[j-1][0] = dataSort[j][0];
        dataSort[j][0] = temp;

      }

    }
  }

  //Conditional statement depending on which category chosen
  if (whichOne == 1){
    printf("Top %d players ranked on Aces\n\n",n);
  }
  else if (whichOne == 2){
    printf("Top %d players ranked on Double Faults\n\n",n);
  }
  else if (whichOne == 3){
    printf("Top %d players ranked on Service Games Won\n\n",n);
  }

  //For loop to print from the greatest down the given number of top players to display
  //Using our sorted data, ranks are used to find proper names and countries in unsorted data
  for (l = 0; l < n; l++){

    printf("%s, %s, %d (Rank %d)\n",playerNames[dataSort[l][0]-1],countryNames[dataSort[l][0]-1],dataSort[l][1],dataSort[l][0]);

  }

}
