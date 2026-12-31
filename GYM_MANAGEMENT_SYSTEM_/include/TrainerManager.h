#ifndef TRAINER_MANAGER_H
#define TRAINER_MANAGER_H

class TrainerManager {
   public:
    void addTrainer();
    void viewTrainers() const;
    void searchTrainer() const;
    void deleteTrainer();
    void viewDeletedTrainers() const;
    void updateTrainer();
};

#endif