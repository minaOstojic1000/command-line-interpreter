#pragma once
#include "Format.h"

class FormOpt : public Format {
public:

	// Creates FormOpt element using given Option parameter.
	static CLIElement* create(Option*);

	// Returns option of format.
	virtual Option* getOption() override;

	// Returns nullptr.
	virtual Argument* getArgument() override;

protected:

	FormOpt(Option*);

	Option* opt;

private:

	static bool registered;
};

inline bool FormOpt::registered = Creator::Register("formOpt", (CLIElement * (*) (CLIElement*)) & FormOpt::create);

inline CLIElement* FormOpt::create(Option* opt) {
	return new FormOpt(opt);
}

inline FormOpt::FormOpt(Option* opt) : opt(opt) { this->setName("formOpt"); }

inline Option* FormOpt::getOption() { return opt; }

inline Argument* FormOpt::getArgument() { return nullptr; }
