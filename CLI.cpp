#include <stdexcept>
#include <sstream>
#include <format>
#include "CLI.h"
#include "Command.h"
#include "Console.h"
#include "Pipe.h"

std::vector<std::string> CLI::splitStringByPipe(std::string str) {
	if (str.size() == 0) return {};
	std::vector<std::string> words = {};
	int start = -1, end = -1;
	char sep1 = '\"';
	bool text = false;
	for (int i = 0; i < str.size() + 1; i += 1) {
		if (str[i] == sep1) {
			text = !text;
		}
		if (start == -1 && (str[i] != '|') && str[i] != '\0') {
			start = i;
		}

		else if (end == -1 && start != -1 && (((str[i] == '|') && !text) || str[i] == '\0')) {
			end = i;
		}
		if (start != -1 && end != -1) {
			words.push_back(str.substr(start, end - start));
			start = end = -1;
		}
	}
	return words;
}

std::vector<Command*> CLI::createCommands() {
	std::string commandS;
	Command* currCmd = nullptr, * prevCmd = nullptr;
	std::vector<Command*> cmds = {};
	creator = new Creator();
	std::vector<std::string> words = splitStringByPipe(cmdLine);
	for (std::string commandS : words) {
		currCmd = creator->takeCommand(commandS);
		if (!currCmd) {
			throw;
		};
		if (prevCmd) {
			IInputStream* checkIS = currCmd->getInputStream();
			if (checkIS && !dynamic_cast<Console*>(currCmd->getInputStream()))
				throw std::logic_error
				(std::format("Error: input stream of piped command '{0}' is ambiguous.", currCmd->getName()));
			IOutputStream* checkOS = prevCmd->getOutputStream();
			if (checkOS && !dynamic_cast<Console*>(prevCmd->getOutputStream()))
				throw std::logic_error
				(std::format("Error: output stream of piped command '{0}' is ambiguous.", prevCmd->getName()));
			*prevCmd | *currCmd;
		}
		cmds.push_back(currCmd);
		prevCmd = currCmd;
	}
	return cmds;
} 

void CLI::simulate() {
	Console* console = Console::Instance();
	bool stop = false;
	while (!stop)
	{
		try {
			console->putChar(this->promptChar); // print prompt char
			console->putChar(' ');
			cmdLine = console->readLine();
			if (console->endOfStream()) { stop = true; continue; } // when to stop
			if (cmdLine.size() > sizeBound) {
				cmdLine = cmdLine.substr(0, sizeBound);
			};
			std::vector<Command*> simCmds = createCommands();
			for (Command* simCmd : simCmds) {
				simCmd->process();
				delete simCmd;
			}
			console->putChar('\n');
		}
		catch(std::exception& e) {
			console->writeLine(e.what());
			console->putChar('\n');
			try {
				std::rethrow_if_nested(e); // throws nested exception if there is one;
			}
			catch (std::exception& ne) {
				console->writeLine(ne.what());
				console->putChar('\n');
			}
		}
	}
}