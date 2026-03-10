#include <iostream>
#include"Result.h"
#include"Error.h"

Result<float, Error> divider(int div) {
    if(div == 0) {
        return Result<float, Error>::fail(new Error("Cant divide by 0"));
    }
    return Result<float, Error>::ok(100/div);
}

Result<void, Error> willItFail(int val) {
    std::vector<Error*> newErrs; newErrs.push_back(new Error("Err 1")); newErrs.push_back(new Error("Err 2")); newErrs.push_back(new Error("Err 3"));
    if(val%2==0) return Result<void, Error>::fail(newErrs);
    return Result<void, Error>::ok();
}

int main() {
    std::vector<Result<float, Error> > divResults;
    std::vector<Result<void, Error> > wifResults;
    divResults.push_back(divider(5)); divResults.push_back(divider(0));
    wifResults.push_back(willItFail(1)); wifResults.push_back(willItFail(2));

    Result<float, Error> failedDivRes;
    failedDivRes = divResults[1];
    std::cout << failedDivRes.getErrors()[0]->toString() << '\n';
    
    for(int i=0; i<divResults.size(); i++) {
        if(divResults[i].isSuccess()) std::cout << divResults[i].getValue() << '\n';
        else {
            for(int j=0; j<divResults[i].getErrors().size(); j++) {
                std::cout << divResults[i].getErrors()[j]->toString() << " ";
            }
            std::cout << '\n';
        }
    }
    std::cout << '\n';
    for(int i=0; i<wifResults.size(); i++) {
        if(!wifResults[i].isSuccess()){
            for(int j=0; j<wifResults[i].getErrors().size(); j++) {
                std::cout << wifResults[i].getErrors()[j]->toString() << " ";
            }
            std::cout << '\n';
        }
    }
}
