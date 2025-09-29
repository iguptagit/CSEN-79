/*
CSEN 79 Lab: Poker Statistics
Name: Ishika Gupta
Program Description: This program implements two functions: pokerHands and pokerStats. pokerHands shuffles and deals hands until it has returned a sample hand for each rank. pokerStats calculates and outputs the how often (number of times and percentage) each rank occurs when about 8 million hands are dealt.   
School ID: 7700006186
Contact: igupta@scu.edu
 */

#include <ctime>
#include <iomanip>
#include <iostream>
#include <cstring>
#include <cmath>
#include <vector>
#include "card.h"
#include "deck.h"
#include "poker.h"

using namespace std;
using namespace lab2igupta;

// Generate one sample hand for each rank
void pokerHands(Poker &poker) {
	/*
	 * Loop until you have found one of each rank.
	 * Print that "sample hand"
	 */
	const int NUM_RANKS = 9;
	int numfound = 0;
	vector<bool> ranksfound(NUM_RANKS, false);
	while(numfound < NUM_RANKS) {
		poker.dealHand();
		Poker::Rank rank = poker.rankHand();
		if(!ranksfound[rank]) {
			ranksfound[rank] = true;
			numfound++;
			cout << Poker::RankNames[rank] << ": " << poker << endl;
		}
	}
}

// Collect statistics for each rank of Poker
void pokerStats(Poker &poker) {
	time_t tmark = clock();  // ready, get set, go!

	/*
	 * Do your thing here.
	 * This is supposed to be big loop that deal many many poker hands and collect the
	 * statistics for each rank.
	 * Once you believe the statistics are good.  Exit the loop.
	 * "tmark" then computes the number of "clock ticks" in your loop.
	 * You should convert that to human friendly units, such as "seconds"
	 * 
	 * Output your stats then, with the amount of time it took you collect the stats.
	 */

	const int stat_runs = 160;     // number of runs
	const int avg_hands = 50000;  // hands per run - so total hands dealt = 160 * 50000
	const int num_ranks = 9; 
	int avgtime_count = 0;
	int statscounter = stat_runs;
	vector<double> avgtimes(stat_runs, 0); // store time per 50k hands
	vector<int> rankcounter(num_ranks, 0);

	while(statscounter > 0) { // runs 160 times
		for (int i = 0; i < avg_hands; ++i) { // runs 50000 times
			poker.dealHand();
			Poker::Rank rank = poker.rankHand();
			rankcounter[rank]++;
		}
		clock_t current_time = clock();
		avgtimes[avgtime_count] = static_cast<double>(current_time - tmark) / CLOCKS_PER_SEC;
		avgtime_count++;
		tmark = clock();
		statscounter--;
	}

	cout << "Dealt " << stat_runs * avg_hands << " hands" << endl;
	double avg;
	for(int i = 0; i < num_ranks; i++) {
		avg = static_cast<double>(rankcounter[i]) / (stat_runs * avg_hands);
		cout << Poker::RankNames[i] << ": " << rankcounter[i] << "   " << (avg * 100) << "%" << endl;
	}

	double total_time = 0;
	double sumtime = 0;
	for (int i = 0; i < stat_runs; i++) {
		sumtime += avgtimes[i];
	}
	total_time = sumtime;

	cout << "Total Time taken: " << total_time << " seconds" << endl;
	cout << "Average " << sumtime / stat_runs << " seconds per 50k hands" << endl;
}

int main(void) {
	Poker poker;
	cout << "Sample hand for each Rank:" << endl;
	pokerHands(poker);
	cout << endl << "Statistics:" << endl;
	pokerStats(poker);
	return EXIT_SUCCESS;
}
