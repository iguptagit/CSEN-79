/*
Name: Ishika Gupta
Program Description: This program implements the shuffle and deal functions of the Deck class. The shuffle function uses the Fisher-yates algorithm and does not return anything. The deal function call shuffle and deals a card until there are 5 cards left (then it shuffles again).
School ID: 7700006186
Contact: igupta@scu.edu
*/
#include <iostream>
#include <stdlib.h>
#include <time.h>
#include "card.h"
#include "deck.h"

using namespace std;

namespace lab2igupta {
	// implement Fisher-Yates here
	void Deck::shuffle(void) {
		for(int i = CARDS_PER_DECK - 1; i > 0; i--) {
			int j = rand() % (i+1);
			Card temp = cards[i];
			cards[i] = cards[j];
			cards[j] = temp;
		}
	}

	// deal out one card
	const Card &Deck::deal() {
		guard = 5;
		if(next < guard) {
			shuffle();
			next = CARDS_PER_DECK;
			return cards[--next];
		}
		else {
			return cards[--next];
		}
	}
}

