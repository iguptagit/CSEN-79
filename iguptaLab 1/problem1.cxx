/*
Name: Ishika Gupta
Program Description: This program takes a sentence as input and counts and outputs the number of alphanumeric and non-alphanumeric characters.
School ID: 7700006186
Contact: igupta@scu.edu
*/

#include <iostream>
using namespace std;

int main()
{
   string x;
   cout << "Enter a sentence" << endl;
   getline(cin, x);

   int countalpha = 0;
   int countnonalpha = 0;
   for (int i = 0; i < x.length(); i++)
   {
      char c = x[i];
      if(!isspace(c))
      {
         if(isalnum(c)) {
            countalpha++;
         }
         else {
            countnonalpha++;
         }
      }
   }
   cout << "\"" << x << "\"" << " has " << countalpha << " alphanumeric characters and " << countnonalpha << " non-alphanumeric characters.";
   return EXIT_SUCCESS;
}