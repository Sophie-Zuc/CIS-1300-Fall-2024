/***************** zuccoloSophieA1.c ******************

Student Name: Sophie Zuccolo	Email Id: szuccolo
Due Date: October 4th 2024	Course Name: CIS 1300
I have exclusive control over this submission via my password.
By including this statement in this header comment, I certify that:

1) I have read and understood the University policy on academic integrity;

2) I have completed the Computing with Integrity Tutorial on Moodle; and

3) I have achieved at least 80% in the Computing with Integrity Self Test.

I assert that this work is my own. I have appropriately acknowledged any
and all material that I have used, whether directly quoted or paraphrased.
Furthermore, I certify that this assignment was prepared by me specifically
for this course.

Compiling the program
The program should be compiled using the following flags: -std=c99 -Wall

Compiling
gcc -Wall -std=c99 zuccoloSophieA1.c
OR
gcc -Wall -std=c99 zuccoloSophieA1.c -o assn1

Running the Program
Running: ./a.out
OR
Running: ./assn1

******************************************************/

#include <stdio.h>

int main() {

  //Declaring variables. Cost variables are floats to account for cents

  int timeFormat,hour,minutes,hotelYesNo,hotelChoice,hotelDays,rideYesNo,birthDay;
  char amPm;
  float flightCost,hotelCost,rideCost,totalCost;

  //Getting input of the user's choice of time format

  printf("Would you like to enter the time in 12-hour format (enter 1) or 24-hour format (enter 2)? ");
  scanf("%d",&timeFormat);

  //If statement for if 12 hour time format was chosen

  if (timeFormat == 1){
    //Getting and storing input for hours, minutes, and whether the time is in AM or PM
    printf("\nEnter time in 12 hour format\n\nEnter a value between 0 and 12 for hour: ");
    scanf("%d",&hour);
    printf("Enter a value between 0 and 60 for minutes: ");
    scanf("%d",&minutes);
    getchar(); //to prevent enter from being saved as the char in the following scanf
    printf("Enter a for am or p for pm: ");
    scanf("%c",&amPm);
    //Outputting the time in 12 hour format. %02d is used to add a 0 in front of the int if its one digit
    printf("---------------------------\nYou entered %02d:%02d %cm\n",hour,minutes,amPm);
    //Conditional statements to properly print the time in 24 hour format
    //If the time is PM and hour is less than 12, 12 must be added to hour (i.e. 1:00PM -> 13:00)
    if (amPm == 'p' && hour < 12){
      hour = hour + 12;
      printf("In 24 hour format - you entered %02d:%02d\n---------------------------\n",hour,minutes);
    }
    //If the hour is 12AM, 12 must be subtracted from hour (i.e. 12:30AM -> 00:30)
    else if (amPm == 'a' && hour == 12){
      hour = hour - 12;
      printf("In 24 hour format - you entered %02d:%02d\n---------------------------\n",hour,minutes);
    }
    //Else hours and minutes don't need to be changed (i.e. 8:00AM -> 8:00)
    else{
      printf("In 24 hour format - you entered %02d:%02d\n---------------------------\n",hour,minutes);
    }//hours are kept in 24 hour format to make the departure time statements easier
  }
  //Else if statement for if 24 hour time format was chosen
  else if (timeFormat == 2){
    //Getting and storing input for hours and minutes
    printf("\nEnter time in 24 hour format\n\nEnter a value between 0 and 24 for hour: ");
    scanf("%d",&hour);
    printf("Enter a value between 0 and 60 for minutes: ");
    scanf("%d",&minutes);
    //Outputting the time in 24 hour format
    printf("---------------------------\nYou entered %02d:%02d\n",hour,minutes);
    //Conditional statements to properly print the time in 12 hour format
    //If the hour is 0, 12 must be added to hour (i.e. 00:30 -> 12:30AM) and the time is in AM
    if (hour == 0){
      hour = hour + 12;
      amPm = 'a';
      printf("In 12 hour format - you entered %02d:%02d %cm\n---------------------------\n",hour,minutes,amPm);
      hour = hour - 12;//hour is set back to original 24 hour format to make the departure time statements easier
    }
    //If the hour is greater than 12, 12 must be subtracted from hour (i.e. 13:00 -> 1:00PM) and the time is in PM
    else if (hour > 12){
      hour = hour - 12;
      amPm = 'p';
      printf("In 12 hour format - you entered %02d:%02d %cm\n---------------------------\n",hour,minutes,amPm);
      hour = hour + 12;//hour is set back to original 24 hour format to make the departure time statements easier
    }
    //Else the hour can be printed without any modification (i.e. 7:00 -> 7:00AM)
    else{
      //Conditional statement to properly assign AM or PM to the time in 12 hour format for hours <=12 and >0
      if (hour == 12){
        amPm = 'p';
      }
      else{
        amPm = 'a';
      }
      printf("In 12 hour format - you entered %02d:%02d %cm\n---------------------------\n",hour,minutes,amPm);
    }
  }

  //Conditional statements to determine the closest departure time to the time inputted. Conditional expressions are in 24 hour time
  /*For this if statement, the time inputted must be less than or equal to 7:15, but since hours and minutes are stored in seperate variables, the
  conditional expression keeps times with minutes over 15 when the hour is less than 7, but not when it equals 7 (i.e. 6:45 is valid, 7:45 isn't)*/
  if ((hour < 7) || (hour == 7 && minutes <= 15)){
    printf("Closest departure times is 7:15 a.m., arriving at 8:25 a.m.\n\n");//the appropriate departure and arrival times are printed
    flightCost = 231;//the cost of the flight that was determined is stored
  }
  /*The same format is used in a series of else if statements for each of the rest of the possible departure times.
  The conditional statements, printed output, and the stored cost of the flight are changed accordingly
  They are in order of earliest to latest departure time to properly assign the flight to the closest time
  (ex: 7:00 is less than both 7:15 and 8:15, but the closest time we want is 7:15, so it is checked first)*/
  else if ((hour < 8) || (hour == 8 && minutes <= 15)){
    printf("Closest departure times is 8:15 a.m., arriving at 9:25 a.m.\n\n");
    flightCost = 226;
  }
  else if ((hour < 9) || (hour == 9 && minutes <= 15)){
    printf("Closest departure times is 9:15 a.m., arriving at 10:25 a.m.\n\n");
    flightCost = 226;
  }
  else if ((hour < 10) || (hour == 10 && minutes <= 15)){
    printf("Closest departure times is 10:15 a.m., arriving at 11:25 a.m.\n\n");
    flightCost = 283;
  }
  else if ((hour < 11) || (hour == 11 && minutes <= 15)){
    printf("Closest departure times is 11:15 a.m., arriving at 12:25 p.m.\n\n");
    flightCost = 283;
  }
  else if ((hour < 15) || (hour == 15 && minutes <= 15)){
    printf("Closest departure times is 3:15 p.m., arriving at 4:25 p.m.\n\n");
    flightCost = 226;
  }
  else if ((hour < 16) || (hour == 16 && minutes <= 15)){
    printf("Closest departure times is 4:15 p.m., arriving at 5:25 p.m.\n\n");
    flightCost = 226;
  }
  else if ((hour < 17) || (hour == 17 && minutes <= 15)){
    printf("Closest departure times is 5:15 p.m., arriving at 6:25 p.m.\n\n");
    flightCost = 401;
  }
  //Else in this case is every time greater than 5:15pm, which is assigned to the flight at 7:15am the next day
  else{
    printf("Closest departure times is 7:15 a.m., arriving at 8:15 a.m.\n\n");
    flightCost = 231;
  }

  //Getting and storing input (0 or 1) on whether the user would like a hotel
  printf("Would you like a hotel in Montreal - enter 0 for no; 1 for yes? ");
  scanf("%d",&hotelYesNo);

  //If the stored input was a 1 (yes), print the information about the hotels available
  //Get and store inputs from user choices for which hotel, how many days, whether a ride is desired
  if (hotelYesNo == 1){
    printf("\nThere are 3 hotels:\n1. Marriott: $248 per night\n2. Sheraton: $90 per night\n3. Double Tree: $128 per night\n\nYour choice?:");
    scanf("%d",&hotelChoice);
    printf("How many days in Montreal?");
    scanf("%d",&hotelDays);
    printf("\nWould you like a ride from airport to hotel? - enter 0 for no; 1 for yes ");
    scanf("%d",&rideYesNo);
  }

  //Conditional statement to calculate the cost of the hotel stay depending on hotel choice (if input == 1, 2 or 3) and the length of stay (*hotelDays)
  //Stored in hotelCost
  if (hotelChoice == 1){
    hotelCost = 248 * hotelDays;
    //No ride cost necessary, the Marriott ride is free regardless
  }
  else if (hotelChoice == 2){
    hotelCost = 90 * hotelDays;
    //If ride is requested, add cost for Sheraton ride to rideCost
    if (rideYesNo == 1){
      rideCost = 25;
    }
  }
  else if (hotelChoice == 3){
    hotelCost = 128 * hotelDays;
    //If ride is requested, add cost for Double Tree ride to rideCost
    if (rideYesNo == 1){
      rideCost = 20;
    }
  }

  //Getting and storing input for the user's day of birth
  printf("\nNow enter your day of birth to qualify for discount2: ");
  scanf("%d",&birthDay);

  //Printing out the breakdown of the cost, each individual cost variable. %.2f is used to print cents (two digits after decimal)
  printf("\nYour total cost comes to:\n\nCost of closest departure flight: $ %.2f\n",flightCost);
  printf("Cost of Hotel for %d days: $ %.2f\nCost of Ride: $ %.2f\n\n",hotelDays,hotelCost,rideCost);

  //All the cost variables are added together to get total cost, which is stored and printed
  totalCost = flightCost + hotelCost + rideCost;
  printf("Total cost before tax: $ %.2f\n\n",totalCost);

  //Conditional statement for discount 1: if the total cost is a multiple of eleven (the remainder of dividing by eleven is 0)
  //Explicit casting is used so that the total cost is considered an integer for the modulus division to work
  if ((int)totalCost%11 == 0){
    printf("You get a 5%% discount because the total cost was a multiple of 11 :)\n");
    //5% discount is applied to total cost
    totalCost = totalCost * 0.95;
  }
  else{
    printf("Sorry - you missed out on 5%% discount because the total cost was not a multiple of 11\n");
  }

  //Conditional statement for discount 2: if the sum of the first digit and the second digit of the user's birthday is a factor of the total cost (total cost % sum == 0)
  //First digit is birthday/10, second digit is birthday%10
  //Explicit casting is used so that the total cost is considered an integer for the modulus division to work
  if ((int)totalCost % ((birthDay%10)+(birthDay/10)) == 0){
    printf("You get an additional 5%% discount because the total cost after discount1 was a multiple of the sum of digits in your day of birth :)\n");
    //5% discount is applied to total cost
    totalCost = totalCost * 0.95;
  }
  else{
    printf("Sorry - you missed out on the additional 5%% discount because the total cost after discount1 was not a multiple of the sum of digits in your day of birth\n");
  }

  //Output total cost after potential discounts
  printf("\nTotal cost after discounts 1 and 2: $ %.2f\n\n",totalCost);
  //Calculate an additional 13% tax and output final cost
  totalCost = totalCost * 1.13;
  printf("Finally, your total cost after taxes: $ %.2f\n",totalCost);

  return 0;

}
