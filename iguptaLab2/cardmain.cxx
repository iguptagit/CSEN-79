/*
Name: Ishika Gupta
Program Description: This program is to test the Card class, and it prints out all 52 cards in order (13 cards of spade, 13 cards of hearts, and so on).
School ID: 7700006186
Contact: igupta@scu.edu
*/

#include <iomanip>
#include <iostream>
#include "card.h"

using namespace std;
using namespace lab2igupta;

// Test program for Card
int main(void) {
	cout << "Card Testing" << endl;
	for (auto s = Card::Suit::SPADE; s <= Card::Suit::CLUB; s=static_cast<Card::Suit>(s+1)) {
		for (auto r = 1; r <= Card::NRANKS; r++) 
			cout << Card(s, r);
		cout << endl;
	}
}
