#pragma once
#include "Option.h"

class OptionW : public Option {

public:

	// Creates an OptionW object.
	static CLIElement* create();

	// Returns text that is meant to be processed.
	virtual std::string getText() override;

	// Sets text that is meant to be be processed.
	virtual void setText(std::string) override;

	// Returns number of words in text. Initialized by calling process();
	virtual int getCount() override;

	// Counts words in text string and stores the result in count member.
	virtual void process() override;

protected:

	OptionW(bool optional = true);

private:

	std::string text = "";

	int count = 0;

	static bool registered;
};

inline bool OptionW::registered = Creator::Register("-w", (CLIElement* (*) ()) & OptionW::create);

inline CLIElement* OptionW::create() {
	return new OptionW();
}

inline OptionW::OptionW(bool optional) : Option('w', optional) {
	this->setName("optionW");
}

inline std::string OptionW::getText() { return text; }

inline void OptionW::setText(std::string text) { this->text = text; }

inline int OptionW::getCount() { return count; }