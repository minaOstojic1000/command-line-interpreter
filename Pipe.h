#pragma once
#include "StreamInterfaces.h"

class Command;

void operator | (Command&, Command&);

class Pipe : public IInputStream, public IOutputStream {

public:
	
	// Creates a pipe-bond between first and second given format. 
	// Output stream of first command is being used as input stream of second command.
	// Realized via operator '|'.
	Pipe(Command*, Command*);
	
	// Returns first piped Command.
	Command* getFirstCommand();
	
	// Returns second piped command.
	Command* getSecondCommand();

	// Takes data given from first command's output as input for second command.
	virtual Data* getInput() override;

	// Returns true.
	virtual bool endOfStream() override;

	// Does nothing.
	virtual void clearErrorFlag() override;

	// Saves given data for second command's input.
	virtual void acceptResult(Data*) override;

private:

	Command* cmd1;
	
	Command* cmd2;

	Data* data = nullptr;
};

inline Pipe::Pipe(Command* cmd1, Command* cmd2) { this->cmd1 = cmd1; this->cmd2 = cmd2; }

inline Command* Pipe::getFirstCommand() { return cmd1; }

inline Command* Pipe::getSecondCommand() { return cmd2; }

inline bool Pipe::endOfStream() { return true; }

inline void Pipe::clearErrorFlag() {}

