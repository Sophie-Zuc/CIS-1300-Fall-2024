/**********************zuccoloSophieA2.c**************************
Student Name: Sophie Zuccolo	Email ID: szuccolo
Due Date: November 8th 2024	Course Name: CIS 1300
I have exclusive control over this submission via my password.
By including this statement in this header comment, I certify that:
1) I have read and understood the University policy on academic integrity.
2) I have completed the Computing with Integrity Tutorial on Moodle; and
3) I have achieved at least 80% in the Computing with Integrity Self Test.
I assert that this work is my own. I have appropriately acknowledged any
and all material that I have used, whether directly quoted or paraphrased.
Furthermore, I certify that this assignment was prepared by me
specifically for this course.

Compiling the program
The program should be compiled using the following flags: -std=c99 -Wall -lm
Compiling:
gcc -Wall -std=c99 zuccoloSophieA2.c zuccoloSophieA2Main.c -lm
or
gcc -Wall -std=c99 zuccoloSophieA2.c zuccoloSophieA2Main.c -lm -o assn2
Running the program:
./a.out		or	./assn2
*****************************************************************/

//math.h is included so the pow function can be used. Must be compiled with -lm as a result
#include "givenA2.h"
#include <math.h>

/*
Takes an integer and returns an int value for its number of digits
*/
int countDig (int num){

  int numDigits = 0;

  //lets function work with negative integer values, converts to positive for counting
  if (num < 0){
    num = num * -1;
  }

  //the number of times the int is divided by 10 corresponds to the number of digits
  //a conditional loop is used to stop counting once num is 0
  do{

    num = num / 10;
    numDigits++;

  }while(num > 0);

  return numDigits;

}

/*
Takes an integer and populates an int array with it's 8-bit binary equivalent
Parameters are an int and an array of int size 8. Returns void
*/
void convertToBinary(int octet, int octetBinary[8]){

  //digit saves 0 or 1 from modulus division. count helps determine its placement in the array
  int digit;
  int count = 1;

  /*
  The binary equivalent of a number is derived from storing the result of the int mod 2, dividing int by 2,
  and repeating both steps until the number is 0. A conditional statement is used to achieve this
  */
  while (octet != 0){

    digit = octet % 2;
    //This process creates the binary equivalent backwards, so the array is populated in reverse (index 7, then 6, then 5, etc.)
    octetBinary[8-count] = digit;
    octet = octet / 2;
    count++;

  }

}

/*
Converts a 32-bit binary number into its decimal equivalent
Parameter is an array of int size 32. Returns a long int
*/
long int convertBinaryToDecimal(int binaryAllOctets[32]){

  long int sum = 0;
  int i;

  /* Since we know the 4 octets combined will always be 32 digits, we can convert manually with powers of 2
  ex: 1011 = 1*2^3 + 0*2^2 + 1*2^1 + 1*2^0 = 11
  For 32 digits, powers range from 31 to 0 */
  for (i = 0; i < 32; i++){

    sum = sum + (binaryAllOctets[i]*pow(2,31-i));

  }

  return sum;
}

/*
Takes a 8-bit binary octet and places it in a larger 32-bit array starting at a specfic index value
Parameters are an int array size 8 for the octet, int array size 32 that stores all octets, and an int for the position index. Returns void
*/
void combineAllOctets(int octetBinary[8], int pos, int binaryAllOctets[32]){

  int i;

  //The first digit of the octet goes to the index of the position int in the 32 array. Loops for all 8 digits
  for (i = 0; i < 8; i++){

    binaryAllOctets[pos+i] = octetBinary[i];

  }

}

