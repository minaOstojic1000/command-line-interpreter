#include <sstream>
#include "Batch.h"
#include "FormEmpty.h"
#include "FormArg.h"
#include "ArgFile.h"
#include "Data.h"
#include "FileWriter.h"

Batch::Batch(IInputStream* inputStr, IOutputStream* outputStr) :
	Command(dynamic_cast<Format*>(FormEmpty::create()), inputStr, outputStr){
	this->setName("batch");
}

Batch::Batch(FormArg* frm, IOutputStream* outputStr) :
	Command(frm, outputStr) {
	this->setName("batch");
}

CLIElement* Batch::create(Format* frm) {
	if (!frm) throw std::runtime_error("MyError: batch - format is null.");
	FormArg* frmA = dynamic_cast<FormArg*>(frm);
	if (!frmA) {
		FormEmpty* frmE = dynamic_cast<FormEmpty*>(frm);
		if (!frmE)
			throw
			std::invalid_argument("Error: invalid format for command \'batch\'. Valid format: batch [argument]");
		else return new Batch();
	}
	else if (Filename* fn = dynamic_cast<Filename*>(frmA->getArgument())) {
		try {
			frmA->setArgument(new ArgFile(fn));
			return new Batch(frmA);
		}
		catch (...) { throw; }
	}
	else
		return new Batch(frmA);
}

void Batch::process() {
	if (!getInputStream()) return;
	std::vector<std::string> lines = loadCommands();
	Creator* creator = new Creator();
	for (std::string& cmdLine : lines) {
		try {
			// converting input strings to command objects
			Command* batchCmd = creator->takeCommand(cmdLine);
			if (!batchCmd)
				continue;
			batchCmd->process();
			IOutputStream* os = batchCmd->getOutputStream();
			if (Console* cos = dynamic_cast<Console*>(os))
				cos->putChar('\n');

		}
		catch (std::exception& e) {
			setResult(new Data(std::string(e.what()) + '\n'));
			getOutputStream()->acceptResult(getResult());
		}
	}
}

std::vector<std::string> Batch::loadCommands() {
	// loading batch of command lines
	acceptInput();
	std::stringstream ss(getInputData()->getDataAsString());
	std::vector<std::string> lines;
	std::string line;

	while (getline(ss, line, '\n')) {
		lines.push_back(line);
	}
	return lines;
}
