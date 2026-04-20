#include "Command.h"
#include "StreamInterfaces.h"
#include "ArgumentIS.h"
#include "Format.h"
#include "FileReader.h"
#include "FileWriter.h";

Command::Command(Format* frm) : cmdFormat(frm){
	ArgumentIS* is = dynamic_cast<ArgumentIS*>(frm->getArgument());
	if (dynamic_cast<IInputStream*>(frm->getArgument()))
		this->inputStr = dynamic_cast<IInputStream*>(frm->getArgument());
}

Command::Command(Format* frm, IOutputStream* outputStr) : Command(frm) {
	this->outputStr = outputStr;
}

Command::Command(Format* frm, IInputStream* inputStr, IOutputStream* outputStr) : 
	cmdFormat(frm), outputStr(outputStr) {
	if (frm->getArgument() && !inputStr)
		this->inputStr = dynamic_cast<IInputStream*>(frm->getArgument());
	else this->inputStr = inputStr;
}

void Command::sendResult() {
	if (outputStr) outputStr->acceptResult(result);
}

void Command::acceptInput() {
	if (this->inputStr) 
		this->inputData = inputStr->getInput();
}

void Command::operator < (std::string filename) {
	if (dynamic_cast<ArgumentIS*>(inputStr))
		throw std::exception("Error: command already has defined input stream by its argument.");
	inputStr = new FileReader(filename);
}

void Command::operator > (std::string filename) {
	outputStr = new FileWriter(filename, std::ios::out);
}

void Command::operator >> (std::string filename) {
	outputStr = new FileWriter(filename, std::ios::app);
}

