#include <PMS5003.h>

PMS5003::PMS5003(int RXpin, int TXpin):
    serial(2),
    pms(serial),
    RXpin(RXpin),
    TXpin(TXpin)
{
}

bool PMS5003::begin() {
    this->serial.begin(
        9600,
        SERIAL_8N1,
        this->RXpin,
        this->TXpin
    );

    this->pms.passiveMode();

    return true;
}

void PMS5003::requestMeasurement() {
    this->pms.requestRead();
    this->measurementPending = true;
}

bool PMS5003::read() {
    if (this->pms.read(this->data)) {
        this->measurementPending = false;
        return true;
    }
    return  false;
}

int PMS5003::getMeasurementsCount() {
    return this->measurementsCount;
}

Measurement PMS5003::getMeasurement(int index) {
    Measurement measurement{};

    switch (index) {
    
    case 0:
        measurement.type = MeasurementTypes::PM1;
        measurement.value = this->data.PM_AE_UG_1_0;
        break;
    
    case 1:
        measurement.type = MeasurementTypes::PM2_5;
        measurement.value = this->data.PM_AE_UG_2_5;
        break;
    
    case 2:
        measurement.type = MeasurementTypes::PM10;
        measurement.value = this->data.PM_AE_UG_10_0;
        break;

    default:
        break;
    }

    return measurement;
}