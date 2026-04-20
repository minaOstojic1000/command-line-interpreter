#include "Pipe.h"
#include "Command.h"

void operator | (Command& cmd1, Command& cmd2) {
	Pipe* pipe = new Pipe(&cmd1, &cmd2);
	cmd1.setOutputStream(pipe);
	cmd2.setInputStream(pipe);
}

Data* Pipe::getInput() {
	return data;
}

void Pipe::acceptResult(Data* data) {
	this->data = data;
}
