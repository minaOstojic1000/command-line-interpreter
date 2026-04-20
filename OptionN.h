#pragma once
#include "Option.h"

class OptionN : public Option {

public:

	// Creates an OptionN object.
	static CLIElement* create();

	// Returns text that is meant to be processed.
	virtual std::string getText() override;

	// Sets text that is meant to be be processed.
	virtual void setText(std::string) override;

	// Returns number of text lines that should be returned.
	virtual int getCount() override;

	// Initializes 'count' class member if given string is valid, otherwise - throws an error.
	virtual void setAddText(std::string text);

protected:

	OptionN(bool optional = true);

private:

	std::string text = "";

	int count = 0;

	static bool registered;
};

inline bool OptionN::registered = Creator::Register("-n", (CLIElement * (*) ()) & OptionN::create);

inline CLIElement* OptionN::create() {
	return new OptionN();
}

inline OptionN::OptionN(bool optional) : Option('n', optional) {
	this->setName("optionN");
}

inline std::string OptionN::getText() { return text; }

inline void OptionN::setText(std::string text) { this->text = text; }

inline int OptionN::getCount() { return count; }
