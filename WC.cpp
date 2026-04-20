#include "WC.h"
#include "FormOpt.h"
#include "FormOptArg.h"
#include "OptionC.h"
#include "OptionW.h"
#include "ArgFile.h"
#include "Data.h"

WC::WC(FormOpt* frm, IInputStream* inputStr, IOutputStream* outputStr) :
Command(frm, inputStr, outputStr) {
	this->setName("wc");
}

WC::WC(FormOptArg* frm, IOutputStream* outputStr) :
Command(frm, outputStr) {
	this->setName("wc");
}

CLIElement* WC::create(Format* frm) {
	if (!frm) throw std::runtime_error("MyError: wc - format is null.");
	FormOptArg* frmOA = dynamic_cast<FormOptArg*>(frm);
	if (!frmOA) {
		FormOpt* frmO = dynamic_cast<FormOpt*>(frm);
		if (!frmO)
			throw
			std::invalid_argument("Error: invalid format for command \'wc\'. Valid format: wc -opt [argument]");
		else if (!dynamic_cast<OptionC*>(frmO->getOption()) && !dynamic_cast<OptionW*>(frmO->getOption()))
			throw
			std::invalid_argument("Error: invalid option for command \'wc\'. Valid options: -w, -c.");
		else
			return new WC(frmO);
	}
	else if (Filename* fn = dynamic_cast<Filename*>(frmOA->getArgument())) {
		try {
			frmOA->setArgument(new ArgFile(fn));
			return new WC(frmOA);
		}
		catch (...) { throw; }
	}
	else if (!dynamic_cast<OptionC*>(frmOA->getOption()) && !dynamic_cast<OptionW*>(frmOA->getOption()))
		throw
		std::invalid_argument("Error: invalid option for command \'wc\'. Valid options: -w, -c.");
	else return new WC(frmOA);
}

void WC::process() {
	acceptInput();
	Option* opt = getFormat()->getOption();
	opt->setText(getInputData()->getDataAsString());
	opt->process();
	setResult(new Data(opt->getCount()));
	sendResult();
}