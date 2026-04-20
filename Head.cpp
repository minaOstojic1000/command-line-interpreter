#include <vector>
#include "Head.h"
#include "FormOpt.h"
#include "FormOptArg.h"
#include "OptionN.h"
#include "ArgFile.h"
#include "Data.h"

Head::Head(FormOpt* frm, IInputStream* inputStr, IOutputStream* outputStr) :
	Command(frm, inputStr, outputStr) {
	this->setName("head");
}

Head::Head(FormOptArg* frm, IOutputStream* outputStr) :
	Command(frm, outputStr) {
	this->setName("head");
}

CLIElement* Head::create(Format* frm) {
	if (!frm) throw std::runtime_error("MyError: head - format is null.");
	FormOptArg* frmOA = dynamic_cast<FormOptArg*>(frm);
	if (!frmOA) {
		FormOpt* frmO = dynamic_cast<FormOpt*>(frm);
		if (!frmO)
			throw
			std::invalid_argument("Error: invalid format for command \'head\'. Valid format: head -ncount [argument]");
		else if (!dynamic_cast<OptionN*>(frmO->getOption()))
			throw
			std::invalid_argument("Error: invalid option for command \'head\'. Valid options: -ncount.");
		else
			return new Head(frmO);
	}
	else if (Filename* fn = dynamic_cast<Filename*>(frmOA->getArgument())) {
		try {
			frmOA->setArgument(new ArgFile(fn));
			return new Head(frmOA);
		}
		catch (...) { throw; }
	}
	else if (!dynamic_cast<OptionN*>(frmOA->getOption()))
		throw
		std::invalid_argument("Error: invalid option for command \'head\'. Valid options: -ncount.");

	else return new Head(frmOA);
}

void Head::process() {
	OptionN* opt = dynamic_cast<OptionN*>(getFormat()->getOption());
	acceptInput();

	// Using str in a string stream
	std::stringstream ss(getInputData()->getDataAsString());
	std::vector<std::string> lines;
	std::string line;
	while (getline(ss, line, '\n')) {
		lines.push_back(line);
	}
	std::string res = "";
	for (int i = 0; i < opt->getCount() && i < lines.size(); i++) {
		if (i == opt->getCount() - 1 || i == lines.size() - 1) res += lines[i];
		else res += lines[i] + '\n';
	}
	setResult(new Data(res));
	sendResult();
}