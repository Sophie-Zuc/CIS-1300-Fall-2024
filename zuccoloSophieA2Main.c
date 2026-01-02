/*************************zuccoloSophieA2Main.c**************************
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
************************************************************************/

#include "givenA2.h"

/*
Main tests the functions for tasks 1, 2, and 3 as well as all helper functions. Has no parameters and returns 0
*/
int main(){

  //initalizing arrays and variables for testing main tasks
  char ipAddress[MAX];
  int numDigits = 0;
  long int numDecimal;
  char ipClass;

  //initializing arrays and variables to test helper functions
  int numToCount;
  int octet;
  int octetBinary[8];
  int position;
  int binaryAllOctets[32] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
  int i, j;

  //Testing Tasks 1, 2 and 3

  printf("\nTesting Task 1 in main\n\n");
  readIPAddress(ipAddress); //calling Task 1 function
  printf("IP Addr: %s\n",ipAddress); //printing IP address for testing purposes

  printf("\nTask 1 ends\n\nTesting Task 2 in main\n");

  numDecimal = convertIPToLongNumber(ipAddress,strlen(ipAddress),&numDigits); //calling Task 2 function, given IP address, its strlen, and address of numDigits
  printf("ipDecimal = %ld\nNumber of digits = %d\n",numDecimal,numDigits); //printing decimal equivalent and its number of digits

  printf("\nTask 2 ends\n\nTesting Task 3 in main\n\n");

  ipClass = classifyIPAddress(ipAddress); //calling Task 3 function
  printf("Class for %s = %c\n",ipAddress,ipClass); //printing the class of the IP address

  printf("\nTask 3 ends\n\n");

  //Testing Helper Functions

  //Testing count dig, reading and counting the digits of an integer
  printf("\nTesting Helper Functions\n\nTesting countDig\nEnter an integer: ");
  scanf("%d",&numToCount);
  printf("%d has %d digits\n",numToCount,countDig(numToCount));

  //Testing convert to binary, reading an integer and converting it, then printing the binary equivalent
  printf("\nTesting convertToBinary\nEnter an interger between 0 and 255: ");
  scanf("%d",&octet);
  convertToBinary(octet,octetBinary);
  printf("Binary conversion: ");
  for (i = 0; i < 8; i++){
    printf("%d",octetBinary[i]);
  }

  //Testing combine all octets, reading an index number and placing the previous binary octet into an empty (all 0s) 32-bit array at that location, then printing the array
  printf("\n\nTesting combineAllOctets\nEnter an index number from 0 to 24: ");
  scanf("%d",&position);
  combineAllOctets(octetBinary,position,binaryAllOctets);
  for (j = 0; j < 32; j++){
    printf("%d",binaryAllOctets[j]);
  }
  printf("\nOctet placed at position %d\n",position);

  //Testing convert binary to decimal, gets the decimal equivalent of the previous 32-bit binary number, prints it
  printf("\nTesting convertBinaryToDecimal\nThe decimal equivalent of the above 32-bit binary number is %ld\n\n",convertBinaryToDecimal(binaryAllOctets));

  printf("Testing Helper Functions ends\n\n");

  return 0;
}
