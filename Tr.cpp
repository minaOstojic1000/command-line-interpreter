#include "Tr.h"
#include "FormEmptyWW.h"
#include "FormArgWW.h"
#include "ArgFile.h"
#include "Data.h"

Tr::Tr(FormEmptyWW* frm, IInputStream* inputStr, IOutputStream* outputStr) :
	Command(frm, inputStr, outputStr) {
	this->setName("tr");
}

Tr::Tr(FormArgWW* frm, IOutputStream* outputStr) :
	Command(frm, outputStr) {
	this->setName("tr");
}

CLIElement* Tr::create(Format* frm) {
	if (!frm) throw std::runtime_error("MyError: tr - format is null.");
	FormArgWW* frmA = dynamic_cast<FormArgWW*>(frm);
	if (!frmA) {
		FormEmptyWW* frmE = dynamic_cast<FormEmptyWW*>(frm);
		if (!frmE)
			throw
			std::invalid_argument("Error: invalid format for command \'tr\'. Valid format: tr [argument] what [with]");
		else return new Tr(frmE);
	}
	else if (Filename* fn = dynamic_cast<Filename*>(frmA->getArgument())) {
		try {
			frmA->setArgument(new ArgFile(fn));
			return new Tr(frmA);
		}
		catch (...) { throw; }
	}
	else
		return new Tr(frmA);
}

void Tr::process() {
	if (!getInputStream() || !getOutputStream()) return;
	acceptInput();
	std::string resultS = getInputData()->getDataAsString();
	IWW* wwFrm = dynamic_cast<IWW*>(getFormat());
	if (!wwFrm) throw std::runtime_error("MyError: ww parameters not good.");
	const std::string& what = wwFrm->getWWParams()->getWhat();
	const std::string& with = wwFrm->getWWParams()->getWith();
	size_t startP = resultS.find(what);
	while (what.compare(with) != 0 && startP != std::string::npos) {
		resultS.replace(startP, what.length(), with);
		startP = resultS.find(what);
	}
	setResult(new Data(resultS));
	sendResult();
}