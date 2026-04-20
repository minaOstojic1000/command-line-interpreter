#pragma once
#include <vector>
#include <string>
#include "CLIElement.h"

class FormatElement;

class Option;

class Argument;

class Format : public CLIElement {
public:
	// Is mainly consisted of option and argument.
	// Abstract class.

	// Returns list of its elements.
	std::vector<FormatElement*> getElements();
	
	// Adds element to the list.
	void add(FormatElement*);
	
	// Removes element from the list.
	void remove(FormatElement*);

	// Returns format option.
	virtual Option* getOption() = 0;

	// Returns format argument.
	virtual Argument* getArgument() = 0;

	// Destructor - calls destructors for all of the listed format elements.
	~Format();

protected:

	Format();

private:

	std::vector<FormatElement*> elements = {};

};

inline Format::Format() {}

inline Format::~Format() { for (FormatElement* fe : elements) delete fe; }

inline std::vector<FormatElement*> Format::getElements() { return elements; }
