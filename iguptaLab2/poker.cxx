/*
CSEN 79 Lab: Poker Statistics
Name: Ishika Gupta
Program Description: This program implements the functions of the Poker class such as sortHand. There are helper functions to rank the cards of a hand and the function rankHand returns the rank of the hand. 
School ID: 7700006186
Contact: igupta@scu.edu
*/

#include <iomanip>
#include <iostream>
#include <string>
#include <algorithm>
#include <cstring>
#include <vector>
#include "card.h"
#include "deck.h"
#include "poker.h"

using namespace std;

namespace lab2igupta {
	const std::string Poker::RankNames[] = {
		"High Card",	// 0
		"Pair",			// 1
		"Two Pairs",	// 2
		"Triple",		// 3
		"Straight",		// 4
		"Flush",		// 5
		"Full House",	// 6
		"Four of a Kind",	// 7
		"Straight Flush"	// 8
		};
	
	Poker::Poker() { deck.shuffle(); }

	// deal 5 cards
	void Poker::dealHand() {
		for (auto i = 0; i < Poker::POKER_HANDCARDS; ++i)
			hand[i] = deck.deal();
		this->sortHand();
	}

	// sort them in nice order
	// fancy way to use "greater", a lambda construct
	void Poker::sortHand() {
		size_t n = sizeof(hand) / sizeof(hand[0]);
		std::sort(hand, hand+n, std::greater<int>());
	}

	//prints the dealt hand
	void Poker::printHand() {
		for (int i = 0; i < 5; i++) {
			std::cout << hand[i] << " "; 
		}
		std::cout << std::endl;
	}

	// helper funtions for ranking
	// We implemeneted "isStraight" as an example.
	bool Poker::isStraight(uint r[]) { 
		uint rankBits = 0;
		for (auto i = 0; i < Card::NRANKS; i++)
			if (r[i] != 0)
				rankBits |= 0x1 << (i+1);
		if (r[12] != 0)
				rankBits |= 0x1;
		while ((rankBits & 0x1) == 0)
			rankBits >>= 1;
		return rankBits == 0x1F;
	}

	// You are to implement these
	bool Poker::isFlush(uint s[]) { // all 5 of same suit
		for (auto i = 0; i < 4; i++) {
			if(s[i] == POKER_HANDCARDS) {
				return true;
			}
		}
		return false; 
	}
	bool Poker::isQuad(uint r[]) { // 4 of the same rank
		for (auto i = 0; i < Card::NRANKS; i++) {
			if(r[i] == POKER_HANDCARDS-1) {
				return true;
			}
		}
		return false;
	}
	bool Poker::isTriple(uint r[]) { // 3 of the same rank
		for (auto i = 0; i < Card::NRANKS; i++) {
			if(r[i] == POKER_HANDCARDS-2) {
				return true;
			}
		}
		return false;
	}
	bool Poker::isPair(uint r[]) { // one pair (2 of the same rank)
		int countpairs = 0;
		for (auto i = 0; i < Card::NRANKS; i++) {
			if(r[i] == POKER_HANDCARDS-3) {
				countpairs++;
			}
		}
		if(countpairs == 1) {
			return true;
		}
		else {return false;}
	}
	bool Poker::is2Pair(uint r[]) { // two pairs
		int countpairs = 0;
		for (auto i = 0; i < Card::NRANKS; i++) {
			if(r[i] == POKER_HANDCARDS-3) {
				countpairs++;
			}
		}
		if(countpairs == 2) {
			return true;
		}
		else {return false;}
	}

	bool Poker::countRank(uint r[], int n) {
		for (auto i = 0; i < Card::NRANKS; i++)
			if (r[i] == n)
				return true;
		return false;
	}


	Poker::Rank Poker::rankHand() {
		Poker::Rank rank;	// the return value

		uint rankCount[Card::NRANKS];
		uint suitCount[Card::Suit::CLUB+1];

		memset(rankCount, 0, sizeof(rankCount));
		memset(suitCount, 0, sizeof(suitCount));

		// first count the hand by rank and suit
		for (auto i = 0; i < this->POKER_HANDCARDS; ++i) {
			rankCount[hand[i].getRank()-1]++;
			suitCount[hand[i].getSuit()]++;
		}

		// Poker ranking is a series of if/else's
		if (isFlush(suitCount)) {
			// Flush can be a straight
			if (isStraight(rankCount)) {
				rank = POKER_STRAIGHT_FLUSH;
				//cout << "Straight Flush: ";
				//printHand();
			}
			else
				rank = POKER_FLUSH;
				////cout << "Flush: ";
				//printHand();
		} else if (isQuad(rankCount))	{// 4 of a kind
				rank = POKER_QUAD;
				//cout << "Four of a kind: ";
				//printHand();
		} else if (isTriple(rankCount)) {	// 3 of a kind
			if (isPair(rankCount))	{ // also have a pair?  Then full house
				rank = POKER_FULLHOUSE;
				//cout << "Full house: ";
				//printHand();
			} else {
				rank = POKER_TRIPLE;
				//cout << "Triple: ";
				//printHand(); 
				}
		} else if (isStraight(rankCount)) {	// simple straight
			rank = POKER_STRAIGHT;
			//cout << "Straight: ";
			//printHand();
		} else if (is2Pair(rankCount)) {
			rank = POKER_2_PAIR;
			//cout << "Two pairs: ";
			//printHand();
		} else if (isPair(rankCount)) {
			rank = POKER_PAIR;
			//cout << "Pair: ";
			//printHand();
		} else {
			rank = POKER_HIGHCARD;	// default
			//cout << "High Card: ";
			//printHand();
		}
		return rank;
	}

	ostream& operator<<(ostream& os, const Poker &h) {
		for (auto i = 0; i < h.POKER_HANDCARDS; i++)
			cout << h.hand[i];
		return os;
	}
}

