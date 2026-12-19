// Author: William Cox
// Course: CS 210
// Project: Corner Grocer Item Tracker
// Description: Defines the item tracking class.

#ifndef ITEM_TRACKER_H
#define ITEM_TRACKER_H

#include <map>
#include <string>

class ItemTracker {
public:
	// Controls the overall application flow.
	int run();

private:
	// Stores grocery items and their purchase frequencies.
	std::map<std::string, int> itemFrequencies;

	// Defines the input and backup file names.
	const std::string inputFileName = "CS210_Project_Three_Input_File.txt";
	const std::string backupFileName = "frequency.dat";

	// File handling functions.
	void loadPurchaseData();
	void createBackupFile() const;

	// Menu and input handling functions.
	void displayMenu() const;
	int getMenuSelection() const;
	void waitForEnter() const;

	// Item tracking and reporting functions.
	void searchItem() const;
	void displayFrequencies() const;
	void displayHistogram() const;
	int getTotalPurchases() const;

	// Normalizes input for case-insensitive comparisons.
	std::string normalizeInput(const std::string& input) const;
};

#endif