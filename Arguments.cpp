#include "ArgFile.h"
#include "ArgTextVar.h"
#include "Data.h"

void ArgFile::openFile() { if (fileReader) fileReader->openFile(); }

void ArgFile::closeFile() { if (fileReader) fileReader->closeFile(); }

std::string ArgFile::readLine() {
	if (fileReader) return fileReader->readLine();
	else return "";
}

Data* ArgFile::getInput() {
	if (fileReader) fileReader->getInput();
	else return nullptr;
}

Data* ArgTextVar::getInput() {
	return new Data(this->getArgText());
}