#include <string>
#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    int convertToDays(string date) {
        vector<int> daysInMonth = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        int month = stoi(date.substr(0, 2));
        int day = stoi(date.substr(3, 2));
        
        int totalDays = 0;
        for (int m = 1; m < month; ++m) {
            totalDays += daysInMonth[m];
        }
        totalDays += day;
        
        return totalDays;
    }

    int countDaysTogether(string arriveAlice, string leaveAlice, string arriveBob, string leaveBob) {
        int aliceArrival = convertToDays(arriveAlice);
        int aliceLeaving = convertToDays(leaveAlice);
        int bobArrival = convertToDays(arriveBob);
        int bobLeaving = convertToDays(leaveBob);
        
        int startDay = max(aliceArrival, bobArrival);
        int endDay = min(aliceLeaving, bobLeaving);
        
        return max(0, endDay - startDay + 1);
    }
};
