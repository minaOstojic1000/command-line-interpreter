#pragma once
#include "FormatElement.h"

class Argument : public FormatElement {

public:

	// Returns text of Argument object.
	virtual std::string getArgText();

protected:

	// Constructor : creates Argument object. Only for inheritance - Argument is an abstract class.
	Argument(std::string, bool optional = true);

private:

	std::string text;
};

inline Argument::Argument(std::string text, bool optional) : FormatElement(optional), text(text) {}

inline std::string Argument::getArgText() { return text; }