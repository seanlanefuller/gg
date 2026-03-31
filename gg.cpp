#include <fstream>
#include <string>
#include <vector>
#include <array>
#include <sstream>
#include <cctype>
#include <algorithm>
#include <iostream>
#include "RuleManager.hpp"
#include "Utilities.hpp"

int main() {
	RuleManager ruleManager;
	std::string rulesFile = "rules.txt";
	std::string trainingDataFile = "train.txt";

	if (!ruleManager.loadRules(rulesFile)) {
		std::cerr << "ERROR: main" << std::endl;
		return 1;
	}

	if (!ruleManager.loadTrainingData(trainingDataFile)) {
		std::cerr << "ERROR: main" << std::endl;
		return 1;
	}

	std::string input;
	while (true) {
		std::cout << std::endl << "Q: ";
		std::getline(std::cin, input);
		if (input.substr(0, 1) == "=")
		{
			std::string calculation = "echo $((";
			calculation += input.substr(1);
			calculation += "))";
			system(calculation.c_str());
		}
		else if (input.substr(0, 1) == "!")
		{
			std::string command = input.substr(1);
			system(command.c_str());
			std::cout << "Press <enter>";
			std::cin.get();
		}
		else if (input == "exit" || input == "quit" || input == "x" || input == "q") {
			break;
		}
		else if (input == "bye" || input == "goodbye")
		{
			break;
		}
		else if (input == "verbose") {
			ruleManager.toggleVerbose();
		}
		else if (input == "train") {
			ruleManager.train();
			if (ruleManager.isVerbose()) ruleManager.printTrainingData();
		}
		else if (input == "list")
		{
			std::cout << "Rules ===========================================================" << std::endl;
			ruleManager.printRules();
		}
		else if (input == "list all")
		{
			std::cout << "Rules ===========================================================" << std::endl;
			ruleManager.printRules();
			std::cout << "Training Data ===================================================" << std::endl;
			ruleManager.printTrainingData();
		}
		else if (input == "help")
		{
			std::cout << "Commands: train, list, list all, help, verbose, exit, quit, e, q" << std::endl;
		}
		else {
			std::string response = ruleManager.getAndProcessInput(input);
			if (ruleManager.isVerbose()) std::cout << "(raw response '" << input << "')" << std::endl;
			if (response != "") {
				std::cout << "A: " << response << std::endl;
			}
			else {
				std::cout << "I'll google it for you. Press <enter>";
				std::cin.get();
				std::string googleQuery = "./google.sh ";
				googleQuery += input;
				if (ruleManager.isVerbose()) std::cout << "(google " << googleQuery << ")" << std::endl;
				system(googleQuery.c_str());
			}
		}
	}
	std::cout << "Goodbye." << std::endl;
	return 0;
}
