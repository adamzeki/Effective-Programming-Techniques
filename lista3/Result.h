#ifndef RESULT_H
#define RESULT_H
#include<vector>
#include"consts.h"

template <typename T, typename E>
class Result {
public:
    Result();
    Result(const T& value);//nie musi byc referencja
    Result(E* error);
    Result(std::vector<E*>& newErrors);
    Result(const Result<T, E>& otherResult);

    ~Result();

    static Result<T, E> ok(const T& value);
    static Result<T, E> fail(E* error);
    static Result<T, E> fail(std::vector<E*>& errors);

    Result<T, E>& operator=(const Result<T, E>& otherResult);

    void addError(E* newError);
    void deepCopyAddErrors(std::vector<E*>& errors);
    bool isSuccess() const;
    T getValue();
    std::vector<E*>& getErrors();


private:
    T* value;
    std::vector<E*> errors;
};

template <typename E>
class Result<void, E> {
public:
    Result();
    Result(E* error);
    Result(std::vector<E*>& newErrors);
    Result(const Result<void, E>& otherResult);

    ~Result();

    static Result<void, E> ok();
    static Result<void, E> fail(E* error);
    static Result<void, E> fail(std::vector<E*>& errors);

    Result<void, E>& operator=(const Result<void, E>& otherResult);

    void addError(E* newError);
    void deepCopyAddErrors(std::vector<E*>& errors);
    bool isSuccess() const;
    std::vector<E*>& getErrors();

private:
    std::vector<E*> errors;
};

//<T, E> definitions
template <typename T, typename E>
Result<T, E> Result<T, E>::ok(const T& value) {
    return Result<T, E>(value);
}

template <typename T, typename E>
Result<T, E> Result<T, E>::fail(E* error) {
    return Result<T, E>(error);
}

template <typename T, typename E>
Result<T, E> Result<T, E>::fail(std::vector<E*>& errors) {
    return Result<T, E>(errors);
}

template<typename T, typename E>
Result<T, E>::Result() {
    value = 0;
}

template <typename T, typename E>
Result<T, E>::Result(const T& value) {
    T* temp = new T(value);
    value = temp;
}

template <typename T, typename E>
Result<T, E>::Result(E* error) {
    errors.push_back(error);
}

template <typename T, typename E>
Result<T, E>::Result(std::vector<E*>& newErrors) {
    for(int i=0; i<newErrors.size(); i++) {
        errors.push_back(new E(*newErrors[i]));
    }
}

template <typename T, typename E>
Result<T, E>::Result(const Result<T, E>& otherResult) {
    this->value = new T(*otherResult.value);
    for(int i=0; i < otherResult.errors.size(); i++) {
        errors.push_back(new E(*otherResult.errors[i]));
    }
}

template <typename T, typename E>
Result<T, E>::~Result() {
    delete value;
    for(int i=0; i < errors.size(); i++) {
        delete errors[i];
    }
    errors.clear();
}

template <typename T, typename E>
Result<T, E>& Result<T, E>::operator=(const Result<T, E>& otherResult) {
    if(this != &otherResult) {
        delete value;
        this->value = new T(*otherResult.value);

        for(int i=0; i<errors.size(); i++) {
            delete errors[i];
        }
        errors.clear();
        for(int i=0; i<otherResult.errors.size(); i++) {
            errors.push_back(new E(*otherResult.errors[i]));
        }
    }
    return *this;
}

template<typename T, typename E>
void Result<T, E>::addError(E* newError) {
    errors.push_back(newError);
}

template<typename T, typename E>
void Result<T, E>::deepCopyAddErrors(std::vector<E*>& newErrors) {
    for(int i=0; i<newErrors.size(); i++) {
        errors.push_back(new E(*newErrors[i]));
    }
}

template <typename T, typename E>
bool Result<T, E>::isSuccess() const{
    return errors.empty();
}

template<typename T, typename E>
T Result<T, E>::getValue() {
    return *value;
}

template <typename T, typename E>
std::vector<E*>& Result<T, E>::getErrors() {
    return errors;
}


//<void, E> definitions
template<typename E>
Result<void, E> Result<void, E>::ok() {
    return Result<void, E>();
}

template<typename E>
Result<void, E> Result<void, E>::fail(E* error) {
    return Result<void, E>(error);
}

template<typename E>
Result<void, E> Result<void, E>::fail(std::vector<E*>& errors) {
    return Result<void, E>(errors);
}

template<typename E>
Result<void, E>::Result() {

}

template<typename E>
Result<void, E>::Result(E* error) {
    errors.push_back(error);
}

template<typename E>
Result<void, E>::Result(std::vector<E*>& newErrors) {
    for(int i=0; i<newErrors.size(); i++) {
        errors.push_back(new E(*newErrors[i]));
    }
}

template<typename E>
Result<void, E>::Result(const Result<void, E>& otherResult) {
    for(int i=0; i < otherResult.errors.size(); i++) {
        errors.push_back(new E(*otherResult.errors[i]));
    }
}

template<typename E>
Result<void, E>::~Result() {
    for(int i=0; i<errors.size(); i++) {
        delete errors[i];
    }
    errors.clear();
}

template<typename E>
Result<void, E>& Result<void, E>::operator=(const Result<void, E>& otherResult) {
    if(this != &otherResult) {
        for(int i=0; i<errors.size(); i++) {
            delete errors[i];
        }
        errors.clear();
        for(int i=0; i<otherResult.errors.size(); i++) {
            errors.push_back(new E(*otherResult.errors[i]));
        }
    }
    return *this;
}

template<typename E>
void Result<void, E>::addError(E* newError) {
    errors.push_back(newError);
}

template<typename E>
void Result<void, E>::deepCopyAddErrors(std::vector<E*>& newErrors) {
    for(int i=0; i<newErrors.size(); i++) {
        errors.push_back(new E(*newErrors[i]));
    }
}

template<typename E>
bool Result<void, E>::isSuccess() const {
    return errors.empty();
}

template<typename E>
std::vector<E*>& Result<void, E>::getErrors() {
    return errors;
}

#endif //RESULT_H