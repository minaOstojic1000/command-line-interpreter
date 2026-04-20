#include <stdexcept>
#include <fstream>
#include "Rm.h"
#include "FormArg.h"
#include "Filename.h"

Rm::Rm(FormArg* frm) :
	Command(frm, nullptr, nullptr) {
	this->setName("rm");
}

CLIElement* Rm::create(Format* frm) {
	if (!frm) throw std::runtime_error("MyError: rm - format is null.");
	FormArg* frmA = dynamic_cast<FormArg*>(frm);
	if (!frmA)
		throw
		std::invalid_argument("Error: invalid format for command \'rm\'. Valid format: rm filename");
	else {
		Filename* fn = dynamic_cast<Filename*>(frm->getArgument());
		if (fn && !fn->alreadyExists())
			throw
			std::invalid_argument(std::format("Error: file \'{}\' already doesn't exist.", fn->getArgText()));
		else if (!fn)
			throw
			std::invalid_argument("Error: invalid filename for command \'rm\'.");
		else return new Rm(frmA);
	}
}

void Rm::process() {
	FormArg* frmA = dynamic_cast<FormArg*>(getFormat());
	std::fstream myFileStream(frmA->getArgument()->getArgText());
	if (myFileStream.is_open()) myFileStream.close();
	auto path = std::filesystem::path(frmA->getArgument()->getArgText());
	try {
		std::filesystem::remove(path);
	}
	catch (...) { throw; }
}