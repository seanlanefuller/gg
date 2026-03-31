#include <fstream>
#include <string>
#include <vector>
#include <array>
#include <sstream>
#include <cctype>
#include <algorithm>
#include <iostream>
#include "RuleManager.hpp"

std::string RuleManager::getAndProcessInput(const std::string& input) {
	std::vector<std::string> processedWords = processText(input);
	std::string processedInput;
	std::vector<std::string> matchedWords;
	vars.clear();
	for (const auto& word : processedWords) {
		vars.push_back(word);
		processedInput += word + " ";
	}
	// Remove trailing space
	if (!processedInput.empty()) {
		processedInput.pop_back();
	}
	std::string response = getResponse(processedInput);
	if (verbose) std::cout << "(getResponse returned '" << response << "'" << std::endl;
/*
	if (response == "")
	{
		processedInput = "";
		for (const auto& word : processedWords) {
			if (word != "the" && word != "a") {
				processedInput += word + " ";
			}
		}
		if (!processedInput.empty()) {
			processedInput.pop_back();
		}
		if (verbose) {
			std::cout << "(try " << processedInput << ")" << std::endl;
		}
		response = getResponse(processedInput);
	}
*/
	return response;
}

std::string removeTrailingPunctuation(const std::string& str) {
    size_t end = str.size() - 1;

    // Find the end of the non-punctuation characters
    while (end > 0 && (str[end] == '.' || str[end] == ',')) {
        end--;
    }

    return str.substr(0, end + 1);
}

std::vector<std::string> RuleManager::processText(const std::string& text) {

	std::vector<std::string> words;
	std::stringstream ss(text);
	std::string word;

	while (ss >> word) {
		// remember the word
		std::string rememberWord = removeTrailingPunctuation(word);
		if (verbose) std::cout << "(remember " << rememberWord << ")" << std::endl;
		originalWords.push_back(rememberWord);

		// 1. Lowercasing
		std::transform(word.begin(), word.end(), word.begin(), ::tolower);

		// 2. Punctuation Removal (more robust)
		std::string firstChar = "" + word.at(0);
		if ((word == "*"))
		{
			word.erase(std::remove_if(word.begin(), word.end(), ::ispunct), word.end());
		}
		else
		{
			word.erase(std::remove_if(word.begin(), word.end(), ::ispunct), word.end());

			// 3. Stemming (using the simplified example – REPLACE with a real library)
			word = simpleStem(word);

			if (!word.empty()) { // Skip empty words after punctuation removal
				words.push_back(word);
			}
		}
	}
	return words;
}


bool RuleManager::train() {
	std::vector<std::pair<std::string, std::string>> newRules;

	std::cout << "Training..." << std::endl;
	for (const auto &data : trainingData) {
		//std::cout << ".";
		//if (verbose) std::cout << "train Q: " << data.first << std::endl;
		//if (verbose) std::cout << "train A: " << data.second << std::endl;
		auto dataWords = splitString(data.first);
		//if (verbose) std::cout << "dataWords.size() = " << dataWords.size() << std::endl;
		for (const auto &rule : rules) {
			//if (verbose) std::cout << "train: check rule -> " << rule.first << std::endl;
			auto ruleWords = splitString(rule.first);
			//std::cout << "ruleWords.size() = " << ruleWords.size() << std::endl;
			if (dataWords.size() == ruleWords.size()) {
				bool match = true;
				for (int i = 0; i < dataWords.size(); i++) {
					if (ruleWords[i] == "*") {
						// nothing yet
					} else if (ruleWords[i] != dataWords[i]) {
						match = false;
						break;
					}
				}
				if (match == true) {
					//std::cout << "match found" << std::endl;
					std::string response = rule.second;
					break;
				} else {
					// Add a new rule.
					//std::cout << "Match not found so add new rule.";
					std::vector<std::string> newQ = processText(data.first);
					std::string processedQ = "";
					for (const auto &word : newQ) {
						processedQ += word + " ";
					}
					std::string newA = data.second;
					//std::cout << "new Q: " << processedQ << std::endl;
					//std::cout << "new A: " << newA << std::endl;
					newRules.insert(newRules.begin(), {processedQ, newA});
					break;
				}
			}
		}
	}
	for (auto rule : newRules) {
		rules.insert(rules.begin(), {rule.first, rule.second});
	}
	//std::cout << std::endl;
	return true;
}

bool RuleManager::loadTrainingData(const std::string &filename) {

	std::ifstream file(filename);

	if (!file.is_open()) {
		std::cerr << "Error: Unable to open rule file '" << filename << "'"
				<< std::endl;
		return false;
	}

	trainingData.clear();

	std::string pattern = "";
	std::string response = "";

	while (!file.eof()) {
		std::getline(file, pattern);
		if (pattern == "")
			break;
		std::getline(file, response);
		//std::cout << "Q: " << pattern << std::endl;
		//std::cout << "A: " << response << std::endl;
		try {
			trainingData.push_back( { pattern, response });
		} catch (const std::runtime_error &error) {
			std::cerr << "ERROR: loadRules" << std::endl;
			return false;
		}
	}
	file.close();

	return true;
}

