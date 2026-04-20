#pragma once
#include "Format.h"

class FormEmpty : public Format {

public:

	// Creates FormEmpty object.
	static CLIElement* create();

	// Returns nullptr.
	virtual Option* getOption() override;

	// Returns nullptr.
	virtual Argument* getArgument() override;

protected:

	FormEmpty();

private:

	static bool registered;

};

inline bool FormEmpty::registered = Creator::Register("formEmpty", &FormEmpty::create);

inline FormEmpty::FormEmpty() { this->setName("formEmpty"); }

inline CLIElement* FormEmpty::create() {
	return new FormEmpty();
}

inline Option* FormEmpty::getOption() { return nullptr; }

inline Argument* FormEmpty::getArgument() { return nullptr; }