// Credit: Simple Timer is From Professor Joshua Fox
#pragma once
#include <chrono>
#include <string>
using std::string;
using highResClock = std::chrono::high_resolution_clock; 
using timePoint = highResClock::time_point;

class SimpleTimer {
	string message;
	timePoint start;
	timePoint end;
	std::chrono::duration<double> elapsed;
public:
	SimpleTimer(const char* msg);
	~SimpleTimer();
};