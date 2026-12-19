// Author: William Cox
// Course: CS 210
// Project: Corner Grocer Item Tracker
// Description: Implements the item tracking class.

#include "ItemTracker.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <cstdlib>

// Reads purchase records and accumulates item frequencies.
void ItemTracker::loadPurchaseData() {
	std::ifstream inputFile(inputFileName);
	std::string itemName;

	// Verify that the input file opened successfully.
	if (!inputFile.is_open()) {
		throw std::runtime_error("Unable to open input file: " + inputFileName);
	}

	// Clear existing data before loading purchase records.
	itemFrequencies.clear();

	// Increment the frequency for each purchased item.
	while (inputFile >> itemName) {
		++itemFrequencies[itemName];
	}

	// Check for unexpected file reading errors.
	if (inputFile.bad() || !inputFile.eof()) {
		throw std::runtime_error("An error occurred while reading: " + inputFileName);
	}

	// Verify that the input file contained purchase records.
	if (itemFrequencies.empty()) {
		throw std::runtime_error("No purchase records found in: " + inputFileName);
	}
}

// Creates a backup file containing all accumulated frequencies.
void ItemTracker::createBackupFile() const {
	std::ofstream backupFile(backupFileName, std::ios::trunc);

	// Verify the backup file opened successfully.
	if (!backupFile.is_open()) {
		throw std::runtime_error("Unable to create backup file: " + backupFileName);
	}

	// Write each item and its frequency to the backup file.
	for (const auto& item : itemFrequencies) {
		backupFile << item.first << " " << item.second << '\n';
	}

	// Close the file and verify that all data was written.
	backupFile.close();

	if (backupFile.fail()) {
		throw std::runtime_error("An error occurred while writing: " + backupFileName);
	}
}

// Displays the available menu options.
void ItemTracker::displayMenu() const {
	std::cout << "\n========================================\n";
	std::cout << "             CORNER GROCER\n";
	std::cout << "          Item Tracking System\n";
	std::cout << "========================================\n";
	std::cout << "1. Search for an Item\n";
	std::cout << "2. Display Item Frequencies\n";
	std::cout << "3. Display Frequency Histogram\n";
	std::cout << "4. Exit Program\n";
	std::cout << "========================================\n";
}

// Prompts the user until a valid menu selection is entered.
int ItemTracker::getMenuSelection() const {
	std::string input;
	int selection;
	char extra;

	while (true) {
		std::cout << "Enter your selection (1-4): ";

		// Check for unexpected input stream closure.
		if (!std::getline(std::cin, input)) {
			throw std::runtime_error("Input stream closed unexpectedly.");
		}

		std::istringstream inputStream(input);

		// Accept only a single integer between 1 and 4.
		if (inputStream >> selection && !(inputStream >> extra) && selection >= 1 && selection <= 4) {
			return selection;
		}

		std::cout << "Invalid selection. Please enter a number from 1 to 4.\n";
	}
}

// Waits for the user before returning to the main menu.
void ItemTracker::waitForEnter() const {
	std::string input;

	std::cout << "\nPress Enter to return to the main menu...";

	if (!std::getline(std::cin, input)) {
		throw std::runtime_error("Input stream closed unexpectedly.");
	}
}

// Removes surrounding whitespace and converts input to lowercase.
std::string ItemTracker::normalizeInput(const std::string& input) const {
	// Locate the first and last non-whitespace characters.
	const auto first = input.find_first_not_of(" \t\r\n");
	const auto last = input.find_last_not_of(" \t\r\n");

	// Return an empty string if the input contains only whitespace.
	if (first == std::string::npos) {
		return "";
	}

	std::string normalized = input.substr(first, last - first + 1);

	// Convert each character to lowercase.
	std::transform(normalized.begin(), normalized.end(),
		normalized.begin(), [](unsigned char character) {
			return static_cast<char>(std::tolower(character));
		});

	return normalized;
}

