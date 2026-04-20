#pragma once
#include "Format.h"

class FormOptArg : public Format {

public:

	// Creates FormArg element using given Option and Argument parameters.
	static CLIElement* create(Option*, Argument*);

	// Returns option of format.
	virtual Option* getOption() override;

	// Returns argument of format.
	virtual Argument* getArgument() override;

	// Sets argument of format.
	virtual void setArgument(Argument*);

protected:

	FormOptArg(Option*, Argument*);

private:

	Option* opt;

	Argument* arg;

	static bool registered;
};

inline bool FormOptArg::registered = 
Creator::Register("formOptArg", (CLIElement* (*) (CLIElement*, CLIElement*)) & FormOptArg::create);

inline CLIElement* FormOptArg::create(Option* opt, Argument* arg) {
	return new FormOptArg(opt, arg);
}

inline FormOptArg::FormOptArg(Option* opt, Argument* arg) :
opt(opt), arg(arg)
{ this->setName("formOptArg"); }

inline Option* FormOptArg::getOption() { return opt; }

inline Argument* FormOptArg::getArgument() { return arg; }

inline void FormOptArg::setArgument(Argument* arg) { if (arg) this->arg = arg; }