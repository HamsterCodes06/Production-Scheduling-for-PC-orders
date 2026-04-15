#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;

#include "Constant.h"


int main() {

    Schedule schedule;
    schedule.OrderInput();
    schedule.ScheduleReport();

    return 0;
}