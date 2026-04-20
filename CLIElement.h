#pragma once

#include <string>
#include "Creator.h"

class CLIElement {

public:

	// Returns name of CLIElement.
	virtual std::string getName();

	// Sets name of CLIElement.
	virtual void setName(std::string);

	~CLIElement() = default;

protected:

	// Constructor : only for inheritance.
	CLIElement();

private:

	std::string name = "";

	std::string label = "";

};

inline CLIElement::CLIElement() {}

inline std::string CLIElement::getName() { return name; }

inline void CLIElement::setName(std::string name) { this->name = name; }

