#pragma once
#include "Command.h"

class FormArg;

class Touch : public Command {

public:

	// Checks if given format is compatible with touch command. If so, creates an object of type Touch;
	// otherwise - throws an exception.
	static CLIElement* create(Format*);

	// Creates a file with the specified name and empty content in the current directory. 
	// If the file already exists, it outputs an error message and has no other effect.
	virtual void process() override;

protected:

	Touch(FormArg*);

private:
	
	// Registers class via dynamic initialization in Creator's map(name + pointer to create function).
	static bool registered;
};

inline bool Touch::registered = Creator::Register("touch", (CLIElement * (*) (CLIElement*)) & Touch::create);
