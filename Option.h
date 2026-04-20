#pragma once
#include "FormatElement.h"

class Option : public FormatElement {

public:

	// Returns character that is label for option.
	char getLabel();

	// Process method that is meant to be called in command process method; if not overriden - does nothing.
	virtual void process();
	
	// Returns main text parameter for option to process; if not overriden - returns "".
	virtual std::string getText();

	// Sets main text parameter for option to process; if not overriden - does nothing.
	virtual void setText(std::string);

	// Returns int parameter of option input/result; if not overriden - returns 0.
	virtual int getCount();

protected:

	Option(char, bool optional = true);

private:

	char label;

	std::string additionalTextPar = "";

};


inline Option::Option(char label, bool optional) :FormatElement(optional), label(label) {}

inline char Option::getLabel() { return label; }

inline std::string Option::getText() { return ""; }

inline void Option::setText(std::string) {}

inline int Option::getCount() { return 0; }

inline void Option::process() {}