bool RuleManager::isVerbose() {
	return verbose;
}

bool RuleManager::toggleVerbose() {
	verbose = !verbose;
	if (verbose) {
		std::cout << "verbose = true" << std::endl;
	} else {
		std::cout << "verbose = false" << std::endl;
	}
	return verbose;
}

bool RuleManager::loadRules(const std::string &filename) {

	std::ifstream file(filename);

	if (!file.is_open()) {
		std::cerr << "Error: Unable to open rule file '" << filename << "'"
				<< std::endl;
		return false;
	}

	std::string pattern = "";
	std::string response = "";

	while (!file.eof()) {
		std::getline(file, pattern);
		if (pattern == "")
			break;
		std::getline(file, response);
		try {
			rules.push_back( { pattern, response });
		} catch (const std::runtime_error &error) {
			std::cerr << "ERROR: loadRules" << std::endl;
			return false;
		}
	}
	file.close();

	return true;
}

std::string RuleManager::lookup(char v)
{
	std::string answer = "unknown";
	switch (v)
	{
	case 'a':
		answer = "apples";
		break;
	case 'b':
		answer = "bananas";
		break;
	case 'd':
		answer = define(vars[0]);
		break;
	case 't':
		answer = getCurrentTimeAsString();
		break;
	case 'm':
		std::system("make");
		answer = "Done.";
		break;
	case 'n':
		answer = "GiGi";
		break;
	}
	return answer;
}

std::string RuleManager::substituteVars(const std::string &input) {
	std::string output = input;
	size_t pos = 0;

	// Support only $1 through $9.
	originalWords.clear();
	while ((pos = output.find('$')) != std::string::npos) {
		if (pos + 1 < output.size()) {
			if (verbose) std::cout << "(substitueVars pos = " << pos << ")" << std::endl;
			char indexChar = output[pos + 1];
			if (isdigit(indexChar)) {
				if (verbose) std::cout << "(it is a digit)" << std::endl;
				int index = indexChar - 1 - '0';
				if (index >= 0 && index < vars.size()) {
						if (verbose) std::cout << "(replace with " << vars[index] << ")" << std::endl;
						output.replace(pos, 2, vars[index]);
						pos += vars[index].size() - 2;
				}
			}
			else
			{
				std::string v = lookup(output[pos + 1]);
				output.replace(pos, 2, v);
				pos += output.size() - 2;
			}
		}
		pos += 1; // Move past the '$'
	}

	return output;
}

std::string RuleManager::getResponse(const std::string &input) {
	if (verbose) std::cout << "(enter getResponse)" << std::endl;
	auto inputWords = splitString(input);
	if (vars.size() > 0) vars.clear();
	for (const auto &rule : rules) {
		auto ruleWords = splitString(rule.first);
		if (rule.first == input) { // Try full match first
			std::string response = rule.second;
			if (verbose) {
				std::cout << "(exact match -> " << rule.first << " == "
						<< rule.second << ")" << std::endl;
			}
			response = substituteVars(rule.second);
			return response;
		} else if (inputWords.size() == ruleWords.size()) {
			bool match = true;
			if (verbose) std::cout << "(rule " << rule.first << ")" << std::endl;
			for (int i = 0; i < inputWords.size(); i++) {
				if (verbose) std::cout << "(compare rule: " << ruleWords[i] << " with input: " << inputWords[i] << ")" << std::endl;
				if (ruleWords[i] == "*") {
					if (verbose) std::cout << "(adding " << originalWords[i] << " to variables)" << std::endl;
					vars.push_back(removeTrailingPunctuation(inputWords[i]));
				}
				else if (ruleWords[i] == "$d")
				{
					if (verbose) std::cout << "($d adding " << originalWords[i] << " to variables)" << std::endl;
					vars.push_back(removeTrailingPunctuation(inputWords[i]));
				} else if (ruleWords[i] != inputWords[i]) {
					match = false;
					break;
				}
			}
			if (match == true) {
				std::string response = substituteVars(rule.second);
				return response;
			}
		}
		else
		{
			if (verbose) std::cout << "(size mismatch " << rule.first << ")" << std::endl;
		}
	}
	return "";
}

void RuleManager::printRules() {
	for (const auto &rule : rules) {
		std::string pattern = rule.first;
		std::string response = rule.second;
		std::cout << "Q: " << pattern << std::endl << "A: " << response
				<< std::endl;
	}
}

void RuleManager::printTrainingData() {
	for (const auto &data : trainingData) {
		std::string pattern = data.first;
		std::string response = data.second;
		std::cout << "Q: " << pattern << std::endl << "A: " << response
				<< std::endl;
	}
}


