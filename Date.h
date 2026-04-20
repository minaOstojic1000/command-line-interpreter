#pragma once
#include "Command.h"
#include "Console.h"

class Date : public Command {

public:

	// Checks if given format is compatible with date command. If so, creates an object of type Date;
	// otherwise - throws an exception.
	static CLIElement* create(Format*);

	// Sends date as std::chrono::year_month_day to outputStream.
	virtual void process() override;

protected:

	Date(IOutputStream* outputStr = Console::Instance());

private:

	// Registers class via dynamic initialization in Creator's map(name + pointer to create function).
	static bool registered;
};

inline bool Date::registered = Creator::Register("date", (CLIElement * (*) (CLIElement*)) & Date::create);