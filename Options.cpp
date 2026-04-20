#include <stdexcept>
#include "OptionW.h"
#include "OptionC.h"
#include "OptionN.h"

// Option W
void OptionW::process() {
	count = 0;
	bool word = false;
	for (char ch : text) {
		if (std::isspace(ch)) {
			if (word)
				count++;
			word = false;
		}
		else {
			word = true;
		}
	}
	if (word) count++;
}

// Option C

void OptionC::process() {
	count = 0;
	for (char ch : text) {
		count++;
	}
}

// Option N

void OptionN::setAddText(std::string text) {
	try {
		this->count = std::stoi(text);
		if (count > 99999 && count >= 0)
			throw
			std::invalid_argument("Error: number of lines to be passed is too big. Maximal possible number is 99.999.");
	}
	catch (...) {
		throw
			std::invalid_argument("Error: Wrong input of integer.");
	}
}