#include <stdexcept>
#include "Prompt.h"
#include "FormArg.h"
#include "CLI.h"
#include "ArgTextVar.h"

Prompt::Prompt(FormArg* frm) :
Command(frm, nullptr, nullptr) {
	this->setName("prompt");
}

CLIElement* Prompt::create(Format* frm) {
	if (!frm) throw std::runtime_error("MyError: prompt - format is null.");
	FormArg* frmA = dynamic_cast<FormArg*>(frm);
	if (!frmA)
		throw
		std::invalid_argument("Error: invalid format for command \'prompt\'. Valid format: prompt argument");
	else if (!dynamic_cast<ArgTextVar*>(frmA->getArgument()))
		throw
		std::invalid_argument("Error: invalid argument for command \'prompt\'. It must start and end with \".");
	else if ((frm->getArgument()->getArgText()).size() != 1)
		throw std::invalid_argument("Error: argument must be precisely one character.");
	else return new Prompt(frmA);
}

void Prompt::process() {
	this->setPromptChar(CLI::Instance());
}

void Prompt::setPromptChar(CLI* cli) {
	if (!cli) throw std::runtime_error("MyError: prompt - cli in func is null.");
	std::string text = getFormat()->getArgument()->getArgText();
	if (cli->getPromptChar() != text[0])
		cli->setPromptChar(text[0]);
}