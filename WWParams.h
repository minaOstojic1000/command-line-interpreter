#pragma once
#include <string>
#include <stdexcept>

// helper class for FormEmptyWW and FormArgWW;
class WWParams {
public:

	// Contructor : creates WWParams object setting what and with parameters with given values.
	WWParams(std::string, std::string);

	// Returns the value of what parameter.
	std::string getWhat();

	// Returns the value of with parameter.
	std::string getWith();

	// Checks if given string can be used as what parameter.
	virtual bool checkIfValidWhat(const std::string&);

	// Checks if given string can be used as with parameter.
	virtual bool checkIfValidWith(const std::string&);

private:

	std::string what;

	std::string with;
};

inline std::string WWParams::getWhat() { return what; }

inline std::string WWParams::getWith() { return with; }