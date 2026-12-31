#ifndef MEMBER_MANAGER_H
#define MEMBER_MANAGER_H

class MemberManager {
   public:
    // phase 1
    void addMember();
    void viewMembers() const;
    // phase 2
    void searchMember() const;
    // phase 3
    void deleteMember();
    void viewDeletedMembers() const;
    void updateMember();
};

#endif
