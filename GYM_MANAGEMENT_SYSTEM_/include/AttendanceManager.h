
#ifndef ATTENDANCE_MANAGER_H
#define ATTENDANCE_MANAGER_H

class AttendanceManager {
   public:
    void markAttendance();
    void viewAllAttendance() const;
    void searchAttendanceByMemberID() const;
    void viewAttendanceByDate() const;
    void viewMemberAttendanceHistory() const;
    void attendanceSummary() const;
};

#endif