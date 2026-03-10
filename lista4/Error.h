#ifndef ERROR_H
#define ERROR_H
#include<string>

class Error {
public:
    Error(std::string errName);
    Error(const Error& otherError);
    ~Error();

    Error& operator=(const Error& otherError);

    std::string toString();
private:
    std::string errName;
};

#endif //ERROR_H
