#include <stdexcept>
#include <fstream>
#include "Touch.h"
#include "FormArg.h"
#include "Filename.h"

Touch::Touch(FormArg* frm) :
Command(frm, nullptr, nullptr) {
	this->setName("touch");
}

CLIElement* Touch::create(Format* frm) {
	if (!frm) throw std::runtime_error("MyError: touch - format is null.");
	FormArg* frmA = dynamic_cast<FormArg*>(frm);
	if (!frmA)
		throw
		std::invalid_argument("Error: invalid format for command \'touch\'. Valid format: touch filename");
	else {
		Filename* fn = dynamic_cast<Filename*>(frm->getArgument());
		if (fn && fn->alreadyExists())
			throw
				std::invalid_argument(std::format("Error: file \'{}\' already exists.", fn->getArgText()));
		else if (!fn)
			throw
				std::invalid_argument("Error: invalid filename for command \'touch\'.");
		else return new Touch(frmA);
	}
}

void Touch::process() {
	FormArg* frmA = dynamic_cast<FormArg*>(getFormat());
	std::ofstream myFileStream(frmA->getArgument()->getArgText());
	if (!myFileStream) throw;
	myFileStream.close();
}