// Searches for a grocery item and displays its purchase frequency.
void ItemTracker::searchItem() const {
	std::string input;
	std::string normalizedInput;

	std::cout << "\n========================================\n";
	std::cout << "          INDIVIDUAL FREQUENCY\n";
	std::cout << "========================================\n";

	// Prompt the user until a non-empty item name is entered.
	do {
		std::cout << "Enter item name: ";

		if (!std::getline(std::cin, input)) {
			throw std::runtime_error("Input stream closed unexpectedly.");
		}

		normalizedInput = normalizeInput(input);

		if (normalizedInput.empty()) {
			std::cout << "Item name cannot be empty. Please try again.\n";
		}
	} while (normalizedInput.empty());

	// Search for a matching item using case-insensitive comparisons.
	for (const auto& item : itemFrequencies) {
		if (normalizeInput(item.first) == normalizedInput) {
			std::cout << "\nItem:       " << item.first << '\n';
			std::cout << "Frequency:  " << item.second << '\n';
			return;
		}
	}

	// Report a frequency of zero if the item was not found.
	std::cout << "\nItem not found in the purchase records.\n";
	std::cout << "Frequency:  0\n";
}

// Calculates the total number of purchases.
int ItemTracker::getTotalPurchases() const {
	int totalPurchases = 0;

	// Accumulate the frequency of every grocery item.
	for (const auto& item : itemFrequencies) {
		totalPurchases += item.second;
	}

	return totalPurchases;
}

// Displays all grocery items and their purchase frequencies.
void ItemTracker::displayFrequencies() const {
	const int itemWidth = 25;
	const int frequencyWidth = 15;

	std::cout << "\n========================================\n";
	std::cout << "          ITEM FREQUENCY REPORT\n";
	std::cout << "========================================\n";

	// Display the column headings.
	std::cout << std::left << std::setw(itemWidth) << "Item" << 
		std::right << std::setw(frequencyWidth) << "Frequency" << '\n';
	std::cout << "----------------------------------------\n";

	// Display each item and its accumulated frequency.
	for (const auto& item : itemFrequencies) {
		std::cout << std::left << std::setw(itemWidth) << item.first << 
			std::right << std::setw(frequencyWidth) << item.second << '\n';
	}

	// Display summary statistics.
	std::cout << "----------------------------------------\n";
	std::cout << std::left << std::setw(itemWidth) << "Unique Items:" << 
		std::right << std::setw(frequencyWidth) << itemFrequencies.size() << '\n';
	std::cout << std::left << std::setw(itemWidth) << "Total Purchases:" << 
		std::right << std::setw(frequencyWidth) << getTotalPurchases() << '\n';
	std::cout << "========================================\n";
}

// Displays a text-based histogram of grocery item frequencies.
void ItemTracker::displayHistogram() const {
	const int itemWidth = 20;

	std::cout << "\n========================================\n";
	std::cout << "          FREQUENCY HISTOGRAM\n";
	std::cout << "========================================\n";
	std::cout << "Each * represents one purchase.\n";
	std::cout << "----------------------------------------\n";

	// Display each item with a bar representing its frequency.
	for (const auto& item : itemFrequencies) {
		std::cout << std::left << std::setw(itemWidth) << item.first << std::string(item.second, '*') << '\n';
	}

	std::cout << "========================================\n";
}

// Controls the application flow and handles unexpected errors.
int ItemTracker::run() {
	try {
		// Load purchase records and create the backup file at startup.
		loadPurchaseData();
		createBackupFile();

		int selection;

		// Repeat the main menu until the user chooses to exit.
		do {
			displayMenu();
			selection = getMenuSelection();

			// Execute the selected menu option.
			switch (selection) {
				case 1:
					searchItem();
					break;

				case 2:
					displayFrequencies();
					break;

				case 3:
					displayHistogram();
					break;

				case 4:
					std::cout << "\nThank you for using the Corner Grocer "
						<< "Item Tracking System.\n";
					break;
			}

			// Allow the user to review results before returning to the menu.
			if (selection != 4) {
				waitForEnter();
			}
		} while (selection != 4);

		return EXIT_SUCCESS;
	}
	catch (const std::exception& error) {
		// Report unexpected errors and terminate gracefully.
		std::cerr << "\nError: " << error.what() << '\n';
		std::cerr << "The application will now exit.\n";

		return EXIT_FAILURE;
	}
}