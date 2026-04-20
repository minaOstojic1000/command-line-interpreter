#include <chrono>
#include "Time.h"
#include "FormEmpty.h"
#include "Data.h"

Time::Time(IOutputStream* outputStr) :
	Command(dynamic_cast<Format*>(FormEmpty::create()), outputStr) {
	this->setName("time");
}

CLIElement* Time::create(Format* frm) {
	if (!frm) throw std::runtime_error("MyError: time - format is null.");
	if (!dynamic_cast<FormEmpty*>(frm))
		throw
		std::invalid_argument("Error: invalid format for command \'time\'. Valid format: time");
	else
		return new Time();
}

void Time::process() {
	std::chrono::time_point utcNow = std::chrono::system_clock::now();
	std::chrono::time_point localNow = std::chrono::current_zone()->to_local(utcNow);
	auto today = floor<std::chrono::days>(localNow);
	std::chrono::duration duration = duration_cast<std::chrono::seconds>(localNow - today);
	std::chrono::hh_mm_ss timeD(duration);
	setResult(new Data(timeD));
	getOutputStream()->acceptResult(getResult());
}