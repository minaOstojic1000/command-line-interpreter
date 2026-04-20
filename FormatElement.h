#pragma once
#include "CLIElement.h"

class FormatElement : public CLIElement {

public:
	
	// Returns optionality of FormatElement.
	bool getOptional();
	
	// Sets optionality of FormatElement.
	void setOptional(bool);

protected:

	FormatElement(bool optional = true);

	bool optional;

};

inline FormatElement::FormatElement(bool optional):
	CLIElement(), optional(optional) {}

inline bool FormatElement::getOptional() { return optional; }

inline void FormatElement::setOptional(bool optional) { this->optional = optional; }