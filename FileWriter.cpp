#include <filesystem>
#include "FileWriter.h"
#include "Data.h"

FileWriter::FileWriter(std::string fileName, std::ios_base::openmode mode) : 
	fileName(fileName), mode(mode) {
	outputStream = std::ofstream(fileName, mode);
	if (!outputStream) throw std::invalid_argument("Error: file not found.");
}

void FileWriter::openFile() {
	try {
		outputStream.close();
		outputStream.open(fileName, mode);
	}
	catch (std::filesystem::filesystem_error& fileE) {
		throw fileE;
	}
	catch (...) {
		throw std::exception("Unknown file system error.");
	}
}

void FileWriter::writeLine(std::string line) {
	if (!outputStream.is_open()) {
		openFile();
	}
	outputStream << line;
	closeFile();
}

void FileWriter::putChar(char ch) {
	if (!outputStream.is_open()) {
		openFile();
	}
	outputStream.put(ch);
	closeFile();
}

void FileWriter::acceptResult(Data* result) {
	openFile();
	result->printData(outputStream);
	closeFile();
}

void FileWriter::closeFile() {
	try {
		outputStream.close();
	}
	catch (std::filesystem::filesystem_error& fileE) {
		throw fileE;
	}
	catch (...) {
		throw std::exception("Unknown file system error.");
	}
}

FileWriter::~FileWriter() {
	try {
		outputStream.close();
	}
	catch (std::filesystem::filesystem_error& fileE) {
		throw fileE;
	}
	catch (...) {
		throw std::exception("Unknown file system error.");
	}
}