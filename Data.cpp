#include <format>
#include "Data.h"

std::string Data::getDataAsString() {
	if (int* p_int = std::get_if<int>(&data)) {
		return std::to_string(*p_int);
	}
	else if (std::string* p_string = std::get_if<std::string>(&data)) {
		return *p_string;
	}
	else if (auto p_dayTime = std::get_if<std::chrono::hh_mm_ss<std::chrono::seconds>>(&data)) {
		return std::string(std::format("{0:02}", p_dayTime->hours().count()) + ':'
			+ std::format("{0:02}", p_dayTime->minutes().count()) + ':'
			+ std::format("{0:02}", p_dayTime->seconds().count()));
	}
	else if (auto* p_date = std::get_if<std::chrono::year_month_day>(&data)) {
		return std::string(std::format("{0:02}", static_cast<unsigned>(p_date->day())) + "."
			+ std::format("{0:02}", static_cast<unsigned>(p_date->month())) + "."
			+ std::string(static_cast<int>(p_date->year()) + "."));
	}
	return "";
}

void Data::printData(std::ostream& output) {
	if (!output) return;
	if (int* p_int = std::get_if<int>(&data)) {
		output << *p_int;
	}
	else if (std::string* p_string = std::get_if<std::string>(&data)) {
		output << *p_string;
	}
	else if (auto p_dayTime = std::get_if<std::chrono::hh_mm_ss<std::chrono::seconds>>(&data)) {
		output << std::format("{0:02}", p_dayTime->hours().count()) << ':'
			<< std::format("{0:02}", p_dayTime->minutes().count()) << ':'
			<< std::format("{0:02}", p_dayTime->seconds().count());
	}
	else if (auto* p_date = std::get_if<std::chrono::year_month_day>(&data)) {
		output << std::format("{0:02}", static_cast<unsigned>(p_date->day())) << "."
			<< std::format("{0:02}", static_cast<unsigned>(p_date->month())) << "."
			<< static_cast<int>(p_date->year()) << ".";
	}
}