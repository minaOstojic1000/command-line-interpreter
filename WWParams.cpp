#include "WWParams.h"

WWParams::WWParams(std::string what, std::string with) {
	if (checkIfValidWhat(what))
		this->what = what.substr(1, what.size() - 2);
	else
		throw
		std::invalid_argument("Error: invalid format for parameter 'what'. It must begin and end with \".");
	if (checkIfValidWith(with))
		with.size() >= 2 ? this->with = with.substr(1, with.size() - 2) : this->with = "";
	else
		throw
		std::invalid_argument("Error: invalid format for parameter 'with'. It must begin and end with \".");
}

bool WWParams::checkIfValidWhat(const std::string& text) {
	if (text.size() >= 2 &&
		(text[0] == '\"' && text[text.size() - 1] == '\"'))
		return true;
	return false;
}

bool WWParams::checkIfValidWith(const std::string& text) {
	if (text.size() == 0) return true;
	if (text.size() >= 2 &&
		(text[0] == '\"' && text[text.size() - 1] == '\"'))
		return true;
	return false;
}