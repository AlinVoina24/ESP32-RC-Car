#include <RobotComponent.h>

bool RobotComponent::errorAlreadyExists(const Error& err) {
    for (const auto& i : this->componentErrors) {
        if (i.type == err.type && i.source == err.source) {
            return true;
        }
    }

    return false;
}

void RobotComponent::addError(const Error& err) {
    if (!this->errorAlreadyExists(err)) {
        this->componentErrors.push_back(err);
    }
}

void RobotComponent::takeSubsystemErrors(const std::vector<Error>& subsystemErrors) {
    for (const auto& subErr : subsystemErrors) {
        this->addError(subErr);
    }
}

void RobotComponent::addDiagnosis(ErrorType type, ErrorSource source, HealthStatus status) {
    Error newError{
        .type = type, 
        .source = source
    };

    this->addError(newError);
    this->componentHealth = status;
}

HealthStatus RobotComponent::health() const {
    return this->componentHealth;
};

std::vector<Error> RobotComponent::takeErrors() {
    std::vector<Error> copyOfErrors = std::move(this->componentErrors);
    this->componentErrors.clear();

    return copyOfErrors;
}