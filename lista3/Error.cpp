#include "Error.h"

Error::Error(std::string errName) {
    this->errName = errName;
}

Error::Error(const Error& otherError) {
    this->errName = otherError.errName;
}

Error::~Error() {

}

Error& Error::operator=(const Error& otherError) {
    this->errName = otherError.errName;
    return *this;
}

std::string Error::toString() {
    return errName;
}