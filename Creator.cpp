#include <stdexcept>
#include "Creator.h"
#include "Command.h"
#include "Format.h"
#include "ArgTextVar.h"
#include "Option.h"
#include "OptionN.h"
#include "Filename.h"
#include "Redirection.h"

bool Creator::myLess(const std::string& sl, const std::string& sr) {
	if (maxErrInc < errPosInc) maxErrInc = errPosInc;
	errPosInc = 0;
	for (int i = 0; i < sl.size() + 1; i++) {
		if (sr[i] == '\0') {
			errPosInc = i;
			return false; // equal or sr shorter
		}
		else if (sl[i] != '\0') {
			errPosInc = i;
			if (sl[i] < sr[i]) {
				return true;
			}
			else if (sl[i] > sr[i]) {
				return false;
			}
		}
	}
	errPosInc = sl.size();
	return true; // sl shorter
}

std::vector<std::string> Creator::splitString(std::string str, std::vector<int>& positions) {
	if (str.size() == 0) return {};
	std::vector<std::string> words = {};
	int start = -1, end = -1;
	char sep1 = '\"';
	bool text = false;
	for (int i = 0; i < str.size() + 1; i += 1) {
		if (start == -1 && !std::isspace(str[i]) && str[i] != '\0') {
			start = i;
			if (str[i] == sep1 && !text) text = true;
		}
		else if (start != -1 && text && str[i] == sep1)
			text = false;
		else if (end == -1 && start != -1 && ((std::isspace(str[i]) && !text) || str[i] == '\0')) {
			end = i;
		}
		if (start != -1 && end != -1) {
			words.push_back(str.substr(start, end - start));
			positions.push_back(start);
			start = end = -1;
		}
	}
	return words;
}

createFuncT Creator::findInMap(std::map<std::string, createFuncT, MyCompare> map, const std::string& key) {
	maxErrInc = errPosInc = 0;
	auto val = map.find(key);
	if (maxErrInc < errPosInc) maxErrInc = errPosInc;
	if (val == map.end()) 
		throw std::out_of_range(cmdLine + '\n' + std::string(errPos + maxErrInc, ' ') + '^');
	return val->second;
}

#pragma region create functions
CLIElement* Creator::createElement(std::string elName) {
	createFuncT result = findInMap(elementsMap(), elName);
	return std::get<CLIElement * (*)()>(result)();
}

CLIElement* Creator::createElement(std::string elName, bool optional) {
	createFuncT result = findInMap(elementsMap(), elName);
	return std::get<CLIElement * (*)(bool)>(result)(optional);
}

CLIElement* Creator::createElement(std::string elName, std::string text) {
	createFuncT result = findInMap(elementsMap(), elName);
	return std::get<CLIElement * (*)(std::string)>(result)(text);
}

CLIElement* Creator::createElement(std::string elName, CLIElement* cli) {
	createFuncT result = findInMap(elementsMap(), elName);
	return std::get<CLIElement * (*)(CLIElement*)>(result)(cli);
}

CLIElement* Creator::createElement(std::string elName, CLIElement* cli1, CLIElement* cli2) {
	createFuncT result = findInMap(elementsMap(), elName);
	return std::get<CLIElement * (*)(CLIElement*, CLIElement*)>(result)(cli1, cli2);
}
CLIElement* Creator::createElement(std::string elName, CLIElement* cli, std::string what, std::string with) {
	createFuncT result = findInMap(elementsMap(), elName);
	return std::get<CLIElement * (*)(CLIElement*, std::string, std::string)>(result)(cli, what, with);
}

CLIElement* Creator::createElement(std::string elName, std::string what, std::string with) {
	createFuncT result = findInMap(elementsMap(), elName);
	return std::get<CLIElement * (*)(std::string, std::string)>(result)(what, with);
}
#pragma endregion

#pragma region form elements

Format* Creator::takeFormat(Option* opt, Argument* arg) {
	if (!opt && !arg)
		return dynamic_cast<Format*>(createElement("formEmpty"));
	else if (!opt && arg)
		return dynamic_cast<Format*>(createElement("formArg", arg));
	else if (opt && !arg)
		return dynamic_cast<Format*>(createElement("formOpt", opt));
	else if (opt && arg)
		return dynamic_cast<Format*>(createElement("formOptArg", opt, arg));
	return nullptr;
}

