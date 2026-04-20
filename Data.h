#pragma once

#include <variant>
#include <string>
#include <chrono>
#include <ostream>

using dataT = std::variant<std::string, int, std::chrono::hh_mm_ss<std::chrono::seconds>, std::chrono::year_month_day>;

class Data {
public:
	// Wrap class for data that is transfered from input to command via input stream and from command to output stream.
	// Manipulates with types listed in dataT variant, by printing and formatting them.

	Data(dataT data);

	dataT getData();

	std::string getDataAsString();

	void setData(dataT data);

	void printData(std::ostream &output);

private:

	dataT data;

	struct print;
};

inline Data::Data(dataT data) { this->data = data; }

inline dataT Data::getData() { return data; }

inline void Data::setData(dataT data) { this->data = data; }
