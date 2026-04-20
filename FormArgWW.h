#pragma once
#include "FormArg.h";
#include "WWParams.h";
#include "ParamsInterfaces.h";

class FormArgWW : public FormArg, public IWW {

public:

	// Creates FormArgWW object using given argument, what and with parameters.
	static CLIElement* create(Argument*, std::string, std::string);

	// Returns what and with format parameters.
	virtual WWParams* getWWParams() override;

protected:

	FormArgWW(Argument*, std::string what, std::string with);

private:

	WWParams* ww;

	static bool registered;
};

inline bool FormArgWW::registered = 
Creator::Register("formArgWW", (CLIElement* (*) (CLIElement*, std::string, std::string)) & FormArgWW::create);

inline CLIElement* FormArgWW::create(Argument* arg, std::string what, std::string with) {
	return new FormArgWW(arg, what, with);
}

inline FormArgWW::FormArgWW(Argument* arg, std::string what, std::string with) : 
	FormArg(arg), ww(new WWParams(what, with)) {
	this->setName("formArgWW");
}

inline WWParams* FormArgWW::getWWParams() { return ww; }

