#pragma once

#include <vector>
#include <utility>

enum class HealthStatus {
    UNKNOWN,
    OK,
    DEGRADED,
    NON_FUNCTIONAL
};

enum class ErrorType {
    UNKNOWN_WEB_INTERFACE_MODE,
    NO_I2C_CONNECTION_TOF_SENSOR,
    NOT_RESPONDING

};

enum class ErrorSource {
    SCANNER, 
    ENVIRONMENTAL_MEASURE_STATION,
    SCANNER_TOF_SENSOR 

};

struct Error {
    ErrorType type;
    ErrorSource source;
};

class RobotComponent {
    protected:
        HealthStatus componentHealth = HealthStatus::UNKNOWN;
        std::vector<Error> componentErrors;

        bool errorAlreadyExists(const Error& err);
        void addError(const Error& err);
        void takeSubsystemErrors(const std::vector<Error>& subsystemErrors);

        void addDiagnosis(ErrorType type, ErrorSource source, HealthStatus status);

    public:
        virtual void checkComponent() = 0;

        HealthStatus health() const;
        std::vector<Error> takeErrors();

        virtual ~RobotComponent() = default;
};