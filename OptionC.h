#pragma once
#include "Option.h"

class OptionC : public Option {

public:

	// Creates an OptionC object.
	static CLIElement* create();

	// Returns text that is meant to be processed.
	virtual std::string getText() override;

	// Sets text that is meant to be be processed.
	virtual void setText(std::string) override;

	// Returns number of characters in text. Initialized by calling process();
	virtual int getCount() override;

	// Counts characters in text string and stores the result in count member.
	virtual void process() override;

protected:

	OptionC(bool optional = true);

private:

	std::string text = "";

	int count = 0;

	static bool registered;
};

inline bool OptionC::registered = Creator::Register("-c", (CLIElement * (*) ()) & OptionC::create);

inline CLIElement* OptionC::create() {
	return new OptionC();
}

inline OptionC::OptionC(bool optional) : Option('c', optional) {
	this->setName("optionC");
}

inline std::string OptionC::getText() { return text; }

inline void OptionC::setText(std::string text) { this->text = text; }

inline int OptionC::getCount() { return count; }