#pragma once
#include "Command.h"

class FormArg;

class CLI;

class Prompt : public Command {

public:

	// Checks if given format is compatible with prompt command. If so, creates an object of type Prompt;
	// otherwise - throws an exception.
	static CLIElement* create(Format*);

	virtual void process() override;

	// Changes prompt character in CLI to one given in argument.
	void setPromptChar(CLI*);

protected:

	Prompt(FormArg*);

private:

	// Registers class via dynamic initialization in Creator's map(name + pointer to create function).
	static bool registered;
};

inline bool Prompt::registered = Creator::Register("prompt", (CLIElement * (*) (CLIElement*)) & Prompt::create);