#include <stdexcept>
#include <fstream>
#include "Truncate.h"
#include "FormArg.h"
#include "Filename.h"

Truncate::Truncate(FormArg* frm) :
	Command(frm, nullptr, nullptr) {
	this->setName("truncate");
}

CLIElement* Truncate::create(Format* frm) {
	if (!frm) throw std::runtime_error("MyError: truncate - format is null.");
	FormArg* frmA = dynamic_cast<FormArg*>(frm);
	if (!frmA)
		throw
		std::invalid_argument("Error: invalid format for command \'truncate\'. Valid format: truncate filename");
	else {
		Filename* fn = dynamic_cast<Filename*>(frm->getArgument());
		if (fn && !fn->alreadyExists())
			throw
			std::invalid_argument(std::format("Error: file \'{}\' not found.", fn->getArgText()));
		else if (!fn)
			throw
			std::invalid_argument("Error: invalid filename for command \'truncate\'.");
		else return new Truncate(frmA);
	}
}

void Truncate::process() {
	FormArg* frmA = dynamic_cast<FormArg*>(getFormat());
	std::ofstream myFileStream(frmA->getArgument()->getArgText());
	if (myFileStream.is_open()) myFileStream.close();
	myFileStream = std::ofstream(frmA->getArgument()->getArgText(), std::ofstream::out | std::ofstream::trunc);
	myFileStream.close();
}