#pragma once
#include <string>
#include <span>
#include <vector>
#include <stdexcept>

class Command;

class Redirection {

public:

	// Accepts vector of strings that gives info for redirection and creates Redirection object.
	Redirection(std::vector<std::string> words);

	// Accepts and changes vector of strings that gives info for redirection and creates Redirection object.
	Redirection(std::vector<std::string>* words);

	// Returns position of first redirection operator in vector of strings formed by splitting an input vector.
	// If it doesn't exist - returns -1;
	int getFirstOperatorPos();

	// Returns vector of strings formed by splitting an input vector by redirection operators.
	std::vector<std::string> getSplitedWords();

	// Does the redirection for passed Command object.
	void redirect(Command&);

private:

	void splitByOLOperators();

	std::vector<std::string> overloadedOps = { "<", ">>", ">" };

	std::vector<std::string> words;

	std::span<std::string> reInfo;

	int firstOp = -1;

};

inline Redirection::Redirection(std::vector<std::string> words) : words(words) {
	splitByOLOperators();
	firstOp >= 0 ? reInfo = std::span<std::string>(words).subspan(firstOp) :
		reInfo = std::span<std::string>(words).subspan(0, 0);
}

inline Redirection::Redirection(std::vector<std::string>* words) : words(*words) {
	if (!words)
		throw std::invalid_argument("Error: passed vector was null.");
	splitByOLOperators();
	firstOp >= 0 ? reInfo = std::span<std::string>(this->words).subspan(firstOp) :
		reInfo = std::span<std::string>(this->words).subspan(0, 0);
}

inline int Redirection::getFirstOperatorPos() { return firstOp; }

inline std::vector<std::string> Redirection::getSplitedWords() { return words; }