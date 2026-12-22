#pragma once

#include <queue>

#include <RobotComponent.h>
#include <RobotCommands.h>

class SystemHealthManager {
    private:
        RobotComponent& scanner;

        std::vector<Error> errors;
        std::queue<RobotCommands> healthSystemCommands;

        void checkAllComponents();

        bool errorAlreadyExists(const Error&);
        void addError(const Error&);

        void takeComponentErrors(RobotComponent&);
        void takeAllErrors();

        RobotCommands errorToCommand(const Error&);
        void processErrors();

    public:
        SystemHealthManager(RobotComponent&);

};