Format* Creator::takeFormat(Option* opt, Argument* arg, std::string& s1, std::string& s2) {
	if (!opt && !arg)
		return dynamic_cast<Format*>(createElement("formEmptyWW", s1, s2));
	if (!opt && arg)
		return dynamic_cast<Format*>(createElement("formArgWW", arg, s1, s2));
	return nullptr;
}

Argument* Creator::takeArgument(std::string text) {
	try {
		if (text[0] == '"') {
			errPos += text.size();
			return dynamic_cast<ArgTextVar*>(createElement("argTextVar", text));
		}
		else {
			return dynamic_cast<Filename*>(createElement("filename", text));
		}
	}
	catch (std::invalid_argument& e) {
		std::throw_with_nested(std::invalid_argument(cmdLine + '\n' + std::string(errPos, ' ') + '^'));
	}
	catch (...) {
		throw;
	}
}

Option* Creator::takeOption(std::string opt) {
	try {
		if (opt.substr(0, 2) != "-n")
			return dynamic_cast<Option*>(createElement(opt));
		else {
			OptionN* optObj = dynamic_cast<OptionN*>(createElement(opt.substr(0, 2)));
			optObj->setAddText(opt.substr(2, opt.size() - 2));
			return optObj;
		}
	}
	catch (std::out_of_range& rangeE) {
		std::throw_with_nested(std::out_of_range("Error: unknown option: " + opt));
	}
	catch (...) {
		throw;
	}
}

Filename* Creator::takeFilename(std::string text) {
	try {
		return dynamic_cast<Filename*>(createElement("filename", text));
	}
	catch (...) {
		throw;
	}
}

Format* Creator::createFormatFS(const std::vector<int>& wordPositions, std::span<std::string> words) {
	Format* frm = nullptr;
	Option* opt = nullptr;
	Argument* arg = nullptr;

	if (words[0] != "tr") {
		if (words.size() == 2) {
			errPos = wordPositions[1];
			if (words[1][0] == '-')
				opt = takeOption(words[1]);
			else
				arg = takeArgument(words[1]);
		}
		else if (words.size() == 3) {
			errPos = wordPositions[1];
			opt = takeOption(words[1]);
			errPos = wordPositions[2];
			arg = takeArgument(words[2]);
		}
		frm = takeFormat(opt, arg);
	}
	else {
		std::string s1 = ""; // what
		std::string s2 = ""; // with
		if (words.size() == 2) {
			s1 = words[1];
		}
		else if (words.size() == 3) {
			if (words[1][0] == '"') {
				// assumption: first given string is what par, a second - with par;
				// therefor argument is expected to be given via default input - console;
				s1 = words[1];
				s2 = words[2];
			}
			else {
				// assumption: first given string is filename, and a second - what par;
				arg = takeArgument(words[1]);
				s1 = words[2];
			}
		}
		else if (words.size() == 4) {
			arg = takeArgument(words[1]);
			s1 = words[2];
			s2 = words[3];
		}
		frm = takeFormat(opt, arg, s1, s2);
	}
	if (!frm)
		throw std::invalid_argument("Error: wrong format input for this command.");
	return frm;
}

#pragma endregion

Command* Creator::takeCommand(const std::string& cmdLine) {
	std::vector<int> wordPositions = {};
	std::vector<std::string> words = splitString(cmdLine, wordPositions);
	errPos = errPosInc = 0;
	this->cmdLine = cmdLine;
	if (words.size() < 1)
		throw std::exception("Error: invalid command format.");
	Redirection* red = new Redirection(&words);
	int firstOp = red->getFirstOperatorPos();
	
	try {
		errPos = wordPositions[0];
		findInMap(elementsMap(), words[0]);
	}
	catch (std::out_of_range& rangeE) {
		std::throw_with_nested(std::out_of_range("Error: unknown command: " + words[0]));
	}
	if (firstOp == -1)
		firstOp = words.size();
	Format* frm = createFormatFS(wordPositions, std::span<std::string>(words).subspan(0, firstOp));
	errPos = wordPositions[0];
	Command* cmd = dynamic_cast<Command*>(createElement(words[0], dynamic_cast<CLIElement*>(frm)));
	if (!cmd)
		throw std::invalid_argument("Error: unkown command building error.");
	red->redirect(*cmd);
	return cmd;
}