
#include "Attendance.h"

Attendance::Attendance() {
    attendanceID = "";
    memberID = "";
    date = "";
    checkInTime = "";
    status = "";
}

Attendance::Attendance(string attendanceID, string memberID, string date, string checkInTime,
                       string status) {
    this->attendanceID = attendanceID;
    this->memberID = memberID;
    this->date = date;
    this->checkInTime = checkInTime;
    this->status = status;
}

string Attendance::getAttendanceID() const {
    return attendanceID;
}

string Attendance::getMemberID() const {
    return memberID;
}

string Attendance::getDate() const {
    return date;
}

string Attendance::getCheckInTime() const {
    return checkInTime;
}

string Attendance::getStatus() const {
    return status;
}

string Attendance::toFileString() const {
    return attendanceID + "|" + memberID + "|" + date + "|" + checkInTime + "|" + status;
}