/*
Prompts the user to input 4 integers, with input validation to make sure they're in the correct range,
and puts them in a char array with periods in between
Parameter is a char array. Returns void
*/
void readIPAddress (char ipAddress []){

  int num;
  int octets[4]; //a temporary int array to store the octets as they're inputted
  int i;

  //Loops for four octets, reads four values and stores them in the temp array
  for (i = 1; i <= 4; i++){

    do{
      //conditional statement, the first octet is in a different range
      if (i == 1){
        printf("Octet#%d - Enter a number - must be between 0 and 127: ",i);
        scanf("%d",&num);
        printf("\n");
      }
      else{
        printf("Octet#%d - Enter a number - must be between 0 and 255: ",i);
        scanf("%d",&num);
        printf("\n");
      }

    }while((num < 0) || ((i != 1 && num > 255) || (i == 1 && num > 127)));
    //do while is used for input validation to keep octets in correct range, can't be below 0 or over 127 for the first, 255 the rest

    octets[i-1] = num; //puts valid octet in the temp array at correct index value
  }

  /*String print function, included in stdio.h
  Similar to printf, but instead of printing to the console it stores as a string in a given char array (ipAddress)
  I learned about the function from tutorialspoint.com and got permission from Ritu*/
  sprintf(ipAddress,"%d.%d.%d.%d",octets[0],octets[1],octets[2],octets[3]);

}

/*
Converts the octets in a given string to binary, combines them into a 32-bit number, and returns the decimal equivalent
Also outputs the total number of digits in the decimal number via call by reference
Parameters are a string, an int specifying the length of this string, and an int pointer of where to store number of digits (argument would be an int's address)
Returns the decimal equivalent as a long int
*/
long int convertIPToLongNumber (char ipAddress[], int lengthIPAddr, int* numDigits){

  int octetsInt[4] = {0,0,0,0}; //array to store integers as we extract them from the string
  int position = 0; //keeps track of position in the int array
  int i, k, j;
  long int numDecimal;
  int allOctetsBinary[32]; //array to store all combined binary octets
  int octetBinary[8]; //array to store the 8-bit binary conversion of one octet

  //Loops through each character in the string for the length of the ipAddress
  for (i = 0; i < lengthIPAddr; i++){

    if (ipAddress[i] != '.'){

      //saves value of an octet in the int array, converts a char digit to int and adds it to the value of the octet
      //multiplies the existing value by 10, accounts for multiple digits (since we're in base 10)
      octetsInt[position] = octetsInt[position]*10 + ipAddress[i]-'0';

    }
    else{ //if a dot is encountered, stop reading current octet
      position++; //moves to next value in the int array, starts reading next octet
    }
  }

  //Converting each octet into binary and inserting it into 32 size array, repeats for all 4 octets
  for (k = 0; k < 4; k++){

    //loop to reset the values in octetBinary, start with a clean slate
    for (j = 0; j < 8; j++){
      octetBinary[j] = 0;
    }
    //Calling helper functions to convert each octet into binary and place it correctly in the 32-bit array
    convertToBinary(octetsInt[k],octetBinary);
    combineAllOctets(octetBinary,k*8,allOctetsBinary); //k*8 places the octets at indexes 0, 8, 16, and 24

  }

  printf("\n");

  //Helper function used to get decimal equivalent of all 32-bits of binary
  numDecimal = convertBinaryToDecimal(allOctetsBinary);

  //Number of digits in the decimal number outputted to what the pointer numDigits is pointing to (call by reference)
  *numDigits = countDig((int)numDecimal); //helper function is used to count the digits, explicit casting because it takes a int argument, not a long int

  return numDecimal;

}

/*
Identifies the class of the IP address in a given string and returns the result as a char
Parameter is a string/char array of an ipAddress, returns a char 'A' through 'E'
*/
char classifyIPAddress (char ipAddress[]){

  int secondOctet = 0;
  int position = 1;
  char charClass;

  //finds the location where the second octet begins, increasing position up to the first dot
  while (ipAddress[position-1] != '.'){
    position++;
  }

  //reads octet until next dot is reached
  while (ipAddress[position] != '.'){

    secondOctet = secondOctet*10 + ipAddress[position]-'0'; //adds the int value of each digit, multiples base by 10 each time a new digit is added
    position++;

  }

  //chain of conditional statements to classify the ipAddress, find the range of the second octet, saves in char variable that gets returned
  if (secondOctet <= 127){
    charClass = 'A';
  }
  else if (secondOctet <= 191){
    charClass = 'B';
  }
  else if (secondOctet <= 223){
    charClass = 'C';
  }
  else if (secondOctet <= 239){
    charClass = 'D';
  }
  else if (secondOctet <= 255){
    charClass = 'E';
  }

  return charClass;

}
