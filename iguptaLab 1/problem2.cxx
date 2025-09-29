/* 
Name: Ishika Gupta
Program Description: This program takes 10 digits as input, reverses them, and stores the reversed number in a second variable. Then, it outputs the original and reversed numbers in a pattern with spaces 5 times. 
School ID: 7700006186
Contact: igupta@scu.edu
*/

#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
using namespace std;

int main() {
   cout << "Enter 10 digits (no whitespace)\n";
   string num;
   cout << num << endl;
   cin >> num;
   if(num.length()!=10) {
      cout << "Invalid input";
      return 1;
   }
   
   string reversed;
   reversed = num;
   reverse(reversed.begin(), reversed.end());
   int space = 15;
   for(int k=0; k<5; k++) {
      cout << setw(space) << num << setw(20) << reversed << endl;
      space+=2;
   }
   return EXIT_SUCCESS;
}