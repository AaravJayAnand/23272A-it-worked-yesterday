#pragma once
#include "main.h"

int current_routine = 0;

struct routine {
	int index = 0;
	std::string name;
	std::function<void()> routine;
};


std::vector<routine> routines = {
	routine{0, "left side auto", left_auto},
	routine{1, "right side auto", right_auto}
};

void switch_auto() {
	current_routine ++;
	current_routine = current_routine % routines.size();
}
