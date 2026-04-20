#include "Echo.h"
#include "FormEmpty.h"
#include "FormArg.h"
#include "ArgFile.h"

Echo::Echo(IInputStream* inputStr, IOutputStream* outputStr) : 
	Command(dynamic_cast<Format*>(FormEmpty::create()), inputStr, outputStr) {
	this->setName("echo");
}

Echo::Echo(FormArg* frm, IOutputStream* outputStr) :
	Command(frm, outputStr) {
	this->setName("echo");
}

CLIElement* Echo::create(Format* frm) {
	if (!frm) throw std::runtime_error("MyError: echo - format is null.");
	FormArg* frmA = dynamic_cast<FormArg*>(frm);
	if (!frmA) {
		FormEmpty* frmE = dynamic_cast<FormEmpty*>(frm);
		if (!frmE)
			throw
			std::invalid_argument("Error: invalid format for command \'echo\'. Valid format: echo [argument]");
		else return new Echo();
	}
	else if (Filename* fn = dynamic_cast<Filename*>(frmA->getArgument())) {
		try {
			frmA->setArgument(new ArgFile(fn));
			return new Echo(frmA);
		}
		catch (...) { throw; }
	}
	else 
		return new Echo(frmA);
}

void Echo::process() {
	if (!getInputStream() || !getOutputStream()) return;
	acceptInput();
	setResult(getInputData());
	sendResult();
}