#include <fstream>
#include <string>
#include <vector>
#include <array>
#include <sstream>
#include <cctype>
#include <algorithm>
#include <iostream>
#include "Utilities.hpp"

class RuleManager {

private:
	std::vector<std::pair<std::string, std::string>> rules;
	std::vector<std::pair<std::string, std::string>> trainingData;
	std::vector<std::string> vars = {};
	std::vector<std::string> originalWords = {};
	bool verbose = false;

public:
	RuleManager() {}
	std::string getAndProcessInput(const std::string& input);
	std::vector<std::string>  processText(const std::string& input);
	std::string lookup(char v);
	bool isVerbose();
	bool toggleVerbose();
	bool loadRules(const std::string& filename);
	bool loadTrainingData(const std::string& filename);
	std::string getResponse(const std::string& input);
	void printRules();
	void printTrainingData();
	bool train();
	std::string getVar(int index)
	{
		if (index < vars.size())
		{
			return vars[index];
		}
		return "";
	}
	std::string substituteVars(const std::string &input);
};
