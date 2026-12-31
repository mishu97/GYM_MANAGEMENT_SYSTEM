#ifndef ATTENDANCE_H
#define ATTENDANCE_H

#include <string>
using namespace std;

class Attendance {
   private:
    string attendanceID;
    string memberID;
    string date;
    string checkInTime;
    string status;

   public:
    Attendance();

    Attendance(string attendanceID, string memberID, string date, string checkInTime,
               string status);

    string getAttendanceID() const;
    string getMemberID() const;
    string getDate() const;
    string getCheckInTime() const;
    string getStatus() const;

    string toFileString() const;
};

#endif