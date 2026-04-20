#pragma once
#include "Command.h"
#include "Console.h"

class Time : public Command {

public:

	// Checks if given format is compatible with time command. If so, creates an object of type Time;
	// otherwise - throws an exception.
	static CLIElement* create(Format*);

	// Sends local time in std::hh_mm_ss structure to its outputStream.
	virtual void process() override;

protected:

	Time(IOutputStream* outputStr = Console::Instance());

private:

	// Registers class via dynamic initialization in Creator's map(name + pointer to create function).
	static bool registered;
};

inline bool Time::registered = Creator::Register("time", (CLIElement * (*) (CLIElement*)) & Time::create);