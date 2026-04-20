#pragma once
#include "FormEmpty.h";
#include "WWParams.h";
#include "ParamsInterfaces.h";

class FormEmptyWW : public FormEmpty, public IWW {

public:
	// Creates FormEmptyWW object using what and with parameters.
	static CLIElement* create(std::string, std::string);

	// Returns what and with format parameters.
	virtual WWParams* getWWParams() override;

protected:

	FormEmptyWW(std::string what, std::string with);

private:

	WWParams* ww;

	static bool registered;
};

inline bool FormEmptyWW::registered =
Creator::Register("formEmptyWW", (CLIElement * (*) (std::string, std::string)) & FormEmptyWW::create);

inline CLIElement* FormEmptyWW::create(std::string what, std::string with) {
	return new FormEmptyWW(what, with);
}

inline FormEmptyWW::FormEmptyWW(std::string what, std::string with) :
	ww(new WWParams(what, with)) {
	this->setName("formEmptyWW");
}

inline WWParams* FormEmptyWW::getWWParams() { return ww; }
