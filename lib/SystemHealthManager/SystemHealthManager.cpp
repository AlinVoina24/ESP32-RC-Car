#include <SystemHealthManager.h>

SystemHealthManager::SystemHealthManager(RobotComponent& scannerRef):
    scanner(scannerRef)
{
}

void SystemHealthManager::checkAllComponents() {
    this->scanner.checkComponent();
}

bool SystemHealthManager::errorAlreadyExists(const Error& err) {
    for (const auto& i : this->errors) {
        if (i.type == err.type && i.source == err.source) {
            return true;
        }
    }

    return false;
}

void SystemHealthManager::addError(const Error& err) {
    if (!this->errorAlreadyExists(err)) {
        this->errors.push_back(err);
    }
}

void SystemHealthManager::takeComponentErrors(RobotComponent& component) {
    std::vector<Error> componentErrors = component.takeErrors();

    for (const auto& compErr : componentErrors) {
        this->addError(compErr);
    }
    
}

void SystemHealthManager::takeAllErrors() {
    this->takeComponentErrors(this->scanner);
}

RobotCommands SystemHealthManager::errorToCommand(const Error& err) {
    RobotCommands command{};
    command.source = CommandSource::SYSTEM_HEALTH_MANAGER;
    command.scope = CommandScope::BOTH;
    command.type = CommandType::NONE;

    switch(err.source) {
        case ErrorSource::SCANNER_TOF_SENSOR: {
            switch (err.type) {
                case ErrorType::NO_I2C_CONNECTION_TOF_SENSOR:
                    
                    break;
                
                case ErrorType::NOT_RESPONDING:

                    break;
                
                default:
                    break;
                }

                break;
        }
        case ErrorSource::SCANNER: {
            switch (err.type) {        
                default:
                    break;
            }

            break;
        }

        case ErrorSource::ENVIRONMENTAL_MEASURE_STATION: {
            switch (err.type) {        
                default:
                    break;
            }

            break;
        }
        
        default:
            break;
    }

    return command;
}

void SystemHealthManager::processErrors() {
    
}