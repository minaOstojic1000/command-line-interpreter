#pragma once
#include "Format.h"

class FormArg : public Format {

public:

	// Creates FormArg element using given Argument parameter.
	static CLIElement* create(Argument*);

	// Returns nullptr.
	virtual Option* getOption() override;

	// Returns argument of format.
	virtual Argument* getArgument() override;

	// Sets argument of format.
	virtual void setArgument(Argument*);

protected:

	FormArg(Argument*);

	Argument* arg;

private:

	static bool registered;

};

inline bool FormArg::registered = Creator::Register("formArg", (CLIElement * (*) (CLIElement*)) & FormArg::create);

inline CLIElement* FormArg::create(Argument* arg) {
	return new FormArg(arg);
}

inline FormArg::FormArg(Argument* arg) : arg(arg) { this->setName("formArg"); }

inline Option* FormArg::getOption() { return nullptr; }

inline Argument* FormArg::getArgument() { return arg; }

inline void FormArg::setArgument(Argument* arg) { if (arg) this->arg = arg; }