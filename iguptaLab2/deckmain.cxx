/*
CSEN 79 Lab: Poker Statistics
Name: Ishika Gupta
Program Description: This program is used to test the Deck class. It calls the shuffle function to first shuffle the entire deck. Then it deals out a total of 260 cards, 13 per row, that are shuffled. 
School ID: 7700006186
Contact: igupta@scu.edu
*/

#include <iomanip>
#include <iostream>
#include "card.h"
#include "deck.h"

using namespace std;
using namespace lab2igupta;

// Test program for Deck class
int main(void) {
	Deck deck;
	cout << "Fresh deck: " << endl << deck << endl;
	deck.shuffle();
	int nDeals{20};
	cout << "Shuffle then deal " << nDeals * 13 << " cards" << endl;
	int stats[Deck::CARDS_PER_DECK] = {0};
	// Essentially test only with dealing.  That trigger shuffling
	for (auto i = 0; i < nDeals; i++) {
		cout << setw(2) << i + 1 << setw(0) << ": ";
		for (auto j = 0; j < 13; j++) {
			Card c = deck.deal();
			cout << c;
			stats[c-4]++;
		}
		cout << endl;
	}

	return 0;
}

