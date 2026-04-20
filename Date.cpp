#include <chrono>
#include "Date.h"
#include "FormEmpty.h"
#include "Data.h"

Date::Date(IOutputStream* outputStr) :
	Command(dynamic_cast<Format*>(FormEmpty::create()), outputStr) {
	this->setName("date");
}

CLIElement* Date::create(Format* frm) {
	if (!frm) throw std::runtime_error("MyError: date - format is null.");
	if (!dynamic_cast<FormEmpty*>(frm))
		throw
		std::invalid_argument("Error: invalid format for command \'date\'. Valid format: date");
	else
		return new Date();
}

void Date::process() {
	std::chrono::time_point utcNow = std::chrono::system_clock::now();
	std::chrono::time_point localNow = std::chrono::current_zone()->to_local(utcNow);
	std::chrono::year_month_day ymd{ std::chrono::floor<std::chrono::days>(localNow) };
	setResult(new Data(ymd));
	getOutputStream()->acceptResult(getResult());
}