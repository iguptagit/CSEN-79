/*
Name: Ishika Gupta
Program Description: This program takes a file as input and outputs all words that have a length of 10 or more, excluding any non-alphabets.
School ID: 7700006186
Contact: igupta@scu.edu
*/

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

int main(int argc, char *argv[])
{
   if (argc < 2) {
      cout << "Incorrect number of arguments";
      return 1;
   }

   string filename = argv[1];
   ifstream inputFile(filename);
   if (!inputFile.is_open()) {
      cout << "Error opening file" << endl;
      return 1;
   }
   string line;
   int countalpha = 0;
   int startIndex;
   while (getline(inputFile, line)) {
      for (int i = 0; i < line.length(); i++) {
         char c = line[i];
         if (!isspace(c)) {
            if (countalpha == 0) {
               startIndex = i;
            }
            countalpha++;
         }
         else {
            countalpha = 0;
            continue;
         }
         if (countalpha >= 10 && isspace(line[i+1])) {
            string word;
            for (int j = startIndex; j <= i+1; j++) {
               if(!isalpha(line[j])) {
                  continue;
               }
               word+=(char)toupper(line[j]);

            }
            if(word.length() >= 10) {
               cout << word << endl;
            }
            countalpha = 0;
         }
      }
      countalpha = 0;
   }
}
